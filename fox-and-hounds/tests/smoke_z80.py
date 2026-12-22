#!/usr/bin/env python3
"""Smoke FOX AND HOUNDS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fox-and-hounds"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/fox-and-hounds-sg6-screen.ppm" if SG6 else
    "/tmp/fox-and-hounds-mono-screen.ppm" if MONO else
    "/tmp/fox-and-hounds-screen.ppm")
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
for name in ('_game_state', '_score', '_hi_score', '_round_no', '_games', '_frame_no', '_phase_no', '_control_joystick_mode', '_opt_lives', '_opt_speed', '_seconds_no', '_total_pts', '_cursor_x', '_cursor_y', '_done_no', '_matches_no', '_peeks_no', '_turns_no', '_nsym_no', '_lives_no', '_time_left', '_view_left', '_pat', '_inv_on', '_inv_x', '_inv_y', '_last_result', '_ev_char', '_sel_x', '_sel_y', '_ticks', '_move_cool', '_grid', '_base_grid', '_cpu_x_no', '_cpu_y_no', '_home_no', '_cpu_home_no', '_jumps_no', '_chain_no', '_limit_no', '_sel_on', '_cpu_moves_no', '_invalid_no', '_player_period_no', '_round_time_no', '_shots_no', '_fire_prev', '_hud_dirty', '_stun_no', '_year_no', '__BSS_END_head'):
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


def cpu(sim):
    return sim.var("_cpu_x_no"), sim.var("_cpu_y_no")


def cursor(sim):
    return sim.var("_cursor_x"), sim.var("_cursor_y")


def base(sim, x, y):
    return sim.m.memory[symbols["_base_grid"] + y * 20 + x]


def step_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = cursor(sim)
    state0 = (sim.var("_matches_no"), sim.var("_lives_no"))
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.02)
        if cursor(sim) != before:
            break
        if (sim.var("_matches_no"), sim.var("_lives_no")) != state0:
            break
        if sim.var("_game_state") != 2 or sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[d], False)
    sim.run(0.03)
    return cursor(sim) != before



DIRS8 = [(1, 0), (1, 1), (0, 1), (-1, 1),
         (-1, 0), (-1, -1), (0, -1), (1, -1)]


def board(sim):
    return {(x, y): base(sim, x, y)
            for y in range(1, 9) for x in range(6, 14)}


def pieces(b):
    h = tuple(sorted((x - 6, y - 1) for (x, y), c in b.items() if c == 1))
    f = [(x - 6, y - 1) for (x, y), c in b.items() if c == 2][0]
    return h, f


def moves_h(h, f):
    out = []
    for i, (x, y) in enumerate(h):
        for dx in (-1, 1):
            t = (x + dx, y + 1)
            if 0 <= t[0] < 8 and t[1] < 8 and t not in h and t != f:
                nh = list(h)
                nh[i] = t
                out.append(((x + 6, y + 1), (t[0] + 6, t[1] + 1),
                            tuple(sorted(nh))))
    return out


def moves_f(h, f):
    out = []
    for dx in (-1, 1):
        for dy in (-1, 1):
            t = (f[0] + dx, f[1] + dy)
            if 0 <= t[0] < 8 and 0 <= t[1] < 8 and t not in h:
                out.append(t)
    return out


def fox_ai(h, f, level):
    ms = moves_f(h, f)
    if not ms:
        return None
    best = None
    bs = -9999
    for dx in (-1, 1):
        for dy in (-1, 1):
            t = (f[0] + dx, f[1] + dy)
            if t not in ms:
                continue
            mob = len(moves_f(h, t))
            dist = min(abs(t[0] - x) + abs(t[1] - y) for x, y in h)
            if level == 0:
                sc = (t[1] + 1) * 10 + mob * 2
            elif level == 2:
                sc = (8 - t[1]) * 12 + mob * 6 + dist * 2
            else:
                sc = (8 - t[1]) * 10 + mob * 4 + dist
            if sc > bs:
                bs = sc
                best = t
    return best


def evaluate(h, f):
    if not moves_f(h, f):
        return 10000
    if f[1] == 0:
        return -10000
    sc = f[1] * 30 + sum(y for x, y in h) * 4
    sc -= len(moves_f(h, f)) * 25
    ys = [y for x, y in h]
    sc -= (max(ys) - min(ys)) * 15
    if f[1] < min(ys):
        sc -= 500
    sc -= min(abs(f[0] - x) + abs(f[1] - y) for x, y in h) * 5
    return sc


from functools import lru_cache


@lru_cache(maxsize=None)
def search(h, f, depth, turn):
    if not moves_f(h, f):
        return 10000 + depth
    if f[1] == 0:
        return -10000 - depth
    if depth == 0:
        return evaluate(h, f)
    if turn == 0:
        ms = moves_h(h, f)
        if not ms:
            return evaluate(h, f) - 200
        return max(search(nh, f, depth - 1, 1)
                   for _, _, nh in ms)
    return min(search(h, t, depth - 1, 0) for t in moves_f(h, f))


def gen_turns(b, anti=False, level=1):
    h, f = pieces(b)
    out = []
    for src, dst, nh in moves_h(h, f):
        if anti:
            if not moves_f(nh, f):
                sc = 9999
            else:
                sc = evaluate(nh, fox_ai(nh, f, level))
        else:
            sc = search(nh, f, 7, 1)
        out.append((sc, [src, dst]))
    return out


def wait_grid(sim, x, y, val, n=40):
    for _ in range(n):
        if grid(sim, x, y) == val:
            return True
        sim.run(0.05)
    return grid(sim, x, y) == val


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.25)
    set_key(sim, keys["F"], False)
    sim.run(0.3)


def move_to(sim, tx, ty, joy=False):
    for _ in range(40):
        cx, cy = cursor(sim)
        if (cx, cy) == (tx, ty):
            return True
        if sim.var("_game_state") != 2:
            return False
        if cx < tx:
            step_dir(sim, "R", joy)
        elif cx > tx:
            step_dir(sim, "L", joy)
        elif cy < ty:
            step_dir(sim, "D", joy)
        else:
            step_dir(sim, "U", joy)
    return cursor(sim) == (tx, ty)


def execute(sim, seq, joy=False):
    if sim.var("_sel_on"):
        # solta selecao anterior
        move_to(sim, sim.var("_sel_x"), sim.var("_sel_y"), joy)
        for _ in range(4):
            if not sim.var("_sel_on"):
                break
            fire(sim, joy)
    move_to(sim, seq[0][0], seq[0][1], joy)
    for _ in range(4):
        if sim.var("_sel_on") and \
                (sim.var("_sel_x"), sim.var("_sel_y")) == seq[0]:
            break
        fire(sim, joy)
    for tx, ty in seq[1:]:
        if sim.var("_game_state") != 2:
            return
        if sim.var("_phase_no") != 1:
            return
        move_to(sim, tx, ty, joy)
        shots0 = sim.var("_shots_no")
        for _ in range(4):
            if sim.var("_shots_no") != shots0:
                break
            if sim.var("_phase_no") != 1:
                break
            fire(sim, joy)
    if sim.var("_sel_on") and sim.var("_phase_no") == 1:
        # cadeia aberta: M na peca encerra a vez
        move_to(sim, sim.var("_sel_x"), sim.var("_sel_y"), joy)
        for _ in range(4):
            if not sim.var("_sel_on"):
                break
            if sim.var("_phase_no") != 1:
                break
            fire(sim, joy)


def pilot(sim, joy=False, save=False, target=None,
          anti=False):
    if target is None:
        target = sim.var("_matches_no") + 1
    saved = False
    for _ in range(400):
        if sim.var("_matches_no") >= target:
            sim.run(0.4)
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if sim.var("_phase_no") != 1:
            sim.run(0.1)
            continue
        if save and not saved and sim.var("_shots_no") >= 6:
            sim.run(0.8)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "cpu", cpu(sim), "cursor", cursor(sim),
                  "colors", sim.colors())
            saved = True
        turns = gen_turns(board(sim), anti=anti,
                          level=sim.var("_opt_speed"))
        if not turns:
            sim.run(0.2)
            continue
        if anti:
            turns.sort(key=lambda t: t[0])
        else:
            turns.sort(key=lambda t: -t[0])
        execute(sim, turns[0][1], joy)
    return sim.var("_matches_no") >= target


def suicide(sim, joy=False):
    lives0 = sim.var("_lives_no")
    for _ in range(400):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if sim.var("_phase_no") != 1:
            sim.run(0.1)
            continue
        turns = gen_turns(board(sim), anti=True,
                          level=sim.var("_opt_speed"))
        if not turns:
            sim.run(0.2)
            continue
        turns.sort(key=lambda t: t[0])
        execute(sim, turns[0][1], joy)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3541", sim.var("_round_no") == 3541)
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
check("cota 2 partidas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("cursor comeca 7,1", cursor(sim) == (7, 1), str(cursor(sim)))
check("raposa comeca 10,8", cpu(sim) == (10, 8), str(cpu(sim)))
check("limite facil 45", sim.var("_limit_no") == 45)
check("fugas 2 caes 4", sim.var("_home_no") == 2 and sim.var("_cpu_home_no") == 4, str((sim.var("_home_no"), sim.var("_cpu_home_no"))))
check("sem jogadas", sim.var("_shots_no") == 0 and sim.var("_turns_no") == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("inv cpu", inv(sim, "_inv_x", 0) == cpu(sim)[0])
check("cota nao cumprida", pat(sim, 5) == 0)
sim.run(0.4)
check("grade cursor no cao", wait_grid(sim, 7, 1, 9), str(grid(sim, 7, 1)))
check("base caes", base(sim, 7, 1) == 1 and base(sim, 13, 1) == 1)
check("base raposa", base(sim, 10, 8) == 2)
check("raposa na grade", wait_grid(sim, 10, 8, 2))
check("jogo comeca", wait_phase(sim, 1, 30))
_c0 = cursor(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor(sim) == _c0 and pat(sim, 4) == 0)
fire(sim)
check("M pega cao", sim.var("_sel_on") == 1 and pat(sim, 15) == 9)
check("selecionado na grade", wait_grid(sim, 7, 1, 6), str(grid(sim, 7, 1)))
for _ in range(4):
    if sim.var("_sel_on") == 0:
        break
    fire(sim)
check("M solta selecao", sim.var("_sel_on") == 0)
check("anda p direita", step_dir(sim, "R"))
check("cursor 8,1", cursor(sim) == (8, 1), str(cursor(sim)))
step_dir(sim, "R")
for _ in range(4):
    if sim.var("_sel_on") == 1 and sim.var("_sel_x") == 9:
        break
    fire(sim)
check("pega outro cao", sim.var("_sel_on") == 1 and sim.var("_sel_x") == 9)
move_to(sim, 9, 3)
for _ in range(4):
    if sim.var("_invalid_no") == 1:
        break
    fire(sim)
check("destino longe invalido", pat(sim, 15) == 8 and sim.var("_invalid_no") == 1,
      str((pat(sim, 15), sim.var("_invalid_no"))))
check("invalido nao joga", sim.var("_shots_no") == 0)
move_to(sim, 9, 1)
for _ in range(4):
    if sim.var("_sel_on") == 0:
        break
    fire(sim)
check("solta p piloto", sim.var("_sel_on") == 0)
check("piloto vence partida", pilot(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"),
           sim.var("_turns_no"), sim.var("_home_no"))))
check("partida vale pontos", sim.var("_total_pts") >= 150, str(sim.var("_total_pts")))
check("partida contada", sim.var("_done_no") >= 1)
check("passos aconteceram", sim.var("_jumps_no") >= 1, str(sim.var("_jumps_no")))
check("raposa moveu", sim.var("_cpu_moves_no") >= 1, str(sim.var("_cpu_moves_no")))
check("metade vida extra", pat(sim, 2) == 1 and
      sim.var("_lives_no") == 4 - pat(sim, 12),
      str((pat(sim, 2), sim.var("_lives_no"), pat(sim, 12))))
check("piloto cota 2", pilot(sim, target=2),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 700, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("partidas zeradas", sim.var("_matches_no") == 0 and sim.var("_home_no") == 2)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera partidas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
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
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("limite normal 35", sim.var("_limit_no") == 35)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy cursor desceu", cursor(sim)[1] > 1, str(cursor(sim)))
check("joy piloto vence", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"),
           sim.var("_turns_no"))))
check("joy partida contada", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("R joy recomeca", press_until(sim, "R", "_game_state", 2) and wait_phase(sim, 1, 30))
check("R joy vidas cheias", sim.var("_lives_no") == 3)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        break
    if not suicide(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento derrota", pat(sim, 15) in (2, 3), str(pat(sim, 15)))
check("vidas perdidas contadas", pat(sim, 12) >= 3, str(pat(sim, 12)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
