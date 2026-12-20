#!/usr/bin/env python3
"""Smoke ARCHERY (ZX81; troca do Pass the Parcel). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, mira/forca, tiro com carga, resultado, pausa, recomecar, relogio, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "archery"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/archery-sg6-screen.ppm" if SG6 else
    "/tmp/archery-mono-screen.ppm" if MONO else
    "/tmp/archery-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_arrows","_opt_wind","_level_no","_seconds_no","_total_pts","_angle_no","_power_no","_base_power","_arrows_no","_hits_no","_shots_no","_miss_no","_wind_no","_target_y","_arrow_x","_arrow_y","_last_result","_ev_char","_ticks","__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target


def hold_until(sim, key, var, target, ge=True, limit=4000):
    line, mask = KEY_POS[key]
    sim.pressed[line] |= mask
    ok = False
    for _ in range(limit):
        v = sim.var(var)
        if (v >= target) if ge else (v <= target):
            ok = True
            break
        sim.run(0.05)
    sim.pressed[line] &= ~mask
    return ok


def wait_var(sim, var, target, limit=1500):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        sim.run(0.1)
    return sim.var(var) == target


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/archery-title.ppm", PREVIEW_TITLE)
check("padrao 10 flechas vento normal",
      sim.var("_opt_arrows") == 10
      and sim.var("_opt_wind") == 1)
check("A flechas 15", until(sim, "_opt_arrows", 15, "A"))
check("A flechas 6", until(sim, "_opt_arrows", 6, "A"))
check("A volta p/ 10", until(sim, "_opt_arrows", 10, "A"))
check("B vento forte", until(sim, "_opt_wind", 2, "B"))
check("B vento fraco", until(sim, "_opt_wind", 0, "B"))
check("B vento normal", until(sim, "_opt_wind", 1, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

for _ in range(10):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "M")
sim.run(0.5)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_arrows_no") == 10
      and sim.var("_angle_no") == 35
      and sim.var("_shots_no") == 0
      and 72 <= sim.var("_target_y") <= 127,
      "alvo_y=%d vento=%d" % (sim.var("_target_y"),
      sim.var("_wind_no")))
save_images(sim, PPM, PREVIEW)

ang0 = sim.var("_angle_no")
hold(sim, "Q", 0.8); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_angle_no") == ang0)

hold_until(sim, "A", "_angle_no", 45)
sim.run(0.3)
check("A sobe angulo", sim.var("_angle_no") >= 45,
      "ang=%d" % sim.var("_angle_no"))
hold_until(sim, "Z", "_angle_no", 35, ge=False)
sim.run(0.3)
check("Z desce angulo", sim.var("_angle_no") <= 35)
hold_until(sim, "P", "_base_power", 65)
sim.run(0.3)
check("P sobe forca", sim.var("_base_power") >= 65)
hold_until(sim, "O", "_base_power", 55, ge=False)
sim.run(0.3)
check("O desce forca", sim.var("_base_power") <= 55)

# segurar M carrega; soltar atira
line, mask = KEY_POS["M"]
sim.pressed[line] |= mask
sim.run(1.2)
check("segurar M carrega forca",
      sim.var("_phase_no") == 1
      and sim.var("_power_no") != sim.var("_base_power"),
      "for=%d fase=%d" % (sim.var("_power_no"),
      sim.var("_phase_no")))
sim.pressed[line] &= ~mask
sim.run(1.0)
check("soltar M atira",
      sim.var("_shots_no") == 1
      and sim.var("_arrows_no") == 9
      and sim.var("_arrow_x") > 27,
      "x=%d y=%d fase=%d" % (sim.var("_arrow_x"),
      sim.var("_arrow_y"), sim.var("_phase_no")))
check("resultado do tiro",
      wait_var(sim, "_phase_no", 3, limit=300)
      or sim.var("_hits_no") + sim.var("_miss_no") == 1,
      "pts=%d res=%d" % (sim.var("_total_pts"),
      sim.var("_last_result")))
check("acerto ou erro contado",
      sim.var("_hits_no") + sim.var("_miss_no") == 1)
check("pontos coerentes",
      sim.var("_total_pts") == sim.var("_last_result")
      and sim.var("_last_result") in (0, 10, 20, 30, 50))
sim.run(2.5)
check("nova flecha apos resultado",
      sim.var("_phase_no") in (0, 4)
      and sim.var("_game_state") == 2)
check("relogio anda", sim.var("_seconds_no") >= 1,
      "seg=%d" % sim.var("_seconds_no"))

for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "\n")
sim.run(0.5)
check("pausa volta ao jogo", sim.var("_game_state") == 2)
tap(sim, "R")
for _ in range(6):
    if sim.var("_shots_no") == 0 and sim.var("_arrows_no") == 10:
        break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca",
      sim.var("_game_state") == 2
      and sim.var("_shots_no") == 0
      and sim.var("_arrows_no") == 10
      and sim.var("_total_pts") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
for _ in range(10):
    if sim2.var("_game_state") == 2: break
    tap_fast(sim2, "9")
sim2.run(0.5)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_shots_no") == 0)
hold_until(sim2, "I", "_angle_no", 45)
sim2.run(0.3)
check("joy cima sobe angulo", sim2.var("_angle_no") >= 45)
hold_until(sim2, "Q", "_angle_no", 35, ge=False)
sim2.run(0.3)
check("joy baixo desce angulo", sim2.var("_angle_no") <= 35)
hold_until(sim2, "1", "_base_power", 65)
sim2.run(0.3)
check("joy direita sobe forca",
      sim2.var("_base_power") >= 65)
line, mask = KEY_POS["9"]
sim2.pressed[line] |= mask
sim2.run(1.0)
sim2.pressed[line] &= ~mask
sim2.run(0.4)
check("joy fogo atira ao soltar",
      sim2.var("_shots_no") == 1
      and sim2.var("_arrows_no") == 9)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
