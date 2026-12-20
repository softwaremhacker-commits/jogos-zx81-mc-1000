#!/usr/bin/env python3
"""Smoke CROSSWORD (ZX81: Computatutor/Bridge/Timex-Sinclair 1982). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis, inclusive da solucao para preencher palavras): opcoes A/Z/2, ajuda, teclado O/P/A/Z, grade e palavras conferidas na memoria, pausa, digitar palavra certa e errada, apagar, girar direcao, revelar letra, nivel completo, nivel 2, fim por 8 erros e joystick 1 (Q=baixo, fogo abre seletor de letra e completa palavra)."""

import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "crossword"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/crossword-sg6-screen.ppm" if SG6 else
    "/tmp/crossword-mono-screen.ppm" if MONO else
    "/tmp/crossword-screen.ppm")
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
             "_theme_no", "_diff_opt", "_words_opt",
             "_tempo_opt", "_grid_cells",
             "_player_cells", "_found_cells",
             "_given_cells", "_w_x", "_w_y",
             "_w_dx", "_w_dy", "_w_len",
             "_w_found", "_w_text", "_ticks",
             "_dir_mode", "_edit_mode", "_cur_wi",
             "_clues_no", "_facing_no", "_guard_no",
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



def cell_byte(sim, name, x, y):
    return sim.m.memory[symbols[name] + y * 9 + x]


def solution(sim, x, y):
    return chr(cell_byte(sim, "_grid_cells", x, y))


def player(sim, x, y):
    b = cell_byte(sim, "_player_cells", x, y)
    return chr(b) if b else ""


def locked(sim, x, y):
    return (cell_byte(sim, "_given_cells", x, y)
            or cell_byte(sim, "_found_cells", x, y))


def word_cells(sim, i):
    x, y, ex, ey, ln = word_pos(sim, i)
    dx, dy = arr(sim, "_w_dx", i), arr(sim, "_w_dy", i)
    return [(x + dx * k, y + dy * k) for k in range(ln)]


def toggle_edit(sim, want):
    if sim.var("_game_state") != 2:
        return False
    # segura ESPACO ate o modo alternar: um
    # quadro de desenho pesado pode atrasar
    # a varredura e perder um toque curto
    for _ in range(8):
        if sim.var("_edit_mode") == want:
            break
        set_key(sim, " ", True)
        for _ in range(40):
            sim.run(0.05)
            if sim.var("_edit_mode") == want:
                break
        set_key(sim, " ", False)
        sim.run(0.6)
    return sim.var("_edit_mode") == want


def ensure_mover(sim):
    toggle_edit(sim, 0)


def set_dir(sim, want):
    # want: 0 horizontal, 1 vertical (modo MOVER)
    for _ in range(8):
        if sim.var("_facing_no") == want:
            break
        set_key(sim, "M", True)
        for _ in range(40):
            sim.run(0.05)
            if sim.var("_facing_no") == want:
                break
        set_key(sim, "M", False)
        sim.run(0.6)
    return sim.var("_facing_no") == want


def tap_letter(sim, ch):
    cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
    for _ in range(6):
        set_key(sim, ch, True)
        for _ in range(30):
            sim.run(0.05)
            if player(sim, cx, cy) == ch:
                break
            if sim.var("_game_state") != 2:
                break
        set_key(sim, ch, False)
        sim.run(0.35)
        if player(sim, cx, cy) == ch:
            return True
        if sim.var("_game_state") != 2:
            return False
    return player(sim, cx, cy) == ch


def type_word(sim, i, wrong=False):
    """Digita a palavra i (certa ou errada)
    so nas casas editaveis, lendo a solucao
    das variaveis. Devolve True se digitou."""
    if arr(sim, "_w_found", i):
        return True
    cells = word_cells(sim, i)
    editable = []
    for (x, y) in cells:
        if locked(sim, x, y):
            continue
        sol = solution(sim, x, y)
        ch = ("Z" if sol == "X" else "X") if wrong else sol
        if player(sim, x, y) != ch:
            editable.append((x, y))
    if not editable:
        return True
    ensure_mover(sim)
    ok = move_to(sim, editable[0][0], editable[0][1],
                 KEYS_KB)
    want = 0 if arr(sim, "_w_dx", i) else 1
    ok = set_dir(sim, want) and ok
    toggle_edit(sim, 1)         # DIGITAR
    for (x, y) in editable:
        if sim.var("_game_state") != 2:
            break
        sol = solution(sim, x, y)
        ch = ("Z" if sol == "X" else "X") if wrong else sol
        # cursor deve estar na casa (o avanco
        # pula travadas); se nao, realinha
        if (sim.var("_cell_x"), sim.var("_cell_y")) != (x, y):
            toggle_edit(sim, 0)
            move_to(sim, x, y, KEYS_KB)
            set_dir(sim, want)
            toggle_edit(sim, 1)
        ok = tap_letter(sim, ch) and ok
    ensure_mover(sim)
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
save_images(sim, "/tmp/crossword-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A dificil", sim.var("_diff_opt") == 2)
tap_fast(sim, "A")
check("A facil", sim.var("_diff_opt") == 0)
tap_fast(sim, "A")
check("A normal", sim.var("_diff_opt") == 1)
for want in (1, 2, 3, 4, 0):
    tap_fast(sim, "Z")
    if sim.var("_words_opt") != want:
        break
check("Z gira temas", sim.var("_words_opt") == 0)
tap_fast(sim, "2")
check("2 tempo livre", sim.var("_tempo_opt") == 2)
tap_fast(sim, "2")
check("2 tempo 180", sim.var("_tempo_opt") == 0)
tap_fast(sim, "2")
check("2 tempo 360", sim.var("_tempo_opt") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(2.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("8 palavras tema animais",
      sim.var("_words_no") == 8
      and sim.var("_theme_no") == 0
      and sim.var("_level_no") == 1)
check("tempo 360", 345 <= sim.var("_time_left") <= 360,
      str(sim.var("_time_left")))
grid = bytes(sim.m.memory[symbols["_grid_cells"] + i]
             for i in range(81))
check("grade letras e pretas",
      all(b == 0 or 65 <= b <= 90 for b in grid)
      and grid.count(0) > 30,
      "%d pretas" % grid.count(0))
words_ok = True
seen = []
for i in range(sim.var("_words_no")):
    x, y, ex, ey, ln = word_pos(sim, i)
    dx, dy = arr(sim, "_w_dx", i), arr(sim, "_w_dy", i)
    txt = word_text(sim, i)
    seen.append(txt)
    if len(txt) != ln or not (0 <= x < 9 and 0 <= y < 9
                              and 0 <= ex < 9
                              and 0 <= ey < 9):
        words_ok = False
        break
    for k in range(ln):
        if chr(grid[(y + dy * k) * 9 + x + dx * k]) != txt[k]:
            words_ok = False
check("palavras na grade", words_ok, " ".join(seen))
check("grade vazia no normal",
      all(cell_byte(sim, "_player_cells", x, y) == 0
          for y in range(9) for x in range(9)))

x0, y0 = arr(sim, "_w_x", 0), arr(sim, "_w_y", 0)
check("cursor na 1a palavra",
      (sim.var("_cell_x"), sim.var("_cell_y")) == (x0, y0))
check("P direita", move_to(sim, x0 + 1, y0, KEYS_KB))
check("O esquerda", move_to(sim, x0, y0, KEYS_KB))
check("Z desce", move_to(sim, x0, y0 + 1, KEYS_KB))
check("A sobe", move_to(sim, x0, y0, KEYS_KB))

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

# apagar e girar direcao numa casa isolada
zx, zy = word_cells(sim, 2)[0]
move_to(sim, zx, zy, KEYS_KB)
set_dir(sim, 1)
toggle_edit(sim, 1)
check("espaco digita", sim.var("_edit_mode") == 1)
tap_letter(sim, "X")
check("letra digitada", player(sim, zx, zy) == "X")
tap_fast(sim, "\n"); sim.run(0.5)
check("enter gira direcao", sim.var("_facing_no") == 0)
tap_fast(sim, "\n"); sim.run(0.5)
check("enter gira de volta", sim.var("_facing_no") == 1)
for _ in range(8):
    if not player(sim, zx, zy):
        break
    set_key(sim, "\b", True)
    for _ in range(40):
        sim.run(0.05)
        if not player(sim, zx, zy):
            break
    set_key(sim, "\b", False)
    sim.run(0.5)
check("apaga letra", player(sim, zx, zy) == "")
ensure_mover(sim)

x, y, ex, ey, ln = word_pos(sim, 0)
check("digita palavra 1 certa",
      type_word(sim, 0)
      and arr(sim, "_w_found", 0) == 1
      and sim.var("_found_no") >= 1,
      "%s pts=%d" % (word_text(sim, 0), sim.var("_score")))
check("pontos da palavra", sim.var("_score") == 10 * ln,
      str(sim.var("_score")))

score_before = sim.var("_score")
time_before = sim.var("_time_left")
type_word(sim, 1, wrong=True)
check("palavra errada e erro",
      sim.var("_errors_no") == 1
      and sim.var("_score") == score_before - 5
      and sim.var("_time_left") <= time_before - 9
      and not arr(sim, "_w_found", 1),
      "erros=%d pts=%d t=%d" % (sim.var("_errors_no"),
                                sim.var("_score"),
                                sim.var("_time_left")))
type_word(sim, 1)
check("corrige palavra 2",
      arr(sim, "_w_found", 1) == 1
      and sim.var("_found_no") >= 2,
      "pts=%d" % sim.var("_score"))
sim.run(1.3)
save_images(sim, PPM, PREVIEW)

# revelar letra com H numa casa vazia
hint_cell = None
for i in range(sim.var("_words_no")):
    if arr(sim, "_w_found", i):
        continue
    blanks = [(cx, cy) for (cx, cy) in word_cells(sim, i)
              if not player(sim, cx, cy)
              and not locked(sim, cx, cy)]
    if len(blanks) >= 3:
        hint_cell = blanks[0]
        break
score_before = sim.var("_score")
move_to(sim, hint_cell[0], hint_cell[1], KEYS_KB)
tap(sim, "H"); sim.run(1.0)
check("H revela por 20",
      player(sim, hint_cell[0], hint_cell[1])
      == solution(sim, hint_cell[0], hint_cell[1])
      and sim.var("_clues_no") == 1
      and sim.var("_score") == score_before - 20,
      "pts=%d" % sim.var("_score"))

for i in range(sim.var("_words_no")):
    if sim.var("_game_state") != 2:
        break
    type_word(sim, i)
check("todas completam nivel",
      sim.var("_game_state") == 4
      and sim.var("_found_no") == sim.var("_words_no")
      and sim.var("_kills_no") == sim.var("_words_no"),
      "estado=%d pts=%d" % (sim.var("_game_state"),
                            sim.var("_score")))
score1 = sim.var("_score")
check("bonus do nivel", score1 >= 400, str(score1))

sim.run(1.0)
for _ in range(8):
    if sim.var("_game_state") == 2:
        break
    set_key(sim, "M", True)
    for _ in range(40):
        sim.run(0.05)
        if sim.var("_game_state") == 2:
            break
    set_key(sim, "M", False)
    sim.run(0.6)
check("segue nivel 2 tema frutas",
      sim.var("_game_state") == 2
      and sim.var("_level_no") == 2
      and sim.var("_theme_no") == 1
      and sim.var("_found_no") == 0
      and sim.var("_errors_no") == 0)

for _ in range(10):
    if sim.var("_game_state") == 5:
        break
    type_word(sim, 0, wrong=True)
    if sim.var("_game_state") == 5:
        break
    # apaga a ultima casa editavel para a
    # proxima tentativa contar de novo
    cells = [(cx, cy) for (cx, cy) in word_cells(sim, 0)
             if not locked(sim, cx, cy)]
    lx, ly = cells[-1]
    ensure_mover(sim)
    move_to(sim, lx, ly, KEYS_KB)
    set_dir(sim, 0 if arr(sim, "_w_dx", 0) else 1)
    toggle_edit(sim, 1)
    for _ in range(8):
        if not player(sim, lx, ly):
            break
        set_key(sim, "\b", True)
        for _ in range(40):
            sim.run(0.05)
            if not player(sim, lx, ly):
                break
        set_key(sim, "\b", False)
        sim.run(0.5)
    ensure_mover(sim)
check("fim por 8 erros", sim.var("_game_state") == 5
      and sim.var("_errors_no") == 8
      and sim.var("_lives") == 0
      and sim.var("_end_reason") == 1,
      "erros=%d" % sim.var("_errors_no"))
check("recorde guardado", sim.var("_hi_score") >= score1)
sim.run(1.0)
for _ in range(8):
    if sim.var("_game_state") == 0:
        break
    set_key(sim, "M", True)
    for _ in range(40):
        sim.run(0.05)
        if sim.var("_game_state") == 0:
            break
    set_key(sim, "M", False)
    sim.run(0.6)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
jx, jy = sim2.var("_cell_x"), sim2.var("_cell_y")
check("Q desce (joy)", move_to(sim2, jx, jy + 1, KEYS_JOY))
check("I sobe (joy)", move_to(sim2, jx, jy, KEYS_JOY))
check("1 direita (joy)", move_to(sim2, jx + 1, jy, KEYS_JOY))
check("Y esquerda (joy)", move_to(sim2, jx, jy, KEYS_JOY))


def joy_hold(sim, ch, cond):
    for _ in range(8):
        if cond():
            break
        set_key(sim, ch, True)
        for _ in range(40):
            sim.run(0.05)
            if cond():
                break
        set_key(sim, ch, False)
        sim.run(0.5)
    return cond()


def joy_type_word(sim, i):
    cells = word_cells(sim, i)
    editable = [(x, y) for (x, y) in cells
                if not locked(sim, x, y)]
    ok = True
    for (x, y) in editable:
        if sim.var("_game_state") != 2:
            break
        if (sim.var("_cell_x"), sim.var("_cell_y")) != (x, y):
            ok = move_to(sim, x, y, KEYS_JOY) and ok
        sol = solution(sim, x, y)
        ok = joy_hold(sim, "9",
                      lambda: sim.var("_edit_mode") == 1) and ok
        cur = player(sim, x, y)
        if cur != sol:
            if not cur:
                up = ord(sol) - 64          # A=1
                down = 91 - ord(sol)        # Z=1
                steps = [("I", 1)] * up if up <= down \
                    else [("Q", -1)] * down
            else:
                up = (ord(sol) - ord(cur)) % 26
                down = (ord(cur) - ord(sol)) % 26
                steps = [("I", 1)] * up if up <= down \
                    else [("Q", -1)] * down
            for ch, step in steps:
                before = player(sim, x, y)
                if not before:
                    want = "A" if step > 0 else "Z"
                else:
                    want = chr((ord(before) - 65 + step)
                               % 26 + 65)
                ok = joy_hold(
                    sim, ch,
                    lambda w=want: player(sim, x, y) == w) and ok
        ok = player(sim, x, y) == sol and ok
        ok = joy_hold(sim, "9",
                      lambda: sim.var("_edit_mode") == 0) and ok
    return ok


check("fogo seletor completa palavra (joy)",
      joy_type_word(sim2, 0)
      and arr(sim2, "_w_found", 0) == 1
      and sim2.var("_found_no") >= 1,
      "%s pts=%d" % (word_text(sim2, 0),
                     sim2.var("_score")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
