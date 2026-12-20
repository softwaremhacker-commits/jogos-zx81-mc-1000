#!/usr/bin/env python3
"""Smoke THE WALL (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "the-wall"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/the-wall-sg6-screen.ppm" if SG6 else
    "/tmp/the-wall-mono-screen.ppm" if MONO else
    "/tmp/the-wall-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_target_no","_speed_no","_dist_no","_earth_no","_ship_no","_tol_no","_launch_no","_limit_no","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 16 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def ship_pos(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def adj_state(sim):
    return (pat(sim, 6), sim.var("_speed_no"),
            sim.var("_dist_no"))


def step_dir(sim, d, joy=False):
    """Um passo na direcao d (teclado ou
    joystick), esperando o move_cool."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = adj_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return adj_state(sim) != before
        set_key(sim, keys[d], True)
        for _ in range(30):
            sim.run(0.03)
            if adj_state(sim) != before:
                break
            if sim.var("_phase_no") != 1:
                break
        set_key(sim, keys[d], False)
        sim.run(0.15)
        if adj_state(sim) != before:
            return True
    return False


def select_row(sim, row, joy=False):
    for _ in range(4):
        if pat(sim, 6) == row:
            return True
        step_dir(sim, "D" if pat(sim, 6) < row else "U",
                 joy)
    return pat(sim, 6) == row


def adjust_to(sim, var, target, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(6000):
        v = sim.var(var)
        if v == target:
            set_dir(sim, None, joy)
            sim.run(0.2)
            return True
        set_dir(sim, "R" if v < target else "L", joy)
        sim.run(0.02)
    set_dir(sim, None, joy)
    return sim.var(var) == target


def wait_launch(sim, limit=300):
    for _ in range(limit):
        if sim.var("_launch_no") == 0:
            sim.run(0.3)
            return True
        sim.run(0.05)
    return sim.var("_launch_no") == 0


def launch(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(1.2)
    set_key(sim, keys["F"], False)
    sim.run(0.2)
    return wait_launch(sim)


CENTERS = [67, 52, 37, 22, 7]


def row_of(altura):
    if altura >= 60:
        return 0
    if altura >= 45:
        return 1
    if altura >= 30:
        return 2
    if altura >= 15:
        return 3
    return 4


def best_plan(sim, want_row=None):
    """Angulo/forca cuja altura cai na
    fileira da pedra fraca, com o vento."""
    vento = sim.var("_target_no")
    if want_row is None:
        want_row = sim.var("_tol_no")
    best = None
    for ang in range(10, 81):
        for forca in range(10, 91, 5):
            altura = ang * forca // 100 + vento
            if row_of(altura) == want_row:
                cand = (abs(altura - CENTERS[want_row]),
                        abs(ang - sim.var("_speed_no"))
                        + abs(forca
                              - sim.var("_dist_no")) // 5,
                        ang, forca)
                if best is None or cand < best:
                    best = cand
    return best


def pilot_shot(sim, joy=False, save_at=False,
               want_row=None):
    plan = best_plan(sim, want_row)
    if plan is None:
        print("SEM PLANO vento", sim.var("_target_no"),
              "fraca", sim.var("_tol_no"))
        return False
    diff, dist_adj, ang, forca = plan
    if not select_row(sim, 0, joy):
        return False
    if not adjust_to(sim, "_speed_no", ang, joy):
        return False
    if not select_row(sim, 1, joy):
        return False
    if not adjust_to(sim, "_dist_no", forca, joy):
        return False
    before_lim = sim.var("_limit_no")
    before_m = sim.var("_matches_no")
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(1.2)
    set_key(sim, keys["F"], False)
    saved = False
    for _ in range(300):
        if save_at and not saved \
                and sim.var("_cursor_x") >= 6:
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "pedra", ship_pos(sim),
                  "colors", sim.colors())
            saved = True
        if sim.var("_launch_no") == 0:
            break
        sim.run(0.05)
    sim.run(0.3)
    if want_row is not None:
        return True
    return (sim.var("_limit_no") < before_lim
            or sim.var("_matches_no") > before_m)


def pilot(sim, joy=False, target=None, save_at=False):
    """Ajusta angulo e forca pelo vento e
    pela pedra fraca, ate cumprir a cota."""
    if target is None:
        target = sim.var("_nsym_no")
    sim.man_seen = False
    sim.earth_seen = False
    sim.planet_seen = False
    saved = False
    for _ in range(400):
        if inv(sim, "_inv_on", 0):
            sim.man_seen = True
        if grid(sim, 0, 4) == 2:
            sim.earth_seen = True
        wall = False
        for yy in range(5):
            for xx in range(12, 16):
                if grid(sim, xx, yy) in (3, 5):
                    wall = True
        if wall:
            sim.planet_seen = True
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            print("PILOTO MORREU",
                  sim.var("_matches_no"),
                  [pat(sim, j) for j in range(16)])
            set_dir(sim, None, joy)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            sim.run(0.3)
            continue
        want_save = save_at and not saved \
            and sim.var("_matches_no") >= 1
        if pilot_shot(sim, joy, want_save):
            if want_save:
                saved = True
        else:
            print("TIRO FALHOU vento",
                  sim.var("_target_no"), "fraca",
                  sim.var("_tol_no"), "altura",
                  sim.var("_earth_no"), "fileira",
                  sim.var("_ship_no"), "ang",
                  sim.var("_speed_no"), "forca",
                  sim.var("_dist_no"), "fase",
                  sim.var("_phase_no"), "tiros",
                  sim.var("_peeks_no"), "restam",
                  sim.var("_time_left"))
            return False
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def death_trip(sim, joy=False):
    """Atira sempre longe da pedra fraca
    ate gastar as pedras e perder vida."""
    start = sim.var("_lives_no")
    for _ in range(60):
        if sim.var("_lives_no") < start:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        wrong = 4 if sim.var("_tol_no") != 4 else 0
        pilot_shot(sim, joy, want_row=wrong)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 24601", sim.var("_round_no") == 24601)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 4", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 4 muros", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("pedra inicial", ship_pos(sim) == (2, 4), str(ship_pos(sim)))
check("angulo inicial 45", sim.var("_speed_no") == 45)
check("forca inicial 50", sim.var("_dist_no") == 50)
check("tiros facil 8", sim.var("_time_left") == 8
      and pat(sim, 7) == 8 and pat(sim, 13) == 8,
      str(sim.var("_time_left")))
check("vento facil -5..5", -5 <= sim.var("_target_no") <= 5,
      str(sim.var("_target_no")))
check("fraca 0-4", 0 <= sim.var("_tol_no") <= 4)
check("pedras do muro 4", sim.var("_limit_no") == 4)
check("catapulta e muro", grid(sim, 0, 4) == 2
      and grid(sim, 15, 0) == 3)
check("pedra visivel", inv(sim, "_inv_on", 0) == 1)
check("rodada comeca", wait_phase(sim, 1, 30))
state0 = adj_state(sim)
hold(sim, "Q", 0.4)
sim.run(0.3)
check("Q inerte no teclado", adj_state(sim) == state0,
      str(adj_state(sim)))
check("Z linha forca", step_dir(sim, "D") and pat(sim, 6) == 1)
check("A linha angulo", step_dir(sim, "U") and pat(sim, 6) == 0)
check("P angulo 46", step_dir(sim, "R")
      and sim.var("_speed_no") == 46)
check("O angulo 45", step_dir(sim, "L")
      and sim.var("_speed_no") == 45)
check("ajustes contados", sim.var("_turns_no") >= 4,
      str(sim.var("_turns_no")))
hold(sim, "M", 1.2)
sim.run(0.3)
check("tiro contado", sim.var("_peeks_no") >= 1
      and pat(sim, 9) == 1, str(sim.var("_peeks_no")))
check("tiro termina", wait_launch(sim))
check("altura 17-27", 17 <= sim.var("_earth_no") <= 27,
      str(sim.var("_earth_no")))
check("fileira 3", sim.var("_ship_no") == 3,
      str(sim.var("_ship_no")))
check("piloto quebra um muro", pilot(sim, target=1),
      str(sim.var("_matches_no")))
check("muro vale pontos", sim.var("_total_pts") >= 200,
      str(sim.var("_total_pts")))
check("piloto cumpre a cota", pilot(sim, save_at=True),
      str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
check("catapulta surgiu", sim.earth_seen)
check("muro surgiu", sim.planet_seen)
check("pedra surgiu", sim.man_seen)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("tiros dificil 6", pat(sim, 13) == 6, str(pat(sim, 13)))
check("vento dificil -10..10", -10 <= sim.var("_target_no") <= 10,
      str(sim.var("_target_no")))
check("sem pedras perde vida", death_trip(sim), str(sim.var("_lives_no")))
check("morte registrada ev", pat(sim, 15) in (9, 10), str(pat(sim, 15)))
check("perda registrada", pat(sim, 12) >= 1, str(pat(sim, 12)))
ok = True
for _ in range(3):
    if sim.var("_lives_no") <= 0:
        break
    if not death_trip(sim):
        ok = False
        break
check("vidas zeram morrendo", ok and sim.var("_lives_no") == 0,
      str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tiros normal 7", pat(sim, 13) == 7, str(pat(sim, 13)))
check("piloto muro de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera muros", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tiros cheios", pat(sim, 13) == 7)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 6 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 6 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("seis de cota", sim.var("_nsym_no") == 6)
check("pausa cota 6", press_until(sim, " ", "_game_state", 3))
check("titulo cota 6", press_until(sim, "T", "_game_state", 0))
check("B cota 4 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1 and pat(sim, 6) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo linha forca", pat(sim, 6) == 1, str(pat(sim, 6)))
check("joy cima linha angulo", step_dir(sim, "U", joy=True)
      and pat(sim, 6) == 0)
check("joy direita angulo", step_dir(sim, "R", joy=True)
      and sim.var("_speed_no") == 46)
check("joy piloto cumpre a cota", pilot(sim, joy=True),
      str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
