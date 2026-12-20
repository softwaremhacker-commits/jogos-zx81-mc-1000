#!/usr/bin/env python3
"""Smoke test do NIGHT DRIVER (ZX81 2K, 1982; troca declarada do BurgerTime, sem edicao ZX81 confirmada): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D pista, inicio teclado, acelerar com fogo segurado e teto da marcha, marchas cima/baixo, volante esquerda/direita, soltar desacelera, curva empurra, sair da estrada bate, trafego ultrapassado vale 25, batida no trafego, meta da tempo extra, tempo esgota e reinicia, pausa, A encerra, X, e joystick (fogo comeca e acelera, volante Y/1, marchas I/Q, toque duplo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "night-driver"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/night-driver-sg6-screen.ppm" if SG6 else
    "/tmp/night-driver-mono-screen.ppm" if MONO else
    "/tmp/night-driver-screen.ppm")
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
for name in ("_game_state", "_score", "_crashes", "_track",
             "_start_track", "_speed", "_gear",
             "_player_pos", "_road_curve", "_time_frames",
             "_bonus_at", "_dist_acc", "_car_z", "_car_lane",
             "_paused", "_frame_no", "_invuln",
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


def wait_until(sim, cond, timeout=12.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def hold_key(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] &= ~mask


def press_until(sim, ch, cond, tries=10):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


def double_tap(sim, want):
    for _ in range(10):
        if sim.var("_paused") == want:
            return True
        sim.press("9", 0.15)
        sim.press("9", 0.15)
        sim.run(0.5)
    return sim.var("_paused") == want


def pause(sim):
    if sim.var("_control_joystick_mode"):
        return double_tap(sim, 1)
    return press_until(sim, "P", lambda: sim.var("_paused") == 1)


def resume(sim):
    if sim.var("_control_joystick_mode"):
        return double_tap(sim, 0)
    return press_until(sim, "P", lambda: sim.var("_paused") == 0)


def setup(sim):
    # preparo do roteiro: carro parado, reta, sem trafego perto
    pause(sim)
    sim.poke("_score", 0)
    sim.poke("_crashes", 0)
    sim.poke("_speed", 0)
    sim.poke("_gear", 1)
    sim.poke("_player_pos", 0)
    sim.poke("_road_curve", 0)
    sim.poke("_time_frames", 30 * 90)
    sim.poke("_bonus_at", 10000)
    sim.poke("_dist_acc", 0)
    sim.poke("_car_z", 100)
    sim.poke("_car_lane", 40)
    sim.poke("_invuln", 0)


def hold_until(sim, keys, cond, timeout=6.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com estrada e pista 1",
      sim.var("_game_state") == 0
      and sim.var("_start_track") == 1
      and sim.var("_track") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "cores=%s" % (sim.colors(),))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_track") == 2)
check("D muda a pista", sim.var("_start_track") == 2
      and sim.var("_track") == 2)
press_until(sim, "D", lambda: sim.var("_start_track") == 1,
            tries=20)
check("D volta a pista 1", sim.var("_start_track") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca a corrida",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_gear") == 1
      and sim.var("_speed") == 0
      and sim.var("_time_frames") > 30 * 80)
hold_key(sim, " ")
sim.run(2.0)
release(sim, " ")
sim.run(0.2)
pause(sim)  # captura fora do meio do redesenho
save_images(sim, PPM, PREVIEW)
resume(sim)

setup(sim)
resume(sim)
check("fogo segurado acelera",
      hold_until(sim, [" "], lambda: sim.var("_speed") >= 20),
      "speed=%d" % sim.var("_speed"))
hold_key(sim, " ")
sim.run(1.5)
check("marcha 1 tem teto de velocidade",
      30 <= sim.var("_speed") <= 35,
      "speed=%d" % sim.var("_speed"))
release(sim, " ")
sim.run(0.2)
press_until(sim, "7", lambda: sim.var("_gear") == 2)
check("cima sobe a marcha", sim.var("_gear") == 2)
press_until(sim, "7", lambda: sim.var("_gear") == 3)
press_until(sim, "6", lambda: sim.var("_gear") == 2)
check("baixo desce a marcha", sim.var("_gear") == 2)
setup(sim)
sim.poke("_speed", 60)
sim.poke("_gear", 3)
resume(sim)
check("volante para a esquerda",
      hold_until(sim, [" ", "5"],
                 lambda: sim.var("_player_pos") <= -10),
      "pos=%d" % sim.var("_player_pos"))
check("volante para a direita",
      hold_until(sim, [" ", "8"],
                 lambda: sim.var("_player_pos") >= 10),
      "pos=%d" % sim.var("_player_pos"))
setup(sim)
sim.poke("_speed", 60)
sim.poke("_gear", 3)
resume(sim)
check("soltar o fogo desacelera",
      wait_until(sim, lambda: sim.var("_speed") < 10, 6.0),
      "speed=%d" % sim.var("_speed"))
setup(sim)
sim.poke("_speed", 100)
sim.poke("_gear", 4)
sim.poke("_road_curve", 10)
resume(sim)
check("curva empurra o carro para fora",
      hold_until(sim, [" "],
                 lambda: sim.var("_player_pos") <= -5),
      "pos=%d curva=%d" % (sim.var("_player_pos"),
                           sim.var("_road_curve")))
setup(sim)
sim.poke("_speed", 60)
sim.poke("_gear", 3)
sim.poke("_player_pos", 80)
resume(sim)
check("sair da estrada bate e para",
      hold_until(sim, [" "],
                 lambda: sim.var("_crashes") == 1)
      and sim.var("_speed") == 0
      and sim.var("_player_pos") == 0
      and sim.var("_gear") == 1,
      "crashes=%d speed=%d" % (sim.var("_crashes"),
                               sim.var("_speed")))
setup(sim)
sim.poke("_speed", 80)
sim.poke("_gear", 3)
sim.poke("_car_z", 3)
sim.poke("_car_lane", 40)
resume(sim)
check("ultrapassar o trafego vale 25",
      hold_until(sim, [" "],
                 lambda: sim.var("_score") >= 25)
      and sim.var("_crashes") == 0,
      "score=%d" % sim.var("_score"))
setup(sim)
sim.poke("_speed", 80)
sim.poke("_gear", 3)
sim.poke("_car_z", 3)
sim.poke("_car_lane", 0)
resume(sim)
check("bater no trafego para o carro",
      hold_until(sim, [" "],
                 lambda: sim.var("_crashes") == 1)
      and sim.var("_speed") == 0,
      "crashes=%d" % sim.var("_crashes"))
setup(sim)
sim.poke("_score", 340)
sim.poke("_bonus_at", 350)
sim.poke("_speed", 80)
sim.poke("_gear", 3)
sim.poke("_car_z", 3)
sim.poke("_car_lane", 40)
t0 = sim.var("_time_frames")
resume(sim)
check("meta de pontos da tempo extra",
      hold_until(sim, [" "],
                 lambda: sim.var("_bonus_at") == 700, 8.0)
      and sim.var("_time_frames") > t0,
      "bonus=%d tempo %d->%d" % (sim.var("_bonus_at"), t0,
                                 sim.var("_time_frames")))
setup(sim)
sim.poke("_time_frames", 20)
resume(sim)
check("tempo esgotado encerra a corrida",
      wait_until(sim, lambda: sim.var("_game_state") == 3, 8.0))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M corre de novo",
      sim.var("_game_state") == 2 and sim.var("_score") == 0)
pause(sim)
fr = sim.var("_frame_no")
sim.run(1.2)
check("P pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == fr)
resume(sim)
check("P retoma", sim.var("_paused") == 0)
press_until(sim, "A", lambda: sim.var("_game_state") == 3)
check("A encerra a corrida", sim.var("_game_state") == 3)
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
setup(sim2)
check("toque duplo do fogo pausa", sim2.var("_paused") == 1)
sim2.poke("_speed", 60)
sim2.poke("_gear", 3)
resume(sim2)
check("toque duplo retoma", sim2.var("_paused") == 0)
check("joystick fogo acelera e Y guia a esquerda",
      hold_until(sim2, ["9", "Y"],
                 lambda: sim2.var("_player_pos") <= -10
                 and sim2.var("_speed") >= 50),
      "pos=%d speed=%d" % (sim2.var("_player_pos"),
                           sim2.var("_speed")))
sim2.run(3.0)  # fora da janela do toque duplo
check("joystick direita (1)",
      hold_until(sim2, ["9", "1"],
                 lambda: sim2.var("_player_pos") >= 10),
      "pos=%d" % sim2.var("_player_pos"))
press_until(sim2, "I", lambda: sim2.var("_gear") == 4)
check("joystick cima sobe a marcha (I)",
      sim2.var("_gear") == 4)
press_until(sim2, "Q", lambda: sim2.var("_gear") == 3)
check("joystick baixo desce a marcha (Q)",
      sim2.var("_gear") == 3)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
