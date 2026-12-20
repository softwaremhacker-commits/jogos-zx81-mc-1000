#!/usr/bin/env python3
"""Smoke MIND THAT METEOR (ZX81 1K; troca declarada de Operation). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/N/2, ajuda, bot pilota com O/P/A/Z desviando dos meteoros ate atravessar, colisao forcada pelo bot suicida, pausa, joystick 1 sem misturar teclado."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mind-that-meteor"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mind-that-meteor-sg6-screen.ppm" if SG6 else
    "/tmp/mind-that-meteor-mono-screen.ppm" if MONO else
    "/tmp/mind-that-meteor-screen.ppm")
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
             "_round_no", "_frame_no",
             "_skill_mode", "_time_left",
             "_control_joystick_mode",
             "_players_mode", "_phase_no",
             "_speed_no", "_turn_no",
             "_cursor_no", "_sel_no",
             "_ship_x", "_ship_y",
             "_lives_no", "_level_no",
             "_meteors_no", "_crossings_no",
             "_hits_no", "_near_no",
             "_lost_no", "_levels_done",
             "_dist_no", "_best_dist",
             "_mx", "_my", "_ticks",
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.2)
    sim.run(0.35)


def arr(sim, name, n):
    a = symbols[name]
    out = []
    for i in range(n):
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out



def arr(sim, name, n):
    a = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[a + 2*i] | (sim.m.memory[a + 2*i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out

def consistent(sim):
    if not (2 <= sim.var("_ship_x") <= 120):
        return False
    if not (21 <= sim.var("_ship_y") <= 176):
        return False
    if not (8 <= sim.var("_meteors_no") <= 20):
        return False
    if not (0 <= sim.var("_lives_no") <= 5):
        return False
    if sim.var("_score") < 0:
        return False
    return True

def press(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask

def bot(sim, seconds, suicide=False):
    """Pilota p/ direita desviando (ou mirando) meteoros, so O/P/A/Z."""
    steps = int(seconds / 0.1)
    ok = True
    for _ in range(steps):
        if sim.var("_game_state") != 2:
            break
        sx = sim.var("_ship_x"); sy = sim.var("_ship_y")
        n = sim.var("_meteors_no")
        mxs = arr(sim, "_mx", n); mys = arr(sim, "_my", n)
        # alvo vertical: longe do meteoro mais proximo a frente
        ty = 98
        best = 999
        for i in range(n):
            dx = mxs[i] - sx
            if suicide:
                if -5 < dx < 60 and abs(mys[i]-sy) < best:
                    best = abs(mys[i]-sy); ty = mys[i]
            else:
                if -5 < dx < 42:
                    danger = abs(mys[i] - sy)
                    if danger < 26:
                        ty = mys[i] + 44 if mys[i] < 98 else mys[i] - 44
        ty = max(24, min(172, ty))
        press(sim, "P", True)
        press(sim, "O", False)
        press(sim, "A", sy > ty + 3)
        press(sim, "Z", sy < ty - 3)
        sim.run(0.1)
        if not consistent(sim):
            ok = False
            break
    for ch in "OPAZ":
        press(sim, ch, False)
    return ok

sim = Sim()
sim.run(2.0)
check("titulo", sim.var("_game_state") == 0, sim.var("_round_no"))
check("modo video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
cols = sim.colors()
check("titulo desenhado", max(cols) < sum(cols) * 0.98, cols)
check("sem violacao AY reg7", sim.direction_violations == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

tap(sim, "A"); tap(sim, "A"); tap(sim, "A")
check("velocidade volta 1", sim.var("_speed_no") == 1)
tap(sim, "Z")
check("meteoros 16", sim.var("_meteors_no") == 16)
tap(sim, "Z")
check("meteoros 8", sim.var("_meteors_no") == 8)
tap(sim, "Z")
check("meteoros 12", sim.var("_meteors_no") == 12)
tap(sim, "N")
check("vidas 5", sim.var("_lives_no") == 5)
tap(sim, "2"); tap(sim, "2"); tap(sim, "2")
check("nivel volta 1", sim.var("_level_no") == 1)
tap(sim, "H"); sim.run(3.0)
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(3.0)
check("volta titulo", sim.var("_game_state") == 0)
tap(sim, "M")
check("comeca teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("campo inicial", sim.var("_meteors_no") == 12
      and sim.var("_ship_x") == 4,
      (sim.var("_meteors_no"), sim.var("_ship_x")))
check("consistente inicial", consistent(sim))
check("fase pronto", sim.var("_phase_no") == 0)

# bot atravessa desviando
ok = bot(sim, 40.0)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
c2 = sim.colors()
check("campo desenhado", max(c2) < sum(c2) * 0.98, c2)
check("invariantes bot", ok)
check("progresso ou travessia",
      sim.var("_best_dist") >= 60
      or sim.var("_crossings_no") >= 1,
      (sim.var("_best_dist"), sim.var("_crossings_no"),
       sim.var("_hits_no")))
check("pontos", sim.var("_score") >= 5, sim.var("_score"))
check("travessia completa", sim.var("_crossings_no") >= 1,
      (sim.var("_crossings_no"), sim.var("_hits_no"),
       sim.var("_lives_no")))
check("nivel subiu", sim.var("_level_no") >= 2,
      sim.var("_level_no"))

# pausa e retoma
tap(sim, "["); sim.run(3.0)
check("pausa", sim.var("_game_state") == 3)
tap(sim, "["); sim.run(3.0)
check("retoma", sim.var("_game_state") == 2)

# bot suicida: mira nos meteoros p/ colidir
hits0 = sim.var("_hits_no")
lives0 = sim.var("_lives_no")
bot(sim, 45.0, suicide=True)
check("colisao perde vida",
      sim.var("_hits_no") > hits0
      or sim.var("_lives_no") < lives0
      or sim.var("_game_state") == 5,
      (hits0, sim.var("_hits_no"), lives0,
       sim.var("_lives_no")))
check("consistente apos colisao", consistent(sim)
      or sim.var("_game_state") == 5)
check("sem violacao AY reg7 fim",
      sim.direction_violations == 0)
hold(sim, "T", 1.0); sim.run(4.0)
if sim.var("_game_state") == 5:
    tap(sim, "M"); sim.run(3.0)
check("volta titulo", sim.var("_game_state") == 0,
      sim.var("_game_state"))

# joystick 1: fogo (9) comeca; O nao mistura; 1 move
tap_fast(sim, "9"); sim.run(0.5)
check("comeca joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sx0 = sim.var("_ship_x")
hold(sim, "O", 0.5); sim.run(0.3)
check("teclado ignorado no joystick",
      sim.var("_ship_x") == sx0,
      (sx0, sim.var("_ship_x")))
hold(sim, "1", 0.5); sim.run(0.3)
check("joy direita move", sim.var("_ship_x") > sx0,
      (sx0, sim.var("_ship_x")))
sy0 = sim.var("_ship_y")
hold(sim, "Q", 0.5); sim.run(0.3)
check("joy baixo Q move", sim.var("_ship_y") > sy0,
      (sy0, sim.var("_ship_y")))
check("consistente joystick", consistent(sim))
hold(sim, "T", 1.0); sim.run(4.0)
check("T volta titulo", sim.var("_game_state") == 0)

print("SMOKE %d/%d" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
