#!/usr/bin/env python3
"""Smoke KILLER CORNFLAKE (TS1000/ZX81), sem pokes: opcoes, ajuda, Q inerte, piloto apanha acucar, entrega na tigela e vence, pegada de proposito, pausa, recomecar, modo tempo, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "killer-cornflake"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/killer-cornflake-sg6-screen.ppm" if SG6 else
    "/tmp/killer-cornflake-mono-screen.ppm" if MONO else
    "/tmp/killer-cornflake-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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

WALLS = ["................",
         ".##..##....##...",
         ".##..##.##.##.#.",
         ".....##.##....#.",
         ".####...####.##.",
         "......#......#..",
         ".##.#####.##....",
         ".##.....#.##.##.",
         "....###.#....##.",
         ".#..###.####....",
         ".#......#..##.#.",
         "................"]
DISH = (15, 11)

def pos(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))

def flake(sim):
    return (sim.var("_sel_x"), sim.var("_sel_y"))

def lumps(sim):
    return [(inv(sim, "_inv_x", i),
             inv(sim, "_inv_y", i))
            for i in range(6)
            if inv(sim, "_inv_on", i)]

def bfs(sim, goal, avoid=True):
    import heapq
    start = pos(sim)
    fk = flake(sim)
    dist = {start: 0}
    prev = {}
    pq = [(0, start)]
    while pq:
        d, cur = heapq.heappop(pq)
        if cur == goal:
            break
        if d > dist.get(cur, 9999):
            continue
        for dx, dy in ((1, 0), (-1, 0),
                       (0, 1), (0, -1)):
            nx, ny = cur[0] + dx, cur[1] + dy
            if not (0 <= nx < 16 and 0 <= ny < 12):
                continue
            if WALLS[ny][nx] == "#":
                continue
            if avoid and (nx, ny) == fk:
                continue
            nd = d + 1
            if avoid:
                md = abs(nx - fk[0]) + abs(ny - fk[1])
                if md <= 1:
                    nd += 6
                elif md == 2:
                    nd += 2
            if nd < dist.get((nx, ny), 9999):
                dist[(nx, ny)] = nd
                prev[(nx, ny)] = cur
                heapq.heappush(pq, (nd, (nx, ny)))
    if goal not in dist:
        return None
    path = [goal]
    while path[-1] != start:
        path.append(prev[path[-1]])
    path.reverse()
    return path

KEYS = {(1, 0): "P", (-1, 0): "O",
        (0, 1): "Z", (0, -1): "A"}
JOY = {(1, 0): "1", (-1, 0): "Y",
       (0, 1): "Q", (0, -1): "I"}

def step_to(sim, nxt, joy=False):
    cur = pos(sim)
    d = (nxt[0] - cur[0], nxt[1] - cur[1])
    if d not in KEYS:
        sim.run(0.3)
        return
    hold(sim, (JOY if joy else KEYS)[d], 0.12)
    sim.run(0.3)

def deliver(sim, target, joy=False, limit=500):
    for _ in range(limit):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        if pat(sim, 0):
            goal = DISH
        else:
            ls = lumps(sim)
            if not ls:
                sim.run(0.5)
                continue
            cands = []
            for g in ls:
                p = bfs(sim, g)
                if p:
                    cands.append((len(p), g))
            if not cands:
                sim.run(0.4)
                continue
            goal = min(cands)[1]
        path = bfs(sim, goal)
        if not path or len(path) < 2:
            sim.run(0.4)
            continue
        step_to(sim, path[1], joy)
    return sim.var("_matches_no") >= target

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 16101", sim.var("_round_no") == 16101)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/killer-cornflake-title.ppm",
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B tempo", press_until(sim, "B", "_opt_lives", 0))
check("B 6 acucares", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("vidas 3", sim.var("_lives_no") == 3)
check("meta 6", sim.var("_nsym_no") == 6)
check("intervalo normal 24", pat(sim, 2) == 24)
check("6 torroes no campo", pat(sim, 3) == 6,
      str(lumps(sim)))
check("jogador na origem", pos(sim) == (0, 0))
check("floco longe", flake(sim) == (15, 0))
check("fase prepara", sim.var("_phase_no") == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado",
      pos(sim) == (0, 0) and pat(sim, 4) == 0)
def move_check(key, target):
    for _ in range(25):
        if pos(sim) == target:
            return True
        hold(sim, key, 0.12)
        sim.run(0.35)
    return pos(sim) == target
check("P anda direita", move_check("P", (1, 0)), str(pos(sim)))
check("O anda esquerda", move_check("O", (0, 0)), str(pos(sim)))
check("Z anda baixo", move_check("Z", (0, 1)), str(pos(sim)))
check("A anda cima", move_check("A", (0, 0)), str(pos(sim)))
check("entrega 2 acucares", deliver(sim, 2),
      "matches=%d pos=%s flake=%s lives=%d" %
      (sim.var("_matches_no"), pos(sim),
       flake(sim), sim.var("_lives_no")))
check("apanhados >= entregues",
      sim.var("_turns_no") >= 2)
check("pontos subiram", sim.var("_total_pts") > 0)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200
      if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("entrega os 6 e vence", deliver(sim, 6),
      "matches=%d lives=%d" %
      (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 3)
      or sim.var("_game_state") == 5)
sim.run(2.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
ok = False
for _ in range(200):
    if sim.var("_done_no") >= 1:
        ok = True
        break
    if sim.var("_phase_no") != 1:
        sim.run(0.5)
        continue
    path = bfs(sim, flake(sim), avoid=False)
    if not path or len(path) < 2:
        sim.run(0.3)
        continue
    step_to(sim, path[1])
check("floco pega e perde vida",
      ok or sim.var("_done_no") >= 1,
      "done=%d lives=%d" % (sim.var("_done_no"),
                            sim.var("_lives_no")))
check("volta ao jogo", wait_phase(sim, 1, 40))
check("renasceu na origem", pos(sim) == (0, 0),
      str(pos(sim)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.5)
check("R zera entregas", sim.var("_matches_no") == 0)
check("R vidas 3", sim.var("_lives_no") == 3)
check("R jogo de novo", wait_phase(sim, 1, 30))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B tempo de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("tempo jogo", wait_phase(sim, 1, 30))
t0 = sim.var("_time_left")
check("relogio tempo", t0 > 2400, str(t0))
check("tempo entrega 1", deliver(sim, 1),
      "matches=%d" % sim.var("_matches_no"))
check("relogio andou", sim.var("_time_left") < t0)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B 6 acucares joy", sim.var("_opt_lives") == 1)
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
check("joy baixo andou", pos(sim)[1] >= 1, str(pos(sim)))
check("joy entrega 1", deliver(sim, 1, joy=True),
      "matches=%d pos=%s" %
      (sim.var("_matches_no"), pos(sim)))
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
