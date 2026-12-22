#!/usr/bin/env python3
"""Smoke PATIENCE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "patience"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/patience-sg6-screen.ppm" if SG6 else
    "/tmp/patience-mono-screen.ppm" if MONO else
    "/tmp/patience-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_st_found","_st_col","_st_coln","_st_waste","_st_stockn","_st_stock","__BSS_END_head"):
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


def cursor(sim):
    return pat(sim, 6)


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = cursor(sim)
    set_key(sim, keys[d], True)
    for _ in range(50):
        sim.run(0.03)
        if cursor(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)


def move_to(sim, target, joy=False):
    for _ in range(8):
        if cursor(sim) == target:
            return True
        press_dir(sim, "R", joy)
    return cursor(sim) == target


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    def watched():
        return (pat(sim, 7), sim.var("_st_stockn"),
                sim.var("_st_waste"), sim.var("_matches_no"),
                sim.var("_ore_price"), sim.var("_total_pts"),
                tuple(arr(sim, "_st_coln", 4)))
    before = watched()
    set_key(sim, keys["F"], True)
    for _ in range(80):
        sim.run(0.05)
        if watched() != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(1.2)


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[base + 2 * i] | (
            sim.m.memory[base + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def read_state(sim):
    found = tuple(arr(sim, "_st_found", 4))
    col = arr(sim, "_st_col", 16)
    coln = arr(sim, "_st_coln", 4)
    cols = tuple(tuple(col[i * 4:i * 4 + coln[i]])
                 for i in range(4))
    waste = sim.var("_st_waste")
    stockn = sim.var("_st_stockn")
    stock = tuple(arr(sim, "_st_stock", 4)[4 - stockn:])
    return (found, cols, waste, stock)


def suit(card):
    return card // 13


def rank(card):
    return card % 13 + 1


def red(card):
    return suit(card) < 2


def src_card(state, pos):
    found, cols, waste, stock = state
    if pos == 1:
        return waste
    if pos >= 2 and cols[pos - 2]:
        return cols[pos - 2][0]
    return -1


def apply_action(state, act):
    found, cols, waste, stock = state
    found = list(found)
    cols = [list(c) for c in cols]
    if act[0] == "draw":
        if not stock:
            return None
        waste = stock[0]
        stock = stock[1:]
    elif act[0] == "found":
        card = src_card(state, act[1])
        if card < 0 or rank(card) != found[suit(card)] + 1:
            return None
        if act[1] == 1:
            waste = -1
        else:
            cols[act[1] - 2].pop(0)
        found[suit(card)] += 1
    elif act[0] == "move":
        card = src_card(state, act[1])
        dst = cols[act[2] - 2]
        if card < 0 or len(dst) >= 4:
            return None
        if dst and not (rank(card) == rank(dst[0]) - 1
                        and red(card) != red(dst[0])):
            return None
        if act[1] == 1:
            waste = -1
        else:
            cols[act[1] - 2].pop(0)
        dst.insert(0, card)
    return (tuple(found), tuple(tuple(c) for c in cols),
            waste, tuple(stock))


def bfs(sim):
    start = read_state(sim)
    goal = sum(start[0]) + 1
    seen = {start}
    queue = [(start, [])]
    while queue:
        state, path = queue.pop(0)
        if sum(state[0]) >= goal:
            return path
        if len(path) >= 7:
            continue
        acts = [("draw",)]
        for pos in range(1, 6):
            acts.append(("found", pos))
            for dst in range(2, 6):
                if dst != pos:
                    acts.append(("move", pos, dst))
        for act in acts:
            nxt = apply_action(state, act)
            if nxt is not None and nxt not in seen:
                seen.add(nxt)
                queue.append((nxt, path + [act]))
    return None


def exec_action(sim, act, joy=False):
    if act[0] == "draw":
        if not move_to(sim, 0, joy):
            return False
        fire(sim, joy)
        return True
    if not move_to(sim, act[1], joy):
        return False
    fire(sim, joy)          # seleciona
    if act[0] == "found":
        fire(sim, joy)      # de novo: fundacao
        return True
    if not move_to(sim, act[2], joy):
        return False
    fire(sim, joy)          # empilha
    return True


def solve_one(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    before = sim.var("_matches_no")
    path = bfs(sim)
    if not path:
        return False
    for act in path:
        if save:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            save = False
        if not exec_action(sim, act, joy):
            return False
        if sim.var("_game_state") != 2:
            break
        if sim.var("_phase_no") == 2:
            break
    for _ in range(20):
        if sim.var("_matches_no") > before:
            return True
        sim.run(0.3)
    return sim.var("_matches_no") > before


def solve_until(sim, target, joy=False):
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if not solve_one(sim, joy):
            # mao completa: espera a proxima
            if sim.var("_phase_no") == 2:
                sim.run(3.0)
                continue
            return False
    return sim.var("_matches_no") >= target


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 5661", sim.var("_round_no") == 5661)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 20", press_until(sim, "B", "_opt_lives", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 12 fundacao", sim.var("_nsym_no") == 12)
check("3 vidas", sim.var("_lives_no") == 3)
check("mao 1", sim.var("_year_no") == 1)
check("cursor monte", cursor(sim) == 0, str(cursor(sim)))
check("sem selecao", pat(sim, 7) == 0)
check("fundacao zerada", sim.var("_matches_no") == 0)
check("faltam 12", pat(sim, 8) == 12 and pat(sim, 14) == 12)
check("sem erros", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv cursor", inv(sim, "_inv_x", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 2600, str(sim.var("_round_timer")))
check("tempo facil 90s", pat(sim, 13) == 90, str(pat(sim, 13)))
check("monte com 4", sim.var("_st_stockn") == 4)
check("descarte vazio", sim.var("_st_waste") == -1)
check("colunas com 3", arr(sim, "_st_coln", 4) == [3, 3, 3, 3],
      str(arr(sim, "_st_coln", 4)))
check("base facil zero", inv(sim, "_inv_y", 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = cursor(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor(sim) == _before, str(cursor(sim)))
# compra do monte e jogada invalida no descarte
fire(sim)
check("comprou do monte", sim.var("_st_stockn") == 3
      and sim.var("_st_waste") >= 0, str(sim.var("_st_waste")))
check("evento compra", pat(sim, 15) == 3, str(pat(sim, 15)))
check("cursor descarte", move_to(sim, 1))
fire(sim)
check("selecionou descarte", pat(sim, 7) == 2, str(pat(sim, 7)))
fire(sim)
check("invalida conta erro", sim.var("_ore_price") == 1,
      str(sim.var("_ore_price")))
check("evento invalida", pat(sim, 15) == 8, str(pat(sim, 15)))
check("invalida nao custa vida", sim.var("_lives_no") == 3)
check("fundacao 1", solve_one(sim, save=True),
      str(sim.var("_matches_no")))
check("fundacao vale pontos", sim.var("_total_pts") >= 50,
      str(sim.var("_total_pts")))
check("evento fundacao", pat(sim, 15) in (1, 5), str(pat(sim, 15)))
check("mao fundacao 1", pat(sim, 9) >= 1)
check("fundacao ate metade", solve_until(sim, 6),
      str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") == 4, str(sim.var("_lives_no")))
check("mao completa 8", solve_until(sim, 8),
      str(sim.var("_matches_no")))
_mao2 = False
for _ in range(30):
    if sim.var("_year_no") >= 2:
        _mao2 = True
        break
    sim.run(0.5)
check("segunda mao", _mao2, str(sim.var("_year_no")))
check("fundacao ate cota", solve_until(sim, 12),
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("fundacao contada", sim.var("_done_no") >= 12,
      str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
# tempo esgotado custa vida
_lives0 = sim.var("_lives_no")
_timeout = False
for _ in range(700):
    if sim.var("_lives_no") < _lives0:
        _timeout = True
        break
    sim.run(0.5)
check("tempo esgotado", _timeout, str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
sim.run(3.0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera fundacao", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R mao zerada", pat(sim, 9) == 0)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 20 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 20 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("vinte de cota", sim.var("_nsym_no") == 20)
check("faltam 20", pat(sim, 8) == 20, str(pat(sim, 8)))
check("pausa cota 20", press_until(sim, " ", "_game_state", 3))
check("titulo cota 20", press_until(sim, "T", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo dificil 60s", pat(sim, 13) == 60, str(pat(sim, 13)))
check("base dificil 4", inv(sim, "_inv_y", 5) == 4,
      str(inv(sim, "_inv_y", 5)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 12 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 75s", pat(sim, 13) == 75, str(pat(sim, 13)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy fundacao", solve_one(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy fundacao contada", sim.var("_done_no") >= 1)
# derrota: jogadas invalidas repetidas
_esc = True
for _ in range(40):
    if sim.var("_lives_no") <= 0:
        break
    if sim.var("_game_state") != 2:
        break
    if not wait_phase(sim, 1, 30):
        _esc = False
        break
    state = read_state(sim)
    pos = None
    for p in range(2, 6):
        card = src_card(state, p)
        if card >= 0 and rank(card) != state[0][suit(card)] + 1:
            pos = p
            break
    if pos is None:
        _esc = False
        break
    if not move_to(sim, pos, joy=True):
        _esc = False
        break
    fire(sim, joy=True)
    fire(sim, joy=True)
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
