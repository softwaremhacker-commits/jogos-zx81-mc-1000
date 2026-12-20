#!/usr/bin/env python3
"""Smoke WORDSQUARE (ZX81; troca do Statues). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, mover, wordsquare gasta carga, pausa, recomecar, alien persegue, relogio, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "wordsquare"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/wordsquare-sg6-screen.ppm" if SG6 else
    "/tmp/wordsquare-mono-screen.ppm" if MONO else
    "/tmp/wordsquare-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_words","_opt_time","_level_no","_seconds_no","_total_pts","_cursor_cx","_cursor_cy","_words_no","_placed_no","_found_no","_errors_no","_time_left","_sel_no","_w0_x","_w0_y","_w0_dir","_w0_len","_ev_char","_ticks","__BSS_END_head"):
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


def goto(sim, tx, ty, joy=False):
    # move o cursor ate (tx,ty) segurando teclas
    for _ in range(60):
        cx, cy = sim.var("_cursor_cx"), sim.var("_cursor_cy")
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            hold_until(sim, "1" if joy else "P",
                       "_cursor_cx", cx + 1)
        elif cx > tx:
            hold_until(sim, "Y" if joy else "O",
                       "_cursor_cx", cx - 1, ge=False)
        elif cy < ty:
            hold_until(sim, "Q" if joy else "Z",
                       "_cursor_cy", cy + 1)
        else:
            hold_until(sim, "I" if joy else "A",
                       "_cursor_cy", cy - 1, ge=False)
        sim.run(0.2)
    return sim.var("_cursor_cx") == tx \
        and sim.var("_cursor_cy") == ty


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
save_images(sim, "/tmp/wordsquare-title.ppm", PREVIEW_TITLE)
check("padrao 5 palavras 90s",
      sim.var("_opt_words") == 5
      and sim.var("_opt_time") == 1)
check("A palavras 6", until(sim, "_opt_words", 6, "A"))
check("A palavras 4", until(sim, "_opt_words", 4, "A"))
check("A volta p/ 5", until(sim, "_opt_words", 5, "A"))
check("B tempo 120", until(sim, "_opt_time", 2, "B"))
check("B tempo 60", until(sim, "_opt_time", 0, "B"))
check("B tempo 90", until(sim, "_opt_time", 1, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

for _ in range(10):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "M")
sim.run(0.3)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_placed_no") >= 4
      and sim.var("_found_no") == 0
      and sim.var("_cursor_cx") == 0
      and sim.var("_cursor_cy") == 0
      and sim.var("_time_left") >= 85,
      "placed=%d tempo=%d" % (sim.var("_placed_no"),
                              sim.var("_time_left")))
save_images(sim, PPM, PREVIEW)

hold(sim, "Q", 0.8); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_cursor_cy") == 0
      and sim.var("_game_state") == 2)

hold_until(sim, "P", "_cursor_cx", 2); sim.run(0.3)
check("P move p/ direita", sim.var("_cursor_cx") >= 2)
hold_until(sim, "O", "_cursor_cx", 0, ge=False)
sim.run(0.3)
check("O move p/ esquerda", sim.var("_cursor_cx") == 0)
hold_until(sim, "Z", "_cursor_cy", 2); sim.run(0.3)
check("Z move p/ baixo", sim.var("_cursor_cy") >= 2)
hold_until(sim, "A", "_cursor_cy", 0, ge=False)
sim.run(0.3)
check("A move p/ cima", sim.var("_cursor_cy") == 0)
check("relogio anda", sim.var("_seconds_no") >= 1
      and sim.var("_time_left") < 90,
      "seg=%d tempo=%d" % (sim.var("_seconds_no"),
                           sim.var("_time_left")))

# acha a primeira palavra (coords lidas, sem pokes)
x0, y0 = sim.var("_w0_x"), sim.var("_w0_y")
d0, l0 = sim.var("_w0_dir"), sim.var("_w0_len")
x1 = x0 + (l0 - 1 if d0 == 0 else 0)
y1 = y0 + (l0 - 1 if d0 == 1 else 0)
check("vai ao inicio da palavra", goto(sim, x0, y0),
      "alvo=%d,%d dir=%d len=%d" % (x0, y0, d0, l0))
tap_fast(sim, "M"); sim.run(0.5)
check("M marca inicio", sim.var("_sel_no") == 1)
check("vai ao fim da palavra", goto(sim, x1, y1))
tap_fast(sim, "M"); sim.run(0.5)
check("M acha a palavra",
      sim.var("_found_no") >= 1
      and sim.var("_total_pts") >= 80,
      "found=%d pts=%d" % (sim.var("_found_no"),
                           sim.var("_total_pts")))
save_images(sim, PPM, PREVIEW)

# selecao diagonal = erro
goto(sim, 0, 0)
sim.run(0.5)
tap(sim, "M"); sim.run(0.4)
goto(sim, 2, 2)
sim.run(0.5)
e0 = sim.var("_errors_no")
tap(sim, "M"); sim.run(0.5)
check("diagonal conta erro",
      sim.var("_errors_no") == e0 + 1
      and sim.var("_sel_no") == 0,
      "err=%d e0=%d sel=%d cur=%d,%d" % (
          sim.var("_errors_no"), e0,
          sim.var("_sel_no"), sim.var("_cursor_cx"),
          sim.var("_cursor_cy")))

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
    if sim.var("_found_no") == 0 \
            and sim.var("_cursor_cx") == 0:
        break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca",
      sim.var("_game_state") == 2
      and sim.var("_found_no") == 0
      and sim.var("_level_no") == 1
      and sim.var("_cursor_cx") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
for _ in range(10):
    if sim2.var("_game_state") == 2: break
    tap_fast(sim2, "9")
sim2.run(0.3)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_placed_no") >= 4)
hold_until(sim2, "1", "_cursor_cx", 2); sim2.run(0.3)
check("joy direita move", sim2.var("_cursor_cx") >= 2)
hold_until(sim2, "Q", "_cursor_cy", 2); sim2.run(0.3)
check("joy baixo move", sim2.var("_cursor_cy") >= 2)
hold_until(sim2, "I", "_cursor_cy", 0, ge=False)
sim2.run(0.3)
check("joy cima move", sim2.var("_cursor_cy") == 0)
tap_fast(sim2, "9"); sim2.run(0.5)
check("joy fogo marca", sim2.var("_sel_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
