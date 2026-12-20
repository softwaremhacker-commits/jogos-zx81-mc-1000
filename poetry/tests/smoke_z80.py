#!/usr/bin/env python3
"""Smoke POETRY (ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, cursor nas opcoes, dica, erro custa vida, completar poema lendo a posicao da rima certa (sem poke), pausa, recomecar, relogio, joystick e fogo+baixo."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "poetry"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/poetry-sg6-screen.ppm" if SG6 else
    "/tmp/poetry-mono-screen.ppm" if MONO else
    "/tmp/poetry-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_mine","_last_result","_ev_char","_ticks","_verse_no","_hint_no","_poem_hits","__BSS_END_head"):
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


def tap2(sim, ch):
    hold(sim, ch, 0.6)
    sim.run(1.2)


def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)


def wait_phase(sim, target, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == target:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == target


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def goto_option(sim, target, down="Z", up="A"):
    for _ in range(8):
        if sim.var("_cursor_y") == target:
            return True
        if sim.var("_cursor_y") < target:
            tap_move(sim, down)
        else:
            tap_move(sim, up)
    return sim.var("_cursor_y") == target


sim = Sim()
sim.run(4.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/poetry-title.ppm", PREVIEW_TITLE)
check("tempo normal meta 3",
      sim.var("_opt_speed") == 1
      and sim.var("_opt_lives") == 3)
check("A tempo curto", until(sim, "_opt_speed", 2, "A"))
check("A tempo longo", until(sim, "_opt_speed", 0, "A"))
check("A tempo curto p/ roteiro",
      until(sim, "_opt_speed", 2, "A"))
check("B meta 5", until(sim, "_opt_lives", 5, "B"))
check("B meta 3", until(sim, "_opt_lives", 3, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

for _ in range(10):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "M")
sim.run(0.5)
check("teclado comeca poema",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_phase_no") == 1
      and sim.var("_lives_no") == 3
      and sim.var("_cursor_x") == 0
      and sim.var("_cursor_y") == 0
      and 0 <= sim.var("_verse_no") < 12,
      "verso=%d" % sim.var("_verse_no"))
sim.run(2.0)
save_images(sim, PPM, PREVIEW)
check("rima certa entre opcoes",
      0 <= sim.var("_view_left") <= 2
      and arr(sim, "_mine", sim.var("_view_left")) == 0)
check("tempo do verso correndo",
      sim.var("_time_left") > 0,
      "tempo=%d" % sim.var("_time_left"))

y0 = sim.var("_cursor_y")
hold(sim, "Q", 0.5); sim.run(0.2)
check("Q inerte no teclado",
      sim.var("_cursor_y") == y0,
      "y %d -> %d" % (y0, sim.var("_cursor_y")))
hold_until(sim, "Z", "_cursor_y", 2)
sim.run(0.2)
check("Z opcao p/ baixo", sim.var("_cursor_y") == 2,
      "y=%d" % sim.var("_cursor_y"))
hold_until(sim, "A", "_cursor_y", 0, ge=False)
sim.run(0.2)
check("A opcao p/ cima", sim.var("_cursor_y") == 0,
      "y=%d" % sim.var("_cursor_y"))
check("P opcao seguinte", goto_option(sim, 1, "P", "O"))
check("O opcao anterior", goto_option(sim, 0, "P", "O"))

tap2(sim, "K")
check("K dica elimina errada",
      sim.var("_peeks_no") >= 1
      and sim.var("_hint_no") >= 0
      and sim.var("_hint_no") != sim.var("_view_left"),
      "dica=%d certa=%d" % (sim.var("_hint_no"),
                            sim.var("_view_left")))

wrong = [i for i in range(3)
         if i != sim.var("_view_left")
         and i != sim.var("_hint_no")][0]
goto_option(sim, wrong)
tap2(sim, "M")
check("erro custa vida e avanca verso",
      sim.var("_lives_no") == 2
      and sim.var("_cursor_x") == 1
      and sim.var("_turns_no") >= 1,
      "vida=%d verso=%d" % (sim.var("_lives_no"),
                            sim.var("_cursor_x")))

for _ in range(12):
    if sim.var("_done_no") >= 1:
        break
    goto_option(sim, sim.var("_view_left"))
    tap2(sim, "M")
sim.run(0.5)
check("poema completado rimando",
      sim.var("_done_no") >= 1
      and sim.var("_level_no") >= 2
      and sim.var("_matches_no") >= 3,
      "poema=%d niv=%d acertos=%d" % (
          sim.var("_done_no"), sim.var("_level_no"),
          sim.var("_matches_no")))
check("pontos do poema",
      sim.var("_total_pts") >= 75
      and sim.var("_score") == sim.var("_total_pts"),
      "pts=%d" % sim.var("_total_pts"))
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
sim.run(0.5)
check("R recomeca",
      sim.var("_game_state") == 2
      and sim.var("_total_pts") == 0
      and sim.var("_done_no") == 0
      and sim.var("_level_no") == 1
      and sim.var("_lives_no") == 3
      and sim.var("_cursor_x") == 0,
      "pts=%d poema=%d" % (sim.var("_total_pts"),
                           sim.var("_done_no")))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(4.0)
for _ in range(10):
    if sim2.var("_game_state") == 2: break
    tap_fast(sim2, "9")
sim2.run(0.4)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_lives_no") == 3)
hold_until(sim2, "Q", "_cursor_y", 2)
sim2.run(0.2)
check("joy baixo (Q) opcao", sim2.var("_cursor_y") == 2,
      "y=%d" % sim2.var("_cursor_y"))
hold_until(sim2, "I", "_cursor_y", 0, ge=False)
sim2.run(0.2)
check("joy cima opcao", sim2.var("_cursor_y") == 0,
      "y=%d" % sim2.var("_cursor_y"))
check("joy direita opcao seguinte",
      goto_option(sim2, 1, "1", "Y"))
check("joy esquerda opcao anterior",
      goto_option(sim2, 0, "1", "Y"))
t0 = sim2.var("_turns_no")
tap2(sim2, "9")
check("joy fogo escolhe palavra",
      sim2.var("_turns_no") > t0,
      "escolhas=%d" % sim2.var("_turns_no"))
sim2.run(2.0)
for ch in ("9", "Q"):
    line, mask = KEY_POS[ch]
    sim2.pressed[line] |= mask
sim2.run(1.8)
sim2.run(2.0)
for ch in ("9", "Q"):
    line, mask = KEY_POS[ch]
    sim2.pressed[line] &= ~mask
sim2.run(0.8)
check("joy fogo+baixo dica",
      sim2.var("_peeks_no") >= 1,
      "dicas=%d" % sim2.var("_peeks_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
