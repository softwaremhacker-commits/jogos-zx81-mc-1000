#!/usr/bin/env python3
"""Smoke HOPPY (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hoppy"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hoppy-sg6-screen.ppm" if SG6 else
    "/tmp/hoppy-mono-screen.ppm" if MONO else
    "/tmp/hoppy-screen.ppm")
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
for name in ('_game_state', '_score', '_hi_score', '_round_no', '_games', '_frame_no', '_phase_no', '_control_joystick_mode', '_opt_lives', '_opt_speed', '_seconds_no', '_total_pts', '_cursor_x', '_cursor_y', '_done_no', '_matches_no', '_peeks_no', '_turns_no', '_nsym_no', '_lives_no', '_time_left', '_view_left', '_pat', '_inv_on', '_inv_x', '_inv_y', '_last_result', '_ev_char', '_sel_x', '_sel_y', '_ticks', '_move_cool', '_grid', '_weight_no', '_limit_no', '_hung_no', '_sel_no', '_slot_no', '_round_timer', '_spar_state', '_spar_x', '_spar_timer', '_spar_target', '_ore_no', '_ore_price', '_year_no', '_frog_x', '_frog_y', '_scr_no', '_power_no', '_charge_dir', '_key_x', '_key_y', '_key_scr', '_key_on', '_snake_x', '_snake_y', '_snake_dir', '__BSS_END_head'):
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


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def frog(sim):
    return (sim.var("_scr_no"), sim.var("_frog_x"),
            sim.var("_frog_y"))


def terrain(scr, x, y):
    if y == 9:
        v = x + scr
        if v % 8 == 0:
            return 9
        if v % 4 == 0:
            return 3
        return 8
    if y == 8 and (x * 2 + scr) % 5 == 0:
        return 8
    if 1 <= y <= 7 and (x * 3 + y * 5 + scr * 7) % 11 == 0:
        return 1
    return 0


def step_state(state, d):
    scr, x, y = state
    if d == "L":
        x -= 1
    elif d == "R":
        x += 1
    elif d == "U":
        y -= 1
    else:
        y += 1
    while x < 0:
        x += 20
        scr ^= 1
    while x >= 20:
        x -= 20
        scr ^= 1
    while y < 0:
        y += 10
        scr ^= 2
    while y >= 10:
        y -= 10
        scr ^= 2
    return (scr, x, y)


def passable(state):
    return terrain(state[0], state[1], state[2]) not in (1, 8)


def bfs_first(sim, targets):
    start = frog(sim)
    if start in targets:
        return None
    prev = {start: None}
    queue = [start]
    while queue:
        cur = queue.pop(0)
        for d in "LRUD":
            nxt = step_state(cur, d)
            if nxt in prev or not passable(nxt):
                continue
            prev[nxt] = (cur, d)
            if nxt in targets:
                node = nxt
                first = d
                while prev[node] is not None:
                    first = prev[node][1]
                    node = prev[node][0]
                return first
            queue.append(nxt)
    return None


def hop(sim, d, joy=False, power=1):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys[d], True)
    for _it in range(400):
        sim.run(0.03)
        if pat(sim, 13) >= power:
            break
    set_key(sim, keys[d], False)
    for _ in range(80):
        sim.run(0.05)
        if sim.var("_charge_dir") == 0 and pat(sim, 13) == 0:
            break
    sim.run(0.2)


def danger(sim, state):
    scr, x, y = state
    if scr != sim.var("_scr_no"):
        return False
    sx = sim.var("_snake_x")
    sy = sim.var("_snake_y")
    return y == sy and abs(x - sx) <= 1


def pilot(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    saved = False
    for _it in range(400):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if not wait_phase(sim, 1, 60):
            return False
        targets = set()
        for i in range(10):
            if arr(sim, "_key_on", i):
                targets.add((arr(sim, "_key_scr", i),
                             arr(sim, "_key_x", i),
                             arr(sim, "_key_y", i)))
        if not targets:
            sim.run(0.5)
            continue
        d = bfs_first(sim, targets)
        if d is None:
            return False
        nxt = step_state(frog(sim), d)
        if danger(sim, nxt):
            sim.run(0.6)
            continue
        hop(sim, d, joy)
        if save and not saved and sim.var("_weight_no") >= 1:
            sim.run(1.1)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "frog", frog(sim), "colors", sim.colors())
            saved = True
    return sim.var("_matches_no") > before


def fire_tap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    hold(sim, keys["F"], 0.35)
    sim.run(0.6)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 33301",
      (sim.var("_round_no") & 0xFFFF) == 33301)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 lagoas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("sapo inicio", frog(sim) == (0, 2, 7), str(frog(sim)))
check("chaves zero", sim.var("_weight_no") == 0)
check("meta 10 chaves", sim.var("_limit_no") == 10)
check("tempo facil 180", sim.var("_round_timer") == 180,
      str(sim.var("_round_timer")))
check("10 chaves no mapa",
      sum(arr(sim, "_key_on", i) for i in range(10)) == 10)
check("chaves 4 telas",
      set(arr(sim, "_key_scr", i) for i in range(10))
      == {0, 1, 2, 3})
check("cobra tela 0", sim.var("_snake_y") == 2)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv sapo", inv(sim, "_inv_x", 0) == 2
      and inv(sim, "_inv_y", 0) == 7)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = frog(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", frog(sim) == _before,
      str(frog(sim)))
hop(sim, "R", power=3)
check("pulo forca 3", frog(sim) == (0, 5, 7), str(frog(sim)))
for _ in range(40):
    if grid(sim, 5, 7) == 2:
        break
    sim.run(0.05)
check("grade sapo", grid(sim, 5, 7) == 2, str(grid(sim, 5, 7)))
_t0 = sim.var("_round_timer")
fire_tap(sim)
check("teleporte evento", pat(sim, 15) in (6, 4),
      str(pat(sim, 15)))
check("teleporte -10s",
      sim.var("_round_timer") <= _t0 - 9,
      str((_t0, sim.var("_round_timer"))))
check("piloto lagoa 1", pilot(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_weight_no"))))
check("lagoa vale pontos", sim.var("_total_pts") >= 500,
      str(sim.var("_total_pts")))
check("metade vida extra",
      pat(sim, 2) == 1 and sim.var("_lives_no") >= 3,
      str(sim.var("_lives_no")))
check("chaves contadas", sim.var("_ore_no") >= 10)
check("telas visitadas", sim.var("_peeks_no") >= 3,
      str(sim.var("_peeks_no")))
check("piloto lagoa 2", pilot(sim),
      str((sim.var("_matches_no"), sim.var("_weight_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("lagoas contadas", sim.var("_done_no") >= 2,
      str(sim.var("_done_no")))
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
check("bonus da cota", sim.var("_total_pts") >= 1500,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("sapo novo inicio", frog(sim) == (0, 2, 7))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera lagoas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R chaves zero", sim.var("_weight_no") == 0)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 150", sim.var("_round_timer") == 150,
      str(sim.var("_round_timer")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.4)
check("joy piloto lagoa", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_weight_no"))))
check("joy lagoa contada", sim.var("_done_no") >= 1)
_esc = True
for _ in range(240):
    if sim.var("_lives_no") <= 0 or sim.var("_game_state") != 2:
        break
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    fire_tap(sim, joy=True)
else:
    _esc = False
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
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
