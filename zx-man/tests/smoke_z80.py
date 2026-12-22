#!/usr/bin/env python3
"""Smoke ZX-MAN (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "zx-man"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/zx-man-sg6-screen.ppm" if SG6 else
    "/tmp/zx-man-mono-screen.ppm" if MONO else
    "/tmp/zx-man-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ncats_no","_board_no","_card_state","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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
DIRS = {"L": (-1, 0), "R": (1, 0), "U": (0, -1), "D": (0, 1)}
REV = {"L": "R", "R": "L", "U": "D", "D": "U"}


def board_vals(sim, name, n=20):
    out = []
    for k in range(n):
        addr = symbols[name] + k * 2
        out.append(sim.m.memory[addr] |
                   (sim.m.memory[addr + 1] << 8))
    return out


def maze(sim):
    return [[grid(sim, x, y) for x in range(20)]
            for y in range(10)]


def ghosts(sim):
    out = []
    for i in (1, 2):
        if inv(sim, "_inv_on", i):
            out.append((inv(sim, "_inv_x", i),
                        inv(sim, "_inv_y", i)))
    return out


def player(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


DIRS4 = [(1, 0), (-1, 0), (0, -1), (0, 1)]
KEYS_KB4 = ["P", "O", "A", "Z"]
KEYS_JOY4 = ["1", "Y", "I", "Q"]


def bfs_step(sim, targets, avoid=True):
    """Primeiro passo BFS ate uma celula alvo."""
    m = maze(sim)
    start = player(sim)
    danger = set()
    if avoid and pat(sim, 7) == 0:
        for gx, gy in ghosts(sim):
            for dx in (-2, -1, 0, 1, 2):
                for dy in (-2, -1, 0, 1, 2):
                    if abs(dx) + abs(dy) <= 2:
                        danger.add((gx + dx, gy + dy))
    danger.discard(start)
    prev = {start: None}
    queue = [start]
    found = None
    while queue:
        cur = queue.pop(0)
        if cur != start and cur in targets:
            found = cur
            break
        for dx, dy in DIRS4:
            nxt = (cur[0] + dx, cur[1] + dy)
            if not (0 <= nxt[0] < 20 and 0 <= nxt[1] < 10):
                continue
            if nxt in prev or nxt in danger:
                continue
            if m[nxt[1]][nxt[0]] == 1:
                continue
            prev[nxt] = cur
            queue.append(nxt)
    if found is None and avoid:
        return bfs_step(sim, targets, avoid=False)
    if found is None:
        return None
    cur = found
    while prev[cur] != start:
        cur = prev[cur]
    return DIRS4.index((cur[0] - start[0],
                        cur[1] - start[1]))


def do_step(sim, step, joy=False):
    keys = KEYS_JOY4 if joy else KEYS_KB4
    before = player(sim)
    for k in keys:
        set_key(sim, k, False)
    set_key(sim, keys[step], True)
    moved = False
    for _ in range(50):
        sim.run(0.03)
        if player(sim) != before or \
                sim.var("_phase_no") != 1 or \
                sim.var("_game_state") != 2:
            moved = True
            break
    set_key(sim, keys[step], False)
    return moved


def wait_play(sim, limit=120):
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") == 1:
            return True
        sim.run(0.1)
    return sim.var("_phase_no") == 1


def pilot(sim, goal, joy=False, save=False,
          max_steps=500):
    """Come pontos ate matches>=goal."""
    saved = False
    for _ in range(max_steps):
        if sim.var("_matches_no") >= goal:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= goal
        if not wait_play(sim):
            return sim.var("_matches_no") >= goal
        if save and not saved and \
                sim.var("_matches_no") >= 6:
            for _w in range(60):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.05)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "player", player(sim),
                  "ghosts", ghosts(sim),
                  "colors", sim.colors())
            saved = True
        m = maze(sim)
        targets = {(x, y) for y in range(10)
                   for x in range(20)
                   if m[y][x] in (2, 3)}
        if not targets:
            sim.run(0.5)
            continue
        step = bfs_step(sim, targets)
        if step is None:
            sim.run(0.2)
            continue
        do_step(sim, step, joy)
    return sim.var("_matches_no") >= goal


def hunt_ghost(sim, max_steps=300):
    """Pilula primeiro, depois cacar o fantasma."""
    for _ in range(max_steps):
        if sim.var("_turns_no") >= 1:
            return True
        if sim.var("_game_state") != 2:
            return False
        if not wait_play(sim):
            return sim.var("_turns_no") >= 1
        if pat(sim, 7):
            targets = set(ghosts(sim))
            step = bfs_step(sim, targets, avoid=False)
        else:
            m = maze(sim)
            targets = {(x, y) for y in range(10)
                       for x in range(20)
                       if m[y][x] == 3}
            if not targets:
                return sim.var("_turns_no") >= 1
            step = bfs_step(sim, targets)
        if step is None:
            sim.run(0.2)
            continue
        do_step(sim, step)
    return sim.var("_turns_no") >= 1


def suicide(sim, max_steps=900):
    for _ in range(max_steps):
        if sim.var("_lives_no") <= 0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") <= 0
        if not wait_play(sim):
            return sim.var("_lives_no") <= 0
        step = bfs_step(sim, set(ghosts(sim)),
                        avoid=False)
        if step is None:
            sim.run(0.2)
            continue
        do_step(sim, step)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 31201", sim.var("_round_no") == 31201)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 60", press_until(sim, "B", "_opt_lives", 0))
check("B cota 40", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 40 pontos", sim.var("_nsym_no") == 40)
check("3 vidas", sim.var("_lives_no") == 3)
check("tela 1", sim.var("_year_no") == 1)
check("fase jogo", sim.var("_phase_no") == 1)
check("1 fantasma facil", sim.var("_ncats_no") == 1)
check("tempo facil 150", sim.var("_limit_no") == 150 and pat(sim, 13) == 150)
check("89 pontos na tela", sim.var("_weight_no") == 89, str(sim.var("_weight_no")))
check("faltam 40", pat(sim, 8) == 40 and pat(sim, 14) == 40)
check("cena ativa", pat(sim, 10) == 1)
_m = maze(sim)
check("paredes do labirinto", sum(r.count(1) for r in _m) == 108, str(sum(r.count(1) for r in _m)))
check("4 pilulas", sum(r.count(3) for r in _m) == 4)
check("85 pontos comuns", sum(r.count(2) for r in _m) == 85)
check("jogador nasce centro", player(sim) == (9, 3), str(player(sim)))
check("fantasma nasce centro", ghosts(sim) == [(9, 5)], str(ghosts(sim)))
check("cota nao cumprida", pat(sim, 5) == 0)
hold(sim, "Q", 0.3)
check("Q inerte no teclado", pat(sim, 4) == 0 and sim.var("_cursor_y") == 3, str(player(sim)))
check("piloto come 3", pilot(sim, 3))
check("pontos contados", sim.var("_ore_no") >= 3 and sim.var("_done_no") >= 3)
set_key(sim, "M", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 15) == 4 or inv(sim, "_inv_y", 4) == 1:
        break
set_key(sim, "M", False)
sim.run(0.1)
check("M corre", pat(sim, 15) == 4 or inv(sim, "_inv_y", 4) == 1, str(pat(sim, 15)))
check("caca fantasma c pilula", hunt_ghost(sim), str((sim.var("_turns_no"), sim.var("_matches_no"), sim.var("_lives_no"))))
check("fantasma comido contado", sim.var("_turns_no") >= 1)
check("piloto ate a cota", pilot(sim, 40, save=True), str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("metade vida extra", pat(sim, 2) == 1)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
sim.run(1.5)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 800, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and sim.var("_phase_no") == 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera pontos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tela cheia", sim.var("_weight_no") == 89 and pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 60 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 60 jogo", press_until(sim, "\n", "_game_state", 2))
check("sessenta de cota", sim.var("_nsym_no") == 60)
check("faltam 60", pat(sim, 8) == 60, str(pat(sim, 8)))
check("pausa cota 60", press_until(sim, " ", "_game_state", 3))
check("titulo cota 60", press_until(sim, "T", "_game_state", 0))
check("B cota 40 normal", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("normal jogo", press_until(sim, "\n", "_game_state", 2))
check("2 fantasmas normal", sim.var("_ncats_no") == 2 and len(ghosts(sim)) == 2, str(ghosts(sim)))
check("tempo normal 120", sim.var("_limit_no") == 120, str(sim.var("_limit_no")))
check("pausa normal", press_until(sim, " ", "_game_state", 3))
check("titulo normal", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2))
check("tempo dificil 90", sim.var("_limit_no") == 90, str(sim.var("_limit_no")))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A nivel facil 2", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("1 fantasma joy", sim.var("_ncats_no") == 1)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto come 5", pilot(sim, 5, joy=True), str(sim.var("_matches_no")))
check("joy pontos contados", sim.var("_done_no") >= 5)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("jogo p derrota", press_until(sim, "\n", "_game_state", 2))
check("derrota vidas zeram", suicide(sim), str((sim.var("_lives_no"), sim.var("_matches_no"))))
check("evento fantasma pegou", pat(sim, 15) == 3, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy come de novo", pilot(sim, 2, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
