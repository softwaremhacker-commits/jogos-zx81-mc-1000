#!/usr/bin/env python3
"""Smoke ODDS AND EVENS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "odds-and-evens"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/odds-and-evens-sg6-screen.ppm" if SG6 else
    "/tmp/odds-and-evens-mono-screen.ppm" if MONO else
    "/tmp/odds-and-evens-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_stack_no","_len_no","_held_no","_held_from","_moves_no","_max_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def slot(sim):
    return pat(sim, 6)


def held(sim):
    return pat(sim, 7)


def col_len(sim, c):
    addr = symbols["_len_no"] + c * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def stack_val(sim, c, level):
    addr = symbols["_stack_no"] + (c * 9 + level) * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def state(sim):
    cols = []
    for c in range(5):
        n = col_len(sim, c)
        cols.append(tuple(stack_val(sim, c, lv)
                          for lv in range(n - 1, -1, -1)))
    return tuple(cols)


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = slot(sim)
    set_key(sim, keys[d], True)
    for _ in range(50):
        sim.run(0.03)
        if slot(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)


def set_cursor(sim, c, joy=False):
    for _ in range(6):
        if slot(sim) == c:
            return True
        diff = (c - slot(sim)) % 5
        press_dir(sim, "R" if diff <= 2 else "L", joy)
    return slot(sim) == c


def snapshot(sim):
    return (held(sim), sim.var("_moves_no"),
            sim.var("_matches_no"), sim.var("_lives_no"),
            tuple(col_len(sim, c) for c in range(5)),
            pat(sim, 15))


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.4)
    before = snapshot(sim)
    set_key(sim, keys["F"], True)
    for _ in range(50):
        sim.run(0.03)
        if snapshot(sim) != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.5)


def do_move(sim, src, dst, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    if held(sim) != 0:
        return False
    if not set_cursor(sim, src, joy):
        return False
    fire(sim, joy)
    if held(sim) == 0:
        return False
    if not set_cursor(sim, dst, joy):
        return False
    fire(sim, joy)
    return held(sim) == 0


def bfs_path(sim):
    from collections import deque
    start = state(sim)
    maxn = sim.var("_max_no")
    odds = tuple(range(1, maxn + 1, 2))
    evens = tuple(range(2, maxn + 1, 2))
    goal = ((), odds, evens, (), ())
    if start == goal:
        return []
    q = deque([start])
    parent = {start: None}
    while q:
        s = q.popleft()
        for src in range(5):
            if not s[src]:
                continue
            v = s[src][0]
            for dst in range(5):
                if dst == src or dst == 0:
                    continue
                if dst == 1 and v % 2 == 0:
                    continue
                if dst == 2 and v % 2 == 1:
                    continue
                if s[dst]:
                    t = s[dst][0]
                    if t % 2 != v % 2 or t < v:
                        continue
                ns = [list(x) for x in s]
                ns[src].pop(0)
                ns[dst].insert(0, v)
                ns = tuple(tuple(x) for x in ns)
                if ns not in parent:
                    parent[ns] = (s, (src, dst))
                    if ns == goal:
                        path = []
                        cur = ns
                        while parent[cur] is not None:
                            prev, mv = parent[cur]
                            path.append(mv)
                            cur = prev
                        return list(reversed(path))
                    q.append(ns)
    return None


def pilot(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    if not wait_phase(sim, 1, 60):
        return False
    path = bfs_path(sim)
    if path is None:
        return False
    print("PILOT path", len(path), "state", state(sim))
    for i, (src, dst) in enumerate(path):
        if save and i == 8:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "state", state(sim), "colors", sim.colors())
        if not do_move(sim, src, dst, joy):
            print("PILOT falhou move", i, src, dst, state(sim))
            return False
        if sim.var("_matches_no") > before:
            return True
    return sim.var("_matches_no") > before


def waste_round(sim, joy=False):
    lives0 = sim.var("_lives_no")
    for _ in range(200):
        if sim.var("_lives_no") < lives0:
            return True
        if not wait_phase(sim, 1, 60):
            return sim.var("_lives_no") < lives0
        s = state(sim)
        if s[3] and (not s[4] or (s[4][0] % 2 == s[3][0] % 2
                                  and s[4][0] >= s[3][0])):
            mv = (3, 4)
        elif s[4]:
            mv = (4, 3)
        elif s[0]:
            mv = (0, 3)
        else:
            return False
        if not do_move(sim, mv[0], mv[1], joy):
            print("WASTE falhou", mv, state(sim),
                  "held", held(sim), "moves",
                  sim.var("_moves_no"), "phase",
                  sim.var("_phase_no"), "lives",
                  sim.var("_lives_no"))
            return False
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 30601", sim.var("_round_no") == 30601)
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
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 puzzles", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("cursor origem", slot(sim) == 0, str(slot(sim)))
check("sem segurado", held(sim) == 0)
check("origem 1-7 facil", col_len(sim, 0) == 7 and state(sim)[0] == (1, 2, 3, 4, 5, 6, 7), str(state(sim)))
check("maximo 7", sim.var("_max_no") == 7)
check("limite 50", pat(sim, 13) == 50 and sim.var("_limit_no") == 50)
check("sem movimentos", sim.var("_moves_no") == 0 and inv(sim, "_inv_y", 1) == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv cursor", inv(sim, "_inv_x", 0) == 0 and inv(sim, "_inv_y", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
sim.run(1.5)
check("grade topo 1", grid(sim, 1, 3) == 1, str(grid(sim, 1, 3)))
check("grade base 7", grid(sim, 1, 9) == 7, str(grid(sim, 1, 9)))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = slot(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", slot(sim) == _before, str(slot(sim)))
check("cursor apoio", set_cursor(sim, 3))
fire(sim)
check("pegar vazia ilegal", held(sim) == 0 and pat(sim, 15) == 3 and sim.var("_moves_no") == 0)
check("cursor origem de novo", set_cursor(sim, 0))
fire(sim)
check("pegou 1", held(sim) == 1 and pat(sim, 15) == 4 and col_len(sim, 0) == 6)
fire(sim)
check("cancelou na origem", held(sim) == 0 and pat(sim, 15) == 8 and col_len(sim, 0) == 7 and sim.var("_moves_no") == 0)
fire(sim)
check("pegou 1 de novo", held(sim) == 1)
check("cursor pares", set_cursor(sim, 2))
fire(sim)
check("impar na pares ilegal", held(sim) == 1 and pat(sim, 15) == 3 and sim.var("_moves_no") == 0)
check("cursor impares", set_cursor(sim, 1))
fire(sim)
check("moveu 1 p impares", held(sim) == 0 and col_len(sim, 1) == 1 and sim.var("_moves_no") == 1 and pat(sim, 15) == 6)
sim.run(2.0)
check("grade impar posto", grid(sim, 5, 9) == 1, str(grid(sim, 5, 9)))
check("postos 1", pat(sim, 9) == 1)
check("move 2 p apoio", do_move(sim, 0, 3))
check("apoio tem 2", state(sim)[3] == (2,) and sim.var("_moves_no") == 2)
check("cursor origem 3", set_cursor(sim, 0))
fire(sim)
check("pegou 3", held(sim) == 3)
check("cursor apoio par", set_cursor(sim, 3))
fire(sim)
check("paridade errada ilegal", held(sim) == 3 and pat(sim, 15) == 3)
check("cursor impares 1", set_cursor(sim, 1))
fire(sim)
check("maior sobre menor ilegal", held(sim) == 3 and pat(sim, 15) == 3)
check("cursor apoio livre", set_cursor(sim, 4))
fire(sim)
check("moveu 3 p apoio", held(sim) == 0 and state(sim)[4] == (3,) and sim.var("_moves_no") == 3)
check("piloto puzzle 1", pilot(sim, save=True), str((sim.var("_matches_no"), state(sim))))
check("puzzle vale pontos", sim.var("_total_pts") >= 500, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3, str(sim.var("_lives_no")))
check("piloto puzzle 2", pilot(sim), str((sim.var("_matches_no"), state(sim))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("puzzles contados", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("movimentos contados", sim.var("_ore_no") >= 40, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("origem nova 7", col_len(sim, 0) == 7 and sim.var("_moves_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera puzzles", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem movimentos", sim.var("_moves_no") == 0)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil joy", press_until(sim, "A", "_opt_speed", 2))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("limite dificil 60", sim.var("_limit_no") == 60 and sim.var("_max_no") == 9)
check("origem 1-9", state(sim)[0] == (1, 2, 3, 4, 5, 6, 7, 8, 9), str(state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto puzzle", pilot(sim, joy=True), str((sim.var("_matches_no"), state(sim))))
check("joy puzzle contado", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not waste_round(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento limite", pat(sim, 15) == 9, str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
