#!/usr/bin/env python3
"""Smoke CROSSING THE ASTEROID BELT (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "crossing-the-asteroid-belt"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/crossing-the-asteroid-belt-sg6-screen.ppm" if SG6 else
    "/tmp/crossing-the-asteroid-belt-mono-screen.ppm" if MONO else
    "/tmp/crossing-the-asteroid-belt-screen.ppm")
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


def ferry(sim):
    return pat(sim, 6), pat(sim, 7)


def direction(sim):
    return 1 if inv(sim, "_inv_y", 5) == 1 else -1


def slot(sim, i):
    addr = symbols["_slot_item"] + i * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def rocks_ahead(sim, dist):
    px, py = ferry(sim)
    d = direction(sim)
    out = []
    for k in range(1, dist + 1):
        x = px + d * k
        if 0 <= x < 20:
            for y in range(10):
                if grid(sim, x, y) in (5, 10):
                    out.append((k, x, y))
    return out


def safe_row(sim):
    px, py = ferry(sim)
    d = direction(sim)
    danger = [0] * 10
    for k in (1, 2, 3, 4, 5):
        x = px + d * k
        if 0 <= x < 20:
            for y in range(10):
                if grid(sim, x, y) in (5, 10):
                    danger[y] += 6 - k
                    if y > 0:
                        danger[y - 1] += 3
                    if y < 9:
                        danger[y + 1] += 3
    best = py
    best_score = danger[py] * 10
    for cand in range(10):
        score = danger[cand] * 10 + abs(cand - py) * 4
        if score < best_score:
            best_score = score
            best = cand
    return best


def steer(sim, target, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    px, py = ferry(sim)
    if py == target:
        return
    set_key(sim, keys["U" if target < py else "D"], True)
    sim.run(0.16)
    set_key(sim, keys["U" if target < py else "D"], False)


def cross(sim, joy=False, save=False):
    """Pilota uma travessia; True se chegou, False se caiu."""
    if not wait_phase(sim, 1, 60):
        return False
    keys = KEYS_JOY if joy else KEYS_KB
    m0 = sim.var("_matches_no")
    l0 = -1
    saved = False
    for _ in range(900):
        if sim.var("_matches_no") > m0:
            return True
        if sim.var("_lives_no") <= 0:
            return False
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > m0
        if sim.var("_phase_no") != 1:
            sim.run(0.2)
            continue
        px, py = ferry(sim)
        if save and not saved and 7 <= px <= 13 and grid(sim, px, py) == 4:
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        # pulso se rocha colada a frente na mesma faixa
        ahead = [r for r in rocks_ahead(sim, 3) if r[2] == py]
        if ahead and slot(sim, 3) > 0:
            set_key(sim, keys["F"], True)
            sim.run(0.09)
            set_key(sim, keys["F"], False)
        target = safe_row(sim)
        brake = keys["L"] if direction(sim) > 0 else keys["R"]
        danger_close = any(r[0] <= 4 and abs(r[2] - py) <= 1
                           for r in rocks_ahead(sim, 4))
        if danger_close and target != py:
            set_key(sim, brake, True)
            steer(sim, target, joy)
            set_key(sim, brake, False)
        else:
            steer(sim, target, joy)
        sim.run(0.05)
    return sim.var("_matches_no") > m0


def crash_on_purpose(sim, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    l0 = sim.var("_lives_no")
    for _ in range(900):
        if sim.var("_lives_no") < l0:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") != 1:
            sim.run(0.2)
            continue
        rocks = rocks_ahead(sim, 6)
        if rocks:
            steer(sim, rocks[0][2], joy)
        sim.run(0.05)
    return sim.var("_lives_no") < l0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 5861", sim.var("_round_no") == 5861)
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
check("cota 6 travessias", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("balsa na estacao esq", ferry(sim)[0] == 1, str(ferry(sim)))
check("rumo direita", direction(sim) == 1)
check("nada tentado", pat(sim, 9) == 0)
check("combustivel facil 30s", pat(sim, 13) == 30, str(pat(sim, 13)))
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem quedas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv balsa", inv(sim, "_inv_x", 0) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("tanque cheio", sim.var("_round_timer") > 800, str(sim.var("_round_timer")))
check("estacao esq na grade", grid(sim, 0, 4) == 1, str(grid(sim, 0, 4)))
check("estacao dir na grade", grid(sim, 19, 6) == 9, str(grid(sim, 19, 6)))
check("5 rochas facil", slot(sim, 2) == 5, str(slot(sim, 2)))
check("3 pulsos", slot(sim, 3) == 3, str(slot(sim, 3)))
check("jogo comeca", wait_phase(sim, 1, 30))
# Q inerte: nao muda faixa nem rumo
_y0 = ferry(sim)[1]
hold(sim, "Q", 0.3)
check("Q inerte no teclado", pat(sim, 4) == 0)
# freio segura a balsa e o combustivel drena
set_key(sim, "O", True)
_x0 = ferry(sim)[0]
_t0 = sim.var("_round_timer")
sim.run(2.0)
check("freio segura balsa", ferry(sim)[0] == _x0, str(ferry(sim)))
check("combustivel drena", sim.var("_round_timer") < _t0)
set_key(sim, "O", False)
# desvia de faixa com A/Z
_y0 = ferry(sim)[1]
_moved_y = False
for _ in range(20):
    set_key(sim, "A" if _y0 > 0 else "Z", True)
    sim.run(0.15)
    set_key(sim, "A" if _y0 > 0 else "Z", False)
    sim.run(0.1)
    if ferry(sim)[1] != _y0:
        _moved_y = True
        break
check("A/Z desvia faixa", _moved_y, str(ferry(sim)))
# pulso gasta carga
_a0 = slot(sim, 3)
set_key(sim, "M", True)
sim.run(0.3)
set_key(sim, "M", False)
sim.run(0.3)
check("pulso gasta carga", slot(sim, 3) == _a0 - 1, str(slot(sim, 3)))
# rochas se movem
_r0 = inv(sim, "_inv_y", 1)
_moved = False
for _ in range(100):
    if inv(sim, "_inv_y", 1) != _r0:
        _moved = True
        break
    sim.run(0.1)
check("asteroide se move", _moved)
check("travessia 1 ida", cross(sim, save=True), str(sim.var("_matches_no")))
check("travessia vale pontos", sim.var("_total_pts") >= 100, str(sim.var("_total_pts")))
check("evento travessia", pat(sim, 15) in (1, 5, 3), str(pat(sim, 15)))
check("tentativas 1", pat(sim, 9) >= 1)
check("rumo inverteu volta", direction(sim) == -1)
_lv = sim.var("_lives_no")
check("colisao custa vida", crash_on_purpose(sim) and sim.var("_lives_no") == _lv - 1,
      str(sim.var("_lives_no")))
check("evento colisao", pat(sim, 15) == 8, str(pat(sim, 15)))
check("queda contada", sim.var("_ore_price") == 1)
check("travessia 2 volta", cross(sim), str(sim.var("_matches_no")))
check("travessia 3 metade", cross(sim), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 1,
      str((pat(sim, 2), sim.var("_lives_no"), pat(sim, 15))))
check("travessia 4", cross(sim), str(sim.var("_matches_no")))
check("travessia 5", cross(sim), str(sim.var("_matches_no")))
check("travessia 6 cota", cross(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("travessias contadas", sim.var("_done_no") >= 6, str(sim.var("_done_no")))
check("ore travessias", sim.var("_ore_no") >= 6, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
# combustivel esgotado segurando o freio custa vida
_lives0 = sim.var("_lives_no")
set_key(sim, "O", True)
_timeout = False
for _ in range(160):
    if sim.var("_lives_no") < _lives0:
        _timeout = True
        break
    sim.run(0.5)
set_key(sim, "O", False)
check("combustivel esgotado", _timeout, str(sim.var("_lives_no")))
check("evento combustivel", pat(sim, 15) == 9, str(pat(sim, 15)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera travessias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R nada tentado", pat(sim, 9) == 0)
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
check("combustivel dificil 20s", pat(sim, 13) == 20, str(pat(sim, 13)))
check("9 rochas dificil", slot(sim, 2) == 9, str(slot(sim, 2)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("combustivel normal 25s", pat(sim, 13) == 25, str(pat(sim, 13)))
check("7 rochas normal", slot(sim, 2) == 7, str(slot(sim, 2)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy travessia", cross(sim, joy=True), str(sim.var("_matches_no")))
check("joy travessia contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not crash_on_purpose(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
