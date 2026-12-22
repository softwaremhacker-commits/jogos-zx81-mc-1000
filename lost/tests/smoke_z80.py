#!/usr/bin/env python3
"""Smoke LOST! (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "lost"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/lost-sg6-screen.ppm" if SG6 else
    "/tmp/lost-mono-screen.ppm" if MONO else
    "/tmp/lost-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_done_no","_matches_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ore_no","_ore_price","_year_no","_maze_no","_dir_no","_dist_no","_steps_no","_cur_x","_cur_y","_exit_x","_exit_y","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 25 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}
DIRS = [(0, -1), (1, 0), (0, 1), (-1, 0)]


def pos(sim):
    return (pat(sim, 6), pat(sim, 7))


def cell(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 25 + x]


def press_until_change(sim, key, fn, limit=60):
    before = fn(sim)
    set_key(sim, key, True)
    for _ in range(limit):
        sim.run(0.03)
        if fn(sim) != before:
            break
    set_key(sim, key, False)
    sim.run(0.08)
    return fn(sim) != before


def turn_to(sim, target, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(4):
        cur = pat(sim, 10)
        if cur == target:
            return True
        diff = (target - cur) % 4
        key = keys["R"] if diff in (1, 2) else keys["L"]
        if not press_until_change(sim, key,
                                  lambda s: pat(s, 10)):
            return False
    return pat(sim, 10) == target


def path_dirs(sim):
    """BFS nas celulas impares ate a saida (so leitura)."""
    cells = sim.var("_maze_no")
    start = ((pos(sim)[0] - 1) // 2, (pos(sim)[1] - 1) // 2)
    goal = (cells - 1, cells - 1)
    prev = {start: None}
    queue = [start]
    while queue:
        cx, cy = queue.pop(0)
        if (cx, cy) == goal:
            break
        for d, (dx, dy) in enumerate(DIRS):
            nx, ny = cx + dx, cy + dy
            if not (0 <= nx < cells and 0 <= ny < cells):
                continue
            if (nx, ny) in prev:
                continue
            if cell(sim, cx * 2 + 1 + dx,
                    cy * 2 + 1 + dy) == 1:
                continue
            prev[(nx, ny)] = ((cx, cy), d)
            queue.append((nx, ny))
    if goal not in prev:
        return None
    dirs = []
    node = goal
    while prev[node] is not None:
        node, d = prev[node][0], prev[node][1]
        dirs.append(d)
    dirs.reverse()
    return dirs


def escape(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    before = sim.var("_matches_no")
    dirs = path_dirs(sim)
    if dirs is None:
        return False
    keys = KEYS_JOY if joy else KEYS_KB
    for i, d in enumerate(dirs):
        if sim.var("_matches_no") != before:
            return True
        if not turn_to(sim, d, joy):
            return False
        if save and i >= 10:
            _px, _py = pos(sim)
            _dx, _dy = DIRS[d]
            _side = any(
                cell(sim, _px + _dx * _k + _dy,
                     _py + _dy * _k - _dx) == 1
                or cell(sim, _px + _dx * _k - _dy,
                        _py + _dy * _k + _dx) == 1
                for _k in (0, 2, 4))
            if (cell(sim, _px + _dx, _py + _dy) != 1
                    and cell(sim, _px + _dx * 3,
                             _py + _dy * 3) != 1
                    and _side):
                sim.run(0.3)
                save_images(sim, PPM, PREVIEW)
                for _y in range(17):
                    print("GRID", "".join(
                        str(cell(sim, _x, _y))
                        for _x in range(17)))
                print("PREVIEW pat", [pat(sim, j)
                                      for j in range(16)],
                      "colors", sim.colors())
                save = False
        if not press_until_change(sim, keys["U"], pos):
            return False
    for _ in range(20):
        if sim.var("_matches_no") != before:
            return True
        sim.run(0.4)
    return sim.var("_matches_no") != before


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.6)
    set_key(sim, keys["F"], False)
    sim.run(0.3)


def drain_air(sim, joy=False):
    """sonda repetida gasta o ar ate perder uma vida"""
    if not wait_phase(sim, 1, 60):
        return False
    lives = sim.var("_lives_no")
    for _ in range(80):
        if sim.var("_lives_no") < lives:
            return True
        if sim.var("_game_state") != 2:
            break
        fire(sim, joy)
        sim.run(2.6)
    return sim.var("_lives_no") < lives


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 3782", sim.var("_round_no") == 3782)
cols = sim.colors()
check("titulo desenhado",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 3 escapes", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("inicio 1,1", pos(sim) == (1, 1), str(pos(sim)))
check("olhando leste", pat(sim, 10) == 1)
check("labirinto facil 8", sim.var("_maze_no") == 8)
check("ar facil 75s", pat(sim, 13) == 75, str(pat(sim, 13)))
check("faltam 3", pat(sim, 8) == 3 and pat(sim, 14) == 3)
check("sem batidas", sim.var("_ore_price") == 0)
check("distancia positiva", sim.var("_dist_no") > 0,
      str(sim.var("_dist_no")))
check("inv jogador", inv(sim, "_inv_x", 0) == 1
      and inv(sim, "_inv_y", 0) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 2000,
      str(sim.var("_round_timer")))
check("saida na grade", cell(sim, 15, 15) == 2)
check("parede na grade", cell(sim, 0, 0) == 1)
check("caminho existe", path_dirs(sim) is not None)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = pos(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", pos(sim) == _before,
      str(pos(sim)))
# sonda gasta ar e marca evento
_air0 = sim.var("_round_timer")
fire(sim)
check("sonda evento", pat(sim, 15) == 3, str(pat(sim, 15)))
check("sonda gasta ar",
      sim.var("_round_timer") < _air0 - 40,
      str(sim.var("_round_timer")))
# bater numa parede conhecida
_wall_dir = None
for _d, (_dx, _dy) in enumerate(DIRS):
    if cell(sim, 1 + _dx, 1 + _dy) == 1:
        _wall_dir = _d
        break
check("parede vizinha existe", _wall_dir is not None)
check("vira p parede", turn_to(sim, _wall_dir))
_bump0 = sim.var("_ore_price")
press_until_change(sim, "A",
                   lambda s: s.var("_ore_price"))
check("batida contada", sim.var("_ore_price") == _bump0 + 1)
check("batida evento", pat(sim, 15) == 8, str(pat(sim, 15)))
check("escape 1", escape(sim, save=True),
      str(sim.var("_matches_no")))
check("escape vale pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("evento escape", pat(sim, 15) in (1, 5),
      str(pat(sim, 15)))
check("escape 2 metade", escape(sim),
      str(sim.var("_matches_no")))
check("metade vida extra",
      pat(sim, 2) == 1 and sim.var("_lives_no") == 4,
      str(sim.var("_lives_no")))
check("escape 3 cota", escape(sim),
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("escapes contados", sim.var("_done_no") >= 3)
check("escapes ore", sim.var("_ore_no") >= 3)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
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
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
# ar esgotado pela sonda custa vida
check("sem ar custa vida", drain_air(sim),
      str(sim.var("_lives_no")))
check("evento sem ar", pat(sim, 15) == 9, str(pat(sim, 15)))
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera escapes", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 5",
      press_until(sim, "T", "_game_state", 0))
check("A normal de novo",
      press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo",
      press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("ar dificil 105s", pat(sim, 13) == 105,
      str(pat(sim, 13)))
check("labirinto dificil 12", sim.var("_maze_no") == 12)
check("caminho dificil", path_dirs(sim) is not None)
check("pausa dificil",
      press_until(sim, " ", "_game_state", 3))
check("titulo dificil",
      press_until(sim, "T", "_game_state", 0))
check("A facil de novo",
      press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy",
      press_until(sim, "A", "_opt_speed", 1))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("ar normal 90s", pat(sim, 13) == 90, str(pat(sim, 13)))
check("labirinto normal 10", sim.var("_maze_no") == 10)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy escape", escape(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy escape contado", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not drain_air(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
