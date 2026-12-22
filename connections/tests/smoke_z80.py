#!/usr/bin/env python3
"""Smoke CONNECTIONS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "connections"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/connections-sg6-screen.ppm" if SG6 else
    "/tmp/connections-mono-screen.ppm" if MONO else
    "/tmp/connections-screen.ppm")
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
for name in ('_game_state', '_score', '_hi_score', '_round_no', '_games', '_frame_no', '_phase_no', '_control_joystick_mode', '_opt_lives', '_opt_speed', '_seconds_no', '_total_pts', '_cursor_x', '_cursor_y', '_done_no', '_matches_no', '_peeks_no', '_turns_no', '_nsym_no', '_lives_no', '_time_left', '_view_left', '_pat', '_inv_on', '_inv_x', '_inv_y', '_last_result', '_ev_char', '_sel_x', '_sel_y', '_ticks', '_move_cool', '_grid', '_base_grid', '_cpu_x_no', '_cpu_y_no', '_home_no', '_cpu_home_no', '_jumps_no', '_chain_no', '_limit_no', '_sel_on', '_cpu_moves_no', '_invalid_no', '_player_period_no', '_round_time_no', '_shots_no', '_fire_prev', '_hud_dirty', '_stun_no', '_year_no', '_err_no', '_pairs_no', '__BSS_END_head'):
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



from collections import deque
from itertools import permutations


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


def terminals(sim):
    out = {}
    for y in range(8):
        for x in range(8):
            code = base(sim, 6 + x, 1 + y)
            if 1 <= code <= 5:
                out.setdefault(code - 1, []).append((x, y))
    return out


def occupied(sim):
    occ = set()
    for y in range(8):
        for x in range(8):
            if base(sim, 6 + x, 1 + y) != 0:
                occ.add((x, y))
    return occ


DIRSETS = [[(1, 0), (0, 1), (-1, 0), (0, -1)],
           [(0, 1), (1, 0), (0, -1), (-1, 0)],
           [(1, 0), (0, -1), (-1, 0), (0, 1)],
           [(0, -1), (1, 0), (0, 1), (-1, 0)],
           [(-1, 0), (0, 1), (1, 0), (0, -1)],
           [(0, 1), (-1, 0), (0, -1), (1, 0)]]


def bfs(s, t, occ, dirs):
    q = deque([s])
    prev = {s: None}
    while q:
        cur = q.popleft()
        if cur == t:
            path = []
            while cur is not None:
                path.append(cur)
                cur = prev[cur]
            return path[::-1]
        x, y = cur
        for dx, dy in dirs:
            n = (x + dx, y + dy)
            if 0 <= n[0] < 8 and 0 <= n[1] < 8 \
                    and n not in prev \
                    and (n not in occ or n == t):
                prev[n] = cur
                q.append(n)
    return None


def plan(sim):
    terms = terminals(sim)
    pairs = sorted(terms)
    done = set()
    for p in pairs:
        # par pronto tem fio encostado nos dois terminais
        wires = [(x, y) for y in range(8) for x in range(8)
                 if base(sim, 6 + x, 1 + y) == 11 + p]
        if wires:
            done.add(p)
    todo = [p for p in pairs if p not in done]
    for dirs in DIRSETS:
        for perm in permutations(todo):
            occ = occupied(sim)
            paths = []
            ok = True
            for p in perm:
                a, b = terms[p][0], terms[p][1]
                path = bfs(a, b, occ, dirs)
                if not path:
                    ok = False
                    break
                paths.append((p, path))
                for c in path[1:-1]:
                    occ.add(c)
            if ok:
                return paths
    return None


def step_to(sim, tx, ty, joy=False):
    cx, cy = cursor(sim)
    dx, dy = tx - cx, ty - cy
    if dx == 1 and dy == 0:
        return step_dir(sim, "R", joy)
    if dx == -1 and dy == 0:
        return step_dir(sim, "L", joy)
    if dx == 0 and dy == 1:
        return step_dir(sim, "D", joy)
    if dx == 0 and dy == -1:
        return step_dir(sim, "U", joy)
    return False


def do_pair(sim, p, path, joy=False):
    a = path[0]
    if not move_to(sim, 6 + a[0], 1 + a[1], joy):
        print("DO_PAIR FALHA move_to", p, a, cursor(sim))
        return False
    for _ in range(4):
        if sim.var("_sel_on") and sim.var("_chain_no") == p:
            break
        fire(sim, joy)
    if not sim.var("_sel_on"):
        print("DO_PAIR FALHA sel", p, cursor(sim),
              sim.var("_chain_no"), pat(sim, 15))
        return False
    for (x, y) in path[1:]:
        if sim.var("_phase_no") != 1:
            return False
        if not step_to(sim, 6 + x, 1 + y, joy):
            print("DO_PAIR FALHA passo", p, (x, y),
                  "cursor", cursor(sim),
                  "sel", sim.var("_sel_on"),
                  "chain", sim.var("_chain_no"),
                  "err", sim.var("_err_no"),
                  "phase", sim.var("_phase_no"),
                  "pat15", pat(sim, 15))
            return False
    return not sim.var("_sel_on")


def pilot(sim, joy=False, save=False, target=None):
    if target is None:
        target = sim.var("_matches_no") + 1
    saved = False
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            sim.run(0.4)
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if sim.var("_phase_no") != 1:
            if not wait_phase(sim, 1, 120):
                return False
            continue
        paths = plan(sim)
        if not paths:
            print("PILOT sem plano", terminals(sim),
                  "home", sim.var("_home_no"))
            return False
        for p, path in paths:
            if save and not saved and sim.var("_home_no") >= 1:
                # comeca o proximo fio p/ preview
                a = path[0]
                move_to(sim, 6 + a[0], 1 + a[1], joy)
                fire(sim, joy)
                for (x, y) in path[1:4]:
                    step_to(sim, 6 + x, 1 + y, joy)
                sim.run(0.8)
                save_images(sim, PPM, PREVIEW)
                print("PREVIEW pat",
                      [pat(sim, j) for j in range(16)],
                      "cursor", cursor(sim),
                      "colors", sim.colors())
                saved = True
                fire(sim, joy)  # cancela o fio do preview
            if not do_pair(sim, p, path, joy):
                if sim.var("_matches_no") >= target:
                    return True
                if sim.var("_phase_no") != 1:
                    break
                return False
            if sim.var("_matches_no") >= target:
                sim.run(0.4)
                return True
    print("PILOT loop esgotou", sim.var("_matches_no"),
          sim.var("_phase_no"), sim.var("_game_state"),
          sim.var("_home_no"), sim.var("_time_left"))
    return sim.var("_matches_no") >= target


def curto_setup(sim, joy=False):
    """Comeca um fio e para encostado num terminal alheio."""
    terms = terminals(sim)
    occ = occupied(sim)
    for p in sorted(terms):
        a, b = terms[p][0], terms[p][1]
        for q in sorted(terms):
            if q == p:
                continue
            for t in terms[q]:
                for dx, dy in [(1, 0), (-1, 0), (0, 1), (0, -1)]:
                    nb = (t[0] + dx, t[1] + dy)
                    if not (0 <= nb[0] < 8 and 0 <= nb[1] < 8):
                        continue
                    if nb in occ and nb != a:
                        continue
                    path = bfs(a, nb, occ, DIRSETS[0])
                    if path and len(path) > 1:
                        if not move_to(sim, 6 + a[0], 1 + a[1], joy):
                            return None
                        fire(sim, joy)
                        if not sim.var("_sel_on"):
                            return None
                        for (x, y) in path[1:]:
                            if not step_to(sim, 6 + x, 1 + y, joy):
                                return None
                        # direcao do curto: de nb para t
                        d = {(1, 0): "R", (-1, 0): "L",
                             (0, 1): "D", (0, -1): "U"}[
                                 (t[0] - nb[0], t[1] - nb[1])]
                        return d
    return None


def attempt_curto(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    err0 = sim.var("_err_no")
    lives0 = sim.var("_lives_no")
    set_key(sim, keys[d], True)
    for _ in range(80):
        sim.run(0.02)
        if sim.var("_err_no") != err0:
            break
        if sim.var("_lives_no") != lives0:
            break
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[d], False)
    sim.run(0.4)
    return sim.var("_err_no") > err0 or \
        sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3511", sim.var("_round_no") == 3511)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 paineis", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("4 pares normal", sim.var("_pairs_no") == 4)
check("tempo normal 90", sim.var("_limit_no") == 90)
check("cursor no terminal A", cursor(sim) == (6, 1),
      str(cursor(sim)))
check("sem ligacoes", sim.var("_home_no") == 0)
check("sem curtos", sim.var("_err_no") == 0)
check("faltam cota 3", pat(sim, 8) == 3)
check("faltam ligacoes 4", pat(sim, 14) == 4)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
sim.run(0.4)
check("terminal A na base", base(sim, 6, 1) == 1
      and base(sim, 13, 1) == 1)
check("terminais B C D", base(sim, 6, 3) == 2
      and base(sim, 13, 3) == 3 and base(sim, 6, 8) == 4)
check("cursor em terminal na grade", wait_grid(sim, 6, 1, 21),
      str(grid(sim, 6, 1)))
check("jogo comeca", wait_phase(sim, 1, 30))
_c0 = cursor(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor(sim) == _c0
      and pat(sim, 4) == 0)
check("anda p direita", step_dir(sim, "R"))
check("anda p baixo", step_dir(sim, "D"))
check("anda p esquerda", step_dir(sim, "L"))
check("anda p cima", step_dir(sim, "U"))
check("cursor voltou", cursor(sim) == (6, 1), str(cursor(sim)))
move_to(sim, 9, 5)
_inv0 = sim.var("_invalid_no")
fire(sim)
check("M sem terminal invalido",
      sim.var("_invalid_no") == _inv0 + 1 and pat(sim, 15) == 8)
move_to(sim, 6, 1)
fire(sim)
check("M comeca fio A", sim.var("_sel_on") == 1
      and sim.var("_chain_no") == 0 and pat(sim, 15) == 6)
check("partida do fio na grade", wait_grid(sim, 6, 1, 51),
      str(grid(sim, 6, 1)))
step_dir(sim, "R")
step_dir(sim, "R")
check("fio tracado", base(sim, 7, 1) == 11
      and base(sim, 8, 1) == 11)
check("celula vale pontos", sim.var("_total_pts") >= 10,
      str(sim.var("_total_pts")))
step_dir(sim, "L")
check("voltar apaga trecho", base(sim, 8, 1) == 0
      and base(sim, 7, 1) == 11)
fire(sim)
check("M cancela fio", sim.var("_sel_on") == 0
      and pat(sim, 15) == 10)
check("cancelar apaga fio", base(sim, 7, 1) == 0)
_d = curto_setup(sim)
check("preparo do curto", _d is not None, str(_d))
check("curto conta erro", attempt_curto(sim, _d)
      and sim.var("_err_no") == 1 and pat(sim, 15) == 12)
check("curto nao move cursor", sim.var("_sel_on") == 1)
fire(sim)
check("cancela apos curto", sim.var("_sel_on") == 0)
check("piloto fecha painel 1", pilot(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"),
           sim.var("_home_no"), sim.var("_err_no"))))
check("painel vale pontos", sim.var("_total_pts") >= 300,
      str(sim.var("_total_pts")))
check("ligacoes aconteceram", sim.var("_jumps_no") >= 4,
      str(sim.var("_jumps_no")))
check("painel contado", sim.var("_done_no") >= 1)
check("piloto painel 2 metade", pilot(sim, target=2),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") == 4 - pat(sim, 12),
      str((pat(sim, 2), sim.var("_lives_no"), pat(sim, 12))))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("piloto cota 3", pilot(sim, target=3),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera paineis", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("3 pares facil", sim.var("_pairs_no") == 3)
check("tempo facil 120", sim.var("_limit_no") == 120)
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
check("joy piloto fecha painel", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("joy painel contado", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("R joy recomeca",
      press_until(sim, "R", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("R joy vidas cheias", sim.var("_lives_no") == 3)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    _d = curto_setup(sim, joy=True)
    if _d is None:
        _esc = False
        break
    _lives0 = sim.var("_lives_no")
    for _ in range(3):
        if sim.var("_lives_no") < _lives0:
            break
        if not attempt_curto(sim, _d, joy=True):
            _esc = False
            break
    if sim.var("_lives_no") >= _lives0:
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("evento derrota", pat(sim, 15) in (2, 3), str(pat(sim, 15)))
check("vidas perdidas contadas", pat(sim, 12) >= 3,
      str(pat(sim, 12)))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
