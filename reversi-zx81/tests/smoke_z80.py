#!/usr/bin/env python3
"""Smoke test do binario do REVERSI num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(reversi, porta 0x98), fiel monocromatica RG6/HGR
256x192 (reversi-mono, porta 0x9E) e blocos SG6 64x48
elementos (reversi-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, nivel facil, inicio contra a
CPU, lance ilegal recusado, lance legal F5 virando um disco
e resposta da CPU; posicoes montadas na memoria para virada
em tres direcoes, passagem de vez sem lance legal, fim com
tabuleiro cheio e empate; partida completa em demonstracao
(CPU x CPU, nivel facil) ate o fim, com vencedor e contagem
conferidos por motor de regras em Python; em maquina fresca,
inicio por fogo (joystick) com cursor, lance e resposta da
CPU no nivel normal.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "reversi"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/reversi-sg6-screen.ppm" if SG6 else
    "/tmp/reversi-mono-screen.ppm" if MONO else
    "/tmp/reversi-screen.ppm")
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
for name in ("_game_state", "_mode", "_level", "_board", "_turn",
             "_cursor", "_moves_done", "_illegal", "_games",
             "_winner", "_pieces_left", "_last_to",
             "_last_flips", "_passes", "_pass_side", "_score",
             "_control_joystick_mode", "_ticks",
             "__BSS_END_head"):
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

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

    def board(self):
        base = symbols["_board"]
        return [self.m.memory[base + i] for i in range(64)]

    def poke_board(self, pieces):
        base = symbols["_board"]
        for i in range(64):
            self.m.memory[base + i] = 0
        for sq, p in pieces.items():
            self.m.memory[base + sq] = p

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


def flips_py(board, sq, side):
    """Motor de regras em Python (Reversi) p/ conferir."""
    if board[sq]:
        return []
    r, c = sq // 8, sq % 8
    out = []
    for dr in (-1, 0, 1):
        for dc in (-1, 0, 1):
            if dr == 0 and dc == 0:
                continue
            rr, cc, run = r + dr, c + dc, []
            while 0 <= rr < 8 and 0 <= cc < 8 \
                    and board[rr * 8 + cc] == 2 - side:
                run.append(rr * 8 + cc)
                rr += dr
                cc += dc
            if run and 0 <= rr < 8 and 0 <= cc < 8 \
                    and board[rr * 8 + cc] == 1 + side:
                out += run
    return out


def legal_py(board, side):
    return [sq for sq in range(64) if flips_py(board, sq, side)]


def cursor_to(sim, target):
    """Move o cursor com O/P/Q/A ate a casa alvo."""
    for _ in range(20):
        cur = sim.var("_cursor")
        if cur == target:
            return True
        if cur // 8 > target // 8:
            sim.press("Q")
        elif cur // 8 < target // 8:
            sim.press("A")
        elif cur % 8 > target % 8:
            sim.press("O")
        else:
            sim.press("P")
    return sim.var("_cursor") == target


def wait_cpu(sim, moves_target, cap_sec=120):
    waited = 0
    while waited < cap_sec:
        if sim.var("_moves_done") >= moves_target \
                and sim.var("_game_state") in (2, 3):
            if sim.var("_game_state") == 3:
                return waited
            if sim.var("_turn") == 0 or sim.var("_mode") == 3:
                return waited
        sim.run(1.0)
        waited += 1
    return None


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo modo1 nivel2", sim.var("_game_state") == 0
      and sim.var("_mode") == 1 and sim.var("_level") == 2
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(2.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(2.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("D"); sim.run(0.5)
sim.press("D"); sim.run(0.5)
check("nivel cicla ate facil", sim.var("_level") == 1)
sim.press("M"); sim.run(2.5)
b = sim.board()
check("inicio 2x2 no centro, pretas comecam",
      sim.var("_game_state") == 2 and sim.var("_turn") == 0
      and sim.var("_cursor") == 37
      and b[27] == 2 and b[28] == 1 and b[35] == 1 and b[36] == 2
      and sum(1 for p in b if p) == 4
      and legal_py(b, 0) == [19, 26, 37, 44]
      and sim.var("_control_joystick_mode") == 0)

# lance ilegal: canto vazio nao prende ninguem
cursor_to(sim, 0)
sim.press("\n"); sim.run(0.5)
check("lance ilegal recusado", sim.var("_illegal") == 1
      and sim.var("_turn") == 0 and sim.var("_moves_done") == 0)
cursor_to(sim, 37)
sim.press("\n"); sim.run(1.0)
b = sim.board()
check("F5 jogado", b[37] == 1
      and sim.var("_moves_done") >= 1)
waited = wait_cpu(sim, 2)
b = sim.board()
left = [sum(1 for p in b if p == 1), sum(1 for p in b if p == 2)]
check("CPU responde (nivel facil)", waited is not None
      and sim.var("_moves_done") == 2 and sim.var("_turn") == 0
      and left[0] + left[1] == 6 and left[1] >= 3
      and sim.var_idx("_pieces_left", 0) == left[0]
      and sim.var_idx("_pieces_left", 1) == left[1]
      and len(legal_py(b, 0)) > 0,
      "espera=%ss discos=%s ultimo=%d virou=%d"
      % (waited, left, sim.var("_last_to"),
         sim.var("_last_flips")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)

# posicoes montadas: modo 2 jogadores
sim.press("T"); sim.run(2.5)
sim.press("2"); sim.run(0.5)
sim.press("M"); sim.run(2.5)
check("modo 2 jogadores", sim.var("_mode") == 2
      and sim.var("_game_state") == 2)


def setup_position(pieces, cursor):
    sim.poke_board(pieces)
    sim.poke("_turn", 0)
    sim.poke("_winner", -1)
    sim.poke("_passes", 0)
    sim.poke("_pass_side", -1)
    sim.poke("_cursor", cursor)
    sim.poke("_game_state", 2)


# virada em tres direcoes: 37 vira 36, 29 e 28
setup_position({35: 1, 21: 1, 19: 1, 36: 2, 28: 2, 29: 2,
                62: 1, 63: 2}, 37)
sim.press("\n"); sim.run(0.5)
b = sim.board()
check("virada em tres direcoes",
      b[37] == 1 and b[36] == 1 and b[29] == 1 and b[28] == 1
      and sim.var("_last_flips") == 3 and sim.var("_turn") == 1
      and sim.var("_pass_side") == -1)

# passagem: apos 52, brancas sem lance, pretas jogam de novo
setup_position({2: 1, 15: 1, 25: 2, 26: 2, 30: 2, 37: 2,
                47: 1, 50: 1, 51: 2, 54: 2}, 52)
sim.press("\n"); sim.run(0.5)
b = sim.board()
check("sem lance passa a vez",
      b[52] == 1 and b[51] == 1 and sim.var("_turn") == 0
      and sim.var("_pass_side") == 1 and sim.var("_passes") == 1
      and legal_py(b, 1) == [] and legal_py(b, 0) == [61],
      "legais pretas=%s" % legal_py(b, 0))
cursor_to(sim, 61)
sim.press("\n"); sim.run(0.5)
check("quem passou nao joga, o outro segue e fecha",
      sim.board()[61] == 1 and sim.board()[54] == 1
      and sim.var("_game_state") == 3
      and sim.var("_winner") == 0,
      "estado=%d vencedor=%d cursor=%d"
      % (sim.var("_game_state"), sim.var("_winner"),
         sim.var("_cursor")))

# fim com empate: ultima casa 63 vira 62 e 55, fecha 32x32
sim.run(4.0)                    # tela final e som terminam
pieces = {}
for sq in range(63):
    pieces[sq] = 1 if ((sq // 8 + sq % 8) % 2 == 0) else 2
for sq in (0, 2):
    pieces[sq] = 2
# xadrez: 63 vira 62 e 55; antes pretas 29, brancas 34
setup_position(pieces, 63)
games0 = sim.var("_games")
sim.press("\n"); sim.run(1.0)
b = sim.board()
left = [sum(1 for p in b if p == 1), sum(1 for p in b if p == 2)]
check("tabuleiro cheio empata 32x32",
      sim.var("_game_state") == 3 and sim.var("_winner") == 2
      and left == [32, 32] and sim.var("_games") == games0 + 1
      and legal_py(b, 0) == [] and legal_py(b, 1) == [],
      "discos=%s" % left)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
sim.run(2.0)
sim.press("M"); sim.run(2.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# partida completa: demonstracao CPU x CPU no nivel facil
sim = Sim()
sim.run(3.0)
sim.press("3"); sim.run(0.5)
sim.press("D"); sim.run(0.5)
sim.press("D"); sim.run(0.5)
sim.press("M"); sim.run(2.5)
check("demonstracao comeca", sim.var("_mode") == 3
      and sim.var("_level") == 1
      and sim.var("_game_state") == 2)
waited = 0
while sim.var("_game_state") != 3 and waited < 1200:
    sim.run(2.0)
    waited += 2
b = sim.board()
winner = sim.var("_winner")
left = [sum(1 for p in b if p == 1), sum(1 for p in b if p == 2)]
expect = 0 if left[0] > left[1] else 1 if left[1] > left[0] else 2
check("partida completa da demonstracao",
      sim.var("_game_state") == 3 and sim.var("_games") == 1
      and winner == expect
      and left[0] + left[1] == 4 + sim.var("_moves_done")
      and sim.var("_moves_done") >= 40
      and legal_py(b, 0) == [] and legal_py(b, 1) == []
      and sim.var_idx("_pieces_left", 0) == left[0]
      and sim.var_idx("_pieces_left", 1) == left[1],
      "vencedor=%d lances=%d discos=%s passagens=%d espera=%ss"
      % (winner, sim.var("_moves_done"), left,
         sim.var("_passes"), waited))
check("discos espelhados no modo de jogo",
      sim.m.memory[0x0123] == sim.var("_score"))
sim.run(3.0)                    # tela final termina de desenhar
sim.press("M"); sim.run(2.5)
check("fim da demo volta ao titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca (nivel normal), cursor e joga F5
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(2.5)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cursor") == 37)
sim.press("1"); sim.run(0.5)            # joystick direita
check("cursor p/ direita", sim.var("_cursor") == 38)
sim.press("Y"); sim.run(0.5)            # joystick esquerda
check("cursor volta", sim.var("_cursor") == 37)
sim.press("9"); sim.run(0.5)            # fogo joga F5
waited = wait_cpu(sim, 2, cap_sec=240)
b = sim.board()
left = [sum(1 for p in b if p == 1), sum(1 for p in b if p == 2)]
check("fogo joga e CPU responde (normal)",
      waited is not None and sim.var("_moves_done") == 2
      and sim.var("_turn") == 0 and left[0] + left[1] == 6,
      "espera=%ss discos=%s" % (waited, left))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
