#!/usr/bin/env python3
"""Smoke test do binario do SUPER CHESS num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(super-chess, porta 0x98), fiel monocromatica RG6/HGR 256x192
(super-chess-mono, porta 0x9E) e blocos SG6 64x48 elementos
(super-chess-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, opcoes (nivel/estilo/modo/cor), inicio, lance ilegal
recusado, e2-e4 com resposta do computador (nivel 1), desfazer,
e posicoes montadas na memoria para roque, captura en passant,
promocao a cavalo, xeque-mate do jogador (torre na 8a fileira)
e xeque-mate do computador (dama em g2); em maquina fresca,
inicio por fogo (joystick) com cursor e lance pelo fogo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "super-chess"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/super-chess-sg6-screen.ppm" if SG6 else
    "/tmp/super-chess-mono-screen.ppm" if MONO else
    "/tmp/super-chess-screen.ppm")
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
for name in ("_game_state", "_level", "_style", "_mode",
             "_human_side", "_side", "_castle", "_ep_sq",
             "_halfmove", "_ply_count", "_cursor_sq",
             "_selected_sq", "_last_from", "_last_to",
             "_in_check", "_legal_count", "_game_result",
             "_winner_side", "_illegal", "_games", "_board",
             "_flipped", "_control_joystick_mode", "_ticks",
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
        self.ay_regs[7] = 0xFF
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def board(self):
        base = symbols["_board"]
        out = []
        for i in range(64):
            v = self.m.memory[base + i]
            out.append(v - 256 if v & 0x80 else v)
        return out

    def set_position(self, pieces, side=1, castle=0, ep=-1,
                     cursor=12):
        base = symbols["_board"]
        for i in range(64):
            self.m.memory[base + i] = 0
        for sq, p in pieces.items():
            self.m.memory[base + sq] = p & 0xFF
        self.poke("_side", side)
        self.poke("_castle", castle)
        self.poke("_ep_sq", ep)
        self.poke("_halfmove", 0)
        self.poke("_ply_count", 0)
        self.poke("_selected_sq", -1)
        self.poke("_last_from", -1)
        self.poke("_last_to", -1)
        self.poke("_game_result", 0)
        self.poke("_winner_side", 0)
        self.poke("_game_state", 2)
        self.poke("_cursor_sq", cursor)
        self.poke("_flipped", 0)
        self.run(0.5)

    def goto(self, sq):
        """move o cursor com O/P/Q/A ate a casa sq (a1=0)"""
        for _ in range(24):
            cur = self.var("_cursor_sq")
            if cur == sq:
                return True
            cf, cr = cur & 7, cur >> 3
            tf, tr = sq & 7, sq >> 3
            if cf < tf:
                self.press("P")
            elif cf > tf:
                self.press("O")
            elif cr < tr:
                self.press("Q")
            else:
                self.press("A")
        return self.var("_cursor_sq") == sq

    def move(self, frm, to):
        self.run(1.0)
        ok = self.goto(frm)
        self.press("\n")
        self.run(1.0)
        ok = self.goto(to) and ok
        self.press("\n")
        self.run(4.0)
        return ok

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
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


# casas: a1=0 .. h8=63
E1, E2, E4, E5 = 4, 12, 28, 36
G1, F1, A1, A2, A7, A8 = 6, 5, 0, 8, 48, 56
D5, D6, H1, G2, F3, E8, G8 = 35, 43, 7, 14, 21, 60, 62

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 3 contra CPU de brancas",
      sim.var("_game_state") == 0 and sim.var("_level") == 3
      and sim.var("_mode") == 0 and sim.var("_human_side") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("1"); sim.run(0.5)
check("nivel 1 pela tecla", sim.var("_level") == 1)
sim.press("T"); sim.run(0.5)
style1 = sim.var("_style") == 1
sim.press("T"); sim.run(0.5)
check("estilo tatico/posicional", style1
      and sim.var("_style") == 0)
sim.press("V"); sim.run(0.5)
mode1 = sim.var("_mode") == 1
sim.press("V"); sim.run(0.5)
mode2 = sim.var("_mode") == 2
sim.press("V"); sim.run(0.5)
check("modos CPU/2jog/CPUxCPU", mode1 and mode2
      and sim.var("_mode") == 0)
sim.press("C"); sim.run(0.5)
black = sim.var("_human_side") == -1
sim.press("C"); sim.run(0.5)
check("escolha de cor", black and sim.var("_human_side") == 1)
sim.press("M"); sim.run(3.0)
b = sim.board()
check("inicio: brancas, 20 lances, cursor e2",
      sim.var("_game_state") == 2 and sim.var("_side") == 1
      and sim.var("_legal_count") == 20
      and sim.var("_cursor_sq") == E2
      and b[E1] == 6 and b[E8] == -6 and b[E2] == 1
      and sim.var("_control_joystick_mode") == 0)
# lance ilegal: e2-e5
sim.goto(E2); sim.press("\n"); sim.run(1.0)
sel = sim.var("_selected_sq") == E2
sim.goto(E5); sim.press("\n"); sim.run(1.0)
check("lance ilegal recusado", sel
      and sim.var("_illegal") == 1
      and sim.var("_ply_count") == 0
      and sim.board()[E2] == 1)
# e2-e4 e resposta do computador (peao segue selecionado)
sim.goto(E4); sim.press("\n"); sim.run(4.0)
b = sim.board()
check("e2-e4 e CPU responde",
      b[E4] == 1 and b[E2] == 0
      and sim.var("_ply_count") == 2
      and sim.var("_side") == 1
      and sim.var("_legal_count") > 0,
      "ultimo %d-%d" % (sim.var("_last_from"),
                        sim.var("_last_to")))
sim.run(4.0)
save_images(sim, PPM, PREVIEW)
sim.press("U"); sim.run(3.0)
b = sim.board()
check("desfazer volta ao inicio",
      sim.var("_ply_count") == 0 and b[E2] == 1 and b[E4] == 0
      and sim.var("_side") == 1)
# roque pequeno das brancas
sim.set_position({E1: 6, A1: 4, 7: 4, E8: -6, A8: -4, 63: -4},
                 side=1, castle=15, cursor=E1)
sim.move(E1, G1)
b = sim.board()
check("roque: rei g1 torre f1",
      b[G1] == 6 and b[F1] == 4 and b[E1] == 0 and b[7] == 0
      and sim.var("_ply_count") >= 1,
      "ply=%d" % sim.var("_ply_count"))
# captura en passant e5xd6
sim.set_position({E1: 6, E8: -6, E5: 1, D5: -1},
                 side=1, castle=0, ep=D6, cursor=E5)
sim.move(E5, D6)
b = sim.board()
check("en passant: peao em d6, d5 vazio",
      b[D6] == 1 and b[D5] == 0 and b[E5] == 0)
# promocao a cavalo a7-a8=N
sim.set_position({E1: 6, 63: -6, A7: 1},
                 side=1, castle=0, cursor=A7)
sim.goto(A7); sim.press("\n")
sim.goto(A8); sim.press("\n"); sim.run(0.5)
promo_state = sim.var("_game_state") == 4
sim.press("N"); sim.run(1.5)
b = sim.board()
check("promocao a cavalo", promo_state and b[A8] == 2,
      "a8=%d" % b[A8])
# xeque-mate do jogador: Ta1-a8#
sim.set_position({G1: 6, A1: 4, G8: -6, 53: -1, 54: -1, 55: -1},
                 side=1, castle=0, cursor=A1)
sim.move(A1, A8)
check("mate do jogador (Ta8#)",
      sim.var("_game_result") == 1
      and sim.var("_winner_side") == 1
      and sim.var("_game_state") == 3
      and sim.var("_in_check") == 1
      and sim.var("_legal_count") == 0,
      "resultado=%d legal=%d" % (sim.var("_game_result"),
                                 sim.var("_legal_count")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("3"); sim.run(0.5)
sim.press("M"); sim.run(3.0)
# xeque-mate do computador: ...Dxg2# apos Cb1-a3
sim.set_position({H1: 6, G2: 1, 1: 2, G8: -6, F3: -5, 28: -3},
                 side=1, castle=0, cursor=1)
sim.move(1, 16)
b = sim.board()
check("mate do computador (Dxg2#)",
      sim.var("_game_result") == 1
      and sim.var("_winner_side") == -1
      and b[G2] == -5,
      "resultado=%d vencedor=%d g2=%d"
      % (sim.var("_game_result"), sim.var("_winner_side"),
         b[G2]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, cursor e lance pelo fogo (f2-f3)
sim = Sim()
sim.run(3.0)
sim.press("1"); sim.run(0.5)
sim.press("9"); sim.run(3.0)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cursor_sq") == E2)
sim.press("1"); sim.run(1.5)            # joystick direita
check("cursor para f2", sim.var("_cursor_sq") == 13)
sim.press("9"); sim.run(1.5)            # fogo pega
check("fogo pega peao f2", sim.var("_selected_sq") == 13)
sim.press("I"); sim.run(1.5)            # joystick sobe
check("cursor para f3", sim.var("_cursor_sq") == 21)
sim.press("9"); sim.run(4.0)            # fogo solta, CPU responde
b = sim.board()
check("fogo joga f2-f3 e CPU responde",
      b[21] == 1 and b[13] == 0 and sim.var("_ply_count") == 2,
      "ply=%d" % sim.var("_ply_count"))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
