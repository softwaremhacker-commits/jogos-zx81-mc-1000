#!/usr/bin/env python3
"""Smoke HANG GLIDER (ZX81 16K, S. Electronics 1983; troca do Red Rover sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hang-glider"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hang-glider-sg6-screen.ppm" if SG6 else
    "/tmp/hang-glider-mono-screen.ppm" if MONO else
    "/tmp/hang-glider-screen.ppm")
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
for name in ("_game_state","_score","_games","_level_opt","_maps_opt","_sound_opt","_glider_x","_glider_y","_altitude","_vx_no","_dist_no","_target_no","_map_no","_lives_no","_crash_no","_land_no","_thermal_no","_wins_no","_result_no","_end_reason","_phase_no","_river_c","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask






def press_poll(sim, ch, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for i in range(1600):
        sim.run(0.01)
        if until is not None and until():
            break
        if until is None and i >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2)
        t += 0.2
    return fn()


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out





sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
desenho = counts[0] > 200 if MONO else counts[1] > 20 if SG6 else counts[1] > 200 and counts[0] > 1000
check("titulo com desenho", desenho, str(counts))
save_images(sim, "/tmp/hang-glider-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A grau 2", sim.var("_level_opt") == 2)
for _ in range(4): tap_med(sim, "A")
check("A grau 6", sim.var("_level_opt") == 6)
tap_med(sim, "A"); check("A grau 1", sim.var("_level_opt") == 1)
tap_med(sim, "Z"); check("Z mapas 5", sim.var("_maps_opt") == 5)
tap_med(sim, "Z"); check("Z mapas 7", sim.var("_maps_opt") == 7)
tap_med(sim, "Z"); check("Z mapas 3", sim.var("_maps_opt") == 3)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(2.5)
check("teclado comeca limpo", sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 0 and sim.var("_score") == 0 and sim.var("_lives_no") == 3 and sim.var("_map_no") == 1 and sim.var("_altitude") >= 50, "alt=%d dist=%d" % (sim.var("_altitude"), sim.var("_dist_no")))
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
desenho = (counts[0] > 300 and counts[1] > 10000) if MONO else (counts[1] > 20 and counts[0] > 200) if SG6 else (counts[1] > 200 and counts[2] > 100 and counts[0] > 100)
check("tela de jogo com desenho", desenho, str(counts))

x0 = sim.var("_glider_x")
set_key(sim, "O", True)
wait_until(sim, lambda: sim.var("_glider_x") < x0, 10.0)
set_key(sim, "O", False); sim.run(0.5)
check("O gira esquerda", sim.var("_glider_x") < x0, "x=%d" % sim.var("_glider_x"))
set_key(sim, "P", True)
wait_until(sim, lambda: sim.var("_glider_x") >= x0, 10.0)
set_key(sim, "P", False); sim.run(0.5)
check("P gira direita", sim.var("_glider_x") >= x0 - 1, "x=%d" % sim.var("_glider_x"))
a0 = sim.var("_altitude")
hold(sim, "A", 2.5); sim.run(0.3)
check("A sobe altitude", sim.var("_altitude") > a0, "alt=%d" % sim.var("_altitude"))
a0 = sim.var("_altitude")
hold(sim, "Z", 2.5); sim.run(0.3)
check("Z pica altitude cai", sim.var("_altitude") < a0, "alt=%d" % sim.var("_altitude"))

set_key(sim, "O", True)
ok = wait_until(sim, lambda: sim.var("_crash_no") >= 1, 30.0)
set_key(sim, "O", False); sim.run(0.5)
check("margem perde asa", ok and sim.var("_lives_no") == 2, "asas=%d" % sim.var("_lives_no"))

def follow(sim, secs=700.0):
    t = 0.0
    while t < secs:
        if sim.var("_land_no") >= 1 or sim.var("_game_state") != 2:
            return
        c = arr(sim, "_river_c", 32)[25]
        x = sim.var("_glider_x")
        if x < c - 1:
            set_key(sim, "P", True)
            wait_until(sim, lambda: sim.var("_glider_x") >= arr(sim, "_river_c", 32)[25] - 1 or sim.var("_land_no") >= 1 or sim.var("_game_state") != 2, 6.0)
            set_key(sim, "P", False); t += 6.0
        elif x > c + 1:
            set_key(sim, "O", True)
            wait_until(sim, lambda: sim.var("_glider_x") <= arr(sim, "_river_c", 32)[25] + 1 or sim.var("_land_no") >= 1 or sim.var("_game_state") != 2, 6.0)
            set_key(sim, "O", False); t += 6.0
        else:
            sim.run(0.3); t += 0.3
follow(sim)
check("segue rio e pousa mapa 1", sim.var("_land_no") >= 1 and sim.var("_map_no") == 2 and sim.var("_lives_no") == 3 and sim.var("_score") > 0, "pts=%d alt=%d term=%d estado=%d asas=%d quedas=%d dist=%d x=%d c=%d" % (sim.var("_score"), sim.var("_altitude"), sim.var("_thermal_no"), sim.var("_game_state"), sim.var("_lives_no"), sim.var("_crash_no"), sim.var("_dist_no"), sim.var("_glider_x"), arr(sim,"_river_c",32)[25]))
sim.run(2.0)
save_images(sim, PPM, PREVIEW)

for _ in range(8):
    if sim.var("_game_state") == 6: break
    press_poll(sim, ":", lambda: sim.var("_game_state") == 6); sim.run(0.5)
check("pausa estado 6", sim.var("_game_state") == 6)
for _ in range(8):
    if sim.var("_game_state") == 2: break
    press_poll(sim, ":", lambda: sim.var("_game_state") == 2); sim.run(0.5)
check("volta da pausa", sim.var("_game_state") == 2)
if sim.var("_game_state") == 2:
    for _ in range(8):
        if sim.var("_game_state") == 4: break
        press_poll(sim, "D", lambda: sim.var("_game_state") == 4); sim.run(0.5)
    check("D desiste fim", sim.var("_game_state") == 4 and sim.var("_end_reason") == 3)
else:
    check("D desiste fim", sim.var("_game_state") == 4)
for _ in range(8):
    if sim.var("_game_state") == 0: break
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0); sim.run(0.5)
check("T volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(1.0)
check("nova partida limpa", sim.var("_game_state") == 2 and sim.var("_score") == 0 and sim.var("_lives_no") == 3)
for i in range(3):
    set_key(sim, "O", True)
    wait_until(sim, lambda: sim.var("_crash_no") > i or sim.var("_game_state") == 4, 40.0)
    set_key(sim, "O", False); sim.run(1.0)
check("tres quedas fim", sim.var("_game_state") == 4 and sim.var("_end_reason") == 1 and sim.var("_lives_no") == 0, "quedas=%d" % sim.var("_crash_no"))
check("AY reg7 teclado sem violacao", sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2 and sim2.var("_control_joystick_mode") == 1)
x0 = sim2.var("_glider_x")
set_key(sim2, "Y", True)
wait_until(sim2, lambda: sim2.var("_glider_x") < x0, 10.0)
set_key(sim2, "Y", False); sim2.run(0.5)
check("joy esquerda gira", sim2.var("_glider_x") < x0)
set_key(sim2, "1", True)
wait_until(sim2, lambda: sim2.var("_glider_x") >= x0, 10.0)
set_key(sim2, "1", False); sim2.run(0.5)
check("joy direita gira", sim2.var("_glider_x") >= x0 - 1)
a0 = sim2.var("_altitude")
hold(sim2, "I", 2.5); sim2.run(0.3)
check("joy cima sobe", sim2.var("_altitude") > a0, "alt=%d" % sim2.var("_altitude"))
a0 = sim2.var("_altitude")
hold(sim2, "Q", 2.5); sim2.run(0.3)
check("joy baixo pica (Q)", sim2.var("_altitude") < a0, "alt=%d" % sim2.var("_altitude"))
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta", sim2.var("_game_state") == 2)
check("AY reg7 joystick sem violacao", sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
