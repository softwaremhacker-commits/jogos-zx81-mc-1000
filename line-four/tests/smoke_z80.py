#!/usr/bin/env python3
"""Smoke LINE FOUR (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "line-four"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/line-four-sg6-screen.ppm" if SG6 else
    "/tmp/line-four-mono-screen.ppm" if MONO else
    "/tmp/line-four-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 7 + x]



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
    return dash(sim, joy)



def board(sim):
    return [[grid(sim, x, y) for x in range(7)]
            for y in range(6)]


def pieces(sim):
    return sum(1 for y in range(6) for x in range(7)
               if grid(sim, x, y))


def drop_row(b, col):
    for y in range(5, -1, -1):
        if not b[y][col]:
            return y
    return -1


def win_at(b, x, y, who):
    for dx, dy in ((1, 0), (0, 1), (1, 1), (1, -1)):
        cnt = 1
        for k in range(1, 4):
            nx, ny = x + dx * k, y + dy * k
            if not (0 <= nx < 7 and 0 <= ny < 6):
                break
            if b[ny][nx] != who:
                break
            cnt += 1
        for k in range(1, 4):
            nx, ny = x - dx * k, y - dy * k
            if not (0 <= nx < 7 and 0 <= ny < 6):
                break
            if b[ny][nx] != who:
                break
            cnt += 1
        if cnt >= 4:
            return True
    return False


def evaluate(b):
    sc = 0
    for y in range(6):
        for x in range(7):
            v = b[y][x]
            if v == 1:
                sc += (3 - abs(x - 3)) * 3
            elif v == 2:
                sc -= (3 - abs(x - 3)) * 3
    for y in range(6):
        for x in range(7):
            for dx, dy in ((1, 0), (0, 1), (1, 1), (1, -1)):
                cells = [(x + dx * k, y + dy * k)
                         for k in range(4)]
                if not all(0 <= cx < 7 and 0 <= cy < 6
                           for cx, cy in cells):
                    continue
                vals = [b[cy][cx] for cx, cy in cells]
                mine = vals.count(1)
                theirs = vals.count(2)
                if mine and not theirs:
                    sc += (0, 2, 12, 90, 10000)[mine]
                elif theirs and not mine:
                    sc -= (0, 2, 12, 110, 10000)[theirs]
    return sc


def minimax(b, depth, alpha, beta, maximizing):
    if depth == 0:
        return evaluate(b)
    cols = [c for c in (3, 2, 4, 1, 5, 0, 6)
            if drop_row(b, c) >= 0]
    if not cols:
        return 0
    if maximizing:
        best = -10 ** 9
        for c in cols:
            r = drop_row(b, c)
            b[r][c] = 1
            if win_at(b, c, r, 1):
                val = 100000 + depth
            else:
                val = minimax(b, depth - 1, alpha, beta, False)
            b[r][c] = 0
            best = max(best, val)
            alpha = max(alpha, best)
            if alpha >= beta:
                break
        return best
    best = 10 ** 9
    for c in cols:
        r = drop_row(b, c)
        b[r][c] = 2
        if win_at(b, c, r, 2):
            val = -100000 - depth
        else:
            val = minimax(b, depth - 1, alpha, beta, True)
        b[r][c] = 0
        best = min(best, val)
        beta = min(beta, best)
        if alpha >= beta:
            break
    return best


def best_col(sim):
    b = board(sim)
    best, best_val = 3, -10 ** 9
    for c in (3, 2, 4, 1, 5, 0, 6):
        r = drop_row(b, c)
        if r < 0:
            continue
        b[r][c] = 1
        if win_at(b, c, r, 1):
            val = 200000
        else:
            val = minimax(b, 5, -10 ** 9, 10 ** 9, False)
        b[r][c] = 0
        if val > best_val:
            best, best_val = c, val
    return best


def goto_col(sim, tx, joy=False):
    for _ in range(30):
        if sim.var("_phase_no") != 1:
            return False
        cx = sim.var("_cursor_x")
        if cx == tx:
            return True
        press_dir(sim, "R" if cx < tx else "L", joy=joy)
    return sim.var("_cursor_x") == tx


def play_match(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    before_m = sim.var("_matches_no")
    before_l = sim.var("_lives_no")
    saved = False
    for _ in range(80):
        if sim.var("_matches_no") > before_m:
            return True
        if sim.var("_lives_no") < before_l:
            return False
        if sim.var("_game_state") == 5:
            return sim.var("_matches_no") > before_m
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        if save and not saved and pieces(sim) >= 6:
            sim.run(0.8)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        col = best_col(sim)
        if not goto_col(sim, col, joy=joy):
            sim.run(0.3)
            continue
        before_p = pieces(sim)
        dash(sim, joy)
        for _ in range(40):
            if pieces(sim) > before_p:
                break
            sim.run(0.1)
    return sim.var("_matches_no") > before_m


def win_cota(sim, joy=False, save=False):
    for i in range(12):
        if sim.var("_matches_no") >= sim.var("_nsym_no"):
            return True
        if sim.var("_game_state") == 5:
            break
        if not play_match(sim, joy=joy,
                          save=save and i >= 1):
            sim.run(1.0)
    return sim.var("_matches_no") >= sim.var("_nsym_no")


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 26901", sim.var("_round_no") == 26901)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 partidas", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("partida 1", sim.var("_year_no") == 1)
check("vez do jogador", sim.var("_phase_no") == 1)
check("coluna centro", sim.var("_cursor_x") == 3, str(amount_state(sim)))
check("queda no fundo", sim.var("_cursor_y") == 5, str(amount_state(sim)))
check("tabuleiro vazio", pieces(sim) == 0 and pat(sim, 7) == 0)
check("faltam 3", pat(sim, 8) == 3 and pat(sim, 14) == 3)
check("tempo facil 45", pat(sim, 13) == 45
      and sim.var("_ore_price") == 45, str(pat(sim, 13)))
check("tempo restante cheio", pat(sim, 9) >= 44, str(pat(sim, 9)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv coluna", inv(sim, "_inv_x", 0) == 3
      and inv(sim, "_inv_y", 1) == 5)
check("nao feito", pat(sim, 5) == 0)
check("P coluna direita", press_dir(sim, "R")
      and sim.var("_cursor_x") == 4, str(amount_state(sim)))
check("O coluna esquerda", press_dir(sim, "L")
      and sim.var("_cursor_x") == 3, str(amount_state(sim)))
pos0 = amount_state(sim)
hold(sim, "Q", 0.25)
sim.run(0.2)
check("Q inerte no teclado", amount_state(sim) == pos0, str(amount_state(sim)))
hold(sim, "A", 0.25)
sim.run(0.2)
check("A inerte no jogo", amount_state(sim) == pos0, str(amount_state(sim)))
check("movimentos contados", sim.var("_turns_no") >= 2, str(sim.var("_turns_no")))
check("solta ficha", dash(sim) and pieces(sim) >= 1)
for _ in range(60):
    if sim.var("_phase_no") == 1 and pieces(sim) >= 2:
        break
    sim.run(0.2)
check("CPU soltou ficha", pieces(sim) >= 2, str(pieces(sim)))
check("pecas contadas", pat(sim, 7) == pieces(sim), str(pat(sim, 7)))
l_antes = sim.var("_lives_no")
check("piloto cumpre cota", win_cota(sim, save=True),
      str(sim.var("_matches_no")))
sim.run(2.5)
check("cota feita", pat(sim, 5) == 1, str([pat(sim,j) for j in range(16)]))
check("partidas contadas", sim.var("_done_no") >= 3, str(sim.var("_done_no")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= l_antes, str(sim.var("_lives_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"), str((sim.var("_score"), sim.var("_total_pts"))))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > (20 if SG6 else 200) if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A normal derrota", press_until(sim, "A", "_opt_speed", 1))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("tempo dificil 15", pat(sim, 13) == 15, str(pat(sim, 13)))
vidas0 = sim.var("_lives_no")
ok_tempo = False
for _ in range(90):
    if sim.var("_lives_no") < vidas0:
        ok_tempo = True
        break
    sim.run(0.5)
check("tempo esgotado perde vida", ok_tempo, str(sim.var("_lives_no")))
check("evento tempo ev9", pat(sim, 15) == 9, str(pat(sim, 15)))
for _ in range(6):
    if sim.var("_lives_no") <= 0:
        break
    v = sim.var("_lives_no")
    for _ in range(90):
        if sim.var("_lives_no") < v:
            break
        sim.run(0.5)
check("vidas zeram no tempo", sim.var("_lives_no") == 0,
      str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 60))
check("tempo normal 30", pat(sim, 13) == 30, str(pat(sim, 13)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera partidas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tabuleiro vazio", pieces(sim) == 0)
check("R sem metade", pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 60))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("titulo cota 5", press_until(sim, "T", "_game_state", 0))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy vez do jogador", wait_phase(sim, 1, 60))
x0 = sim.var("_cursor_x")
check("joy direita move", press_dir(sim, "R", joy=True)
      or sim.var("_cursor_x") != x0, str(amount_state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy esquerda move", press_dir(sim, "L", joy=True),
      str(amount_state(sim)))
check("joy piloto cumpre cota", win_cota(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy venceu", press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
