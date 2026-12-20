#!/usr/bin/env python3
"""Smoke ZXAGON: mesmo roteiro nas 3 versoes (CG6/RG6/SG6), matriz simulada, teclado e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "zxagon"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/zxagon-sg6-screen.ppm" if SG6 else
    "/tmp/zxagon-mono-screen.ppm" if MONO else
    "/tmp/zxagon-screen.ppm")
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
for name in ("_game_state","_score_ds","_hi_score","_sides",
             "_player_angle","_world_rot","_wall_count","_deaths",
             "_survived_frames","_speed_level","_paused",
             "_rings_passed","_shape_changes","_finished",
             "_frame_no","_last_gap","_wall_r","_wall_gap",
             "_wall_sides","_wall_active",
             "_control_joystick_mode","_ticks","__BSS_END_head"):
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
def hold(sim, chars, sec):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for ch in chars:
        sim.pressed[KEY_POS[ch][0]] = 0
def wait_play(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2:
            return
        sim.run(0.5)
def poke_wall(sim, idx, r, gap, ns):
    sim.poke_idx("_wall_active", idx * 2, 1)
    sim.poke_idx("_wall_active", idx * 2 + 1, 0)
    sim.poke_idx("_wall_r", idx * 2, r)
    sim.poke_idx("_wall_r", idx * 2 + 1, 0)
    sim.poke_idx("_wall_gap", idx * 2, gap)
    sim.poke_idx("_wall_gap", idx * 2 + 1, 0)
    sim.poke_idx("_wall_sides", idx * 2, ns)
    sim.poke_idx("_wall_sides", idx * 2 + 1, 0)
def clear_walls(sim):
    for i in range(8):
        sim.poke_idx("_wall_active", i * 2, 0)
    sim.poke("_wall_count", 0)

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim(); sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0 and sum(1 for c in sim.colors() if c > 50) >= 2, str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta", sim.var("_game_state") == 0)
sim.press("M"); wait_play(sim); sim.run(0.5)
check("inicio teclado hexagono",
      sim.var("_game_state") == 2 and sim.var("_sides") == 6
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_wall_count") >= 1,
      "paredes=%d" % sim.var("_wall_count"))
f0 = sim.var("_survived_frames")
sim.run(2.0)
check("tempo corre", sim.var("_survived_frames") > f0
      and sim.var("_score_ds") >= 1,
      "frames=%d ds=%d" % (sim.var("_survived_frames"), sim.var("_score_ds")))
for _ in range(40):
    if sim.var("_frame_no") % 3 == 1:
        break
    sim.run(0.1)
save_images(sim, PPM, PREVIEW)
clear_walls(sim)
sim.poke("_player_angle", 100); sim.poke("_world_rot", 0)
hold(sim, "P", 0.6)
a1 = sim.var("_player_angle")
check("P gira horario", a1 > 100, "angulo=%d" % a1)
sim.poke("_player_angle", 100)
hold(sim, "O", 0.6)
check("O gira anti-horario", sim.var("_player_angle") < 100,
      "angulo=%d" % sim.var("_player_angle"))
sim.poke("_player_angle", 100)
hold(sim, "8", 0.6)
check("8 gira horario", sim.var("_player_angle") > 100)
sim.poke("_player_angle", 100)
hold(sim, "5", 0.6)
check("5 gira anti-horario", sim.var("_player_angle") < 100)
clear_walls(sim)
sim.poke("_player_angle", 21)
sim.poke("_world_rot", 0)
rings0 = sim.var("_rings_passed")
poke_wall(sim, 0, 24, 0, 6)
sim.poke("_wall_count", 1)
sim.run(1.5)
check("passa pela brecha", sim.var("_game_state") == 2
      and sim.var("_rings_passed") == rings0 + 1,
      "aneis=%d estado=%d" % (sim.var("_rings_passed"), sim.var("_game_state")))
clear_walls(sim)
sim.poke("_player_angle", 21)
sim.poke("_world_rot", 0)
deaths0 = sim.var("_deaths")
poke_wall(sim, 0, 24, 3, 6)
sim.poke("_wall_count", 1)
sim.run(1.5)
check("toca parede e morre", sim.var("_game_state") == 3
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_finished") == 0,
      "estado=%d mortes=%d" % (sim.var("_game_state"), sim.var("_deaths")))
check("recorde guardado", sim.var("_hi_score") >= sim.var("_score_ds"))
sim.run(2.5)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0, "estado=%d" % sim.var("_game_state"))
sim.press("M"); wait_play(sim)
clear_walls(sim)
for _ in range(60):
    clear_walls(sim)
    sim.run(0.5)
    if sim.var("_sides") != 6:
        break
check("forma muda p/ pentagono", sim.var("_sides") == 5
      and sim.var("_shape_changes") >= 1,
      "lados=%d mudancas=%d" % (sim.var("_sides"), sim.var("_shape_changes")))
sim.poke("_survived_frames", 2000)
clear_walls(sim)
sim.run(1.0)
check("velocidade sobe", sim.var("_speed_level") >= 3,
      "vel=%d" % sim.var("_speed_level"))
sim.poke("_survived_frames", 0)
clear_walls(sim)
sim.press("[", 1.5); sim.run(1.5)
clear_walls(sim)
check("pausa", sim.var("_paused") == 1, "paused=%d estado=%d" % (sim.var("_paused"), sim.var("_game_state")))
sim.press("[", 1.5); sim.run(1.0)
check("despausa", sim.var("_paused") == 0)
clear_walls(sim)
sim.press("T", 1.2); sim.run(1.0)
check("T abandona", sim.var("_game_state") == 0,
      "estado=%d" % sim.var("_game_state"))
sim.press("M"); wait_play(sim)
clear_walls(sim)
sim.poke("_survived_frames", 29990)
sim.run(2.0)
check("teto 1000s vitoria", sim.var("_game_state") == 3
      and sim.var("_finished") == 1
      and sim.var("_score_ds") == 10000,
      "estado=%d ds=%d" % (sim.var("_game_state"), sim.var("_score_ds")))
check("sem violacao direcao AY", sim.direction_violations == 0,
      str(sim.direction_violations))
sim2 = Sim(); sim2.run(3.0)
sim2.press("9"); wait_play(sim2)
check("inicio joystick", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
clear_walls(sim2)
sim2.poke("_player_angle", 100)
hold(sim2, "1", 0.6)
check("joy direita gira", sim2.var("_player_angle") > 100,
      "angulo=%d" % sim2.var("_player_angle"))
sim2.poke("_player_angle", 100)
hold(sim2, "Y", 0.6)
check("joy esquerda gira", sim2.var("_player_angle") < 100,
      "angulo=%d" % sim2.var("_player_angle"))
clear_walls(sim2)
sim2.poke("_player_angle", 21); sim2.poke("_world_rot", 0)
poke_wall(sim2, 0, 24, 0, 6); sim2.poke("_wall_count", 1)
r0 = sim2.var("_rings_passed"); sim2.run(1.5)
check("joy passa brecha", sim2.var("_rings_passed") == r0 + 1
      and sim2.var("_game_state") == 2)
clear_walls(sim2)
sim2.poke("_player_angle", 21); sim2.poke("_world_rot", 0)
poke_wall(sim2, 0, 24, 3, 6); sim2.poke("_wall_count", 1)
sim2.run(1.5)
check("joy morre na parede", sim2.var("_game_state") == 3)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
