#!/usr/bin/env python3
"""Smoke test do binario do DRAUGHTS num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(draughts, porta 0x98), fiel monocromatica RG6/HGR
256x192 (draughts-mono, porta 0x9E) e blocos SG6 64x48
elementos (draughts-sg6, porta 0x60; detectadas pelo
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
CPU, destino ilegal recusado, lance legal e resposta da CPU;
posicoes montadas na memoria para salto duplo obrigatorio,
promocao encerrando o lance, captura obrigatoria barrando
peca sem captura e dama capturando para tras; partida
completa em demonstracao (CPU x CPU, nivel facil) ate o fim,
com vencedor conferido por motor de regras em Python; em
maquina fresca, inicio por fogo (joystick) com cursor,
selecao, lance e resposta da CPU no nivel normal.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "draughts"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/draughts-sg6-screen.ppm" if SG6 else
    "/tmp/draughts-mono-screen.ppm" if MONO else
    "/tmp/draughts-screen.ppm")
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
             "_cursor", "_selected", "_must_jump", "_moves_done",
             "_illegal", "_games", "_winner", "_captures",
             "_pieces_left", "_last_from", "_last_to",
             "_last_was_capture", "_quiet_plies", "_score",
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


def legal_moves(board, side):
    """Motor de regras em Python (damas inglesas) p/ conferir."""
    caps, quiet = [], []
    for sq, p in enumerate(board):
        if p == 0 or (p >= 3) != (side == 1):
            continue
        r, c = sq // 8, sq % 8
        for dr, dc in ((-1, -1), (-1, 1), (1, -1), (1, 1)):
            if p == 1 and dr > 0:
                continue
            if p == 3 and dr < 0:
                continue
            r1, c1 = r + dr, c + dc
            if not (0 <= r1 < 8 and 0 <= c1 < 8):
                continue
            q = board[r1 * 8 + c1]
            if q == 0:
                quiet.append((sq, r1 * 8 + c1))
            elif (q >= 3) != (side == 1):
                r2, c2 = r + 2 * dr, c + 2 * dc
                if 0 <= r2 < 8 and 0 <= c2 < 8 \
                        and board[r2 * 8 + c2] == 0:
                    caps.append((sq, r2 * 8 + c2))
    return caps if caps else quiet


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


def wait_cpu(sim, moves_target, cap_sec=90):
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
check("inicio 12x12 vez do jogador",
      sim.var("_game_state") == 2 and sim.var("_turn") == 0
      and sim.var("_cursor") == 42
      and sum(1 for p in b if p in (1, 2)) == 12
      and sum(1 for p in b if p in (3, 4)) == 12
      and sim.var("_control_joystick_mode") == 0)

# destino ilegal: pega a peca de 42 e tenta soltar em 34
sim.press("\n"); sim.run(0.5)
check("seleciona peca", sim.var("_selected") == 42)
cursor_to(sim, 34)
sim.press("\n"); sim.run(0.5)
check("destino ilegal recusado", sim.var("_illegal") == 1
      and sim.var("_selected") == 42 and sim.var("_turn") == 0)
cursor_to(sim, 35)
sim.press("\n"); sim.run(2.0)
b = sim.board()
check("lance legal 42-35", b[35] == 1 and b[42] == 0
      and sim.var("_moves_done") >= 1,
      "ultimo=%d-%d" % (sim.var("_last_from"),
                        sim.var("_last_to")))
waited = wait_cpu(sim, 2)
b = sim.board()
check("CPU responde (nivel facil)", waited is not None
      and sim.var("_moves_done") == 2 and sim.var("_turn") == 0
      and sum(1 for p in b if p in (1, 2)) == 12
      and sum(1 for p in b if p in (3, 4)) == 12,
      "espera=%ss ultimo=%d-%d" % (waited, sim.var("_last_from"),
                                   sim.var("_last_to")))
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
    sim.poke("_selected", -1)
    sim.poke("_must_jump", -1)
    sim.poke("_winner", -1)
    sim.poke("_quiet_plies", 0)
    sim.poke("_cursor", cursor)
    sim.press("P"); sim.press("O")      # redesenha


# salto duplo obrigatorio: 42 x 24 x 10
setup_position({42: 1, 56: 1, 33: 3, 17: 3, 5: 3}, 42)
sim.press("\n"); sim.run(0.5)
cursor_to(sim, 24)
sim.press("\n"); sim.run(0.5)
b = sim.board()
check("primeiro salto continua a vez",
      b[24] == 1 and b[33] == 0 and sim.var("_turn") == 0
      and sim.var("_must_jump") == 24
      and sim.var("_selected") == 24
      and sim.var("_last_was_capture") == 1)
cursor_to(sim, 10)
sim.press("\n"); sim.run(0.5)
b = sim.board()
check("segundo salto fecha a vez",
      b[10] == 1 and b[17] == 0 and sim.var("_turn") == 1
      and sim.var("_must_jump") == -1
      and sim.var_idx("_pieces_left", 1) == 1)

# promocao por captura encerra o lance: 17 x 3 vira dama
setup_position({17: 1, 56: 1, 10: 3, 5: 3}, 17)
sim.press("\n"); sim.run(0.5)
cursor_to(sim, 3)
sim.press("\n"); sim.run(0.5)
b = sim.board()
check("promocao encerra o lance", b[3] == 2
      and sim.var("_turn") == 1 and sim.var("_must_jump") == -1)

# captura obrigatoria: peca sem captura nao pode ser pega
setup_position({42: 1, 44: 1, 33: 3, 5: 3}, 44)
ill = sim.var("_illegal")
sim.press("\n"); sim.run(0.5)
check("captura obrigatoria barra outra peca",
      sim.var("_illegal") == ill + 1
      and sim.var("_selected") == -1)
cursor_to(sim, 42)
sim.press("\n"); sim.run(0.5)
check("peca que captura pode ser pega",
      sim.var("_selected") == 42)

# dama captura para tras: 35 x 53 sobre 44
setup_position({35: 2, 44: 3, 5: 3}, 35)
sim.press("\n"); sim.run(0.5)
cursor_to(sim, 53)
sim.press("\n"); sim.run(0.5)
b = sim.board()
check("dama captura para tras", b[53] == 2 and b[44] == 0
      and sim.var("_turn") == 1)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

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
left = [sum(1 for p in b if p in (1, 2)),
        sum(1 for p in b if p in (3, 4))]
if winner in (0, 1):
    loser = 1 - winner
    end_ok = left[loser] == 0 or not legal_moves(b, loser)
else:
    end_ok = winner == 2 and (sim.var("_quiet_plies") >= 80
                              or sim.var("_moves_done") >= 200)
check("partida completa da demonstracao",
      sim.var("_game_state") == 3 and sim.var("_games") == 1
      and sim.var("_moves_done") >= 10 and end_ok
      and sim.var_idx("_pieces_left", 0) == left[0]
      and sim.var_idx("_pieces_left", 1) == left[1]
      and sim.var_idx("_captures", 0) == 12 - left[1]
      and sim.var_idx("_captures", 1) == 12 - left[0],
      "vencedor=%d lances=%d pecas=%s espera=%ss"
      % (winner, sim.var("_moves_done"), left, waited))
check("capturas espelhadas no modo de jogo",
      sim.m.memory[0x0123] == sim.var("_score"))
sim.run(3.0)                    # tela final termina de desenhar
sim.press("M"); sim.run(2.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca (nivel normal), cursor, pega e joga
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(2.5)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cursor") == 42)
sim.press("1"); sim.run(0.5)            # joystick direita
check("cursor p/ direita", sim.var("_cursor") == 43)
sim.press("Y"); sim.run(0.5)            # joystick esquerda
check("cursor volta", sim.var("_cursor") == 42)
sim.press("9"); sim.run(0.5)            # fogo pega a peca
check("fogo seleciona", sim.var("_selected") == 42)
sim.press("I"); sim.run(0.5)            # joystick sobe
sim.press("1"); sim.run(0.5)            # joystick direita
check("cursor no destino", sim.var("_cursor") == 35)
sim.press("9"); sim.run(0.5)            # fogo solta: joga
waited = wait_cpu(sim, 2, cap_sec=180)
check("fogo joga e CPU responde (normal)",
      waited is not None and sim.var("_moves_done") == 2
      and sim.var("_turn") == 0,
      "espera=%ss" % waited)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
