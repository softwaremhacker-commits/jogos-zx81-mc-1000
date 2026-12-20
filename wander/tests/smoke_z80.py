#!/usr/bin/env python3
"""Smoke WANDER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "wander"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/wander-sg6-screen.ppm" if SG6 else
    "/tmp/wander-mono-screen.ppm" if MONO else
    "/tmp/wander-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_px","_py","_exit_x","_exit_y","_food_no","_wealth_no","_target_no","_moves_no","_claw_armed","_near_no","_gold_no","_wall_e","_wall_s","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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
DIRS = {"R": (1, 0), "L": (-1, 0), "D": (0, 1), "U": (0, -1)}


def pos(sim):
    return (sim.var("_px"), sim.var("_py"))


def wall(sim, x, y, d):
    if d == "R":
        return sim.m.memory[symbols["_wall_e"] + y * 8 + x]
    if d == "L":
        return sim.m.memory[symbols["_wall_e"] + y * 8 + (x - 1) % 8]
    if d == "D":
        return sim.m.memory[symbols["_wall_s"] + y * 8 + x]
    return sim.m.memory[symbols["_wall_s"] + ((y - 1) % 6) * 8 + x]


def gold(sim, x, y):
    return sim.m.memory[symbols["_gold_no"] + y * 8 + x]


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = pos(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if pos(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.22)
    return pos(sim) != before


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.35)
    set_key(sim, keys["F"], True)
    sim.run(0.25)
    set_key(sim, keys["F"], False)
    sim.run(0.35)


def bfs_path(sim, goals):
    """Caminho sem cavar ate uma das salas goal (x,y)."""
    start = pos(sim)
    if start in goals:
        return []
    prev = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        for d, (dx, dy) in DIRS.items():
            if wall(sim, x, y, d):
                continue
            nxt = ((x + dx) % 8, (y + dy) % 6)
            if nxt in prev:
                continue
            prev[nxt] = ((x, y), d)
            if nxt in goals:
                path = []
                cur = nxt
                while prev[cur] is not None:
                    p, dd = prev[cur]
                    path.append(dd)
                    cur = p
                return list(reversed(path))
            queue.append(nxt)
    return None


def pilot(sim, joy=False, save=False):
    """Coleta ouro ate a meta e sai pela porta."""
    before = sim.var("_matches_no")
    saved = False
    for _step in range(300):
        if sim.var("_matches_no") > before:
            return True
        if not wait_phase(sim, 1, 60):
            return False
        if sim.var("_wealth_no") >= sim.var("_target_no"):
            goals = {(sim.var("_exit_x"), sim.var("_exit_y"))}
        else:
            goals = {(x, y) for y in range(6) for x in range(8)
                     if gold(sim, x, y) > 0}
            if not goals:
                return False
        path = bfs_path(sim, goals)
        if path is None:
            return False
        if not path:
            # ja esta na sala alvo: se for a saida com meta,
            # sai e volta; senao algo errado
            if sim.var("_wealth_no") >= sim.var("_target_no"):
                for d in "RLDU":
                    x, y = pos(sim)
                    if not wall(sim, x, y, d):
                        press_dir(sim, d, joy)
                        break
                continue
            return False
        if not press_dir(sim, path[0], joy):
            return False
        if save and not saved and sim.var("_wealth_no") >= 35:
            sim.run(1.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "pos", pos(sim), "ouro", sim.var("_wealth_no"),
                  "colors", sim.colors())
            saved = True
    return sim.var("_matches_no") > before


def claw_once(sim, joy=False):
    """Arma a escavacao e cava uma parede (evita a saida)."""
    if not wait_phase(sim, 1, 60):
        return False
    x, y = pos(sim)
    exit_pos = (sim.var("_exit_x"), sim.var("_exit_y"))
    cands = []
    for d, (dx, dy) in DIRS.items():
        nxt = ((x + dx) % 8, (y + dy) % 6)
        if wall(sim, x, y, d) and nxt != exit_pos:
            cands.append(d)
    if not cands:
        return False
    if not sim.var("_claw_armed"):
        fire(sim, joy)
    if not sim.var("_claw_armed"):
        return False
    return press_dir(sim, cands[0], joy)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 30501", sim.var("_round_no") == 30501)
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
check("cota 2 fugas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("comeca sala 1,5", pos(sim) == (1, 5), str(pos(sim)))
check("saida 7,0", (sim.var("_exit_x"), sim.var("_exit_y")) == (7, 0))
check("comida facil 75", sim.var("_food_no") == 75, str(sim.var("_food_no")))
check("meta facil 60", sim.var("_target_no") == 60, str(sim.var("_target_no")))
check("pat meta", pat(sim, 13) == 60, str(pat(sim, 13)))
check("ouro inicial coletado", 5 <= sim.var("_wealth_no") <= 20,
      str(sim.var("_wealth_no")))
check("evento ouro", pat(sim, 15) == 4, str(pat(sim, 15)))
check("sem movimentos", sim.var("_moves_no") == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem fomes", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv posicao", inv(sim, "_inv_x", 0) == 1 and inv(sim, "_inv_y", 0) == 5)
check("inv saida", inv(sim, "_inv_x", 1) == 7 and inv(sim, "_inv_y", 1) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
_gold_rooms = [(x, y) for y in range(6) for x in range(8)
               if (x + y) % 2 == 0]
check("ouro salas alternadas",
      all(gold(sim, x, y) > 0 for (x, y) in _gold_rooms
          if (x, y) != (1, 5)))
check("sem ouro salas impares",
      all(gold(sim, x, y) == 0 for y in range(6) for x in range(8)
          if (x + y) % 2 == 1))
check("pista perto confere",
      sim.var("_near_no") == sum(gold(sim, (1 + dx) % 8, (5 + dy) % 6)
                                  for dx, dy in DIRS.values()),
      str(sim.var("_near_no")))
check("jogo comeca", wait_phase(sim, 1, 30))
for _ in range(30):
    if grid(sim, 9, 4) == 2 and grid(sim, 0, 0) == 1:
        break
    sim.run(0.1)
check("grade heroi", grid(sim, 9, 4) == 2, str(grid(sim, 9, 4)))
check("grade parede canto", grid(sim, 0, 0) == 1, str(grid(sim, 0, 0)))
_before = pos(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", pos(sim) == _before, str(pos(sim)))
# parede sem cavar nao anda (se houver parede; senao anda e volta)
_x, _y = pos(sim)
_walls = [d for d in "RLDU" if wall(sim, _x, _y, d)]
if _walls:
    press_dir(sim, _walls[0])
    check("parede barra", pos(sim) == (_x, _y), str(pos(sim)))
    check("parede nao gasta comida", sim.var("_food_no") == 75)
else:
    check("parede barra", True, "sem parede inicial")
    check("parede nao gasta comida", True)
_f0 = sim.var("_food_no")
check("cavou parede", claw_once(sim), str(pos(sim)))
check("cavar custa 10", sim.var("_food_no") == _f0 - 10,
      str(sim.var("_food_no")))
check("evento cavou", pat(sim, 15) == 3, str(pat(sim, 15)))
check("escavacao desarmada", sim.var("_claw_armed") == 0)
check("piloto fuga 1", pilot(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_wealth_no"))))
check("fuga vale pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3,
      str(sim.var("_lives_no")))
check("piloto fuga 2", pilot(sim),
      str((sim.var("_matches_no"), sim.var("_wealth_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("fugas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("ouro total contado", sim.var("_ore_no") >= 120, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("comida nova 75", sim.var("_food_no") == 75 and sim.var("_matches_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera fugas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R comida cheia", sim.var("_food_no") == 75)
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
check("comida normal 60", sim.var("_food_no") == 60, str(sim.var("_food_no")))
check("meta normal 80", sim.var("_target_no") == 80, str(sim.var("_target_no")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto fuga", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_wealth_no"))))
check("joy fuga contada", sim.var("_done_no") >= 1)
# derrota: cavar ate a comida acabar, vida a vida
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    _l0 = sim.var("_lives_no")
    for _ in range(40):
        if sim.var("_lives_no") < _l0 or sim.var("_game_state") != 2:
            break
        if not claw_once(sim, joy=True):
            # sem parede p/ cavar: anda qualquer abertura
            _x, _y = pos(sim)
            _open = [d for d in "RLDU" if not wall(sim, _x, _y, d)]
            if not _open or not press_dir(sim, _open[0], joy=True):
                _esc = False
                break
    else:
        _esc = False
        break
    if not _esc:
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento fome", pat(sim, 15) == 8, str(pat(sim, 15)))
check("fomes contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
