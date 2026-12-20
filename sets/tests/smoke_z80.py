#!/usr/bin/env python3
"""Smoke SETS (substituto de FREECELL, sem edicao ZX81 confirmada; Sets de Jonathan Cauldwell, ZX81 16K). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado A/Z/O/P mandando trios com consistencia de celulas/colunas, bot que escolhe conjunto pela regra e forma linha, recusa de conjunto cheio, pausa, tempo esgotado, e o mesmo pelo joystick 1 (Q=baixo)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "sets"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sets-sg6-screen.ppm" if SG6 else
    "/tmp/sets-mono-screen.ppm" if MONO else
    "/tmp/sets-screen.ppm")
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
             "_players_mode", "_phase_no",
             "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no", "_spawn_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x",
             "_treasure_y", "_treasure_state",
             "_bomb_no", "_trio_sym", "_cell_sym",
             "_col_h", "_last_group", "_lines_no",
             "_placed_no", "_rejected_no",
             "_avail_no", "_filled_no", "_nsym_no",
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




def arr(sim, name, n):
    a = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[a + 2 * i] | (sim.m.memory[a + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def consistent(sim):
    cells = arr(sim, "_cell_sym", 72)
    colh = arr(sim, "_col_h", 12)
    trio = arr(sim, "_trio_sym", 3)
    nsym = sim.var("_nsym_no")
    if any(s < 0 or s >= nsym for s in trio):
        return False
    filled = 0
    for g in range(4):
        for c in range(3):
            h = colh[g * 3 + c]
            if h < 0 or h > 6:
                return False
            for r in range(6):
                s = cells[g * 18 + c * 6 + r]
                if r < h:
                    if s < 0 or s >= nsym:
                        return False
                    filled += 1
                elif s != -1:
                    return False
    return filled == sim.var("_filled_no")


def simulate_place(sim, g):
    cells = arr(sim, "_cell_sym", 72)
    colh = arr(sim, "_col_h", 12)
    trio = arr(sim, "_trio_sym", 3)
    hs = colh[g * 3:g * 3 + 3]
    bc = hs.index(min(hs))
    if min(hs) > 3:
        return -1
    grid = [[cells[g * 18 + c * 6 + r] for r in range(6)]
            for c in range(3)]
    grid[bc][min(hs)] = trio[2]
    grid[bc][min(hs) + 1] = trio[1]
    grid[bc][min(hs) + 2] = trio[0]
    total = 0
    for _ in range(8):
        mark = [[False] * 6 for _ in range(3)]
        found = 0
        for r in range(6):
            s = grid[0][r]
            if s >= 0 and grid[1][r] == s and grid[2][r] == s:
                mark[0][r] = mark[1][r] = mark[2][r] = True
                found += 1
        for r in range(4):
            s = grid[0][r]
            if s >= 0 and grid[1][r + 1] == s and grid[2][r + 2] == s:
                mark[0][r] = mark[1][r + 1] = mark[2][r + 2] = True
                found += 1
            s = grid[0][r + 2]
            if s >= 0 and grid[1][r + 1] == s and grid[2][r] == s:
                mark[0][r + 2] = mark[1][r + 1] = mark[2][r] = True
                found += 1
        if not found:
            break
        total += found
        for c in range(3):
            col = [grid[c][r] for r in range(6)
                   if grid[c][r] >= 0 and not mark[c][r]]
            grid[c] = col + [-1] * (6 - len(col))
    return total


KEYS_KB = ["A", "Z", "O", "P"]
KEYS_JOY = ["I", "Q", "Y", "1"]


def place(sim, g, joy=False):
    tap_fast(sim, (KEYS_JOY if joy else KEYS_KB)[g])


def bot_line(sim, joy=False, tries=60):
    lines0 = sim.var("_lines_no")
    for _ in range(tries):
        if sim.var("_game_state") != 2:
            return False
        best_g, best_n = -1, -1
        for g in range(4):
            n = simulate_place(sim, g)
            if n > best_n:
                best_n, best_g = n, g
        if best_g < 0:
            return False
        place(sim, best_g, joy)
        if sim.var("_lines_no") > lines0:
            return True
    return sim.var("_lines_no") > lines0


sim = Sim()
sim.run(2.0)
check("titulo", sim.var("_game_state") == 0,
      sim.var("_round_no"))
check("modo video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
cols = sim.colors()
check("titulo desenhado", max(cols) < sum(cols) * 0.98,
      cols)
check("sem violacao AY reg7",
      sim.direction_violations == 0)

tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "2")
tap(sim, "H")
check("tela ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
check("jogo teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("facil 3 simbolos tempo 90",
      sim.var("_nsym_no") == 3
      and sim.var("_time_left") > 80,
      (sim.var("_nsym_no"), sim.var("_time_left")))
check("tabuleiro vazio consistente",
      sim.var("_filled_no") == 0 and consistent(sim)
      and sim.var("_avail_no") == 4)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("campo desenhado", max(cols) < sum(cols) * 0.98,
      cols)
check("fundo dominante certo",
      (cols[1] > cols[0]) if MONO else True, cols)

for g in range(4):
    p0 = sim.var("_placed_no")
    place(sim, g)
    check("trio conjunto %d" % g,
          sim.var("_placed_no") == p0 + 1
          and sim.var("_last_group") == g
          and consistent(sim),
          (sim.var("_filled_no"), sim.var("_lines_no")))

ok = bot_line(sim)
check("bot forma linha", ok,
      (sim.var("_lines_no"), sim.var("_score")))
check("linha da pontos", sim.var("_score") >= 100
      and consistent(sim))

tap(sim, "[")
check("pausa", sim.var("_game_state") == 3)
tap(sim, "[")
check("retoma", sim.var("_game_state") == 2)

rej0 = sim.var("_rejected_no")
for _ in range(40):
    if sim.var("_game_state") != 2:
        break
    if sim.var("_rejected_no") > rej0:
        break
    if simulate_place(sim, 0) == 0:
        place(sim, 0)
    else:
        done = False
        for g in (1, 2, 3):
            if simulate_place(sim, g) == 0:
                place(sim, g)
                done = True
                break
        if not done:
            place(sim, 0)
check("conjunto cheio recusa ou fim",
      sim.var("_rejected_no") > rej0
      or sim.var("_game_state") == 5,
      (sim.var("_rejected_no"), sim.var("_game_state"),
       arr(sim, "_col_h", 12)))
check("consistencia final teclado", consistent(sim))

waited = 0.0
while sim.var("_game_state") == 2 and waited < 200:
    sim.run(2.0)
    waited += 2.0
check("fim de jogo", sim.var("_game_state") == 5,
      (sim.var("_end_reason"), sim.var("_score")))
check("recorde guardado",
      sim.var("_hi_score") >= sim.var("_score"))
tap(sim, "M")
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "9")
check("jogo joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
check("tabuleiro limpo joystick",
      sim.var("_filled_no") == 0 and consistent(sim))
for g in range(4):
    p0 = sim.var("_placed_no")
    place(sim, g, joy=True)
    check("joy trio conjunto %d" % g,
          sim.var("_placed_no") == p0 + 1
          and sim.var("_last_group") == g
          and consistent(sim))
ok = bot_line(sim, joy=True)
check("joy bot forma linha", ok,
      (sim.var("_lines_no"), sim.var("_score")))
p0 = sim.var("_placed_no")
tap_fast(sim, "O")
check("teclado nao mistura no joystick",
      sim.var("_placed_no") == p0
      or sim.var("_game_state") != 2)
check("consistencia joystick", consistent(sim))
check("sem violacao AY reg7 no fim",
      sim.direction_violations == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
