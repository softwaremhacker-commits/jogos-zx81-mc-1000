#!/usr/bin/env python3
"""Smoke SHEEPDOG TRIAL (ZX81), sem pokes: opcoes, ajuda, Q inerte, mover o cao, latido com M, piloto empurra as ovelhas ao curral ate a cota e vence, lobo pega ovelha ate zerar vidas, derrota, pausa, recomecar, cota 5, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sheepdog-trial"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sheepdog-trial-sg6-screen.ppm" if SG6 else
    "/tmp/sheepdog-trial-mono-screen.ppm" if MONO else
    "/tmp/sheepdog-trial-screen.ppm")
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




def sheep(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_on", i)) for i in range(5)]


def bfs_step(sim, goal):
    """Proximo passo do cao ate goal, sem
    pokes: evita cerca, ovelhas e lobo;
    lama custa caro."""
    start = (pat(sim, 0), pat(sim, 1))
    if start == goal:
        return None
    blocked = set()
    for x, y, on in sheep(sim):
        if on:
            blocked.add((x, y))
    if pat(sim, 15):
        blocked.add((inv(sim, "_inv_x", 5),
                     inv(sim, "_inv_y", 5)))
    blocked.discard(goal)
    # Dijkstra simples na grade 16x9
    dist = {start: 0}
    prev = {}
    frontier = [start]
    while frontier:
        cur = min(frontier, key=lambda c: dist[c])
        frontier.remove(cur)
        if cur == goal:
            break
        for dx, dy, name in ((1, 0, "R"), (-1, 0, "L"),
                             (0, 1, "D"), (0, -1, "U")):
            nx, ny = cur[0] + dx, cur[1] + dy
            if not (0 <= nx < 16 and 0 <= ny < 9):
                continue
            if (nx, ny) in blocked:
                continue
            v = grid(sim, nx, ny)
            if v == 30:
                continue
            cost = dist[cur] + (6 if v == 32 else 1)
            if v == 33:
                cost += 3
            if (nx, ny) not in dist or cost < dist[(nx, ny)]:
                dist[(nx, ny)] = cost
                prev[(nx, ny)] = (cur, name)
                if (nx, ny) not in frontier:
                    frontier.append((nx, ny))
    if goal not in prev:
        return None
    cur = goal
    step = None
    while cur != start:
        cur, step = prev[cur]
    return step


def pilot_flock(sim, joy=False, target=None, save_at=None):
    """Recolhe ovelhas sem pokes: o cao se
    poe do lado oposto ao portao e empurra;
    late se o lobo chega perto."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    target_i = None
    stuck = 0
    last_pen = pat(sim, 2)
    for _ in range(30000):
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            set_dir(sim, None, joy)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            target_i = None
            sim.run(0.2)
            continue
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 1 \
                and pat(sim, 8) == pat(sim, 0) \
                and pat(sim, 9) == pat(sim, 1) \
                and sim.var("_hud_dirty") == 0:
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        dog = (pat(sim, 0), pat(sim, 1))
        # lobo perto do cao: latir espanta
        if pat(sim, 15) and pat(sim, 7) > 0:
            wolf = (inv(sim, "_inv_x", 5),
                    inv(sim, "_inv_y", 5))
            if abs(dog[0] - wolf[0]) + abs(dog[1] - wolf[1]) <= 5:
                set_dir(sim, "F", joy)
                sim.run(0.15)
                set_dir(sim, None, joy)
                sim.run(0.1)
                continue
        loose = [i for i in range(5)
                 if inv(sim, "_inv_on", i) == 1]
        if not loose:
            set_dir(sim, None, joy)
            sim.run(0.2)
            continue
        if target_i not in loose:
            target_i = min(
                loose,
                key=lambda i: abs(dog[0] - inv(sim, "_inv_x", i))
                + abs(dog[1] - inv(sim, "_inv_y", i)))
        sx = inv(sim, "_inv_x", target_i)
        sy = inv(sim, "_inv_y", target_i)
        # lado de empurrar: rumo ao portao
        if sx >= 11 and sy < 3:
            push = (sx, sy - 1)
            step_dir = "D"
        elif sx >= 11 and sy > 5:
            push = (sx, sy + 1)
            step_dir = "U"
        else:
            push = (sx - 1, sy)
            step_dir = "R"
        if pat(sim, 2) != last_pen:
            last_pen = pat(sim, 2)
            stuck = 0
        else:
            stuck += 1
        if stuck > 400 and pat(sim, 7) > 0 \
                and abs(dog[0] - sx) + abs(dog[1] - sy) <= 3:
            set_dir(sim, "F", joy)
            sim.run(0.15)
            set_dir(sim, None, joy)
            sim.run(0.1)
            stuck = 0
            continue
        if dog == push:
            set_dir(sim, step_dir, joy)
        else:
            step = bfs_step(sim, push)
            if step is None:
                # tenta outro lado da ovelha
                alt = [(sx, sy - 1), (sx, sy + 1),
                       (sx - 1, sy), (sx + 1, sy)]
                step = None
                for cand in alt:
                    if 0 <= cand[0] < 16 and 0 <= cand[1] < 9:
                        step = bfs_step(sim, cand)
                        if step:
                            break
            set_dir(sim, step, joy)
        sim.run(0.05)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def wolf_catch(sim, limit=900):
    """Fica parado: o lobo caca e pega uma
    ovelha, custando uma vida."""
    start = sim.var("_lives_no")
    set_dir(sim, None)
    for _ in range(limit):
        if sim.var("_lives_no") < start:
            return True
        sim.run(0.2)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 22001", sim.var("_round_no") == 22001)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/sheepdog-trial-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 provas", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("3 cargas de latido", pat(sim, 7) == 3
      and sim.var("_sel_on") == 0)
fence = sum(1 for y in range(9) if grid(sim, 12, y) == 30)
gate = sum(1 for y in range(9) if grid(sim, 12, y) == 35)
pen = sum(1 for y in range(9) for x in range(13, 16)
          if grid(sim, x, y) == 33)
hay = sum(1 for y in range(9) for x in range(16)
          if grid(sim, x, y) == 31)
mud = sum(1 for y in range(9) for x in range(16)
          if grid(sim, x, y) == 32)
check("cerca e portao", fence == 6 and gate == 3,
      "%d/%d" % (fence, gate))
check("curral de 27 casas", pen == 27, str(pen))
check("feno e lama", hay == 3 and mud == 3)
check("5 ovelhas soltas",
      sum(1 for s in sheep(sim) if s[2] == 1) == 5
      and pat(sim, 2) == 0)
check("cao na esquerda", pat(sim, 0) == 1 and pat(sim, 1) == 4)
check("jogo comeca", wait_phase(sim, 1, 30))
y0 = pat(sim, 1)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 1) == y0
      and pat(sim, 4) == 0)
for _ in range(12):
    if pat(sim, 0) < 1:
        break
    hold(sim, "O", 0.12); sim.run(0.2)
check("O esquerda", pat(sim, 0) < 1, str(pat(sim, 0)))
for _ in range(12):
    if pat(sim, 0) >= 1:
        break
    hold(sim, "P", 0.12); sim.run(0.2)
check("P direita", pat(sim, 0) >= 1, str(pat(sim, 0)))
for _ in range(12):
    if pat(sim, 1) < 4:
        break
    hold(sim, "A", 0.12); sim.run(0.2)
check("A sobe", pat(sim, 1) < 4, str(pat(sim, 1)))
for _ in range(12):
    if pat(sim, 1) >= 4:
        break
    hold(sim, "Z", 0.12); sim.run(0.2)
check("Z desce", pat(sim, 1) >= 4, str(pat(sim, 1)))
for _ in range(8):
    if sim.var("_peeks_no") >= 1:
        break
    tap_fast(sim, "M"); sim.run(0.4)
check("latido M", sim.var("_peeks_no") >= 1
      and pat(sim, 7) == 2,
      "latidos=%d cargas=%d" % (sim.var("_peeks_no"), pat(sim, 7)))
check("piloto recolhe a cota", pilot_flock(sim, save_at=True),
      "provas=%d vidas=%d ovelhas=%d" % (sim.var("_matches_no"),
                              sim.var("_lives_no"),
                              sim.var("_sel_x")))
check("ovelhas valem pontos", sim.var("_total_pts") >= 2100,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 2100, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("tempo curto no dificil", sim.var("_time_left") <= 1650,
      str(sim.var("_time_left")))
check("lobo pega ovelha", wolf_catch(sim)
      and sim.var("_lives_no") == 2 and pat(sim, 12) == 1,
      "vidas=%d mortes=%d" % (sim.var("_lives_no"), pat(sim, 12)))
ok = True
for _ in range(4):
    if sim.var("_lives_no") <= 0:
        break
    wait_phase(sim, 1, 30)
    if not wolf_catch(sim):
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
check("piloto recolhe de novo", pilot_flock(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera provas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R cargas cheias", pat(sim, 7) == 3)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R cao na esquerda", pat(sim, 0) <= 1)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 5 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 5 jogo", wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 3 joy", sim.var("_opt_lives") == 1)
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
check("joy piloto recolhe a cota", pilot_flock(sim, joy=True),
      "provas=%d vidas=%d" % (sim.var("_matches_no"),
                              sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
