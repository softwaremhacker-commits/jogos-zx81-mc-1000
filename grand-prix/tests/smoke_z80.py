#!/usr/bin/env python3
"""Smoke GRAND PRIX: mesmo roteiro nas 3 versoes (CG6/RG6/SG6), matriz simulada, teclado e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "grand-prix"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/grand-prix-sg6-screen.ppm" if SG6 else
    "/tmp/grand-prix-mono-screen.ppm" if MONO else
    "/tmp/grand-prix-screen.ppm")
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
for name in ("_game_state","_lap","_speed_kmh","_gear","_pos_x",
             "_dist_m","_position","_score","_hi_score","_crashes",
             "_spins","_oil_hits","_overtaken","_race_frames",
             "_frame_no","_paused","_spin_timer","_opp_z","_opp_x",
             "_opp_speed","_oil_z","_oil_x","_haz_z","_haz_x",
             "_curve_now","_offroad","_finished_pos",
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
def wait_race(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2:
            return
        sim.run(0.5)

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
sim.press("M"); wait_race(sim); sim.run(0.5)
check("largada teclado pos18 marcha1",
      sim.var("_game_state") == 2 and sim.var("_position") == 18
      and sim.var("_gear") == 1 and sim.var("_lap") == 1
      and sim.var("_control_joystick_mode") == 0)
# acelera com I (cima teclado)
hold(sim, "I", 3.0)
check("acelera", sim.var("_speed_kmh") > 25, "vel=%d" % sim.var("_speed_kmh"))
save_images(sim, PPM, PREVIEW)
# teto da marcha 1
hold(sim, "I", 2.0)
check("teto marcha1", sim.var("_speed_kmh") <= 50, "vel=%d" % sim.var("_speed_kmh"))
# sobe marcha com espaco (fogo teclado), acelera mais
sim.press(" ", 0.5)
check("fogo sobe marcha", sim.var("_gear") == 2, "marcha=%d" % sim.var("_gear"))
hold(sim, "I", 2.0)
check("marcha2 mais rapido", sim.var("_speed_kmh") > 50, "vel=%d" % sim.var("_speed_kmh"))
# direcao P direita, O esquerda (pos_x muda; curva pode interferir: zera curva via dist)
sim.poke("_dist_m", 0); sim.poke("_pos_x", 0); sim.poke("_speed_kmh", 60)
hold(sim, "P", 0.5)
check("P direita", sim.var("_pos_x") > 0, "pos=%d" % sim.var("_pos_x"))
sim.poke("_pos_x", 0)
hold(sim, "O", 0.5)
check("O esquerda", sim.var("_pos_x") < 0, "pos=%d" % sim.var("_pos_x"))
# freio Q
sim.poke("_pos_x", 0); sim.poke("_speed_kmh", 100); sim.poke("_gear", 3)
hold(sim, "Q", 2.0)
check("Q freia", sim.var("_speed_kmh") < 65, "vel=%d" % sim.var("_speed_kmh"))
# desce marcha freio+fogo
sim.poke("_gear", 3); sim.poke("_speed_kmh", 80)
hold(sim, "Q ", 0.8); sim.run(0.5)
check("freio+fogo desce marcha", sim.var("_gear") == 2, "marcha=%d" % sim.var("_gear"))
# oleo roda
sim.poke("_pos_x", 0); sim.poke("_speed_kmh", 100); sim.poke("_gear", 3)
sim.poke("_oil_x", 0); sim.poke("_oil_z", 12); sim.poke("_spin_timer", 0)
oil0 = sim.var("_oil_hits"); sim.run(1.0)
check("oleo roda", sim.var("_oil_hits") == oil0 + 1 and sim.var("_spins") >= 1,
      "oleo=%d spins=%d" % (sim.var("_oil_hits"), sim.var("_spins")))
sim.poke("_spin_timer", 0)
# ultrapassagem
sim.poke("_pos_x", 0); sim.poke("_speed_kmh", 150); sim.poke("_gear", 5)
sim.poke("_opp_x", 25); sim.poke("_opp_z", 5); sim.poke("_opp_speed", 60)
pos0 = sim.var("_position"); over0 = sim.var("_overtaken"); sc0 = sim.var("_score")
sim.run(1.5)
check("ultrapassa rival", sim.var("_overtaken") >= over0 + 1 and sim.var("_position") <= pos0
      and sim.var("_score") >= sc0 + 100,
      "pos=%d over=%d" % (sim.var("_position"), sim.var("_overtaken")))
# batida em rival
sim.poke("_pos_x", 0); sim.poke("_speed_kmh", 120); sim.poke("_gear", 4)
sim.poke("_opp_x", 0); sim.poke("_opp_z", 12); sim.poke("_opp_speed", 60)
sim.poke("_spin_timer", 0)
cr0 = sim.var("_crashes"); sim.run(1.0)
check("bate no rival", sim.var("_crashes") >= cr0 + 1, "batidas=%d" % sim.var("_crashes"))
sim.poke("_spin_timer", 0)
# cone
sim.poke("_pos_x", 0); sim.poke("_speed_kmh", 120); sim.poke("_gear", 4)
sim.poke("_haz_x", 0); sim.poke("_haz_z", 12); sim.poke("_opp_z", 100)
cr0 = sim.var("_crashes"); sim.run(1.0)
check("bate no cone", sim.var("_crashes") >= cr0 + 1)
sim.poke("_spin_timer", 0)
# fora da pista freia / sair demais roda
sim.poke("_pos_x", 50); sim.poke("_speed_kmh", 60); sim.poke("_gear", 2)
sim.poke("_dist_m", 0)
sim.run(1.5)
check("fora da pista", sim.var("_offroad") == 1 or sim.var("_speed_kmh") < 60,
      "pos=%d vel=%d off=%d" % (sim.var("_pos_x"), sim.var("_speed_kmh"), sim.var("_offroad")))
sim.poke("_pos_x", 70); sim.poke("_speed_kmh", 100); sim.poke("_spin_timer", 0)
cr0 = sim.var("_crashes"); sim.run(1.5)
check("saiu demais roda/bate", sim.var("_crashes") >= cr0 + 1)
sim.poke("_spin_timer", 0); sim.poke("_pos_x", 0)
# volta e fim de corrida
sim.poke("_lap", 3); sim.poke("_dist_m", 895); sim.poke("_speed_kmh", 180)
sim.poke("_gear", 5); sim.poke("_position", 5)
hold(sim, "I", 3.0)
check("fim 3 voltas", sim.var("_game_state") == 3 and sim.var("_finished_pos") == 5,
      "estado=%d" % sim.var("_game_state"))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# pausa e abandono
sim.press("M"); wait_race(sim)
sim.press("[", 1.5); sim.run(1.5)
check("pausa", sim.var("_paused") == 1, "paused=%d estado=%d" % (sim.var("_paused"), sim.var("_game_state")))
sim.press("[", 1.5); sim.run(1.5)
check("despausa", sim.var("_paused") == 0)
sim.press("T"); sim.run(0.5)
check("T abandona", sim.var("_game_state") == 0)
check("sem violacao direcao AY", sim.direction_violations == 0,
      str(sim.direction_violations))
# joystick: fogo 9 comeca; I sobe acelera, Y esq, 1 dir, Q desce freia
sim2 = Sim(); sim2.run(3.0)
sim2.press("9"); wait_race(sim2)
check("inicio joystick", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
hold(sim2, "I", 5.0)
check("joy sobe acelera", sim2.var("_speed_kmh") > 25)
sim2.poke("_pos_x", 0); sim2.poke("_dist_m", 0); sim2.poke("_speed_kmh", 60)
hold(sim2, "Y", 0.5)
check("joy esquerda", sim2.var("_pos_x") < 0, "pos=%d" % sim2.var("_pos_x"))
sim2.poke("_pos_x", 0)
hold(sim2, "1", 0.5)
check("joy direita", sim2.var("_pos_x") > 0, "pos=%d" % sim2.var("_pos_x"))
sim2.poke("_pos_x", 0); sim2.poke("_speed_kmh", 100); sim2.poke("_gear", 3)
hold(sim2, "Q", 2.0)
check("joy desce freia", sim2.var("_speed_kmh") < 65)
g0 = sim2.var("_gear"); sim2.press("9", 1.0)
check("joy fogo sobe marcha", sim2.var("_gear") == g0 + 1)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
