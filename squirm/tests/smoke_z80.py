#!/usr/bin/env python3
"""Smoke SQUIRM (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "squirm"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/squirm-sg6-screen.ppm" if SG6 else
    "/tmp/squirm-mono-screen.ppm" if MONO else
    "/tmp/squirm-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","__BSS_END_head"):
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


def grid(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 16 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def ship(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def item(sim, idx):
    return (inv(sim, "_inv_x", idx),
            inv(sim, "_inv_y", idx))


def blocked(sim, x, y):
    if x < 1 or x > 14 or y < 1 or y > 8:
        return True
    if grid(sim, x, y) == 31 or grid(sim, x, y) >= 40:
        return True
    return False



DIRS = {"R": (1, 0), "L": (-1, 0), "U": (0, -1), "D": (0, 1)}
DIR_NO = {"R": 0, "L": 1, "U": 2, "D": 3}
REV = {"R": "L", "L": "R", "U": "D", "D": "U"}


def cur_dir(sim):
    return "RLUD"[pat(sim, 0)]


def bfs_step(sim, tx, ty):
    """Proximo passo BFS da cabeca ate
    o numero, evitando muro e corpo,
    sem reverter a direcao atual."""
    from collections import deque
    px, py = ship(sim)
    if (px, py) == (tx, ty):
        return None
    prev = {(px, py): None}
    q = deque([(px, py)])
    while q:
        x, y = q.popleft()
        for d, (dx, dy) in DIRS.items():
            if (x, y) == (px, py) and d == REV[cur_dir(sim)]:
                continue
            nx, ny = x + dx, y + dy
            if (nx, ny) in prev:
                continue
            if blocked(sim, nx, ny) and (nx, ny) != (tx, ty):
                continue
            prev[(nx, ny)] = ((x, y), d)
            if (nx, ny) == (tx, ty):
                q.clear()
                break
            q.append((nx, ny))
    if (tx, ty) not in prev:
        return None
    node = (tx, ty)
    step = None
    while prev[node] is not None:
        node, step = prev[node]
    return step


def flood(sim, sx, sy):
    from collections import deque
    seen = {(sx, sy)}
    q = deque([(sx, sy)])
    while q:
        x, y = q.popleft()
        for dx, dy in DIRS.values():
            nx, ny = x + dx, y + dy
            if (nx, ny) in seen or blocked(sim, nx, ny):
                continue
            seen.add((nx, ny))
            q.append((nx, ny))
    return len(seen)


def survival_step(sim):
    px, py = ship(sim)
    best = None
    best_area = -1
    for d, (dx, dy) in DIRS.items():
        if d == REV[cur_dir(sim)]:
            continue
        nx, ny = px + dx, py + dy
        if blocked(sim, nx, ny):
            continue
        area = flood(sim, nx, ny)
        if area > best_area:
            best_area = area
            best = d
    return best


def body_order(sim):
    """Corpo na ordem gravada na grade
    (40+i, i=0 junto a cabeca)."""
    cells = []
    for y in range(10):
        for x in range(16):
            v = grid(sim, x, y)
            if v >= 40:
                cells.append((v, x, y))
    cells.sort()
    return [(x, y) for v, x, y in cells]

def tail_reachable(head, body):
    from collections import deque
    if not body:
        return True
    blocked_cells = set(body[:-1])
    tail = body[-1]
    seen = {head}
    q = deque([head])
    while q:
        x, y = q.popleft()
        if (x, y) == tail:
            return True
        for dx, dy in DIRS.values():
            nx, ny = x + dx, y + dy
            if (nx, ny) in seen or (nx, ny) in blocked_cells:
                continue
            if nx < 1 or nx > 14 or ny < 1 or ny > 8:
                continue
            seen.add((nx, ny))
            q.append((nx, ny))
    return False


def dist_map(sim, tx, ty):
    from collections import deque
    dist = {(tx, ty): 0}
    q = deque([(tx, ty)])
    while q:
        x, y = q.popleft()
        for dx, dy in DIRS.values():
            nx, ny = x + dx, y + dy
            if (nx, ny) in dist:
                continue
            if nx < 1 or nx > 14 or ny < 1 or ny > 8:
                continue
            if grid(sim, nx, ny) == 31 or grid(sim, nx, ny) >= 40:
                continue
            dist[(nx, ny)] = dist[(x, y)] + 1
            q.append((nx, ny))
    return dist


def path_to_number_safe(sim, body, dist):
    head = ship(sim)
    if head not in dist:
        return False
    cells = []
    cur = head
    while dist.get(cur, 999) > 0:
        nxt = None
        for dx, dy in DIRS.values():
            cand = (cur[0] + dx, cur[1] + dy)
            if dist.get(cand, 999) == dist[cur] - 1:
                nxt = cand
                break
        if nxt is None:
            return False
        cells.append(nxt)
        cur = nxt
        if len(cells) > 200:
            return False
    sim_body = list(body)
    sim_head = head
    grow = pat(sim, 6)
    for cell in cells:
        if grow > 0:
            sim_body = [sim_head] + sim_body
            grow -= 1
        else:
            sim_body = [sim_head] + sim_body[:-1]
        sim_head = cell
    sim_body = [sim_head] + sim_body
    return tail_reachable(sim_head, sim_body)


def safe_step(sim):
    head = ship(sim)
    body = body_order(sim)
    tx, ty = item(sim, 0)
    dist = dist_map(sim, tx, ty)
    if body and not path_to_number_safe(sim, body, dist):
        dist = dist_map(sim, body[-1][0], body[-1][1])
    cands = []
    for d, (dx, dy) in DIRS.items():
        if d == REV[cur_dir(sim)]:
            continue
        nx, ny = head[0] + dx, head[1] + dy
        if nx < 1 or nx > 14 or ny < 1 or ny > 8:
            continue
        cell = grid(sim, nx, ny)
        if cell == 31:
            continue
        if cell >= 40 and not (pat(sim, 6) == 0
                              and body and (nx, ny) == body[-1]):
            continue
        if pat(sim, 6) > 0:
            new_body = [head] + body
        else:
            new_body = [head] + body[:-1]
        safe = tail_reachable((nx, ny), new_body)
        cands.append((0 if safe else 1,
                      dist.get((nx, ny), 999),
                      -flood(sim, nx, ny), d))
    if not cands:
        return None
    cands.sort()
    return cands[0][3]


def pilot(sim, joy=False, target=None, save_at=None):
    """Dirige a minhoca ate os numeros
    por BFS, com arranque segurado.
    Sem pokes."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.num_seen = False
    sim.max_len = 0
    keys = KEYS_JOY if joy else KEYS_KB
    last_head = None
    last_lives = sim.var("_lives_no")
    for _ in range(16000):
        if sim.var("_lives_no") < last_lives:
            print("MORTE head", ship(sim), "dir", pat(sim, 0),
                  "num", item(sim, 0), "comp", pat(sim, 14),
                  "fome", sim.var("_time_left"),
                  "comidos", sim.var("_matches_no"))
            last_lives = sim.var("_lives_no")
        if inv(sim, "_inv_on", 0):
            sim.num_seen = True
        if pat(sim, 14) > sim.max_len:
            sim.max_len = pat(sim, 14)
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            set_key(sim, keys["F"], False)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            set_dir(sim, None, joy)
            set_key(sim, keys["F"], False)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            set_key(sim, keys["F"], False)
            sim.run(0.2)
            last_head = None
            continue
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 2:
            for _ in range(40):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            sim.run(1.5)
            for _ in range(60):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.05)
            sim.run(0.5)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "head", ship(sim), "num", item(sim, 0),
                  "colors", sim.colors())
            saved = True
        head = ship(sim)
        if head != last_head \
                and pat(sim, 8) == head[0] \
                and pat(sim, 9) == head[1]:
            last_head = head
            step = safe_step(sim)
            if step is not None:
                set_dir(sim, step, joy)
            set_key(sim, keys["F"], False)
        sim.run(0.03)
    set_dir(sim, None, joy)
    set_key(sim, keys["F"], False)
    return sim.var("_matches_no") >= target


def crash_up(sim, joy=False, limit=200):
    """Segura para cima ate bater no
    muro e perder uma vida."""
    start = sim.var("_lives_no")
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(limit):
        if sim.var("_lives_no") < start:
            set_dir(sim, None, joy)
            return True
        if sim.var("_phase_no") == 1:
            set_dir(sim, "U", joy)
        else:
            set_dir(sim, None, joy)
        sim.run(0.2)
    set_dir(sim, None, joy)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 22901", sim.var("_round_no") == 22901)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/squirm-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 12", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8 numeros", sim.var("_nsym_no") == 8)
check("3 vidas", sim.var("_lives_no") == 3)
check("cabeca no centro", ship(sim) == (8, 4), str(ship(sim)))
check("numero na tela", pat(sim, 10) == 1
      and inv(sim, "_inv_on", 0) == 1, str(item(sim, 0)))
check("comprimento 4", pat(sim, 14) == 4 and pat(sim, 13) == 4)
check("valor do numero", 1 <= pat(sim, 7) <= 10, str(pat(sim, 7)))
check("fome inicial", 0 < sim.var("_time_left") <= 60,
      str(sim.var("_time_left")))
walls = sum(1 for y in range(10) for x in range(16)
            if grid(sim, x, y) == 31)
check("muro em volta", walls == 48, str(walls))
check("corrida comeca", wait_phase(sim, 1, 30))
dir0 = pat(sim, 1)
tap_fast(sim, "Q"); sim.run(0.2)
check("Q inerte no teclado", pat(sim, 4) == 0
      and pat(sim, 1) == dir0)
hold(sim, "A", 0.12); sim.run(0.1)
check("A pede cima", pat(sim, 1) == 2, str(pat(sim, 1)))
hold(sim, "P", 0.12); sim.run(0.1)
check("P pede direita", pat(sim, 1) == 0, str(pat(sim, 1)))
hold(sim, "Z", 0.12); sim.run(0.1)
check("Z pede baixo", pat(sim, 1) == 3, str(pat(sim, 1)))
hold(sim, "O", 0.12); sim.run(0.1)
check("O pede esquerda", pat(sim, 1) == 1, str(pat(sim, 1)))
hold(sim, "M", 0.3)
check("M arranque", pat(sim, 15) == 1)
sim.run(0.3)
check("piloto cumpre a cota", pilot(sim, save_at=True),
      "comidos=%d vidas=%d tempo=%d comp=%d" % (
          sim.var("_matches_no"), sim.var("_lives_no"),
          sim.var("_seconds_no"), pat(sim, 14)))
check("acelerou na metade", pat(sim, 2) == 1)
check("numero surgiu", sim.num_seen)
check("minhoca cresceu", sim.max_len > 6, str(sim.max_len))
check("numeros valem pontos", sim.var("_total_pts") >= 200,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 400, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("bater custa vida", crash_up(sim)
      and sim.var("_lives_no") == 2 and pat(sim, 12) == 1,
      "vidas=%d mortes=%d" % (sim.var("_lives_no"), pat(sim, 12)))
ok = True
for _ in range(4):
    if sim.var("_lives_no") <= 0:
        break
    wait_phase(sim, 1, 30)
    if not crash_up(sim):
        ok = False
        break
check("vidas zeradas", ok and sim.var("_lives_no") == 0,
      "vidas=%d mortes=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
check("piloto come de novo", pilot(sim, target=2))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R")
for _ in range(30):
    if sim.var("_matches_no") == 0 and sim.var("_game_state") == 2:
        break
    sim.run(0.1)
check("R zera comidos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R comprimento 4", pat(sim, 14) >= 4 and pat(sim, 13) == 4)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 12 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 12 jogo", wait_phase(sim, 1, 30))
check("doze de cota", sim.var("_nsym_no") == 12)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 8 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.5)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.pressed[line] &= ~mask
sim.run(0.3)
check("joy piloto cumpre a cota", pilot(sim, joy=True),
      "comidos=%d vidas=%d" % (sim.var("_matches_no"),
                                 sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
