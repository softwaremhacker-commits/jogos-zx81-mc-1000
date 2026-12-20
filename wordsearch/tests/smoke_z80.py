#!/usr/bin/env python3
"""Smoke WORDSEARCH (ZX81: SYNC 1981 / ZX-Appeal 1990). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, teclado O/P/A/Z, grade e posicoes das palavras conferidas na memoria, pausa, marcacao pelos dois extremos achando palavras, erro, cancelamento, nivel completo, nivel 2, fim por 8 erros e joystick 1 (Q=baixo, fogo marca)."""

import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "wordsearch"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/wordsearch-sg6-screen.ppm" if SG6 else
    "/tmp/wordsearch-mono-screen.ppm" if MONO else
    "/tmp/wordsearch-screen.ppm")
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
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_kills_no", "_quota_no", "_exit_x",
             "_exit_y", "_enemy_no", "_errors_no",
             "_max_errors", "_words_no", "_found_no",
             "_theme_no", "_sel_x", "_sel_y",
             "_sel_active", "_diff_opt", "_words_opt",
             "_tempo_opt", "_grid_cells", "_w_x",
             "_w_y", "_w_dx", "_w_dy", "_w_len",
             "_w_found", "_w_text", "_ticks",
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask



def arr(sim, name, i):
    addr = symbols[name] + 2 * i
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def word_text(sim, i):
    addr = arr(sim, "_w_text", i) & 0xFFFF
    out = ""
    while sim.m.memory[addr]:
        out += chr(sim.m.memory[addr])
        addr += 1
    return out


def word_pos(sim, i):
    x, y = arr(sim, "_w_x", i), arr(sim, "_w_y", i)
    dx, dy = arr(sim, "_w_dx", i), arr(sim, "_w_dy", i)
    ln = arr(sim, "_w_len", i)
    return x, y, x + dx * (ln - 1), y + dy * (ln - 1), ln


KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q"}


def move_to(sim, tx, ty, keys):
    for _ in range(300):
        cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            ch = keys["R"]
        elif cx > tx:
            ch = keys["L"]
        elif cy < ty:
            ch = keys["D"]
        else:
            ch = keys["U"]
        set_key(sim, ch, True)
        for _ in range(60):
            sim.run(0.03)
            if (sim.var("_cell_x"), sim.var("_cell_y")) != (cx, cy):
                break
        set_key(sim, ch, False)
        sim.run(0.12)
    return sim.var("_cell_x") == tx and sim.var("_cell_y") == ty


def tap_mark(sim, mark):
    # segura ate a marcacao alternar: um quadro
    # de desenho pesado pode atrasar a varredura
    before = sim.var("_sel_active")
    set_key(sim, mark, True)
    for _ in range(40):
        sim.run(0.1)
        if sim.var("_sel_active") != before:
            break
        if sim.var("_game_state") != 2:
            break
    set_key(sim, mark, False)
    sim.run(2.0)


def find_word(sim, i, keys, mark):
    x, y, ex, ey, ln = word_pos(sim, i)
    ok = move_to(sim, x, y, keys)
    tap_mark(sim, mark)
    ok = ok and sim.var("_sel_active") == 1
    ok = move_to(sim, ex, ey, keys) and ok
    tap_mark(sim, mark)
    sim.run(0.5)
    return ok


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/wordsearch-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A dificil", sim.var("_diff_opt") == 2)
tap_fast(sim, "A")
check("A facil", sim.var("_diff_opt") == 0)
tap_fast(sim, "A")
check("A normal", sim.var("_diff_opt") == 1)
tap_fast(sim, "Z")
check("Z 9 palavras", sim.var("_words_opt") == 2)
tap_fast(sim, "Z")
check("Z 5 palavras", sim.var("_words_opt") == 0)
tap_fast(sim, "Z")
check("Z 7 palavras", sim.var("_words_opt") == 1)
tap_fast(sim, "2")
check("2 tempo livre", sim.var("_tempo_opt") == 2)
tap_fast(sim, "2")
check("2 tempo 120", sim.var("_tempo_opt") == 0)
tap_fast(sim, "2")
check("2 tempo 240", sim.var("_tempo_opt") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(2.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("7 palavras tema animais",
      sim.var("_words_no") == 7
      and sim.var("_theme_no") == 0
      and sim.var("_level_no") == 1)
check("tempo 240", 230 <= sim.var("_time_left") <= 240,
      str(sim.var("_time_left")))
grid = bytes(sim.m.memory[symbols["_grid_cells"] + i]
             for i in range(90))
check("grade so letras",
      all(65 <= b <= 90 for b in grid),
      grid.decode("ascii", "replace"))
words_ok = True
seen = []
for i in range(sim.var("_words_no")):
    x, y, ex, ey, ln = word_pos(sim, i)
    dx, dy = arr(sim, "_w_dx", i), arr(sim, "_w_dy", i)
    txt = word_text(sim, i)
    seen.append(txt)
    if len(txt) != ln or not (0 <= x < 9 and 0 <= y < 10
                              and 0 <= ex < 9
                              and 0 <= ey < 10):
        words_ok = False
        break
    for k in range(ln):
        if chr(grid[(y + dy * k) * 9 + x + dx * k]) != txt[k]:
            words_ok = False
check("palavras escondidas na grade", words_ok,
      " ".join(seen))

check("cursor na origem", sim.var("_cell_x") == 0
      and sim.var("_cell_y") == 0)
check("P direita", move_to(sim, 1, 0, KEYS_KB))
check("O esquerda", move_to(sim, 0, 0, KEYS_KB))
check("Z desce", move_to(sim, 0, 1, KEYS_KB))
check("A sobe", move_to(sim, 0, 0, KEYS_KB))

for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)

x, y, ex, ey, ln = word_pos(sim, 0)
check("marca e acha palavra 1",
      find_word(sim, 0, KEYS_KB, "M")
      and sim.var("_found_no") == 1
      and arr(sim, "_w_found", 0) == 1,
      "%s pts=%d" % (word_text(sim, 0), sim.var("_score")))
check("pontos da palavra", sim.var("_score") == 10 * ln,
      str(sim.var("_score")))

find_word(sim, 1, KEYS_KB, "M")
check("acha palavra 2", sim.var("_found_no") == 2)
sim.run(1.3)
save_images(sim, PPM, PREVIEW)

score_before = sim.var("_score")
time_before = sim.var("_time_left")
tap_mark(sim, "M")
cx = sim.var("_cell_x")
move_to(sim, cx + 1 if cx < 8 else cx - 1,
        sim.var("_cell_y"), KEYS_KB)
tap_mark(sim, "M"); sim.run(0.5)
check("selecao curta e erro",
      sim.var("_errors_no") == 1
      and sim.var("_score") == score_before - 5
      and sim.var("_time_left") <= time_before - 9,
      "erros=%d pts=%d t=%d" % (sim.var("_errors_no"),
                                sim.var("_score"),
                                sim.var("_time_left")))
tap_mark(sim, "M")
check("marca de novo", sim.var("_sel_active") == 1)
tap_mark(sim, "M"); sim.run(0.5)
check("mesma celula cancela",
      sim.var("_sel_active") == 0
      and sim.var("_errors_no") == 1)

for i in range(2, 7):
    find_word(sim, i, KEYS_KB, "M")
check("todas achadas fecham nivel",
      sim.var("_game_state") == 4
      and sim.var("_found_no") == 7
      and sim.var("_kills_no") == 7,
      "estado=%d pts=%d" % (sim.var("_game_state"),
                            sim.var("_score")))
score1 = sim.var("_score")
check("bonus do nivel", score1 >= 300, str(score1))

sim.run(1.0); tap(sim, "M"); sim.run(1.0)
check("segue nivel 2 tema frutas",
      sim.var("_game_state") == 2
      and sim.var("_level_no") == 2
      and sim.var("_theme_no") == 1
      and sim.var("_found_no") == 0
      and sim.var("_errors_no") == 0)

for _ in range(10):
    if sim.var("_game_state") == 5:
        break
    tap_mark(sim, "M")
    cx = sim.var("_cell_x")
    move_to(sim, cx + 1 if cx < 8 else cx - 1,
            sim.var("_cell_y"), KEYS_KB)
    tap_mark(sim, "M"); sim.run(0.4)
check("fim por 8 erros", sim.var("_game_state") == 5
      and sim.var("_errors_no") == 8
      and sim.var("_lives") == 0
      and sim.var("_end_reason") == 1,
      "erros=%d" % sim.var("_errors_no"))
check("recorde guardado", sim.var("_hi_score") >= score1)
sim.run(1.0); tap(sim, "M"); sim.run(2.0)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
check("Q desce (joy)", move_to(sim2, 0, 1, KEYS_JOY))
check("I sobe (joy)", move_to(sim2, 0, 0, KEYS_JOY))
check("1 direita (joy)", move_to(sim2, 1, 0, KEYS_JOY))
check("Y esquerda (joy)", move_to(sim2, 0, 0, KEYS_JOY))
check("fogo marca e acha (joy)",
      find_word(sim2, 0, KEYS_JOY, "9")
      and sim2.var("_found_no") == 1,
      "%s pts=%d" % (word_text(sim2, 0),
                     sim2.var("_score")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
