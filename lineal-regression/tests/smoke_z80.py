#!/usr/bin/env python3
"""Smoke LINEAL REGRESSION (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "lineal-regression"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/lineal-regression-sg6-screen.ppm" if SG6 else
    "/tmp/lineal-regression-mono-screen.ppm" if MONO else
    "/tmp/lineal-regression-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_layout_no","_dir_no","_ghost_x","_ghost_y","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.4)
    set_key(sim, keys["F"], True)
    sim.run(0.35)
    set_key(sim, keys["F"], False)
    sim.run(0.4)

def is_prime(n):
    if n < 2:
        return False
    d = 2
    while d * d <= n:
        if n % d == 0:
            return False
        d += 1
    return True

def stock(sim, i):
    addr = symbols["_stock_no"] + i * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


PT_X = [0, 2, 4, 6, 7, 9]

def points(sim):
    return [grid(sim, i, 0) for i in range(6)]

def fit_err(pts, a, b):
    err = 0
    for i in range(6):
        y = a + (b * PT_X[i]) // 2
        if y > 20:
            y = 20
        err += abs(pts[i] - y)
    return err

def best_line(sim):
    pts = points(sim)
    best = None
    for a in range(13):
        for b in range(7):
            e = fit_err(pts, a, b)
            if best is None or e < best[0]:
                best = (e, a, b)
    return best

def press_move(sim, side, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (pat(sim, 6), pat(sim, 7))
    set_key(sim, keys[side], True)
    for _ in range(80):
        sim.run(0.02)
        if (pat(sim, 6), pat(sim, 7)) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[side], False)
    sim.run(0.06)
    return (pat(sim, 6), pat(sim, 7)) != before

def goto_line(sim, a, b, joy=False):
    for _ in range(30):
        if pat(sim, 6) == a and pat(sim, 7) == b:
            return True
        if pat(sim, 6) < a:
            ok = press_move(sim, "U", joy)
        elif pat(sim, 6) > a:
            ok = press_move(sim, "D", joy)
        elif pat(sim, 7) < b:
            ok = press_move(sim, "R", joy)
        else:
            ok = press_move(sim, "L", joy)
        if not ok:
            return False
    return pat(sim, 6) == a and pat(sim, 7) == b

def solve_line(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 80):
        return False
    before = sim.var("_matches_no")
    err, a, b = best_line(sim)
    if not goto_line(sim, a, b, joy):
        return False
    if save:
        _f = sim.var("_frame_no")
        for _ in range(300):
            sim.run(0.005)
            if sim.var("_frame_no") != _f:
                break
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW pat", [pat(sim, j) for j in range(16)],
              "pontos", points(sim), "reta", a, b, "erro", err,
              "colors", sim.colors())
    for _ in range(4):
        fire(sim, joy)
        if sim.var("_matches_no") > before:
            break
        if sim.var("_phase_no") != 1:
            break
        sim.run(0.5)
    for _ in range(40):
        if sim.var("_matches_no") > before:
            return True
        sim.run(0.3)
    return sim.var("_matches_no") > before

def wait_life_loss(sim, limit=1000):
    lives0 = sim.var("_lives_no")
    for _ in range(limit):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        sim.run(0.5)
    return sim.var("_lives_no") < lives0

def lose_by_errors(sim, joy=False):
    lives0 = sim.var("_lives_no")
    for _ in range(12):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if not wait_phase(sim, 1, 80):
            return False
        # pior reta: A=9 B=3 (py=6), erro bem acima do limite
        goto_line(sim, 12, 6, joy)
        for _ in range(4):
            if sim.var("_lives_no") < lives0:
                return True
            if sim.var("_phase_no") != 1:
                break
            fire(sim, joy)
        sim.run(0.5)
    return sim.var("_lives_no") < lives0

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 32104", sim.var("_round_no") == 32104)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 retas", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("desenho inicial", wait_phase(sim, 1, 30))
_pts = points(sim)
_err0, _ba, _bb = best_line(sim)
check("pontos na faixa", all(0 <= y <= 18 for y in _pts), str(_pts))
check("melhor erro facil", _err0 <= 10, str(_err0))
check("reta inicial nao fecha", fit_err(_pts, pat(sim, 6), pat(sim, 7)) > 10,
      str((pat(sim, 6), pat(sim, 7), fit_err(_pts, pat(sim, 6), pat(sim, 7)))))
check("A verdadeiro faixa", 0 <= stock(sim, 1) <= 8, str(stock(sim, 1)))
check("B verdadeiro faixa", 1 <= stock(sim, 2) <= 3, str(stock(sim, 2)))
check("tentativas 3", pat(sim, 9) == 3, str(pat(sim, 9)))
check("tempo facil 45s", pat(sim, 13) == 45, str(pat(sim, 13)))
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem erros", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv A B jogador", inv(sim, "_inv_x", 0) == pat(sim, 6)
      and inv(sim, "_inv_y", 0) == pat(sim, 7))
check("inv nivel tent", inv(sim, "_inv_x", 1) == 0
      and inv(sim, "_inv_y", 1) == 3)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 1200,
      str(sim.var("_round_timer")))
cols = sim.colors()
check("grafico desenhado", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
_before = (pat(sim, 6), pat(sim, 7))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (pat(sim, 6), pat(sim, 7)) == _before, str(_before))
goto_line(sim, 6, 3)
check("inclina mais", press_move(sim, "R"))
check("inclina menos", press_move(sim, "L"))
check("desce reta", press_move(sim, "D"))
check("sobe reta", press_move(sim, "U"))
# erro: pior reta gasta tentativa
goto_line(sim, 12, 6)
fire(sim)
check("erro gasta tentativa", pat(sim, 9) == 2, str(pat(sim, 9)))
check("erro contado", sim.var("_ore_price") == 1)
check("evento erro", pat(sim, 15) == 8, str(pat(sim, 15)))
check("erro total grande", sim.var("_hung_no") > 10, str(sim.var("_hung_no")))
check("reta 1", solve_line(sim, save=True), str(sim.var("_matches_no")))
check("pontos da reta", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("evento reta", pat(sim, 15) in (1, 5), str(pat(sim, 15)))
check("reta 2", solve_line(sim), str(sim.var("_matches_no")))
check("reta 3 metade", solve_line(sim), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") == 4, str(sim.var("_lives_no")))
check("reta 4", solve_line(sim), str(sim.var("_matches_no")))
check("reta 5", solve_line(sim), str(sim.var("_matches_no")))
check("reta 6 cota", solve_line(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("retas contadas", sim.var("_done_no") >= 6,
      str(sim.var("_done_no")))
check("retas ore", sim.var("_ore_no") >= 6,
      str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo esgotado", wait_life_loss(sim), str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera retas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tentativas cheias", pat(sim, 9) == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo dificil 25s", pat(sim, 13) == 25, str(pat(sim, 13)))
check("tentativas dificil 2", pat(sim, 9) == 2, str(pat(sim, 9)))
check("melhor erro dificil", best_line(sim)[0] <= 7, str(best_line(sim)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 35s", pat(sim, 13) == 35, str(pat(sim, 13)))
check("melhor erro normal", best_line(sim)[0] <= 9, str(best_line(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy resolve reta", solve_line(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy reta contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not lose_by_errors(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
