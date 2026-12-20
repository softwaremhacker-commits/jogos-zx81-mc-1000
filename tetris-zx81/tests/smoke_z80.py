#!/usr/bin/env python3
"""Smoke test do TETRIS ZX81 (troca declarada do 2048, sem edicao ZX81 confirmada): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, inicio teclado, mover/girar/queda suave/dura, linha completa com subida de nivel, pausa, fim de jogo forcado, recomeco, X, e joystick (fogo comeca e derruba, direcoes com Q descendo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tetris-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tetris-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/tetris-zx81-mono-screen.ppm" if MONO else
    "/tmp/tetris-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_lines", "_level",
             "_start_level", "_paused", "_frame_no",
             "_piece_type", "_piece_x", "_piece_y",
             "_piece_rot", "_next_type", "_pieces_locked",
             "_last_clear", "_board",
             "_control_joystick_mode",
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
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
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def board_cells(sim):
    return sum(1 for i in range(200) if sim.var_idx("_board", i))


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 1",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.5); sim.run(0.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.5); sim.run(0.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("D", 0.5); sim.run(0.5)
check("D sobe nivel inicial p/ 2", sim.var("_start_level") == 2)
# volta ao nivel 1 girando 2..9,1
for _ in range(8):
    sim.press("D", 0.4); sim.run(0.3)
check("D gira de volta ao nivel 1", sim.var("_start_level") == 1,
      "nivel=%d" % sim.var("_start_level"))
sim.press("M", 0.5); sim.run(0.5)
check("teclado comeca o jogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and 0 <= sim.var("_piece_type") <= 6
      and 0 <= sim.var("_next_type") <= 6
      and sim.var("_piece_type") != sim.var("_next_type"),
      "peca=%d prox=%d" % (sim.var("_piece_type"),
                           sim.var("_next_type")))
# mover esquerda/direita (O/P)
x0 = sim.var("_piece_x")
hold(sim, "O", 0.3)
check("O move peca p/ esquerda", sim.var("_piece_x") < x0,
      "x %d->%d" % (x0, sim.var("_piece_x")))
x1 = sim.var("_piece_x")
hold(sim, "P", 0.3)
check("P move peca p/ direita", sim.var("_piece_x") > x1,
      "x %d->%d" % (x1, sim.var("_piece_x")))
# girar (I); peca O nao muda forma mas rotacao avanca
r0 = sim.var("_piece_rot")
hold(sim, "I", 0.3)
check("I gira a peca", sim.var("_piece_rot") == (r0 + 1) % 4,
      "rot %d->%d" % (r0, sim.var("_piece_rot")))
# queda suave (Q) acelera e pontua
y0, s0 = sim.var("_piece_y"), sim.var("_score")
hold(sim, "Q", 0.8)
check("Q queda suave desce e pontua",
      sim.var("_piece_y") > y0 or sim.var("_pieces_locked") > 0,
      "y %d->%d pts %d->%d" % (y0, sim.var("_piece_y"),
                               s0, sim.var("_score")))
# queda dura (M) trava a peca e nasce outra
locked0 = sim.var("_pieces_locked")
sim.press("M", 0.4); sim.run(0.6)
check("M queda dura trava a peca",
      sim.var("_pieces_locked") == locked0 + 1
      and board_cells(sim) == 4 * sim.var("_pieces_locked")
      and sim.var("_game_state") == 2,
      "travadas=%d celulas=%d" % (sim.var("_pieces_locked"),
                                  board_cells(sim)))
# mais tres quedas duras deslocadas p/ montar a pilha da previa
for key in ("O", "O", "P", "P", "P"):
    hold(sim, key, 0.25)
    sim.press("M", 0.4); sim.run(0.5)
check("pilha cresce com quedas duras",
      sim.var("_pieces_locked") >= 5 and board_cells(sim) >= 20,
      "travadas=%d celulas=%d pts=%d" % (
          sim.var("_pieces_locked"), board_cells(sim),
          sim.var("_score")))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
# linha completa forcada: fundo cheio menos 4 casas, peca I
# horizontal encaixada pelo roteiro; lines=9 p/ subir nivel
for i in range(200):
    sim.poke_idx("_board", i, 0)
for c in range(6):
    sim.poke_idx("_board", 19 * 10 + c, 3)
sim.poke("_lines", 9)
sim.poke("_piece_type", 0)     # I
sim.poke("_piece_rot", 0)
sim.poke("_piece_x", 6)
sim.poke("_piece_y", 18)       # celulas na linha 19, col 6-9
s0 = sim.var("_score")
sim.press("M", 0.4); sim.run(1.0)
check("linha completa some, pontua e sobe nivel",
      sim.var("_last_clear") == 1
      and sim.var("_lines") == 10
      and sim.var("_level") == 2
      and sim.var("_score") >= s0 + 100
      and all(sim.var_idx("_board", 19 * 10 + c) == 0
              for c in range(10)),
      "linhas=%d nivel=%d pts %d->%d" % (
          sim.var("_lines"), sim.var("_level"), s0,
          sim.var("_score")))
# pausa com ENTER congela o relogio de quadros
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
y0 = sim.var("_piece_y")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1
      and sim.var("_frame_no") == f0
      and sim.var("_piece_y") == y0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo forcado: topo quase cheio (sem linha cheia),
# queda dura trava e a peca nova nao nasce
for i in range(200):
    sim.poke_idx("_board", i, 0)
for r in range(6):
    for c in range(1, 10):
        sim.poke_idx("_board", r * 10 + c, 2)
press_until(sim, "M", lambda: sim.var("_game_state") == 3)
sim.run(1.0)
check("pilha no topo encerra o jogo",
      sim.var("_game_state") == 3,
      "state=%d" % sim.var("_game_state"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lines") == 0
      and board_cells(sim) == 0)
sim.press("X", 0.4); sim.run(0.8)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9", 0.4); sim2.run(0.6)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
x0 = sim2.var("_piece_x")
hold(sim2, "Y", 0.3)
check("joystick esquerda move", sim2.var("_piece_x") < x0,
      "x %d->%d" % (x0, sim2.var("_piece_x")))
x1 = sim2.var("_piece_x")
hold(sim2, "1", 0.3)
check("joystick direita move", sim2.var("_piece_x") > x1,
      "x %d->%d" % (x1, sim2.var("_piece_x")))
r0 = sim2.var("_piece_rot")
hold(sim2, "I", 0.3)
check("joystick cima gira",
      sim2.var("_piece_rot") == (r0 + 1) % 4)
y0 = sim2.var("_piece_y")
hold(sim2, "Q", 0.8)
check("joystick baixo (Q) queda suave",
      sim2.var("_piece_y") > y0
      or sim2.var("_pieces_locked") > 0,
      "y %d->%d" % (y0, sim2.var("_piece_y")))
locked0 = sim2.var("_pieces_locked")
sim2.press("9", 0.4); sim2.run(0.6)
check("fogo queda dura trava a peca",
      sim2.var("_pieces_locked") == locked0 + 1
      and sim2.var("_game_state") == 2)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
