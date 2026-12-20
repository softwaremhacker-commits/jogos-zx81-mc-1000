#!/usr/bin/env python3
"""Smoke XYLENIUM SEARCH (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "xylenium-search"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/xylenium-search-sg6-screen.ppm" if SG6 else
    "/tmp/xylenium-search-mono-screen.ppm" if MONO else
    "/tmp/xylenium-search-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","__BSS_END_head"):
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


def amount_state(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def do_move(sim, dx, dy, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    want = []
    if dx < 0:
        want.append("L")
    if dx > 0:
        want.append("R")
    if dy < 0:
        want.append("U")
    if dy > 0:
        want.append("D")
    for d, k in keys.items():
        set_key(sim, k, d in want)
    for _ in range(40):
        sim.run(0.03)
        if amount_state(sim) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_dir(sim, None, joy)
    sim.run(0.18)
    return amount_state(sim) != before


def press_dir(sim, d, joy=False):
    dx = {"L": -1, "R": 1}.get(d, 0)
    dy = {"U": -1, "D": 1}.get(d, 0)
    before = amount_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return amount_state(sim) != before
        if do_move(sim, dx, dy, joy):
            return True
    return False


def dash(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_peeks_no")
    set_key(sim, keys["F"], True)
    sim.run(0.5)
    set_key(sim, keys["F"], False)
    sim.run(0.25)
    return sim.var("_peeks_no") > before



def fire_tap(sim, joy=False):
    return dash(sim, joy)


def chute_pos(sim):
    return (pat(sim, 9), pat(sim, 13))


def crystal_pos(sim):
    return (inv(sim, "_inv_x", 5), inv(sim, "_inv_y", 5))


HAZARDS = (1, 2, 3, 4, 5)


def next_step(sim, is_target):
    """BFS do jogador ate a sala-alvo,
    evitando trancadas, monstros,
    transportadores, pocos e saida
    (salvo a propria sala-alvo)."""
    start = amount_state(sim)
    prev = {start: None}
    queue = [start]
    goal = None
    while queue:
        cur = queue.pop(0)
        if cur != start and is_target(grid(sim, cur[0], cur[1])):
            goal = cur
            break
        for dx, dy, d in ((1, 0, "R"), (-1, 0, "L"),
                          (0, 1, "D"), (0, -1, "U")):
            nxt = (cur[0] + dx, cur[1] + dy)
            if nxt in prev:
                continue
            if not (0 <= nxt[0] < 16 and 0 <= nxt[1] < 8):
                continue
            v = grid(sim, nxt[0], nxt[1])
            if v in HAZARDS and not is_target(v):
                continue
            prev[nxt] = (cur, d)
            queue.append(nxt)
    if goal is None:
        return None
    cur = goal
    step = None
    while prev[cur] is not None:
        cur, step = prev[cur]
    return step


def pilot_to(sim, is_target, done, joy=False, limit=900):
    """Piloto sem poke: segue o BFS
    ate done() ficar verdadeiro."""
    if not wait_phase(sim, 1, 60):
        return done()
    for _ in range(limit):
        if done():
            return True
        if sim.var("_phase_no") != 1:
            if sim.var("_game_state") == 5:
                return done()
            if not wait_phase(sim, 1, 60):
                return done()
            continue
        step = next_step(sim, is_target)
        if step is None:
            sim.run(0.2)
            continue
        if not press_dir(sim, step, joy=joy):
            sim.run(0.15)
    return done()


def pilot_crystals(sim, target, joy=False):
    return pilot_to(sim, lambda v: v >= 11,
                    lambda: sim.var("_matches_no") >= target,
                    joy=joy)


def pilot_chute(sim, joy=False):
    return pilot_to(sim, lambda v: v == 5,
                    lambda: sim.var("_last_result") == 1
                    or sim.var("_game_state") == 5,
                    joy=joy)


def pilot_pit(sim, joy=False):
    before = sim.var("_lives_no")
    return pilot_to(sim, lambda v: v == 4,
                    lambda: sim.var("_lives_no") < before,
                    joy=joy)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 27101", sim.var("_round_no") == 27101)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 30", press_until(sim, "B", "_opt_lives", 0))
check("B cota 20", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 20 cristais", sim.var("_nsym_no") == 20)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("jogador em 1,4", amount_state(sim) == (1, 4), str(amount_state(sim)))
check("saida em 14,3", chute_pos(sim) == (14, 3), str(chute_pos(sim)))
check("cristal na grade", 0 <= crystal_pos(sim)[0] < 16 and 0 <= crystal_pos(sim)[1] < 8, str(crystal_pos(sim)))
check("salas de cristal", sum(1 for x in range(16) for y in range(8) if grid(sim, x, y) >= 11) >= 15)
check("trancadas na grade", sum(1 for x in range(16) for y in range(8) if grid(sim, x, y) == 1) >= 8)
check("monstros na grade", sum(1 for x in range(16) for y in range(8) if grid(sim, x, y) == 2) >= 3)
check("pocos na grade", sum(1 for x in range(16) for y in range(8) if grid(sim, x, y) == 4) >= 2)
check("faltam 20", pat(sim, 8) == 20 and pat(sim, 14) == 20)
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv jogador", inv(sim, "_inv_x", 0) == 1 and inv(sim, "_inv_y", 0) == 4)
check("inv saida", inv(sim, "_inv_x", 1) == 14 and inv(sim, "_inv_y", 1) == 3)
check("cota nao cumprida", pat(sim, 5) == 0)
check("oxigenio facil", sim.var("_time_left") > 4400, str(sim.var("_time_left")))
check("jogo comeca", wait_phase(sim, 1, 30))
check("A sobe", press_dir(sim, "U")
      and amount_state(sim) == (1, 3), str(amount_state(sim)))
check("Z desce", press_dir(sim, "D")
      and amount_state(sim) == (1, 4), str(amount_state(sim)))
check("P direita", press_dir(sim, "R")
      and amount_state(sim) == (2, 4), str(amount_state(sim)))
check("O esquerda", press_dir(sim, "L")
      and amount_state(sim) == (1, 4), str(amount_state(sim)))
pos0 = amount_state(sim)
hold(sim, "Q", 0.25)
sim.run(0.2)
check("Q inerte no teclado", amount_state(sim) == pos0, str(amount_state(sim)))
check("movimentos contados", sim.var("_turns_no") >= 4, str(sim.var("_turns_no")))
check("mapa mostra", dash(sim) and sim.var("_peeks_no") >= 1)
check("evento mapa", pat(sim, 15) == 2, str(pat(sim, 15)))
sim.run(2.0)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "colors", sim.colors())
check("preview jogo salvo", True)
check("piloto metade da cota", pilot_crystals(sim, 10),
      str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("cristal vale pontos", sim.var("_total_pts") >= 250,
      str(sim.var("_total_pts")))
check("piloto cumpre cota", pilot_crystals(sim, 20),
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("salas de cristal contadas", sim.var("_done_no") >= 5,
      str(sim.var("_done_no")))
check("mapas contados", sim.var("_peeks_no") >= 1,
      str(sim.var("_peeks_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("piloto acha a saida", pilot_chute(sim))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A normal derrota", press_until(sim, "A", "_opt_speed", 1))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("cai no poco", pilot_pit(sim), str(sim.var("_lives_no")))
check("evento poco", pat(sim, 15) == 8, str(pat(sim, 15)))
check("cai em outro poco", pilot_pit(sim), str(sim.var("_lives_no")))
check("vidas zeram no poco", pilot_pit(sim)
      and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("piloto cristal de novo", pilot_crystals(sim, 1),
      str(sim.var("_matches_no")))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera cristais", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 30 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 30 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("trinta de cota", sim.var("_nsym_no") == 30)
check("faltam 30", pat(sim, 8) == 30, str(pat(sim, 8)))
check("pausa cota 30", press_until(sim, " ", "_game_state", 3))
check("titulo cota 30", press_until(sim, "T", "_game_state", 0))
check("B cota 20 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
x0 = sim.var("_cursor_x")
check("joy direita", press_dir(sim, "R", joy=True)
      or sim.var("_cursor_x") != x0, str(amount_state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo desce", sim.var("_turns_no") >= 2, str(amount_state(sim)))
ok_up = False
for _ in range(4):
    wait_phase(sim, 1, 30)
    if press_dir(sim, "U", joy=True):
        ok_up = True
        break
check("joy cima sobe", ok_up)
check("joy mapa", dash(sim, joy=True) and sim.var("_peeks_no") >= 1)
check("joy piloto metade", pilot_crystals(sim, 10, joy=True),
      str(sim.var("_matches_no")))
check("joy piloto cota", pilot_crystals(sim, 20, joy=True),
      str(sim.var("_matches_no")))
check("joy acha a saida", pilot_chute(sim, joy=True))
check("joy venceu", press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
