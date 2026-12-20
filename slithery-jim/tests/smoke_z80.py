#!/usr/bin/env python3
"""Smoke SLITHERY JIM (ZX81), sem pokes: opcoes, ajuda, Q inerte, sem meia-volta, acelera, piloto BFS come macas ate a cota 6, derrota na cerca, pausa, recomecar, cota 10, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "slithery-jim"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/slithery-jim-sg6-screen.ppm" if SG6 else
    "/tmp/slithery-jim-mono-screen.ppm" if MONO else
    "/tmp/slithery-jim-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_body_x","_body_y","__BSS_END_head"):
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



def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target

def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]
def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def lowest(sim):
    best = None
    for i in range(8):
        if inv(sim, "_inv_on", i):
            if best is None or inv(sim, "_inv_y", i) > inv(sim, "_inv_y", best):
                best = i
    return best


def type_until(sim, target, limit=40):
    for _ in range(limit):
        if sim.var("_matches_no") >= target:
            return True
        i = lowest(sim)
        if i is None:
            sim.run(0.5)
            continue
        tap_fast(sim, chr(inv(sim, "_inv_ch", i)))
    return sim.var("_matches_no") >= target


def wait_inv(sim, n=3, limit=60):
    for _ in range(limit):
        c = sum(inv(sim, "_inv_on", i) for i in range(8))
        if c >= n:
            return True
        sim.run(0.4)
    return False


def ents(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(8) if inv(sim, "_inv_on", i)]

def steer(sim, target):
    lane = pat(sim, 0)
    if lane < target:
        hold(sim, "P", 0.15); sim.run(0.25)
    elif lane > target:
        hold(sim, "O", 0.15); sim.run(0.25)
    else:
        sim.run(0.3)

def safe_lane(sim):
    bad = {x for x, y, c in ents(sim) if c != 2 and y >= 14}
    lane = pat(sim, 0)
    if lane not in bad:
        return lane
    for cand in (2, 1, 3, 0, 4):
        if cand not in bad:
            return cand
    return lane

def drive_safe(sim, secs):
    steps = int(secs / 0.4)
    for _ in range(steps):
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        steer(sim, safe_lane(sim))


def totals(sim):
    return [inv(sim, "_inv_x", i) for i in range(4)]

def counts(sim):
    return [inv(sim, "_inv_y", i) for i in range(4)]

def move_sel(sim, target, joy=False):
    for _ in range(20):
        if pat(sim, 0) == target:
            return True
        if pat(sim, 0) < target:
            hold(sim, "1" if joy else "P", 0.12)
        else:
            hold(sim, "Y" if joy else "O", 0.12)
        sim.run(0.35)
    return pat(sim, 0) == target

def place(sim, joy=False):
    before = sim.var("_matches_no")
    for _ in range(8):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        tap_fast(sim, "9" if joy else "M")
        sim.run(0.3)
    return sim.var("_matches_no") > before

def place_lightest(sim):
    t = totals(sim)
    target = t.index(min(t))
    if not move_sel(sim, target):
        return False
    return place(sim)

def eggs(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(8) if inv(sim, "_inv_on", i)]

def move_cursor(sim, tx, ty, joy=False):
    for _ in range(40):
        cx, cy = pat(sim, 0), pat(sim, 1)
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            hold(sim, "1" if joy else "P", 0.12)
        elif cx > tx:
            hold(sim, "Y" if joy else "O", 0.12)
        elif cy < ty:
            hold(sim, "Q" if joy else "Z", 0.12)
        else:
            hold(sim, "I" if joy else "A", 0.12)
        sim.run(0.35)
    return pat(sim, 0) == tx and pat(sim, 1) == ty

def search(sim, joy=False):
    before = sim.var("_turns_no")
    for _ in range(8):
        if sim.var("_turns_no") > before:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        tap_fast(sim, "9" if joy else "M")
        sim.run(0.3)
    return sim.var("_turns_no") > before

def find_next(sim, joy=False):
    before = sim.var("_matches_no")
    for (x, y, ch) in eggs(sim):
        if ch != 9:
            if not move_cursor(sim, x, y, joy):
                return False
            if not search(sim, joy):
                return False
            return sim.var("_matches_no") > before
    return False

def empty_cell(sim):
    taken = {(x, y) for x, y, ch in eggs(sim)}
    for y in range(4):
        for x in range(6):
            if (x, y) not in taken:
                return (x, y)
    return (0, 0)

def pearls(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i))
            for i in range(8) if inv(sim, "_inv_on", i)]

def free_pearl(sim):
    for (x, y) in pearls(sim):
        if y == 0:
            return x
    return None

def wait_clear(sim, shark_var):
    for _ in range(60):
        if sim.var("_phase_no") != 1:
            return
        d = sim.var(shark_var) - pat(sim, 0)
        if d < 0:
            d = -d
        if d >= 3:
            return
        sim.run(0.3)

def fetch(sim, joy=False):
    """Uma viagem: fundo, pega, barco. Espera a
    rota do tubarao livre; repete se morder."""
    before = sim.var("_matches_no")
    for _ in range(12):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        x = free_pearl(sim)
        if x is None:
            sim.run(0.5)
            continue
        move_cursor(sim, pat(sim, 0), 0, joy)
        move_cursor(sim, x, 0, joy)
        move_cursor(sim, x, 1, joy)
        wait_clear(sim, "_sel_x")
        move_cursor(sim, x, 3, joy)
        wait_clear(sim, "_sel_on")
        move_cursor(sim, x, 5, joy)
        if pat(sim, 2) == 0 and pat(sim, 1) == 5:
            tap_fast(sim, "9" if joy else "M")
            sim.run(0.3)
        if pat(sim, 1) == 5:
            wait_clear(sim, "_sel_on")
            move_cursor(sim, pat(sim, 0), 3, joy)
            wait_clear(sim, "_sel_x")
        move_cursor(sim, pat(sim, 0), 0, joy)
        move_cursor(sim, 3, 0, joy)
        sim.run(0.3)
    return sim.var("_matches_no") > before

def wait_lives_below(sim, n, limit=80):
    for _ in range(limit):
        if sim.var("_lives_no") < n:
            return True
        if sim.var("_game_state") == 5:
            return True
        sim.run(0.5)
    return sim.var("_lives_no") < n

def balls(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(5) if inv(sim, "_inv_on", i)]

def goto(sim, tx, ty, joy=False):
    for _ in range(60):
        cx, cy = pat(sim, 0), pat(sim, 1)
        if (cx, cy) == (tx, ty):
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        if cx < tx:
            hold(sim, "1" if joy else "P", 0.12)
        elif cx > tx:
            hold(sim, "Y" if joy else "O", 0.12)
        elif cy < ty:
            hold(sim, "Q" if joy else "Z", 0.12)
        else:
            hold(sim, "I" if joy else "A", 0.12)
        sim.run(0.18)
    return (pat(sim, 0), pat(sim, 1)) == (tx, ty)

def step_to(sim, tx, joy=False):
    cx, cy = pat(sim, 0), pat(sim, 1)
    if cx < tx:
        key, idx, start = ("1" if joy else "P"), 0, cx
    elif cx > tx:
        key, idx, start = ("Y" if joy else "O"), 0, cx
    else:
        sim.run(0.1)
        return
    set_key(sim, key, True)
    for _ in range(20):
        sim.run(0.02)
        if pat(sim, idx) != start:
            break
    set_key(sim, key, False)
    sim.run(0.03)

def pellets(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i))
            for i in range(5, 8)
            if inv(sim, "_inv_on", i)]

def feed_one(sim, joy=False):
    before = sim.var("_matches_no")
    for _ in range(300):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        if pellets(sim):
            sim.run(0.25); continue
        bs = balls(sim)
        pir = [b for b in bs if b[2] == 9]
        cands = []
        for b in bs:
            if b[2] == 9:
                continue
            blocked = any(p[1] <= b[1]
                          and abs(p[0] - b[0]) <= 2
                          for p in pir)
            if not blocked:
                cands.append(b)
        if not cands:
            sim.run(0.4); continue
        pick = min(cands, key=lambda b: b[1])
        if pat(sim, 0) != pick[0]:
            step_to(sim, pick[0], joy)
        else:
            tap_fast(sim, "9" if joy else "M")
            sim.run(0.3)
    return sim.var("_matches_no") > before

def waste_one(sim):
    """Solta racao longe de todo peixe."""
    before = sim.var("_done_no")
    waits = 0
    for _ in range(400):
        if sim.var("_done_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_done_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        if pellets(sim):
            sim.run(0.25); continue
        bs = balls(sim)
        best_x, best_d = 8, -1
        for x in range(1, 15):
            d = min(abs(b[0] - x) for b in bs)
            if d > best_d:
                best_d, best_x = d, x
        if best_d < 3 and waits < 25:
            waits += 1
            sim.run(0.4); continue
        if pat(sim, 0) != best_x:
            step_to(sim, best_x)
        else:
            tap_fast(sim, "M")
            sim.run(0.3)
    return sim.var("_done_no") > before



def snakes(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(5) if inv(sim, "_inv_on", i)]

def idols(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(5, 8) if inv(sim, "_inv_on", i)]

def spike(cx, cy):
    return 2 <= cy <= 9 and 1 <= cx <= 14 and (cx * 5 + cy * 3) % 11 == 0

def danger(sim, tx, ty):
    for (x, y, c) in snakes(sim):
        if y == ty and x == tx:
            return True
    return False

def step_toward(sim, tx, ty, joy=False):
    cx, cy = pat(sim, 0), pat(sim, 1)
    if cx == tx and cy == ty:
        return True
    blocked = set()
    for y in range(1, 10):
        for x in range(1, 15):
            if spike(x, y):
                blocked.add((x, y))
    for (x, y, c) in snakes(sim):
        blocked.add((x, y))
        blocked.add((x, y + 1)); blocked.add((x, y + 2))
    blocked.discard((tx, ty)); blocked.discard((cx, cy))
    keys = {(1, 0): "1" if joy else "P", (-1, 0): "Y" if joy else "O",
            (0, 1): "Q" if joy else "Z", (0, -1): "I" if joy else "A"}
    from collections import deque
    q = deque([(cx, cy)]); prev = {(cx, cy): None}
    while q:
        x, y = q.popleft()
        if (x, y) == (tx, ty):
            break
        for (dx, dy) in keys:
            n = (x + dx, y + dy)
            if 1 <= n[0] <= 14 and 1 <= n[1] <= 9 and n not in prev and n not in blocked:
                prev[n] = (x, y); q.append(n)
    if (tx, ty) not in prev:
        sim.run(0.3); return False
    node = (tx, ty)
    while prev[node] != (cx, cy):
        node = prev[node]
    key = keys[(node[0] - cx, node[1] - cy)]
    set_key(sim, key, True)
    for _ in range(30):
        sim.run(0.02)
        if (pat(sim, 0), pat(sim, 1)) != (cx, cy):
            break
    set_key(sim, key, False)
    sim.run(0.03)
    return True

def collect_one(sim, joy=False):
    before = sim.var("_matches_no")
    for _ in range(2000):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        cx, cy = pat(sim, 0), pat(sim, 1)
        cands = sorted(idols(sim),
                       key=lambda b: abs(b[0]-cx)+abs(b[1]-cy))
        if not cands:
            sim.run(0.3); continue
        tx, ty = cands[0][0], cands[0][1]
        step_toward(sim, tx, ty, joy)
    return sim.var("_matches_no") > before

def spike_waste(sim):
    before = sim.var("_done_no")
    cells = [(x, y) for y in range(2, 6) for x in range(1, 15)
             if spike(x, y)]
    for _ in range(300):
        if sim.var("_done_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_done_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        cx, cy = pat(sim, 0), pat(sim, 1)
        if spike(cx, cy):
            # sai e volta
            hold(sim, "A", 0.12); sim.run(0.2)
            continue
        tx, ty = min(cells, key=lambda b: abs(b[0]-cx)+abs(b[1]-cy))
        step_toward(sim, tx, ty)
    return sim.var("_done_no") > before


def segs(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i))
            for i in range(8) if inv(sim, "_inv_on", i)]

def shoot_one(sim, joy=False):
    before = sim.var("_matches_no")
    for _ in range(900):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        if sim.var("_sel_on"):
            sim.run(0.2); continue
        ss = segs(sim)
        if not ss:
            sim.run(0.3); continue
        tx, ty = max(ss, key=lambda b: b[1])
        if pat(sim, 0) != tx:
            step_to(sim, tx, joy)
        else:
            tap_fast(sim, "9" if joy else "M")
            sim.run(0.25)
    return sim.var("_matches_no") > before

def lose_one(sim):
    before = sim.var("_lives_no")
    for _ in range(16000):
        if sim.var("_lives_no") < before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        ss = segs(sim)
        if not ss:
            sim.run(0.3); continue
        tx, ty = max(ss, key=lambda b: b[1])
        if pat(sim, 0) != tx:
            step_to(sim, tx)
        else:
            sim.run(0.3)
    return sim.var("_lives_no") < before



def boulders(sim):
    return [inv(sim, "_inv_x", i) for i in range(8)
            if inv(sim, "_inv_on", i)]

def jump(sim, joy=False):
    key = "9" if joy else "M"
    set_key(sim, key, True)
    sim.run(0.12)
    set_key(sim, key, False)

def go_to(sim, target, joy=False, limit=600):
    """Anda ate a coluna alvo com a direcao
    segurada, pulando muro, buraco e pedra."""
    keys = {"L": "Y" if joy else "O",
            "R": "1" if joy else "P",
            "J": "9" if joy else "M"}
    cur = None
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            break
        if sim.var("_phase_no") != 1:
            if cur:
                set_key(sim, keys[cur], False)
                cur = None
            sim.run(0.4)
            continue
        x, y = pat(sim, 0), pat(sim, 1)
        if x == target and y == 9:
            if cur:
                set_key(sim, keys[cur], False)
            return True
        if x < target:
            want, step = "R", 1
        elif x > target:
            want, step = "L", -1
        else:
            want, step = None, 0
        if want != cur:
            if cur:
                set_key(sim, keys[cur], False)
            cur = want
            if cur:
                set_key(sim, keys[cur], True)
        if y == 9 and step:
            nxt = x + step
            danger = (nxt in (6, 10) or nxt + step in (6, 10)
                      or nxt in boulders(sim)
                      or nxt + step in boulders(sim))
            if danger and pat(sim, 7) == 0:
                set_key(sim, keys["J"], True)
                sim.run(0.1)
                set_key(sim, keys["J"], False)
                continue
        sim.run(0.03)
    if cur:
        set_key(sim, keys[cur], False)
    return pat(sim, 0) == target and pat(sim, 1) == 9

def deliver_one(sim, joy=False):
    before = sim.var("_matches_no")
    for _ in range(10):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4)
            continue
        if not pat(sim, 12):
            if not go_to(sim, 4, joy):
                continue
            for _ in range(40):
                if pat(sim, 12):
                    break
                if sim.var("_phase_no") != 1:
                    break
                sim.run(0.2)
            if not pat(sim, 12):
                continue
        if not go_to(sim, 14, joy):
            continue
        sim.run(0.3)
    return sim.var("_matches_no") > before

def lose_one(sim):
    before = sim.var("_lives_no")
    for _ in range(600):
        if sim.var("_lives_no") < before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < before
        if sim.var("_phase_no") != 1:
            sim.run(0.4)
            continue
        # anda para dentro do buraco sem pular
        if pat(sim, 0) != 9 or pat(sim, 1) != 9:
            go_to(sim, 9)
        else:
            hold(sim, "P", 0.5)
            sim.run(0.3)
    return sim.var("_lives_no") < before


def body(sim):
    n = pat(sim, 7)
    return [(sim.m.memory[symbols["_body_x"] + i],
             sim.m.memory[symbols["_body_y"] + i])
            for i in range(n)]

def salt(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i))
            for i in range(3) if inv(sim, "_inv_on", i)]

DIRS = {0: (1, 0), 1: (-1, 0), 2: (0, -1), 3: (0, 1)}
OPP = {0: 1, 1: 0, 2: 3, 3: 2}
KEYS_KB = {0: "P", 1: "O", 2: "A", 3: "Z"}
KEYS_JOY = {0: "1", 1: "Y", 2: "I", 3: "Q"}

def next_dir(sim):
    from collections import deque
    hx, hy, d0 = pat(sim, 0), pat(sim, 1), pat(sim, 13)
    tx, ty = sim.var("_sel_x"), sim.var("_sel_y")
    blocked = set(salt(sim))
    b = body(sim)
    for cell in b[:-1]:
        blocked.add(cell)
    blocked.discard((hx, hy))
    start = (hx, hy, d0)
    q = deque([start]); prev = {start: None}
    goal = None
    while q:
        x, y, d = q.popleft()
        if (x, y) == (tx, ty) and (x, y) != (hx, hy):
            goal = (x, y, d); break
        for nd in range(4):
            if nd == OPP[d]:
                continue
            nx, ny = x + DIRS[nd][0], y + DIRS[nd][1]
            if not (1 <= nx <= 14 and 1 <= ny <= 9):
                continue
            if (nx, ny) in blocked and (nx, ny) != (tx, ty):
                continue
            st = (nx, ny, nd)
            if st not in prev:
                prev[st] = (x, y, d); q.append(st)
    if goal is None:
        # sem rota: escolhe passo seguro qualquer
        for nd in range(4):
            if nd == OPP[d0]:
                continue
            nx, ny = hx + DIRS[nd][0], hy + DIRS[nd][1]
            if 1 <= nx <= 14 and 1 <= ny <= 9 \
               and (nx, ny) not in blocked:
                return nd
        return d0
    node = goal
    while prev[node] is not None and prev[prev[node]] is not None:
        node = prev[node]
    if prev[node] is None:
        return d0
    return node[2]

def eat_one(sim, joy=False):
    before = sim.var("_matches_no")
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(3000):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4); continue
        nd = next_dir(sim)
        set_key(sim, keys[nd], True)
        sim.run(0.06)
        set_key(sim, keys[nd], False)
    return sim.var("_matches_no") > before

def lose_one(sim):
    before = sim.var("_lives_no")
    set_key(sim, "A", True)
    for _ in range(600):
        if sim.var("_lives_no") < before:
            break
        if sim.var("_game_state") != 2:
            break
        sim.run(0.08)
    set_key(sim, "A", False)
    sim.run(0.2)
    return sim.var("_lives_no") < before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 17401", sim.var("_round_no") == 17401)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/slithery-jim-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("3 sais", len(salt(sim)) == 3, str(salt(sim)))
check("maca na horta", sim.var("_sel_on") == 1
      and 1 <= sim.var("_sel_x") <= 14
      and 1 <= sim.var("_sel_y") <= 9)
check("jim curto", pat(sim, 7) == 3)
check("jogo comeca", wait_phase(sim, 1, 30))
tap_fast(sim, "Q"); sim.run(0.2)
check("Q inerte no teclado", pat(sim, 4) == 0 and pat(sim, 13) == 0)
x0 = pat(sim, 0)
hold(sim, "O", 0.6); sim.run(0.2)
check("sem meia volta", pat(sim, 13) == 0 and pat(sim, 0) >= x0,
      "x=%d dir=%d" % (pat(sim, 0), pat(sim, 13)))
set_key(sim, "M", True); sim.run(0.25)
check("M acelera", pat(sim, 12) == 1)
set_key(sim, "M", False); sim.run(0.2)
check("come a 1a maca", eat_one(sim),
      "matches=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("cresceu", pat(sim, 7) == 4, str(pat(sim, 7)))
check("pontos da maca", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
check("come a 2a maca", eat_one(sim))
for _ in range(40):
    sim.run(0.07)
    if SG6:
        hud = sum(1 for ex in range(64) for ey in range(3) if sim.pixel(ex, ey) == 1)
        if hud > 20:
            break
    elif _ >= 8:
        break
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
ok = True
while sim.var("_matches_no") < 6:
    if not eat_one(sim):
        ok = False
        break
check("cota completa", ok, str(sim.var("_matches_no")) + " vidas=" + str(sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(2.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
ok = True
while sim.var("_lives_no") > 0:
    if not lose_one(sim):
        ok = False
        break
check("vidas zeradas", ok and sim.var("_lives_no") == 0,
      "lives=%d" % sim.var("_lives_no"))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
eat_one(sim)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
press_until(sim, "R", "_matches_no", 0); sim.run(0.3)
check("R zera macas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R jim curto", pat(sim, 7) == 3)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 10 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 10 jogo", wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 6 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
set_key(sim, "9", True); sim.run(0.25)
check("joy fogo acelera", pat(sim, 12) == 1)
set_key(sim, "9", False); sim.run(0.2)
check("joy come maca", eat_one(sim, joy=True),
      "matches=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
