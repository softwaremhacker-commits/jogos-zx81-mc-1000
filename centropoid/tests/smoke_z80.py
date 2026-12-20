#!/usr/bin/env python3
"""Smoke CENTROPOID (ZX81; troca do Grandmother's Footsteps). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, viradas, perseguicao de estrela, parede, pausa, recomecar, relogio, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "centropoid"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/centropoid-sg6-screen.ppm" if SG6 else
    "/tmp/centropoid-mono-screen.ppm" if MONO else
    "/tmp/centropoid-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_time","_opt_speed","_level_no","_seconds_no","_total_pts","_stars_no","_caught_no","_lives_no","_player_x","_player_y","_dir_no","_time_left","_last_result","_ev_char","_ticks","_star_x","_star_y","_star_on","__BSS_END_head"):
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


def var_at(sim, name, i):
    addr = symbols[name] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def press(sim, ch, on=True):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def steer_to_star(sim, limit=600):
    """Persegue a primeira estrela acesa so
    com teclas (leitura de posicoes, sem poke)."""
    for _ in range(limit):
        if sim.var("_caught_no") >= 1:
            return True
        if sim.var("_game_state") != 2:
            return False
        tgt = None
        for i in range(10):
            if var_at(sim, "_star_on", i):
                tgt = (var_at(sim, "_star_x", i),
                       var_at(sim, "_star_y", i))
                break
        if tgt is None:
            return sim.var("_caught_no") >= 1
        dx = tgt[0] - sim.var("_player_x")
        dy = tgt[1] - sim.var("_player_y")
        for ch in "OPAZ":
            press(sim, ch, False)
        if abs(dx) >= abs(dy):
            press(sim, "P" if dx > 0 else "O")
        else:
            press(sim, "Z" if dy > 0 else "A")
        sim.run(0.08)
    for ch in "OPAZ":
        press(sim, ch, False)
    return sim.var("_caught_no") >= 1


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
save_images(sim, "/tmp/centropoid-title.ppm", PREVIEW_TITLE)
check("padrao tempo 45 veloc normal",
      sim.var("_opt_time") == 45
      and sim.var("_opt_speed") == 1)
check("A tempo 60", until(sim, "_opt_time", 60, "A"))
check("A tempo 30", until(sim, "_opt_time", 30, "A"))
check("A volta p/ 45", until(sim, "_opt_time", 45, "A"))
check("B veloc rapida", until(sim, "_opt_speed", 2, "B"))
check("B veloc lenta", until(sim, "_opt_speed", 0, "B"))
check("B veloc normal", until(sim, "_opt_speed", 1, "B"))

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
      and sim.var("_stars_no") >= 9
      and sim.var("_lives_no") == 3
      and sim.var("_dir_no") == 0
      and 40 <= sim.var("_time_left") <= 45,
      "tempo=%d x=%d y=%d est=%d vid=%d dir=%d joy=%d st=%d" % (
      sim.var("_time_left"), sim.var("_player_x"),
      sim.var("_player_y"), sim.var("_stars_no"),
      sim.var("_lives_no"), sim.var("_dir_no"),
      sim.var("_control_joystick_mode"),
      sim.var("_game_state")))
sim.run(0.23)
save_images(sim, PPM, PREVIEW)

x0 = sim.var("_player_x")
sim.run(1.0)
check("bicho anda sozinho",
      sim.var("_player_x") != x0
      or sim.var("_dir_no") != 0,
      "x %d->%d" % (x0, sim.var("_player_x")))

hold(sim, "Q", 0.8); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_dir_no") in (0, 1))

for key, want, nome in (("A", 2, "A vira p/ cima"),
                        ("Z", 3, "Z vira p/ baixo"),
                        ("O", 1, "O vira p/ esquerda"),
                        ("P", 0, "P vira p/ direita")):
    press(sim, key)
    ok = wait_var(sim, "_dir_no", want, limit=60)
    press(sim, key, False)
    sim.run(0.2)
    check(nome, ok, "dir=%d" % sim.var("_dir_no"))

check("persegue e pega estrela", steer_to_star(sim),
      "peg=%d est=%d pts=%d" % (sim.var("_caught_no"),
      sim.var("_stars_no"), sim.var("_total_pts")))
check("pontos da estrela",
      sim.var("_total_pts") >= 100
      and sim.var("_stars_no")
      == 10 - sim.var("_caught_no"))
check("dentro da arena",
      4 <= sim.var("_player_x") <= 118
      and 24 <= sim.var("_player_y") <= 162)
check("relogio anda", sim.var("_seconds_no") >= 1,
      "seg=%d tempo=%d" % (sim.var("_seconds_no"),
      sim.var("_time_left")))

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
    if sim.var("_caught_no") == 0 and sim.var("_stars_no") == 10:
        break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca",
      sim.var("_game_state") == 2
      and sim.var("_caught_no") <= 1
      and sim.var("_stars_no") >= 9
      and sim.var("_total_pts")
          == sim.var("_caught_no") * 100
      and sim.var("_lives_no") == 3
      and sim.var("_level_no") == 1)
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
      and sim2.var("_stars_no") == 10)
for key, want, nome in (("I", 2, "joy cima vira"),
                        ("Q", 3, "joy baixo vira"),
                        ("Y", 1, "joy esquerda vira"),
                        ("1", 0, "joy direita vira")):
    press(sim2, key)
    ok = wait_var(sim2, "_dir_no", want, limit=60)
    press(sim2, key, False)
    sim2.run(0.2)
    check(nome, ok, "dir=%d" % sim2.var("_dir_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
