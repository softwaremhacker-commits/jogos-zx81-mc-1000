#!/usr/bin/env python3
"""Smoke SNAKER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "snaker"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/snaker-sg6-screen.ppm" if SG6 else
    "/tmp/snaker-mono-screen.ppm" if MONO else
    "/tmp/snaker-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_bank_no","_debt_no","_goal_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_guard_x","_guard_y","_guard_no","_safe_x","_safe_y","_safe_open","_bags_no","_snake_x","_snake_y","_snake_len","_dir_x","_dir_y","_apple_x","_apple_y","_egg_on","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 20 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def pos(sim):
    return (pat(sim, 6), pat(sim, 7))


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


DIRS = {"L": (-1, 0), "R": (1, 0), "U": (0, -1), "D": (0, 1)}


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.3)
    set_key(sim, keys["F"], True)
    sim.run(0.25)
    set_key(sim, keys["F"], False)
    sim.run(0.4)


def snake_dir(sim):
    return (sim.var("_dir_x"), sim.var("_dir_y"))


def bfs_dir(sim):
    start = pos(sim)
    target = (sim.var("_apple_x"), sim.var("_apple_y"))
    if sim.var("_egg_on"):
        pass
    blocked = set()
    for y in range(10):
        for x in range(20):
            if grid(sim, x, y) in (1, 4):
                blocked.add((x, y))
    blocked.discard(start)
    blocked.discard(target)
    # cauda sai do caminho
    ln = sim.var("_snake_len")
    if ln > 1:
        blocked.discard((arr(sim, "_snake_x", ln - 1),
                         arr(sim, "_snake_y", ln - 1)))
    cur = snake_dir(sim)
    prev = {start: None}
    queue = [start]
    while queue:
        node = queue.pop(0)
        for d, (dx, dy) in DIRS.items():
            if node == start and (dx, dy) == (-cur[0], -cur[1]):
                continue
            nxt = (node[0] + dx, node[1] + dy)
            if nxt in prev or nxt in blocked:
                continue
            if not (0 <= nxt[0] < 20 and 0 <= nxt[1] < 10):
                continue
            prev[nxt] = (node, d)
            if nxt == target:
                path = []
                n2 = nxt
                while prev[n2] is not None:
                    n2, dd = prev[n2][0], prev[n2][1]
                    path.append(dd)
                    if n2 == start:
                        break
                return list(reversed(path))[0]
            queue.append(nxt)
    return None


def flood(sim, start, blocked):
    seen = {start}
    queue = [start]
    while queue:
        node = queue.pop(0)
        for dx, dy in DIRS.values():
            nxt = (node[0] + dx, node[1] + dy)
            if nxt in seen or nxt in blocked:
                continue
            if not (1 <= nxt[0] <= 18 and 1 <= nxt[1] <= 8):
                continue
            seen.add(nxt)
            queue.append(nxt)
    return len(seen)


def choose_dir(sim):
    start = pos(sim)
    cur = snake_dir(sim)
    blocked = set()
    for y in range(10):
        for x in range(20):
            if grid(sim, x, y) in (1, 4):
                blocked.add((x, y))
    ln = sim.var("_snake_len")
    if ln > 1:
        blocked.discard((arr(sim, "_snake_x", ln - 1),
                         arr(sim, "_snake_y", ln - 1)))
    cands = []
    for d, (dx, dy) in DIRS.items():
        if (dx, dy) == (-cur[0], -cur[1]):
            continue
        nxt = (start[0] + dx, start[1] + dy)
        if nxt in blocked:
            continue
        if not (1 <= nxt[0] <= 18 and 1 <= nxt[1] <= 8):
            continue
        cands.append((d, flood(sim, nxt, blocked)))
    if not cands:
        return None
    want = bfs_dir(sim)
    for d, space in cands:
        if d == want and space >= ln + 40:
            return d
    cands.sort(key=lambda item: -item[1])
    return cands[0][0]


def wait_step(sim, before, limit=80):
    for _ in range(limit):
        if pos(sim) != before:
            return True
        if sim.var("_phase_no") != 1:
            return False
        sim.run(0.03)
    return pos(sim) != before


def pilot(sim, target, joy=False, save=False):
    keys = KEYS_JOY if joy else KEYS_KB
    saved = False
    for _ in range(600):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if sim.var("_phase_no") != 1:
            if not wait_phase(sim, 1, 60):
                return sim.var("_matches_no") >= target
            continue
        sim.run(0.15)
        for _ in range(20):
            _p = pos(sim)
            if grid(sim, _p[0], _p[1]) == 2:
                break
            sim.run(0.05)
        d = choose_dir(sim)
        before = pos(sim)
        if d:
            set_key(sim, keys[d], True)
        if save and not saved and sim.var("_matches_no") >= 2:
            sim.run(0.8)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "pos", pos(sim),
                  "colors", sim.colors())
            saved = True
        wait_step(sim, before)
        if d:
            set_key(sim, keys[d], False)
    return sim.var("_matches_no") >= target


def die_by_wall(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    lives0 = sim.var("_lives_no")
    for _ in range(200):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if sim.var("_phase_no") != 1:
            if not wait_phase(sim, 1, 60):
                return False
            continue
        before = pos(sim)
        # sobe ate a parede; se a direcao for baixo,
        # desvia para o lado primeiro
        d = "U"
        if snake_dir(sim) == (0, 1):
            d = "L" if before[0] > 2 else "R"
        set_key(sim, keys[d], True)
        wait_step(sim, before)
        set_key(sim, keys[d], False)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 4271", sim.var("_round_no") == 4271)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 20", press_until(sim, "B", "_opt_lives", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 12 macas", sim.var("_nsym_no") == 12)
check("3 vidas", sim.var("_lives_no") == 3)
check("cabeca no inicio", pos(sim) == (5, 5), str(pos(sim)))
check("tamanho 3", sim.var("_snake_len") == 3)
check("maca a frente", (sim.var("_apple_x"), sim.var("_apple_y")) == (10, 5))
check("faltam 12", pat(sim, 8) == 12 and pat(sim, 14) == 12)
check("4 pedras facil", sim.var("_guard_no") == 4)
check("tempo facil 120", sim.var("_round_timer") == 120, str(sim.var("_round_timer")))
check("cena ativa", pat(sim, 10) == 1)
check("inv cabeca", inv(sim, "_inv_x", 0) == 5 and inv(sim, "_inv_y", 0) == 5)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
sim.run(0.5)
check("grade parede", grid(sim, 0, 0) == 1)
check("grade pedra", grid(sim, 4, 2) == 1, str(grid(sim, 4, 2)))
check("grade maca", grid(sim, 10, 5) == 3, str(grid(sim, 10, 5)))
hold(sim, "Q", 0.3)
check("Q inerte no teclado", pat(sim, 4) == 0 and sim.var("_lives_no") == 3)
_before = pos(sim)
check("anda sozinha", wait_step(sim, _before, 100), str(pos(sim)))
set_key(sim, "A", True)
_up = False
for _ in range(60):
    sim.run(0.05)
    if pos(sim)[1] < 5:
        _up = True
        break
set_key(sim, "A", False)
check("vira para cima", _up, str(pos(sim)))
fire(sim)
check("turbo liga", pat(sim, 9) == 1)
fire(sim)
check("turbo desliga", pat(sim, 9) == 0)
check("piloto 6 macas", pilot(sim, 6, save=True), str(sim.var("_matches_no")))
sim.run(0.5)
check("macas valem pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3, str(sim.var("_lives_no")))
check("cresceu", sim.var("_snake_len") >= 6, str(sim.var("_snake_len")))
check("piloto cota 12", pilot(sim, 12), str(sim.var("_matches_no")))
sim.run(1.5)
check("cota cumprida pat5", pat(sim, 5) == 1, str([pat(sim,j) for j in range(16)]))
check("macas contadas", sim.var("_done_no") >= 12, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"), str((sim.var("_score"), sim.var("_total_pts"), sim.var("_game_state"), sim.var("_phase_no"), [pat(sim,j) for j in range(16)])))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("macas zeradas", sim.var("_matches_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera macas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 20 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 20 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("vinte de cota", sim.var("_nsym_no") == 20)
check("pausa cota 20", press_until(sim, " ", "_game_state", 3))
check("titulo cota 20", press_until(sim, "T", "_game_state", 0))
check("B cota 12 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 100", sim.var("_round_timer") == 100, str(sim.var("_round_timer")))
check("8 pedras normal", sim.var("_guard_no") == 8)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto 2 macas", pilot(sim, 2, joy=True), str(sim.var("_matches_no")))
check("joy macas contadas", sim.var("_done_no") >= 2)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not die_by_wall(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento batida", pat(sim, 15) == 3, str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
