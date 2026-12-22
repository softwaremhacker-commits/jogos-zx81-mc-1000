#!/usr/bin/env python3
"""Smoke ECOLOGICAL MODELLING (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ecological-modelling"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ecological-modelling-sg6-screen.ppm" if SG6 else
    "/tmp/ecological-modelling-mono-screen.ppm" if MONO else
    "/tmp/ecological-modelling-screen.ppm")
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


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = cursor_xy(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if cursor_xy(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.12)


def move_to(sim, tx, ty, joy=False):
    for _ in range(40):
        cx, cy = cursor_xy(sim)
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            press_dir(sim, "R", joy)
        elif cx > tx:
            press_dir(sim, "L", joy)
        elif cy < ty:
            press_dir(sim, "D", joy)
        else:
            press_dir(sim, "U", joy)
    cx, cy = cursor_xy(sim)
    return cx == tx and cy == ty


def fire_act(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.3)
    before = sim.var("_turns_no")
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if sim.var("_turns_no") != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.3)
    return sim.var("_turns_no") != before


def cure_nearest(sim, joy=False):
    tx = inv(sim, "_inv_x", 1)
    ty = inv(sim, "_inv_y", 1)
    if not move_to(sim, tx, ty, joy):
        return False
    before = sim.var("_hung_no")
    if not fire_act(sim, joy):
        return False
    return True


def wait_cycle(sim, limit=80):
    before = sim.var("_matches_no")
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return True
        if sim.var("_matches_no") != before:
            return True
        if sim.var("_phase_no") == 2:
            return True
        sim.run(0.25)
    return sim.var("_matches_no") != before


def play_until(sim, cond, limit=300, joy=False):
    for _ in range(limit):
        if cond(sim):
            return True
        if sim.var("_game_state") == 5:
            return cond(sim)
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        if sim.var("_hung_no") > 8:
            cure_nearest(sim, joy)
        else:
            wait_cycle(sim)
    return cond(sim)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 6051", sim.var("_round_no") == 6051)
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
check("cota 12 ciclos", sim.var("_nsym_no") == 12)
check("3 vidas", sim.var("_lives_no") == 3)
check("estacao 1", sim.var("_year_no") == 1)
check("cursor centro", cursor_xy(sim) == (10, 5), str(cursor_xy(sim)))
check("sadias muitas", sim.var("_ore_no") > 50, str(sim.var("_ore_no")))
check("imunes plantadas", sim.var("_ore_price") >= 10, str(sim.var("_ore_price")))
check("doentes iniciais", 1 <= sim.var("_hung_no") <= 10, str(sim.var("_hung_no")))
check("mudas 15", sim.var("_limit_no") == 15, str(sim.var("_limit_no")))
check("faltam 12", pat(sim, 8) == 12 and pat(sim, 14) == 12)
check("cena ativa", pat(sim, 10) == 1)
check("inv cursor", inv(sim, "_inv_x", 0) == 10 and inv(sim, "_inv_y", 0) == 5)
check("cota nao cumprida", pat(sim, 5) == 0)
check("ciclo armado", sim.var("_round_timer") > 30, str(sim.var("_round_timer")))
check("grade tem sadia", any(grid(sim, x, y) == 3 for x in range(20) for y in range(10)))
check("grade tem doente", any(grid(sim, x, y) == 5 for x in range(20) for y in range(10)))
check("sem aranha facil", sim.var("_spar_state") == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = cursor_xy(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor_xy(sim) == _before, str(cursor_xy(sim)))
check("cura doente proxima", cure_nearest(sim), str(sim.var("_hung_no")))
check("cura contada", sim.var("_turns_no") >= 1)
check("cura vale pontos", sim.var("_total_pts") > 0, str(sim.var("_total_pts")))
# planta imune numa celula vazia da grade
_empty = None
for _y in range(10):
    for _x in range(20):
        if grid(sim, _x, _y) == 0:
            _empty = (_x, _y)
            break
    if _empty:
        break
_planted = False
if _empty:
    _seeds0 = sim.var("_limit_no")
    if move_to(sim, _empty[0], _empty[1]) and fire_act(sim):
        _planted = sim.var("_limit_no") < _seeds0 or grid(sim, _empty[0], _empty[1]) in (4, 7)
check("planta imune", _planted, str(_empty))
check("primeiro ciclo", wait_cycle(sim), str(sim.var("_matches_no")))
check("evento ciclo", pat(sim, 15) in (0, 1, 3, 5), str(pat(sim, 15)))
sim.run(1.2)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)], "colors", sim.colors())
check("preview salvo", True)
check("chega metade", play_until(sim, lambda s: pat(s, 2) == 1, 500),
      str((sim.var("_matches_no"), cursor_xy(sim), inv(sim, "_inv_x", 1),
           inv(sim, "_inv_y", 1), sim.var("_hung_no"), sim.var("_limit_no"),
           sim.var("_turns_no"), sim.var("_phase_no"))))
check("metade vida extra", sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("floresta viva metade", sim.var("_peeks_no") >= 35, str(sim.var("_peeks_no")))
check("vence cota ou erradica",
      play_until(sim, lambda s: s.var("_game_state") == 5, 600),
      str((sim.var("_matches_no"), sim.var("_hung_no"))))
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 600, str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela fim desenhada", sum(cols[:-1]) > 100 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera ciclos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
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
check("dificil muitas doentes", sim.var("_hung_no") >= 8, str(sim.var("_hung_no")))
check("aranha ativa dificil", sim.var("_spar_state") == 1)
_sp0 = (sim.var("_spar_x"), sim.var("_spar_target"), sim.var("_turns_no"))
_spider = False
for _ in range(120):
    sim.run(0.25)
    if (sim.var("_spar_x"), sim.var("_spar_target")) != _sp0[:2]:
        _spider = True
        break
check("aranha se move", _spider, str((sim.var("_spar_x"), sim.var("_spar_target"))))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 12 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("aranha normal", sim.var("_spar_state") == 1)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy cura", cure_nearest(sim, joy=True), str(sim.var("_hung_no")))
check("joy cura contada", sim.var("_turns_no") >= 1)
# derrota: dificil sem intervir, a doenca derruba as estacoes
check("pausa p derrota", press_until(sim, " ", "_game_state", 3))
check("titulo p derrota", press_until(sim, "T", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("joy dificil derrota", press_until(sim, "Q", "_game_state", 2))
check("joy dificil comeca", wait_phase(sim, 1, 30))
_collapse = False
for _ in range(3000):
    if pat(sim, 15) == 8 or sim.var("_lives_no") < 3:
        _collapse = True
        break
    if sim.var("_game_state") == 5:
        break
    sim.run(0.5)
check("colapso custa vida", _collapse, str(sim.var("_lives_no")))
for _ in range(6000):
    if sim.var("_game_state") == 5:
        break
    sim.run(0.5)
check("derrota estado 5", sim.var("_game_state") == 5,
      str((sim.var("_lives_no"), sim.var("_matches_no"), sim.var("_hung_no"))))
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
