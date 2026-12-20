#!/usr/bin/env python3
"""Smoke do METEORS num emulador Z80.
Troca declarada: Red Dead Redemption 2 sem edicao
ZX81; substituto confirmado Meteors (Sinclair
Research, Cassette 1 - Games, ZX81, 1981).
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, dificuldade Z/X, inicio pelo teclado,
manobra O/P/I/A, escudo warp, anos-luz, batidas
steeradas so pela matriz (sem pokes no essencial)
ate o warp zero e fim; joystick em maquina fresca
(fogo comeca, Y/1/I/Q manobram, fogo escudo, batida).
Requer z80 e Pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "meteors-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/meteors-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/meteors-zx81-mono-screen.ppm" if MONO else
    "/tmp/meteors-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_games", "_difficulty", "_warp_factor",
             "_hits", "_dodged", "_shields",
             "_light_years", "_end_reason",
             "_meteor_count", "_ship_x", "_ship_y",
             "_invuln", "_shield_timer",
             "_shield_cool", "_meteors_x",
             "_meteors_y", "_meteors_on",
             "_frame_no", "_control_joystick_mode",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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


def tap(sim, ch, hold=1.5, wait=1.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(hold)
    sim.pressed[line] &= ~mask
    sim.run(wait)


def tap_panel(sim, ch):
    tap(sim, ch, hold=3.5, wait=3.5)


def short(sim, ch):
    tap(sim, ch, hold=0.8, wait=0.2)


def var_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def steer_into_meteor(sim, left, right, want_state=None,
                      want_warp=None):
    """Dirige a nave contra o meteoro mais proximo
    abaixo dela, so digitando na matriz e lendo as
    variaveis, sem pokes."""
    for _ in range(2400):
        if sim.var("_game_state") != 2:
            return
        if want_warp is not None \
                and sim.var("_warp_factor") <= want_warp:
            return
        ship_x = sim.var("_ship_x")
        ship_y = sim.var("_ship_y")
        best = None
        for i in range(20):
            if var_at(sim, "_meteors_on", i):
                mx = var_at(sim, "_meteors_x", i)
                my = var_at(sim, "_meteors_y", i)
                if my >= ship_y - 2:
                    dist = my - ship_y
                    if best is None or dist < best[0]:
                        best = (dist, mx)
        if best is None:
            sim.run(0.2)
            continue
        target = best[1] + 1
        center = ship_x + 3
        if target < center - 1:
            ch = left
        elif target > center + 1:
            ch = right
        else:
            sim.run(0.08)
            continue
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
        sim.run(0.08)
        sim.pressed[line] &= ~mask


sim = Sim()
sim.run(4.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/meteors-title.ppm", PREVIEW_TITLE)
tap_panel(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_panel(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_panel(sim, "X")
check("X sobe dificuldade", sim.var("_difficulty") == 2)
tap_panel(sim, "Z")
check("Z volta dificuldade", sim.var("_difficulty") == 1)
tap(sim, "M", hold=0.6, wait=0.6)
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_warp_factor") == 5
      and sim.var("_ship_x") == 28
      and sim.var("_ship_y") == 9
      and sim.var("_meteor_count") >= 8,
      "state=%d warp=%d ship=%d,%d meteors=%d" % (
          sim.var("_game_state"), sim.var("_warp_factor"),
          sim.var("_ship_x"), sim.var("_ship_y"),
          sim.var("_meteor_count")))
# captura com a nave desenhada (nao no meio do
# redesenho incremental) e a tempestade em curso
for _ in range(100):
    sx = sim.var("_ship_x")
    sy = sim.var("_ship_y")
    if SG6:
        drawn = sim.pixel(sx, sy + 2) == 0
    elif MONO:
        drawn = sim.pixel(sx * 4, (sy + 2) * 4) == 0
    else:
        drawn = sim.pixel(sx * 2, (sy + 2) * 4) == 1
    if drawn:
        break
    sim.run(0.02)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("cores da partida",
      sum(1 for c in cols if c > 0) >= 2, str(cols))
x0 = sim.var("_ship_x")
short(sim, "O")
check("O move para a esquerda", sim.var("_ship_x") < x0,
      "x %d -> %d" % (x0, sim.var("_ship_x")))
x0 = sim.var("_ship_x")
short(sim, "P")
check("P move para a direita", sim.var("_ship_x") > x0,
      "x %d -> %d" % (x0, sim.var("_ship_x")))
y0 = sim.var("_ship_y")
short(sim, "I")
check("I sobe na faixa", sim.var("_ship_y") < y0,
      "y %d -> %d" % (y0, sim.var("_ship_y")))
y0 = sim.var("_ship_y")
short(sim, "A")
check("A desce na faixa", sim.var("_ship_y") > y0,
      "y %d -> %d" % (y0, sim.var("_ship_y")))
short(sim, "M")
check("M dispara o escudo warp",
      sim.var("_shields") == 1
      and sim.var("_shield_timer") > 0,
      "shields=%d timer=%d" % (sim.var("_shields"),
                               sim.var("_shield_timer")))
for _ in range(20):
    if sim.var("_light_years") > 0:
        break
    sim.run(0.5)
check("anos-luz acumulam", sim.var("_light_years") > 0
      and sim.var("_score") == sim.var("_light_years"),
      "anos=%d" % sim.var("_light_years"))
steer_into_meteor(sim, "O", "P", want_warp=4)
check("primeira batida tira 1 do warp",
      sim.var("_warp_factor") == 4
      and sim.var("_hits") >= 1
      and sim.var("_game_state") == 2,
      "warp=%d hits=%d dodged=%d" % (
          sim.var("_warp_factor"), sim.var("_hits"),
          sim.var("_dodged")))
steer_into_meteor(sim, "O", "P")
check("warp zero encerra a viagem",
      sim.var("_game_state") == 3
      and sim.var("_warp_factor") == 0
      and sim.var("_hits") == 5
      and sim.var("_end_reason") == 1
      and sim.var("_light_years") > 0,
      "state=%d warp=%d hits=%d anos=%d dodged=%d" % (
          sim.var("_game_state"), sim.var("_warp_factor"),
          sim.var("_hits"), sim.var("_light_years"),
          sim.var("_dodged")))
tap_panel(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca
sim = Sim()
sim.run(4.0)
tap(sim, "9", hold=0.6, wait=0.6)
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_warp_factor") == 5)
x0 = sim.var("_ship_x")
short(sim, "Y")   # esquerda do joystick 1
check("joystick esquerda", sim.var("_ship_x") < x0,
      "x %d -> %d" % (x0, sim.var("_ship_x")))
x0 = sim.var("_ship_x")
short(sim, "1")   # direita do joystick 1
check("joystick direita", sim.var("_ship_x") > x0,
      "x %d -> %d" % (x0, sim.var("_ship_x")))
y0 = sim.var("_ship_y")
short(sim, "I")   # cima do joystick 1
check("joystick cima", sim.var("_ship_y") < y0,
      "y %d -> %d" % (y0, sim.var("_ship_y")))
y0 = sim.var("_ship_y")
short(sim, "Q")   # Q = baixo do joystick 1
check("joystick baixo (Q)", sim.var("_ship_y") > y0,
      "y %d -> %d" % (y0, sim.var("_ship_y")))
short(sim, "9")
check("fogo do joystick dispara o escudo",
      sim.var("_shields") == 1
      and sim.var("_shield_timer") > 0,
      "shields=%d timer=%d" % (sim.var("_shields"),
                               sim.var("_shield_timer")))
sim.run(2.0)
steer_into_meteor(sim, "Y", "1", want_warp=4)
check("joystick tambem bate e perde warp",
      sim.var("_warp_factor") == 4
      and sim.var("_hits") >= 1,
      "warp=%d hits=%d" % (sim.var("_warp_factor"),
                           sim.var("_hits")))
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
