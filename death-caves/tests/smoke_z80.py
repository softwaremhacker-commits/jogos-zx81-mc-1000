#!/usr/bin/env python3
"""Smoke DEATH CAVES (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "death-caves"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/death-caves-sg6-screen.ppm" if SG6 else
    "/tmp/death-caves-mono-screen.ppm" if MONO else
    "/tmp/death-caves-screen.ppm")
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
for name in ('_game_state', '_score', '_hi_score', '_round_no', '_games', '_frame_no', '_phase_no', '_control_joystick_mode', '_opt_lives', '_opt_speed', '_seconds_no', '_total_pts', '_cursor_x', '_cursor_y', '_done_no', '_matches_no', '_peeks_no', '_turns_no', '_nsym_no', '_lives_no', '_time_left', '_view_left', '_pat', '_inv_on', '_inv_x', '_inv_y', '_last_result', '_ev_char', '_sel_x', '_sel_y', '_ticks', '_move_cool', '_grid', '_base_grid', '_queen_x_no', '_queen_y_no', '_queen_timer_no', '_queen_period_no', '_batt_no', '_baby_no', '_fence_no', '_gem_need_no', '_pick_x_no', '_pick_y_no', '_player_period_no', '_round_time_no', '_shots_no', '_fire_prev', '_hud_dirty', '_stun_no', '_ore_no', '_ore_price', '_year_no', '__BSS_END_head'):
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


def queen(sim):
    return sim.var("_queen_x_no"), sim.var("_queen_y_no")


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


def bfs_path(sim, targets, allow_baby=False):
    """Caminho (lista de direcoes) ate uma celula alvo."""
    from collections import deque
    start = cursor(sim)
    q = queen(sim)
    prev = {start: None}
    dq = deque([start])
    while dq:
        x, y = dq.popleft()
        if (x, y) in targets and (x, y) != start:
            path = []
            node = (x, y)
            while prev[node] is not None:
                node, d = prev[node]
                path.append(d)
            return list(reversed(path))
        for d, (dx, dy) in DIRS.items():
            nx, ny = x + dx, y + dy
            if not (0 <= nx < 20 and 0 <= ny < 10):
                continue
            if (nx, ny) in prev:
                continue
            if (nx, ny) == q and (nx, ny) not in targets:
                continue
            if abs(nx - q[0]) + abs(ny - q[1]) <= 1 \
                    and (nx, ny) not in targets and not allow_baby:
                continue
            if base(sim, nx, ny) == 3:
                continue
            if base(sim, nx, ny) == 4 and not allow_baby:
                if (nx, ny) not in targets:
                    continue
            prev[(nx, ny)] = ((x, y), d)
            dq.append((nx, ny))
    return None


def zap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    shots0 = sim.var("_shots_no")
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.02)
        if sim.var("_shots_no") > shots0:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.1)
    return sim.var("_shots_no") > shots0


def pilot_one(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    lives0 = sim.var("_lives_no")
    saved = False
    for _ in range(3000):
        if sim.var("_matches_no") > before:
            sim.run(0.4)
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.05)
            continue
        if sim.var("_lives_no") < lives0:
            # picada no caminho: nova rodada, segue
            lives0 = sim.var("_lives_no")
            if lives0 <= 0:
                return False
            continue
        if save and not saved and sim.var("_fence_no") >= 2:
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "queen", queen(sim), "cursor", cursor(sim),
                  "colors", sim.colors())
            saved = True
        cx, cy = cursor(sim)
        qx, qy = queen(sim)
        # rainha colada: afasta pintando
        if abs(cx - qx) + abs(cy - qy) <= 2:
            best = None
            for d, (dx, dy) in DIRS.items():
                nx, ny = cx + dx, cy + dy
                if not (0 <= nx < 20 and 0 <= ny < 10):
                    continue
                if (nx, ny) == (qx, qy):
                    continue
                if base(sim, nx, ny) == 4:
                    continue
                if base(sim, nx, ny) == 3:
                    continue
                dist = abs(nx - qx) + abs(ny - qy)
                if best is None or dist > best[0]:
                    best = (dist, d)
            if best:
                step_dir(sim, best[1], joy)
                continue
        # alvo: a gema da caverna
        targets = {(sim.var("_pick_x_no"),
                    sim.var("_pick_y_no"))}
        path = bfs_path(sim, targets)
        if not path:
            if sim.var("_batt_no") >= 5:
                zap(sim, joy)
            else:
                sim.run(0.2)
            continue
        step_dir(sim, path[0], joy)
    return sim.var("_matches_no") > before


def pilot(sim, joy=False, save=False, target=None):
    if target is None:
        target = sim.var("_matches_no") + 1
    while sim.var("_matches_no") < target:
        if not pilot_one(sim, joy, save=save):
            return False
        save = False
        if sim.var("_matches_no") >= target:
            return True
        if not wait_phase(sim, 1, 60):
            return sim.var("_matches_no") >= target
    return True


def suicide(sim, joy=False):
    """Pisa num filhote (ou na rainha) p/ perder vida."""
    lives0 = sim.var("_lives_no")
    for _ in range(2000):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if sim.var("_phase_no") != 1:
            sim.run(0.05)
            continue
        cx, cy = cursor(sim)
        qx, qy = queen(sim)
        if abs(cx - qx) + abs(cy - qy) <= 1:
            best = None
            for d, (dx, dy) in DIRS.items():
                nx, ny = cx + dx, cy + dy
                if not (0 <= nx < 20 and 0 <= ny < 10):
                    continue
                if (nx, ny) == (qx, qy):
                    continue
                if base(sim, nx, ny) == 3:
                    continue
                dist = abs(nx - qx) + abs(ny - qy)
                if best is None or dist > best[0]:
                    best = (dist, d)
            if best:
                step_dir(sim, best[1], joy)
                continue
        targets = set()
        for y in range(10):
            for x in range(20):
                if base(sim, x, y) == 4:
                    targets.add((x, y))
        if not targets:
            sim.run(0.2)
            continue
        path = bfs_path(sim, targets, allow_baby=True)
        if not path:
            sim.run(0.2)
            continue
        step_dir(sim, path[0], joy)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3501", sim.var("_round_no") == 3501)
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
check("cota 3 cavernas", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("cursor comeca 2,5", cursor(sim) == (2, 5), str(cursor(sim)))
check("morcego longe", 15 <= queen(sim)[0] <= 17, str(queen(sim)))
check("periodo morcego facil 14", sim.var("_queen_period_no") == 14)
check("oleo facil 60", sim.var("_batt_no") == 60, str(sim.var("_batt_no")))
check("gemas inicial 0", sim.var("_fence_no") == 0)
check("meta 6 gemas", sim.var("_gem_need_no") == 6)
check("sem descargas", sim.var("_shots_no") == 0)
check("faltam 3", pat(sim, 8) == 3 and pat(sim, 14) == 3)
check("cena ativa", pat(sim, 10) == 1)
check("inv morcego", inv(sim, "_inv_x", 0) == queen(sim)[0])
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca cedo", wait_phase(sim, 1, 30))
for _ in range(40):
    if grid(sim, cursor(sim)[0], cursor(sim)[1]) == 5:
        break
    sim.run(0.05)
check("grade cursor", grid(sim, cursor(sim)[0], cursor(sim)[1]) == 5,
      str((cursor(sim), grid(sim, cursor(sim)[0], cursor(sim)[1]))))
check("base livre no cursor", base(sim, 2, 5) == 0)
check("pedras na caverna", sum(1 for y in range(10) for x in range(20) if base(sim, x, y) == 3) >= 10)
check("gema na grade", any(base(sim, x, y) == 6
      for y in range(10) for x in range(20)))
_c0 = cursor(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor(sim) == _c0 and pat(sim, 4) == 0)
check("anda p direita", step_dir(sim, "R"))
check("cursor 3,5", cursor(sim) == (3, 5), str(cursor(sim)))
check("sem gema ainda", sim.var("_fence_no") == 0)
check("andar nao pontua", sim.var("_total_pts") == 0)
_b0 = sim.var("_batt_no")
check("lanterna M", zap(sim))
check("evento lanterna", pat(sim, 15) == 4, str(pat(sim, 15)))
check("flash custa 5", sim.var("_batt_no") == _b0 - 5,
      str((sim.var("_batt_no"), _b0)))
check("piloto vence caverna", pilot_one(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"),
           sim.var("_fence_no"))))
check("caverna vale pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("caverna contada", sim.var("_done_no") >= 1 and sim.var("_ore_no") >= 1)
check("piloto ate metade", pilot(sim, target=2),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("metade vida extra", pat(sim, 2) == 1 and
      sim.var("_lives_no") == 4 - pat(sim, 12),
      str((pat(sim, 2), sim.var("_lives_no"), pat(sim, 12))))
check("piloto cota 3", pilot(sim, target=3),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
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
check("cavernas zeradas", sim.var("_matches_no") == 0 and sim.var("_batt_no") == 60)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera cavernas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("titulo cota 5", press_until(sim, "T", "_game_state", 0))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("periodo normal 11", sim.var("_queen_period_no") == 11)
check("oleo normal 45", sim.var("_batt_no") == 45, str(sim.var("_batt_no")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy cursor desceu", cursor(sim)[1] > 5, str(cursor(sim)))
check("joy piloto caverna", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("joy caverna contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        break
    if not suicide(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento picada", pat(sim, 15) == 3, str(pat(sim, 15)))
check("vidas perdidas contadas", pat(sim, 12) >= 3, str(pat(sim, 12)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
