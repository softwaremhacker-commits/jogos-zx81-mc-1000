#!/usr/bin/env python3
"""Smoke test do binario do CONNECT FOUR num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(connect-four, porta 0x98), fiel monocromatica RG6/HGR 256x192
(connect-four-mono, porta 0x9E) e blocos SG6 64x48 elementos
(connect-four-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado e partida completa
contra a CPU (jogador guloso lido do estado: vence, bloqueia e
avalia janelas) ate vitoria, derrota ou empate, com o resultado
conferido contra a grade; rodada 2 aberta pela CPU; posicao
arranjada pelo harness com coluna cheia recusada e diagonal de
quatro do jogador; Q encerrando e, em maquina fresca, inicio
por fogo (joystick) com cursor e fichas pelo fogo. Precisa do
pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "connect-four"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/connect-four-sg6-screen.ppm" if SG6 else
    "/tmp/connect-four-mono-screen.ppm" if MONO else
    "/tmp/connect-four-screen.ppm")
PREVIEW = ("preview-sg6.png" if SG6 else
           "preview-mono.png" if MONO else "preview.png")
PREVIEW_TITLE = ("preview-title-sg6.png" if SG6 else
                 "preview-title-mono.png" if MONO
                 else "preview-title.png")
EXPECT_PORT = 0x60 if SG6 else 0x9E if MONO else 0x98

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"([A-Za-z_]\w*)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_player_score", "_cpu_score",
             "_draws", "_round_no", "_wins", "_losses",
             "_illegal", "_games", "_cursor", "_board",
             "_heights", "_moves", "_player_moves",
             "_cpu_moves", "_winner", "_last_col",
             "_last_row", "_last_player", "_first_player",
             "_win_cells", "_control_joystick_mode",
             "_ticks", "__BSS_END_head"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

COL_CHARS = ["@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
             "XYZ[\\]^_", "01234567", "89:;,-./"]
KEY_POS = {}
for col, chars in enumerate(COL_CHARS):
    for row, ch in enumerate(chars):
        KEY_POS[ch] = (row, 1 << col)
KEY_POS[" "] = KEY_POS["\\"]
KEY_POS["\n"] = KEY_POS["["]
KEY_POS["\b"] = KEY_POS["]"]


class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038,
                                bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
        self.m.pc = 0x0200
        self.m.sp = 0x3FFF
        self.ay_reg = 0
        self.ay_regs = [0] * 16
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
        self.keylatch = 0xFF
        self.video_mode = None
        self.pressed = {line: 0 for line in range(8)}
        self.direction_violations = 0
        self.m.set_output_callback(self.on_output)
        self.m.set_input_callback(self.on_input)

    def on_output(self, port, value):
        port &= 0xFF
        if port == 0x80:
            self.video_mode = value
        elif port == 0x20:
            self.ay_reg = value & 0x0F
        elif port == 0x60:
            reg = self.ay_reg
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
                else:
                    self.direction_violations += 1
            self.ay_regs[reg] = value

    def on_input(self, port):
        port &= 0xFF
        if port == 0x40:
            if self.ay_reg == 15:
                if self.ay_regs[7] & 0x80:
                    self.direction_violations += 1
                    return self.ay_regs[15]
                data = 0xFF
                for line, mask in self.pressed.items():
                    if not (self.keylatch >> line) & 1:
                        data &= ~mask
                return data & 0xFF
            return self.ay_regs[self.ay_reg]
        return 0xFF

    def run(self, sec):
        steps = int(sec * 368)
        for _ in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()

    def press(self, ch, sec=0.60):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4                    # preto
            return (b >> 6) & 3
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3

    def colors(self):
        if SG6:
            counts = [0, 0, 0, 0, 0]
            for ey in range(48):
                for ex in range(64):
                    counts[self.pixel(ex, ey)] += 1
            return counts
        if MONO:
            white = sum(bin(self.m.memory[i]).count("1")
                        for i in range(0x8000, 0x8000 + 6144))
            return [256 * 192 - white, white]
        counts = [0, 0, 0, 0]
        for i in range(0x8000, 0x8000 + 6144):
            b = self.m.memory[i]
            for shift in (6, 4, 2, 0):
                counts[(b >> shift) & 3] += 1
        return counts


def save_images(sim, ppm_path, png):
    if SG6:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220),
                   (220, 30, 30), (0, 0, 0)]
        width, height = 64, 48
    elif MONO:
        palette = [(0, 0, 0), (255, 255, 255)]
        width, height = 256, 192
    else:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220),
                   (220, 30, 30)]
        width, height = 128, 192
    with open(ppm_path, "wb") as f:
        f.write(b"P6\n%d %d\n255\n" % (width, height))
        for y in range(height):
            for x in range(width):
                f.write(bytes(palette[sim.pixel(x, y)]))
    try:
        from PIL import Image
    except ImportError:
        return False
    img = Image.new("RGB", (width, height))
    img.putdata([palette[sim.pixel(x, y)]
                 for y in range(height) for x in range(width)])
    img = img.resize((512, 384 if SG6 else 768), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


def read_board(sim):
    return [sim.var_idx("_board", i) for i in range(42)]


def read_heights(sim):
    return [sim.var_idx("_heights", i) for i in range(7)]


def has_line(board, who):
    for col in range(7):
        for row in range(6):
            if board[row * 7 + col] != who:
                continue
            for dc, dr in ((1, 0), (0, 1), (1, 1), (1, -1)):
                cells = [(col + k * dc, row + k * dr)
                         for k in range(4)]
                if all(0 <= c < 7 and 0 <= r < 6
                       and board[r * 7 + c] == who
                       for c, r in cells):
                    return True
    return False


def drop_wins(board, heights, col, who):
    if heights[col] >= 6:
        return False
    b = list(board)
    b[heights[col] * 7 + col] = who
    return has_line(b, who)


def window_score(board, c0, r0, dc, dr):
    mine = theirs = 0
    for k in range(4):
        v = board[(r0 + k * dr) * 7 + c0 + k * dc]
        if v == 1:
            mine += 1
        elif v == 2:
            theirs += 1
    if mine and theirs:
        return 0
    return {3: 90, 2: 12, 1: 2}.get(mine, 0) \
        + {3: -80, 2: -10, 1: -1}.get(theirs, 0)


def evaluate(board):
    s = 0
    for r in range(6):
        for c in range(4):
            s += window_score(board, c, r, 1, 0)
    for c in range(7):
        for r in range(3):
            s += window_score(board, c, r, 0, 1)
    for c in range(4):
        for r in range(3):
            s += window_score(board, c, r, 1, 1)
            s += window_score(board, c, r + 3, 1, -1)
    for r in range(6):
        if board[r * 7 + 3] == 1:
            s += 6
        elif board[r * 7 + 3] == 2:
            s -= 6
    return s


def player_choose(board, heights):
    order = [3, 2, 4, 1, 5, 0, 6]
    for col in order:
        if drop_wins(board, heights, col, 1):
            return col
    for col in order:
        if drop_wins(board, heights, col, 2):
            return col
    best, best_score = -1, -30000
    for col in order:
        if heights[col] >= 6:
            continue
        b = list(board)
        h = list(heights)
        b[h[col] * 7 + col] = 1
        h[col] += 1
        s = evaluate(b)
        if sum(1 for j in range(7)
               if drop_wins(b, h, j, 1)) >= 2:
            s += 300
        for j in range(7):
            if h[j] >= 6:
                continue
            if drop_wins(b, h, j, 2):
                s -= 400
                continue
            b2 = list(b)
            h2 = list(h)
            b2[h2[j] * 7 + j] = 2
            h2[j] += 1
            if sum(1 for k in range(7)
                   if drop_wins(b2, h2, k, 2)) >= 2:
                s -= 300
        if s > best_score:
            best, best_score = col, s
    return best


def wait_moves(sim, target, limit=60):
    for _ in range(limit):
        if sim.var("_moves") >= target \
                or sim.var("_game_state") == 4:
            return
        sim.run(0.2)


def play_full_round(sim, preview_at=10):
    saved = False
    for _ in range(30):
        if sim.var("_game_state") != 3:
            break
        if not saved and sim.var("_moves") >= preview_at:
            sim.run(3.0)
            save_images(sim, PPM, PREVIEW)
            saved = True
        col = player_choose(read_board(sim), read_heights(sim))
        assert col >= 0
        before = sim.var("_moves")
        sim.press(str(col + 1), sec=0.35)
        wait_moves(sim, before + 2)
        sim.run(0.5)
    return saved


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0)
check("inicio por teclado: rodada 1, jogador abre",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 1
      and sim.var("_player_score") == 0
      and sim.var("_first_player") == 1
      and sim.var("_control_joystick_mode") == 0)
sim.press("\n"); sim.run(1.2)
check("grade vazia, cursor no centro",
      sim.var("_game_state") == 3 and sim.var("_moves") == 0
      and sim.var("_cursor") == 3)
sim.press("Z", sec=0.35); sim.run(0.6)
check("Z move o cursor", sim.var("_cursor") == 2)
sim.press("X", sec=0.35); sim.run(0.6)
check("X volta o cursor", sim.var("_cursor") == 3)

saved = play_full_round(sim)
check("preview de jogo gerado", saved)
board = read_board(sim)
heights = read_heights(sim)
winner = sim.var("_winner")
check("partida completa contra a CPU",
      sim.var("_game_state") == 4 and winner in (0, 1, 2)
      and sim.var("_moves") >= 7
      and sim.var("_moves") == sim.var("_player_moves")
      + sim.var("_cpu_moves")
      and sim.var("_player_moves") in (sim.var("_cpu_moves"),
                                      sim.var("_cpu_moves") + 1)
      and sum(1 for v in board if v) == sim.var("_moves")
      and sum(heights) == sim.var("_moves")
      and all(heights[c] == sum(1 for r in range(6)
                                if board[r * 7 + c])
              for c in range(7)),
      "vencedor=%d fichas=%d" % (winner, sim.var("_moves")))
check("resultado confere com a grade",
      (has_line(board, winner) if winner else
       sim.var("_moves") == 42 and not has_line(board, 1)
       and not has_line(board, 2))
      and not has_line(board, 3 - winner if winner else 1))
check("placar da rodada e espelho no modo de jogo",
      sim.var("_player_score") + sim.var("_cpu_score")
      + sim.var("_draws") == 1
      and sim.m.memory[0x0123] == sim.var("_player_score"))
score_after_round1 = sim.var("_player_score")
sim.run(1.5)
sim.press("\n"); sim.run(1.0)
check("rodada 2 anunciada, CPU abre",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 2
      and sim.var("_first_player") == 2
      and sim.var("_moves") == 0)
sim.press("\n"); wait_moves(sim, 1); sim.run(0.8)
check("CPU abriu a rodada 2",
      sim.var("_game_state") == 3 and sim.var("_moves") == 1
      and sim.var("_cpu_moves") == 1
      and sim.var("_last_player") == 2)

# posicao arranjada: coluna 1 cheia (recusa) e diagonal do
# jogador (2,1)-(3,2)-(4,3) completada soltando na coluna 5
arranged = [0] * 42
for row, v in enumerate((2, 1, 2, 1, 2, 1)):
    arranged[row * 7 + 0] = v
arranged[0 * 7 + 1] = 1
arranged[0 * 7 + 2] = 2
arranged[1 * 7 + 2] = 1
arranged[0 * 7 + 3] = 2
arranged[1 * 7 + 3] = 2
arranged[2 * 7 + 3] = 1
arranged[0 * 7 + 4] = 2
arranged[1 * 7 + 4] = 1
arranged[2 * 7 + 4] = 2
for i, v in enumerate(arranged):
    addr = symbols["_board"] + i * 2
    sim.m.memory[addr] = v & 0xFF
    sim.m.memory[addr + 1] = (v >> 8) & 0xFF
for col, h in enumerate((6, 1, 2, 3, 3, 0, 0)):
    addr = symbols["_heights"] + col * 2
    sim.m.memory[addr] = h & 0xFF
    sim.m.memory[addr + 1] = (h >> 8) & 0xFF
sim.poke("_moves", 15)
sim.poke("_winner", 0)
illegal_before = sim.var("_illegal")
sim.press("1", sec=0.35); sim.run(0.9)
check("coluna cheia recusada sem perder a vez",
      sim.var("_illegal") == illegal_before + 1
      and sim.var("_moves") == 15
      and sim.var("_game_state") == 3,
      "illegal=%d moves=%d estado=%d alturas=%s"
      % (sim.var("_illegal"), sim.var("_moves"),
         sim.var("_game_state"), read_heights(sim)))
sim.press("5", sec=0.35); sim.run(1.2)
check("diagonal de quatro vence a rodada",
      sim.var("_game_state") == 4 and sim.var("_winner") == 1
      and sim.var("_last_col") == 4 and sim.var("_last_row") == 3
      and [sim.var_idx("_win_cells", k) for k in range(4)]
      == [1, 9, 17, 25]
      and sim.var("_player_score") == score_after_round1 + 1)
sim.run(1.5)
sim.press("\n"); sim.run(1.0)
check("rodada 3 anunciada, jogador abre de novo",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 3
      and sim.var("_first_player") == 1)
sim.press("Q"); sim.run(1.0)
check("Q encerra a partida", sim.var("_game_state") == 5
      and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca e abre a rodada, cursor pelas
# direcoes e fichas pelo fogo, CPU respondendo
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.0)
check("inicio por fogo: rodada",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sim.press("9", sec=0.60); sim.run(1.2)
check("fogo abre a rodada", sim.var("_game_state") == 3
      and sim.var("_moves") == 0 and sim.var("_cursor") == 3)
sim.press("1", sec=0.60); sim.run(0.6)          # joystick direita
check("cursor vai p/ coluna 5", sim.var("_cursor") == 4)
sim.press("Y", sec=0.60); sim.run(0.6)          # joystick esquerda
check("cursor volta ao centro", sim.var("_cursor") == 3)
sim.press("9", sec=0.60); wait_moves(sim, 2); sim.run(0.8)
check("fogo solta no centro e CPU responde",
      sim.var("_moves") == 2 and sim.var("_player_moves") == 1
      and sim.var("_cpu_moves") == 1
      and sim.var("_last_player") == 2
      and read_board(sim)[3] == 1,
      "moves=%d pm=%d cm=%d last=%d centro=%d estado=%d"
      % (sim.var("_moves"), sim.var("_player_moves"),
         sim.var("_cpu_moves"), sim.var("_last_player"),
         read_board(sim)[3], sim.var("_game_state")))
sim.press("1", sec=0.60); sim.run(0.8)
sim.press("9", sec=0.60); wait_moves(sim, 4); sim.run(0.8)
check("segunda ficha pelo fogo, CPU responde de novo",
      sim.var("_moves") == 4 and sim.var("_player_moves") == 2
      and sim.var("_cpu_moves") == 2,
      "moves=%d estado=%d" % (sim.var("_moves"),
                              sim.var("_game_state")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
