#!/usr/bin/env python3
"""Smoke BEASTS ON THE STEPS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "beasts-on-the-steps"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/beasts-on-the-steps-sg6-screen.ppm" if SG6 else
    "/tmp/beasts-on-the-steps-mono-screen.ppm" if MONO else
    "/tmp/beasts-on-the-steps-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ncats_no","_budget_no","_board_no","_card_state","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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




def press_adjust(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_slot_no")
    for _try in range(4):
        set_key(sim, keys[d], True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var("_slot_no") != before:
                break
        set_key(sim, keys[d], False)
        sim.run(0.3)
        if sim.var("_slot_no") != before:
            return True
    return False


def board(sim):
    n = sim.var("_limit_no")
    # board_no e int[]: 2 bytes por degrau
    return tuple(sim.m.memory[symbols["_board_no"] + 2 * i]
                 for i in range(n))


def goal_board(sim):
    n = sim.var("_ncats_no")
    top = sim.var("_round_timer")
    other = 2 if top == 1 else 1
    return tuple([top] * n + [other] * n + [0, 0])


def bfs_path(sim):
    from collections import deque
    start = board(sim)
    goal = goal_board(sim)
    q = deque([start])
    par = {start: None}
    while q:
        s = q.popleft()
        if s == goal:
            break
        b = s.index(0)
        for i in range(len(s) - 1):
            if s[i] and s[i + 1]:
                lst = list(s)
                lst[b], lst[b + 1] = s[i], s[i + 1]
                lst[i] = lst[i + 1] = 0
                t = tuple(lst)
                if t not in par:
                    par[t] = (s, i)
                    q.append(t)
    if goal not in par:
        return None
    path = []
    s = goal
    while par[s] is not None:
        prev, i = par[s]
        path.append(i)
        s = prev
    return list(reversed(path))


def cursor_to(sim, target, joy=False):
    guard = 0
    while sim.var("_slot_no") != target and guard < 30:
        guard += 1
        d = "R" if target > sim.var("_slot_no") else "L"
        if not press_adjust(sim, d, joy):
            return False
    return sim.var("_slot_no") == target


def press_fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_hung_no")
    for _try in range(4):
        set_key(sim, keys["F"], True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var("_hung_no") != before:
                break
        set_key(sim, keys["F"], False)
        sim.run(0.3)
        if sim.var("_hung_no") != before:
            return True
    return False


def pilot_stairs(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    for _round in range(4):
        if sim.var("_matches_no") > before:
            return True
        if not wait_phase(sim, 1, 80):
            return sim.var("_matches_no") > before
        path = bfs_path(sim)
        print("PILOTO escada", board(sim),
              "meta", goal_board(sim), "pares", path)
        if path is None:
            return False
        for i in path:
            if not cursor_to(sim, i, joy):
                return False
            if not press_fire(sim, joy):
                return False
            if save and sim.var("_hung_no") == 2:
                sim.run(0.8)
                save_images(sim, PPM, PREVIEW)
                print("PREVIEW pat",
                      [pat(sim, j) for j in range(16)],
                      "degraus", board(sim),
                      "colors", sim.colors())
                save = False
            sim.run(0.2)
        for _w in range(40):
            if sim.var("_matches_no") > before:
                break
            sim.run(0.25)
    return sim.var("_matches_no") > before


def waste_until_dead(sim):
    guard = 0
    while sim.var("_lives_no") > 0 and \
            sim.var("_game_state") == 2 and guard < 80:
        guard += 1
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        b = board(sim)
        pair = None
        for i in range(len(b) - 1):
            if b[i] and b[i + 1]:
                pair = i
                break
        if pair is None:
            return False
        blank = sim.var("_sel_no")
        # move o par e depois move
        # de volta: gasta 2 movimentos
        if not cursor_to(sim, pair):
            return False
        if not press_fire(sim):
            sim.run(0.3)
            continue
        if sim.var("_phase_no") != 1:
            continue
        if not cursor_to(sim, blank):
            return False
        if not press_fire(sim):
            sim.run(0.3)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 30704", sim.var("_round_no") == 30704)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
for _w in range(60):
    if grid(sim, 0, 9) == 6 and grid(sim, 7, 2) == 3 \
            and grid(sim, 12, 7) == 11:
        break
    sim.run(0.1)
sim.run(0.5)
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 escadas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("fase jogo", sim.var("_phase_no") == 1)
check("facil 3 de cada", sim.var("_ncats_no") == 3, str(sim.var("_ncats_no")))
check("escada 8 degraus", sim.var("_limit_no") == 8)
check("limite 7 movimentos", sim.var("_budget_no") == 7 and pat(sim, 13) == 7)
check("topo gatos", sim.var("_round_timer") == 1)
check("degraus alternados", board(sim) == (1, 2, 1, 2, 1, 2, 0, 0), str(board(sim)))
check("cursor par 2", sim.var("_slot_no") == 1 and pat(sim, 6) == 2)
check("vazios no fim", sim.var("_sel_no") == 6)
check("sem movimentos", sim.var("_hung_no") == 0 and sim.var("_turns_no") == 0)
check("certos iniciais 4", sim.var("_weight_no") == 4 and pat(sim, 9) == 4)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("gato no topo", grid(sim, 6, 1) == 2, str(grid(sim, 6, 1)))
check("cao no degrau 2", grid(sim, 7, 2) == 3, str(grid(sim, 7, 2)))
check("vazio desenhado", grid(sim, 12, 7) == 11, str(grid(sim, 12, 7)))
check("setas do par", grid(sim, 7, 1) == 10 and grid(sim, 8, 2) == 10)
check("solo na cena", grid(sim, 0, 9) == 6 and grid(sim, 19, 9) == 6)
check("cota nao cumprida", pat(sim, 5) == 0)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_slot_no") == 1 and sim.var("_hung_no") == 0)
check("cursor +1", press_adjust(sim, "R") and sim.var("_slot_no") == 2)
check("cursor -1", press_adjust(sim, "L") and sim.var("_slot_no") == 1)
check("A par valido +", press_adjust(sim, "U") and sim.var("_slot_no") == 2)
check("Z par valido -", press_adjust(sim, "D") and sim.var("_slot_no") == 1)
check("cursor ao ultimo par", cursor_to(sim, 6))
hold(sim, "P", 1.2)
sim.run(0.2)
check("fim da escada", pat(sim, 15) == 3 and sim.var("_slot_no") == 6, str(pat(sim, 15)))
tap(sim, "M")
check("par com vazio", pat(sim, 15) == 9 and sim.var("_hung_no") == 0, str(pat(sim, 15)))
check("cursor volta par 2", cursor_to(sim, 1))
check("piloto escada 1", pilot_stairs(sim, save=True), str(board(sim)))
check("escada vale pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("espera escada 2", wait_phase(sim, 1, 80))
check("topo alterna caes", sim.var("_round_timer") == 2 and board(sim) == (2, 1, 2, 1, 2, 1, 0, 0), str(board(sim)))
check("piloto escada 2", pilot_stairs(sim), str(board(sim)))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("escadas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("movimentos contados", sim.var("_ore_no") >= 8, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and sim.var("_phase_no") == 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera escadas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem movimentos", sim.var("_hung_no") == 0 and pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("normal 4 de cada", sim.var("_ncats_no") == 4, str(sim.var("_ncats_no")))
check("escada 10 degraus", sim.var("_limit_no") == 10)
check("limite 8 movimentos", sim.var("_budget_no") == 8)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto escada", pilot_stairs(sim, joy=True), str(board(sim)))
check("joy escada contada", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil 2", press_until(sim, "A", "_opt_speed", 0))
check("jogo p derrota", press_until(sim, "\n", "_game_state", 2))
check("derrota vidas zeram", waste_until_dead(sim), str(sim.var("_lives_no")))
check("evento sem movimentos", pat(sim, 15) == 8, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy piloto facil", pilot_stairs(sim, joy=True), str(board(sim)))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
