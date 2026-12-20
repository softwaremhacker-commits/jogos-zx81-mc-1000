#!/usr/bin/env python3
"""Smoke test do DEFLEXX ZX81 (troca declarada: Galaga sem edicao ZX81 confirmada; Deflexx DK'Tronics 1981 confirmado): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, inicio teclado, bola cardinal, O poe / e desvia, P poe barra invertida e desvia, alvo tocado pontua e renova, defletor inverte na batida, borda rebate 180, pausa, tempo esgotado encerra, recomeco, X, e joystick (fogo comeca, esq/dir poem defletores)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "deflexx-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/deflexx-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/deflexx-zx81-mono-screen.ppm" if MONO else
    "/tmp/deflexx-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_level",
             "_start_level", "_paused", "_frame_no",
             "_ball_x", "_ball_y", "_ball_dx", "_ball_dy",
             "_target_x", "_target_y", "_targets_hit",
             "_deflectors", "_time_left", "_grid",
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


def var16(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF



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
for _ in range(7):
    sim.press("D", 0.4); sim.run(0.3)
check("D gira de volta ao nivel 1", sim.var("_start_level") == 1,
      "nivel=%d" % sim.var("_start_level"))
sim.press("M", 0.5); sim.run(0.5)
check("teclado comeca, bola cardinal, tempo cheio",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_targets_hit") == 0
      and sim.var("_deflectors") == 0
      and sim.var("_time_left") > 800,
      "bola=(%d,%d) d=(%d,%d) tempo=%d" % (
          sim.var("_ball_x"), sim.var("_ball_y"),
          sim.var("_ball_dx"), sim.var("_ball_dy"),
          sim.var("_time_left")))
x0 = sim.var("_ball_x")
sim.run(1.0)
check("bola anda sozinha na horizontal",
      sim.var("_ball_x") != x0 and sim.var("_ball_dy") == 0,
      "x %d->%d" % (x0, sim.var("_ball_x")))

def park(sim, x, y, dx, dy, tx=2, ty=2):
    sim.poke("_ball_x", x); sim.poke("_ball_y", y)
    sim.poke("_ball_dx", dx); sim.poke("_ball_dy", dy)
    sim.poke("_target_x", tx); sim.poke("_target_y", ty)
    sim.poke("_time_left", 900)

# O poe / na bola andando p/ direita: desvia p/ cima
park(sim, 14, 18, 1, 0)
sim.press("O", 0.4); sim.run(0.3)
check("O poe defletor / e desvia p/ cima",
      sim.var("_deflectors") == 1
      and sim.var("_ball_dx") == 0
      and sim.var("_ball_dy") == -1,
      "d=(%d,%d) defl=%d" % (sim.var("_ball_dx"),
                             sim.var("_ball_dy"),
                             sim.var("_deflectors")))
# P poe \ na bola subindo: desvia p/ esquerda
park(sim, 10, 22, 0, -1)
sim.press("P", 0.4); sim.run(0.3)
check("P poe defletor invertido e desvia p/ esquerda",
      sim.var("_deflectors") == 2
      and sim.var("_ball_dx") == -1
      and sim.var("_ball_dy") == 0,
      "d=(%d,%d) defl=%d" % (sim.var("_ball_dx"),
                             sim.var("_ball_dy"),
                             sim.var("_deflectors")))
# alvo a frente: tocar pontua, renova alvo e tempo
park(sim, 10, 18, 1, 0, tx=13, ty=18)
score0 = sim.var("_score")
for _ in range(10):
    sim.run(0.5)
    if sim.var("_targets_hit") >= 1:
        break
check("tocar o alvo pontua e poe outro alvo",
      sim.var("_targets_hit") == 1
      and sim.var("_score") > score0
      and sim.var("_time_left") > 700
      and sim.var("_deflectors") == 2,
      "pts=%d alvo=(%d,%d)" % (sim.var("_score"),
                               sim.var("_target_x"),
                               sim.var("_target_y")))
# defletor existente inverte na batida: / em (16,10),
# bola vem da esquerda -> sobe e a celula vira 2 (\)
sim.poke_idx("_grid", 10 * 28 + 16, 1)
park(sim, 12, 10, 1, 0)
for _ in range(12):
    sim.run(0.4)
    if sim.var("_ball_dy") == -1:
        break
check("bola bate no defletor, desvia e ele inverte",
      sim.var("_ball_dy") == -1
      and sim.var_idx("_grid", 10 * 28 + 16) == 2,
      "d=(%d,%d) celula=%d" % (sim.var("_ball_dx"),
                               sim.var("_ball_dy"),
                               sim.var_idx("_grid", 10 * 28 + 16)))
# borda rebate a 180 graus
park(sim, 1, 10, -1, 0)
for _ in range(8):
    sim.run(0.4)
    if sim.var("_ball_dx") == 1:
        break
check("borda rebate a bola a 180 graus",
      sim.var("_ball_dx") == 1 and sim.var("_ball_x") >= 0,
      "bola=(%d,%d) d=(%d,%d)" % (sim.var("_ball_x"),
                                  sim.var("_ball_y"),
                                  sim.var("_ball_dx"),
                                  sim.var("_ball_dy")))
sim.run(0.3)
# pausa com ENTER congela quadros e tempo
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no"); t0 = sim.var("_time_left")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0
      and sim.var("_time_left") == t0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# tempo esgotado encerra
sim.poke("_time_left", 5)
for _ in range(8):
    sim.run(0.5)
    if sim.var("_game_state") == 3:
        break
check("tempo esgotado encerra o jogo",
      sim.var("_game_state") == 3,
      "state=%d" % sim.var("_game_state"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2, tries=12)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2
      and sim.var("_deflectors") == 0
      and sim.var("_time_left") > 0,
      "state=%d pts=%d alvos=%d defl=%d" % (
          sim.var("_game_state"), sim.var("_score"),
          sim.var("_targets_hit"), sim.var("_deflectors")))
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
park(sim2, 14, 18, 1, 0)
sim2.press("Y", 0.4); sim2.run(0.3)   # joystick esquerda
check("joystick esquerda poe / e desvia p/ cima",
      sim2.var("_deflectors") == 1
      and sim2.var("_ball_dy") == -1,
      "d=(%d,%d)" % (sim2.var("_ball_dx"), sim2.var("_ball_dy")))
park(sim2, 10, 22, 0, -1)
sim2.press("1", 0.4); sim2.run(0.3)   # joystick direita
check("joystick direita poe invertido e desvia p/ esquerda",
      sim2.var("_deflectors") == 2
      and sim2.var("_ball_dx") == -1,
      "d=(%d,%d)" % (sim2.var("_ball_dx"), sim2.var("_ball_dy")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo de partida natural, sem pokes
sim3 = Sim()
sim3.run(3.0)
sim3.press("M", 0.5); sim3.run(1.2)
sim3.press("O", 0.4); sim3.run(1.0)
sim3.press("P", 0.4); sim3.run(1.2)
check("partida natural com defletores p/ previa",
      sim3.var("_game_state") == 2
      and sim3.var("_deflectors") >= 2,
      "defl=%d bola=(%d,%d)" % (sim3.var("_deflectors"),
                                sim3.var("_ball_x"),
                                sim3.var("_ball_y")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
