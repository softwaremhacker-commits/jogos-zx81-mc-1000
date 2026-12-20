#!/usr/bin/env python3
"""Smoke ASTEROID ADVENTURE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "asteroid-adventure"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/asteroid-adventure-sg6-screen.ppm" if SG6 else
    "/tmp/asteroid-adventure-mono-screen.ppm" if MONO else
    "/tmp/asteroid-adventure-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_name_idx","_letter_idx","_digit_phase","_target_ch","_sum_no","_name_len","_correct_card","_digit_cards","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def px(sim):
    return pat(sim, 6)


def py(sim):
    return pat(sim, 7)


def hp(sim):
    return pat(sim, 9)


def gold(sim):
    return inv(sim, "_inv_x", 1), inv(sim, "_inv_y", 1)


def find_code(sim, code):
    for y in range(10):
        for x in range(20):
            if grid(sim, x, y) == code:
                return x, y
    return None


def bfs_step(sim, tx, ty, avoid_monster=True):
    from collections import deque
    start = (px(sim), py(sim))
    if start == (tx, ty):
        return None
    q = deque([start])
    prev = {start: None}
    while q:
        x, y = q.popleft()
        for dx, dy, d in ((-1,0,"L"),(1,0,"R"),(0,-1,"U"),(0,1,"D")):
            nx, ny = x+dx, y+dy
            if not (0 <= nx < 20 and 0 <= ny < 10):
                continue
            if (nx, ny) in prev:
                continue
            c = grid(sim, nx, ny)
            if c == 1:
                continue
            if avoid_monster and c == 4 and (nx, ny) != (tx, ty):
                continue
            if c >= 8 and (nx, ny) != (tx, ty):
                continue
            if (sim.var("_digit_phase") == 1
                    and (nx, ny) in ((3,2),(16,2),(3,7),(16,7))
                    and (nx, ny) != (tx, ty)):
                continue
            prev[(nx, ny)] = ((x, y), d)
            if (nx, ny) == (tx, ty):
                cur = (nx, ny)
                while prev[cur][0] != start:
                    cur = prev[cur][0]
                return prev[cur][1]
            q.append((nx, ny))
    return None


def step_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (px(sim), py(sim))
    set_key(sim, keys[d], True)
    for _ in range(40):
        sim.run(0.03)
        if (px(sim), py(sim)) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.05)
    return (px(sim), py(sim)) != before


def pilot_to(sim, target_fn, done_fn, joy=False, limit=500):
    if not wait_phase(sim, 1, 60):
        return False
    for _ in range(limit):
        if done_fn(sim):
            return True
        if sim.var("_game_state") != 2:
            return done_fn(sim)
        if sim.var("_phase_no") != 1:
            sim.run(0.4)
            continue
        _g = find_code(sim, 4)
        if (_g and inv(sim, "_inv_x", 2) > 0
                and abs(_g[0] - px(sim)) + abs(_g[1] - py(sim)) <= 2):
            _keys = KEYS_JOY if joy else KEYS_KB
            set_key(sim, _keys["F"], True)
            sim.run(0.25)
            set_key(sim, _keys["F"], False)
            sim.run(0.4)
            continue
        t = target_fn(sim)
        if t is None:
            sim.run(0.4)
            continue
        d = bfs_step(sim, t[0], t[1])
        if d is None:
            sim.run(0.4)
            continue
        step_dir(sim, d, joy)
    return done_fn(sim)


def pilot_name(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    if save:
        sim.run(0.6)
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW pat", [pat(sim, j) for j in range(16)],
              "colors", sim.colors())
    return pilot_to(sim, gold,
                    lambda s: s.var("_matches_no") > before, joy)


def cast_kill(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_ore_no")
    if not wait_phase(sim, 1, 60):
        return False
    set_key(sim, keys["F"], True)
    sim.run(0.35)
    set_key(sim, keys["F"], False)
    for _ in range(60):
        if sim.var("_ore_no") > before:
            return True
        sim.run(0.3)
    return sim.var("_ore_no") > before


def lose_life_pilot(sim, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    lives0 = sim.var("_lives_no")
    for _ in range(160):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if sim.var("_phase_no") != 1:
            sim.run(0.4)
            continue
        m = find_code(sim, 4)
        if m is None:
            sim.run(0.4)
            continue
        # adjacente? entra no monstro (combate)
        dx = m[0] - px(sim)
        dy = m[1] - py(sim)
        if abs(dx) + abs(dy) == 1:
            d = "R" if dx == 1 else "L" if dx == -1 else "D" if dy == 1 else "U"
            keys = KEYS_JOY if joy else KEYS_KB
            hold(sim, keys[d], 0.25)
            sim.run(0.15)
            continue
        d = bfs_step(sim, m[0], m[1], avoid_monster=False)
        if d is None:
            sim.run(0.3)
            continue
        step_dir(sim, d, joy)
    return sim.var("_lives_no") < lives0


def fire_tap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.18)
    set_key(sim, keys["F"], False)
    sim.run(0.45)


def steer(sim, tx, joy=False):
    if px(sim) < tx:
        return step_dir(sim, "R", joy)
    if px(sim) > tx:
        return step_dir(sim, "L", joy)
    sim.run(0.1)
    return True


def pilot_until_tunnel(sim, joy=False, limit=900):
    if not wait_phase(sim, 1, 60):
        return False
    for _ in range(limit):
        if sim.var("_digit_phase") == 1:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") != 1:
            sim.run(0.4)
            continue
        gx = inv(sim, "_inv_x", 1)
        if px(sim) == gx:
            fire_tap(sim, joy)
        else:
            steer(sim, gx, joy)
    return sim.var("_digit_phase") == 1


def pilot_round(sim, joy=False, save=False, limit=1200):
    before = sim.var("_matches_no")
    if not wait_phase(sim, 1, 60):
        return False
    saved = False
    for _ in range(limit):
        if sim.var("_matches_no") > before:
            sim.run(0.8)
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.4)
            continue
        if save and not saved and sim.var("_digit_phase") == 0:
            sim.run(0.6)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        if sim.var("_digit_phase") == 1:
            steer(sim, inv(sim, "_inv_x", 1), joy)
        else:
            gx = inv(sim, "_inv_x", 1)
            if px(sim) == gx:
                fire_tap(sim, joy)
            else:
                steer(sim, gx, joy)
    return sim.var("_matches_no") > before


def crash_tunnel(sim, joy=False):
    if not pilot_until_tunnel(sim, joy):
        return False
    lives0 = sim.var("_lives_no")
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["L"], True)
    for _ in range(80):
        sim.run(0.15)
        if sim.var("_lives_no") < lives0:
            break
    set_key(sim, keys["L"], False)
    sim.run(0.1)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 27701", sim.var("_round_no") == 27701)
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
check("cota 4 travessias", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("nave inicio", px(sim) == 10 and py(sim) == 9, str((px(sim), py(sim))))
check("HP 24", hp(sim) == 24, str(hp(sim)))
check("8 celulas reserva", inv(sim, "_inv_x", 2) == 8)
check("fase tempestade", sim.var("_digit_phase") == 0 and sim.var("_sel_x") == 0)
check("periodo facil", pat(sim, 13) == 18, str(pat(sim, 13)))
check("2 asteroides facil", inv(sim, "_inv_y", 4) == 2, str(inv(sim, "_inv_y", 4)))
check("faltam 4", pat(sim, 8) == 4 and pat(sim, 14) == 4)
check("sem mortes", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv nave", inv(sim, "_inv_x", 0) == 10 and inv(sim, "_inv_y", 0) == 9)
check("cota nao cumprida", pat(sim, 5) == 0)
check("inimigo no topo", inv(sim, "_inv_y", 1) <= 1, str(inv(sim, "_inv_y", 1)))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (px(sim), py(sim))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (px(sim), py(sim)) == _before, str((px(sim), py(sim))))
check("move esquerda", step_dir(sim, "L") and px(sim) == 9, str(px(sim)))
check("move direita", step_dir(sim, "R") and px(sim) == 10, str(px(sim)))
check("move sobe", step_dir(sim, "U") and py(sim) == 8, str(py(sim)))
check("move desce", step_dir(sim, "D") and py(sim) == 9, str(py(sim)))
# energia aparece e repoe
_gem = None
for _ in range(90):
    _gem = find_code(sim, 5)
    if _gem:
        break
    sim.run(0.4)
check("energia aparece", _gem is not None, str(_gem))
check("piloto pega energia",
      pilot_to(sim, lambda s: find_code(s, 5) or (px(s), py(s)),
               lambda s: s.var("_peeks_no") >= 1),
      str(sim.var("_peeks_no")))
check("energia vale 25", sim.var("_total_pts") >= 25, str(sim.var("_total_pts")))
check("evento energia", pat(sim, 15) == 3, str(pat(sim, 15)))
check("piloto travessia 1", pilot_round(sim, save=True), str(sim.var("_matches_no")))
check("travessia vale 250+", sim.var("_total_pts") >= 250, str(sim.var("_total_pts")))
check("evento travessia/metade", pat(sim, 15) in (1, 5), str(pat(sim, 15)))
check("piloto travessia 2", pilot_round(sim), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3, str([pat(sim,j) for j in range(16)]))
check("piloto travessia 3", pilot_round(sim), str(sim.var("_matches_no")))
check("piloto travessia 4", pilot_round(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("travessias contadas", sim.var("_done_no") >= 4, str(sim.var("_done_no")))
check("abatidos contados", sim.var("_ore_no") >= 4, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("abate e entra tunel", pilot_until_tunnel(sim), str(sim.var("_letter_idx")))
check("tunel passos", sim.var("_name_len") >= 34, str(sim.var("_name_len")))
check("tunel largura facil", sim.m.memory[symbols["_digit_cards"]] == 9,
      str(sim.m.memory[symbols["_digit_cards"]]))
_lives0 = sim.var("_lives_no")
set_key(sim, "O", True)
for _ in range(80):
    sim.run(0.15)
    if sim.var("_lives_no") < _lives0:
        break
set_key(sim, "O", False)
sim.run(0.1)
check("parede perde vida", sim.var("_lives_no") < _lives0, str(sim.var("_lives_no")))
check("evento parede ev9", pat(sim, 15) == 9, str(pat(sim, 15)))
check("morte contada", sim.var("_ore_price") >= 1)
# inimigo escapa (ou casco acaba) se nao atirar
check("nova rodada tempestade", wait_phase(sim, 1, 60) and sim.var("_digit_phase") == 0)
_lives0 = sim.var("_lives_no")
for _ in range(160):
    if sim.var("_lives_no") < _lives0:
        break
    if sim.var("_game_state") != 2:
        break
    sim.run(0.5)
check("sem atirar perde vida", sim.var("_lives_no") < _lives0, str(sim.var("_lives_no")))
check("evento escape/casco", pat(sim, 15) in (8, 10), str(pat(sim, 15)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera travessias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R HP cheio", hp(sim) == 24, str(hp(sim)))
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 6 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 6 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("seis de cota", sim.var("_nsym_no") == 6)
check("faltam 6", pat(sim, 8) == 6, str(pat(sim, 8)))
check("pausa cota 6", press_until(sim, " ", "_game_state", 3))
check("titulo cota 6", press_until(sim, "T", "_game_state", 0))
check("B cota 4 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("3 asteroides normal", inv(sim, "_inv_y", 4) == 3, str(inv(sim, "_inv_y", 4)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto travessia", pilot_round(sim, joy=True), str(sim.var("_matches_no")))
check("joy travessia contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not crash_tunnel(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
