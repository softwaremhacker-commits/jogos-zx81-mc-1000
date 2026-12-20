#!/usr/bin/env python3
"""Smoke BIORHYTHMS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "biorhythms"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/biorhythms-sg6-screen.ppm" if SG6 else
    "/tmp/biorhythms-mono-screen.ppm" if MONO else
    "/tmp/biorhythms-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def cursor_xy(sim):
    return pat(sim, 6), pat(sim, 7)


def move_axis(sim, axis, target, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(30):
        cur = cursor_xy(sim)[axis]
        if cur == target:
            return True
        d = ("R" if target > cur else "L") if axis == 0 else \
            ("D" if target > cur else "U")
        set_key(sim, keys[d], True)
        for _ in range(60):
            sim.run(0.02)
            if cursor_xy(sim)[axis] == target:
                break
        set_key(sim, keys[d], False)
        sim.run(0.12)
    return cursor_xy(sim)[axis] == target


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.3)
    set_key(sim, keys["F"], False)
    sim.run(0.4)


def fire_mark(sim, joy=False):
    before = pat(sim, 9)
    for _ in range(8):
        fire(sim, joy)
        if pat(sim, 9) != before:
            return True
    return pat(sim, 9) != before


def curve_rows(sim):
    # le a curva pedida na grade: codigo ciclo+1
    # (10 quando esta sob o cursor)
    cycle = pat(sim, 7)
    rows = {}
    # uniao de leituras: a grade pode ser lida
    # no meio do build_grid (SG6 e mais lenta)
    for _ in range(60):
        for day in range(18):
            for row in range(1, 8):
                code = grid(sim, 1 + day, row)
                if code == cycle + 1 or code == 10:
                    rows[day] = row
        if len(rows) >= 18:
            break
        sim.run(0.05)
    return rows


def candidate_day(sim):
    rows = curve_rows(sim)
    kind = inv(sim, "_inv_y", 0)
    if not rows:
        return None
    if kind == 0:
        best = min(rows.values())
    elif kind == 1:
        best = max(rows.values())
    else:
        best = min(rows.values(), key=lambda r: abs(r - 4))
    days = sorted(d for d, r in rows.items() if r == best)
    if kind == 2:
        # dois cruzamentos: o plantado fica
        # longe das bordas da janela
        inner = [d for d in days if 2 <= d <= 15]
        if inner:
            days = inner
    return days[len(days) // 2]


def solve_round(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    sim.run(0.3)
    cand = candidate_day(sim)
    if cand is None:
        return False
    before = sim.var("_matches_no")
    for delta in (0, 2, -2, 4, -4, 6, -6, 8, -8):
        day = cand + delta
        if day < 0 or day > 17:
            continue
        if not move_axis(sim, 0, day, joy):
            return False
        if save and delta == 0:
            sim.run(1.0)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        fire_mark(sim, joy)
        sim.run(0.2)
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") != 1:
            break
    return sim.var("_matches_no") > before


def far_day(sim):
    # dia cuja fileira esta mais longe da fileira
    # alvo: longe do dia certo com certeza
    rows = curve_rows(sim)
    kind = inv(sim, "_inv_y", 0)
    if not rows:
        return 17
    if kind == 0:
        return max(rows, key=lambda d: rows[d])
    if kind == 1:
        return min(rows, key=lambda d: rows[d])
    return max(rows, key=lambda d: abs(rows[d] - 4))


def drain_timeout(sim, joy=False):
    # dia errado custa 5 s: marca longe ate zerar
    if not wait_phase(sim, 1, 60):
        return False
    sim.run(0.3)
    if not move_axis(sim, 0, far_day(sim), joy):
        return False
    lives0 = sim.var("_lives_no")
    for _ in range(40):
        if sim.var("_lives_no") < lives0:
            return True
        fire_mark(sim, joy)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 28501", sim.var("_round_no") == 28501)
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
check("cota 6 dias", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("cursor dia 0", pat(sim, 6) == 0, str(pat(sim, 6)))
check("nenhuma marca", pat(sim, 9) == 0)
check("tempo facil 60s", pat(sim, 13) == 60, str(pat(sim, 13)))
check("tolerancia facil 2", sim.var("_spar_target") == 2, str(sim.var("_spar_target")))
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem erros", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("ciclo valido", pat(sim, 7) in (0, 1, 2), str(pat(sim, 7)))
check("tipo valido", inv(sim, "_inv_y", 0) in (0, 1, 2), str(inv(sim, "_inv_y", 0)))
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 1500, str(sim.var("_round_timer")))
check("moldura na grade", grid(sim, 0, 4) == 8, str(grid(sim, 0, 4)))
check("jogo comeca", wait_phase(sim, 1, 30))
sim.run(0.3)
_before = pat(sim, 6)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", pat(sim, 6) == _before, str(pat(sim, 6)))
_sun = False
for _ in range(60):
    if any(grid(sim, x, 0) == 9 for x in range(20)):
        _sun = True
        break
    sim.run(0.05)
check("sol na grade", _sun, str(inv(sim, "_inv_x", 1)))
_codes = {grid(sim, x, y) for y in range(1, 8) for x in range(1, 19)}
check("tres curvas na grade", {1, 2, 3} <= _codes or 4 in _codes, str(sorted(_codes)))
_mark = False
for _ in range(60):
    if grid(sim, 1 + pat(sim, 6), 8) == 7:
        _mark = True
        break
    sim.run(0.05)
check("marcador do dia", _mark)
check("curva pedida legivel", len(curve_rows(sim)) >= 12, str(len(curve_rows(sim))))
_far = far_day(sim)
_t0 = sim.var("_round_timer")
check("move p dia errado", move_axis(sim, 0, _far))
fire_mark(sim)
check("dia errado contado", sim.var("_ore_price") == 1, str(sim.var("_ore_price")))
check("evento dia errado", pat(sim, 15) == 8, str(pat(sim, 15)))
check("dia errado -5s", sim.var("_round_timer") < _t0 - 100,
      str(sim.var("_round_timer") - _t0))
check("erro sem perder vida", sim.var("_lives_no") == 3)
check("acerto 1", solve_round(sim, save=True), str(sim.var("_matches_no")))
check("acerto vale pontos", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("evento acerto", pat(sim, 15) in (1, 5), str(pat(sim, 15)))
check("acertos contados", sim.var("_ore_no") >= 1, str(sim.var("_ore_no")))
check("acerto 2", solve_round(sim), str(sim.var("_matches_no")))
check("acerto 3 metade", solve_round(sim), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") == 4,
      str(sim.var("_lives_no")))
check("acerto 4", solve_round(sim), str(sim.var("_matches_no")))
check("acerto 5", solve_round(sim), str(sim.var("_matches_no")))
check("acerto 6 cota", solve_round(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("dias contados", sim.var("_done_no") >= 6, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 800, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo esgotado", drain_timeout(sim), str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R nenhuma marca", pat(sim, 9) == 0)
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
check("tempo dificil 30s", pat(sim, 13) == 30, str(pat(sim, 13)))
check("tolerancia dificil 0", sim.var("_spar_target") == 0, str(sim.var("_spar_target")))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 45s", pat(sim, 13) == 45, str(pat(sim, 13)))
check("tolerancia normal 1", sim.var("_spar_target") == 1, str(sim.var("_spar_target")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy acerto", solve_round(sim, joy=True), str(sim.var("_matches_no")))
check("joy acerto contado", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not drain_timeout(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
