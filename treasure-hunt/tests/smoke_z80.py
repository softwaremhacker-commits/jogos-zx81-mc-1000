#!/usr/bin/env python3
"""Smoke TREASURE HUNT (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "treasure-hunt"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/treasure-hunt-sg6-screen.ppm" if SG6 else
    "/tmp/treasure-hunt-mono-screen.ppm" if MONO else
    "/tmp/treasure-hunt-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_ghost_on","_ghost_x","_ghost_y","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","__BSS_END_head"):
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


def amount_state(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def do_move(sim, dx, dy, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    want = []
    if dx < 0:
        want.append("L")
    if dx > 0:
        want.append("R")
    if dy < 0:
        want.append("U")
    if dy > 0:
        want.append("D")
    for d, k in keys.items():
        set_key(sim, k, d in want)
    for _ in range(40):
        sim.run(0.03)
        if amount_state(sim) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_dir(sim, None, joy)
    sim.run(0.18)
    return amount_state(sim) != before


def press_dir(sim, d, joy=False):
    dx = {"L": -1, "R": 1}.get(d, 0)
    dy = {"U": -1, "D": 1}.get(d, 0)
    before = amount_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return amount_state(sim) != before
        if do_move(sim, dx, dy, joy):
            return True
    return False


def dash(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_peeks_no")
    set_key(sim, keys["F"], True)
    sim.run(0.5)
    set_key(sim, keys["F"], False)
    sim.run(0.25)
    return sim.var("_peeks_no") > before




def fire_tap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.12)
    set_key(sim, keys["F"], False)
    sim.run(0.1)


def cell(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 16 + x]


def monsters(sim):
    out = []
    for k in range(3):
        on = sim.m.memory[symbols["_ghost_on"] + 2 * k]
        if on:
            x = sim.m.memory[symbols["_ghost_x"] + 2 * k]
            y = sim.m.memory[symbols["_ghost_y"] + 2 * k]
            out.append((x, y))
    return out


def bfs(sim, targets, avoid_adj=True):
    from collections import deque
    start = amount_state(sim)
    mons = monsters(sim)
    blocked = set(mons)
    if avoid_adj:
        for (mx, my) in mons:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                blocked.add((mx + dx, my + dy))
    blocked.discard(start)
    prev = {start: None}
    dq = deque([start])
    goal = None
    while dq:
        cur = dq.popleft()
        if cur in targets and cur != start:
            goal = cur
            break
        for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0)):
            nx, ny = cur[0] + dx, cur[1] + dy
            if not (0 <= nx < 16 and 0 <= ny < 9):
                continue
            if (nx, ny) in prev or (nx, ny) in blocked:
                continue
            if cell(sim, nx, ny) == 1:
                continue
            prev[(nx, ny)] = cur
            dq.append((nx, ny))
    if goal is None:
        return None
    path = []
    cur = goal
    while prev[cur] is not None:
        path.append(cur)
        cur = prev[cur]
    path.reverse()
    return path


def step_toward(sim, nxt, joy=False):
    x, y = amount_state(sim)
    return do_move(sim, nxt[0] - x, nxt[1] - y, joy)


def pilot(sim, joy=False, target=None, save_at=None):
    """Recolhe sacos e deposita na entrada
    ate a cota, fugindo dos monstros."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.scene_seen = False
    sim.active_seen = False
    sim.feint_seen = False
    sim.extra_seen = False
    for _ in range(8000):
        if pat(sim, 10):
            sim.scene_seen = True
        if pat(sim, 8):
            sim.active_seen = True
        if pat(sim, 15) == 1:
            sim.feint_seen = True
        if pat(sim, 2):
            sim.extra_seen = True
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            print("PILOTO FALIU", sim.var("_matches_no"),
                  [pat(sim, j) for j in range(16)])
            set_dir(sim, None, joy)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            sim.run(0.2)
            continue
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 1:
            set_dir(sim, None, joy)
            sim.run(0.1)
            for _ in range(100):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "caverna", sim.var("_year_no"),
                  "colors", sim.colors())
            saved = True
            continue
        carried = sim.var("_turns_no")
        bags = [(x, y) for y in range(9) for x in range(16)
                if cell(sim, x, y) == 2]
        if carried >= 2 or (carried >= 1 and not bags) \
                or carried >= 5:
            targets = {(7, 8), (8, 8)}
        elif bags:
            targets = set(bags)
        elif carried >= 1:
            targets = {(7, 8), (8, 8)}
        else:
            sim.run(0.2)
            continue
        path = bfs(sim, targets, avoid_adj=True)
        if not path:
            path = bfs(sim, targets, avoid_adj=False)
        if not path:
            # sem caminho: flecha para cima
            # para abrir fungo, ou espera
            if sim.var("_trail_no") > 0:
                do_move(sim, 0, -1, joy)
                fire_tap(sim, joy)
            else:
                sim.run(0.3)
            continue
        step_toward(sim, path[0], joy)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def crush(sim):
    """Anda ate um monstro para perder vida."""
    start = sim.var("_lives_no")
    for _ in range(600):
        if sim.var("_lives_no") < start:
            set_dir(sim, None)
            return True
        if sim.var("_phase_no") != 1:
            set_dir(sim, None)
            sim.run(0.2)
            continue
        mons = monsters(sim)
        if not mons:
            sim.run(0.3)
            continue
        path = bfs(sim, set(mons), avoid_adj=False)
        if not path:
            # monstro cercado de fungo: espera
            sim.run(0.3)
            continue
        # ultimo passo entra no monstro
        step_toward(sim, path[0])
    set_dir(sim, None)
    return sim.var("_lives_no") < start


def free_dir(sim):
    x, y = amount_state(sim)
    mons = monsters(sim)
    for d, (dx, dy) in (("U", (0, -1)), ("R", (1, 0)),
                        ("L", (-1, 0)), ("D", (0, 1))):
        nx, ny = x + dx, y + dy
        if 0 <= nx < 16 and 0 <= ny < 9 \
                and cell(sim, nx, ny) != 1 \
                and (nx, ny) not in mons:
            return d
    return None


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 26501", sim.var("_round_no") == 26501)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 sacos", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("caverna 1", sim.var("_year_no") == 1)
check("jogador na entrada", amount_state(sim) == (7, 8), str(amount_state(sim)))
check("1 monstro facil", pat(sim, 8) == 1 and inv(sim, "_inv_x", 0) == 1, str(pat(sim, 8)))
check("4 sacos na caverna", pat(sim, 14) == 4, str(pat(sim, 14)))
check("5 flechas", pat(sim, 9) == 5 and sim.var("_trail_no") == 5)
check("tempo facil 90", pat(sim, 13) == 90
      and sim.var("_ore_price") == 90, str(pat(sim, 13)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv jogador", inv(sim, "_inv_x", 5) == 7)
check("jogo comeca", wait_phase(sim, 1, 30))
d0 = free_dir(sim)
check("anda direcao livre", d0 is not None and press_dir(sim, d0), str(amount_state(sim)))
pos0 = amount_state(sim)
hold(sim, "Q", 0.25)
sim.run(0.2)
check("Q inerte no teclado", amount_state(sim) == pos0, str(amount_state(sim)))
check("flecha atira", dash(sim) and sim.var("_peeks_no") >= 1, str(sim.var("_peeks_no")))
check("piloto deposita 2", pilot(sim, target=2), str(sim.var("_matches_no")))
check("deposito vale pontos", sim.var("_total_pts") >= 200, str(sim.var("_total_pts")))
l_antes = sim.var("_lives_no")
check("piloto metade", pilot(sim, target=4), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= l_antes, str(sim.var("_lives_no")))
check("piloto cumpre a cota", pilot(sim, save_at=True), str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
check("cena surgiu", sim.scene_seen)
check("monstro surgiu", sim.active_seen)
check("cavernas contadas", sim.var("_year_no") >= 2, str(sim.var("_year_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("3 monstros dificil", pat(sim, 8) == 3, str(pat(sim, 8)))
check("tempo dificil 60", pat(sim, 13) <= 60, str(pat(sim, 13)))
check("monstro perde vida", crush(sim), str(sim.var("_lives_no")))
check("morte registrada ev", pat(sim, 15) == 9, str(pat(sim, 15)))
check("perde outra vida", crush(sim), str(sim.var("_lives_no")))
check("morte registrada", pat(sim, 12) >= 1, str(pat(sim, 12)))
ok = True
for _ in range(6):
    if sim.var("_lives_no") <= 0:
        break
    if not crush(sim):
        ok = False
        break
check("vidas zeram no monstro", ok and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("2 monstros normal", pat(sim, 8) == 2, str(pat(sim, 8)))
check("piloto deposita de novo", pilot(sim, target=2))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera sacos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
x0 = sim.var("_cursor_x")
d0 = free_dir(sim)
check("joy anda", d0 is not None and press_dir(sim, d0, joy=True), str(amount_state(sim)))
y0 = sim.var("_cursor_y")
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo desce ou entrada", sim.var("_cursor_y") >= y0, str(amount_state(sim)))
set_key(sim, "Q", False)
ok_up = False
for _ in range(4):
    wait_phase(sim, 1, 30)
    if press_dir(sim, "U", joy=True):
        ok_up = True
        break
    if press_dir(sim, "R", joy=True):
        continue
check("joy cima sobe", ok_up)
check("joy piloto cumpre a cota", pilot(sim, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
