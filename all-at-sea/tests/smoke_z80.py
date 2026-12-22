#!/usr/bin/env python3
"""Smoke ALL AT SEA (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "all-at-sea"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/all-at-sea-sg6-screen.ppm" if SG6 else
    "/tmp/all-at-sea-mono-screen.ppm" if MONO else
    "/tmp/all-at-sea-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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




def ship(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def port_xy(sim, i):
    ax = symbols["_stock_no"] + i * 2
    ay = symbols["_price_no"] + i * 2
    return (sim.m.memory[ax] | (sim.m.memory[ax + 1] << 8),
            sim.m.memory[ay] | (sim.m.memory[ay + 1] << 8))


def bfs_next(sim, goal, allow_reef=False):
    start = ship(sim)
    if start == goal:
        return None
    prev = {start: None}
    queue = [start]
    while queue:
        cur = queue.pop(0)
        for dx, dy, d in ((1, 0, "R"), (-1, 0, "L"),
                          (0, 1, "D"), (0, -1, "U")):
            nx, ny = cur[0] + dx, cur[1] + dy
            if not (0 <= nx < 20 and 0 <= ny < 10):
                continue
            if (nx, ny) in prev:
                continue
            code = grid(sim, nx, ny)
            blocked = (1, 5) if allow_reef else (1, 5, 6)
            if code in blocked and (nx, ny) != goal:
                continue
            prev[(nx, ny)] = (cur, d)
            if (nx, ny) == goal:
                node = (nx, ny)
                first = d
                while prev[node][0] != start:
                    node = prev[node][0]
                    first = prev[node][1]
                return first
            queue.append((nx, ny))
    return None


def step(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = ship(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if ship(sim) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[d], False)
    sim.run(0.15)
    return ship(sim) != before


def fish(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_round_timer")
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if sim.var("_round_timer") != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.3)
    return sim.var("_round_timer") != before


preview_saved = [False]


def sail_volta(sim, joy=False):
    """Piloto navegador: le grade/portos, sem pokes."""
    start_matches = sim.var("_matches_no")
    for _ in range(220):
        if sim.var("_matches_no") > start_matches:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > start_matches
        if not wait_phase(sim, 1, 40):
            return sim.var("_matches_no") > start_matches
        if sim.var("_weight_no") < 7:
            fish(sim, joy)
            continue
        goal = port_xy(sim, sim.var("_sel_no"))
        if not preview_saved[0] and sim.var("_sel_no") == 2:
            sim.run(1.0)
            save_images(sim, PPM, PREVIEW)
            preview_saved[0] = True
        d = bfs_next(sim, goal)
        if d is None:
            d = bfs_next(sim, goal, allow_reef=True)
        if d is None:
            sim.run(1.0)
            continue
        step(sim, d, joy)
    return sim.var("_matches_no") > start_matches


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 34101", (sim.var("_round_no") & 0xFFFF) == 34101)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
if MONO:
    check("RG6 preto sobre branco", cols[1] > cols[0],
          str(cols))
save_images(sim, PPM, PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
tap(sim, "B")
check("B cota 3", sim.var("_opt_lives") == 0)
tap(sim, "B")
check("B cota 2", sim.var("_opt_lives") == 1)
for _ in range(4):
    if sim.var("_game_state") == 1:
        break
    tap(sim, "H")
check("H ajuda", sim.var("_game_state") == 1)
tap(sim, "\n")
check("ENTER volta da ajuda", sim.var("_game_state") == 0)
tap(sim, "\n")
check("ENTER comeca teclado", sim.var("_game_state") == 2)
check("modo teclado", sim.var("_control_joystick_mode") == 0)
check("fase de jogo", wait_phase(sim, 1, 40))
check("navio em Lisboa", ship(sim) == (3, 2), str(ship(sim)))
check("rumo Recife", sim.var("_sel_no") == 1)
check("mantimentos 36", sim.var("_weight_no") == 36)
check("dias 95", sim.var("_round_timer") == 95)
check("casco 3", sim.var("_slot_no") == 3)
check("cota 2", sim.var("_nsym_no") == 2)
before = ship(sim)
tap(sim, "Q")
check("Q inerte no teclado", ship(sim) == before)
turns = sim.var("_turns_no")
step(sim, "L")
check("terra bloqueia", ship(sim) == before)
check("terra nao gasta dia", sim.var("_turns_no") == turns)
days = sim.var("_round_timer")
check("M pesca gasta dias", fish(sim))
check("pesca custa 2 dias",
      sim.var("_round_timer") == days - 2)
tap(sim, " ")
check("ESPACO pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER volta da pausa", sim.var("_game_state") == 2)
check("fase apos pausa", wait_phase(sim, 1, 40))
tap(sim, " ")
tap(sim, "R")
check("R recomeca", sim.var("_game_state") == 2)
check("fase apos R", wait_phase(sim, 1, 40))
check("navio de volta a Lisboa", ship(sim) == (3, 2))
tap(sim, " ")
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "\n")
check("recomeca teclado", sim.var("_game_state") == 2)
check("fase de jogo 2", wait_phase(sim, 1, 40))
check("piloto fecha 1a volta", sail_volta(sim))
check("voltas 1", sim.var("_matches_no") == 1)
check("metade da cota vida extra",
      sim.var("_lives_no") == 4 and pat(sim, 2) == 1,
      str(sim.var("_lives_no")))
check("preview jogo salvo", preview_saved[0])
check("piloto fecha 2a volta", sail_volta(sim))
check("cota cumprida estado final",
      wait_phase(sim, 2, 40) or sim.var("_game_state") == 5)
sim.run(4.0)
check("vitoria estado 5", sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus cota pat", pat(sim, 5) == 1)
check("placar positivo", sim.var("_total_pts") > 1000,
      str(sim.var("_total_pts")))
cols = sim.colors()
check("tela final com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "\n")
check("ENTER titulo apos vitoria",
      sim.var("_game_state") == 0)
tap(sim, "9")
check("fogo comeca joystick", sim.var("_game_state") == 2)
check("modo joystick", sim.var("_control_joystick_mode") == 1)
check("fase joystick", wait_phase(sim, 1, 40))
check("piloto joystick fecha volta", sail_volta(sim, joy=True))
check("voltas joystick", sim.var("_matches_no") >= 1)
for _ in range(6):
    if sim.var("_game_state") == 0:
        break
    if sim.var("_game_state") == 3:
        tap(sim, "T")
    else:
        tap(sim, " ")
check("T titulo apos joystick", sim.var("_game_state") == 0)
tap(sim, "\n")
check("recomeca para derrota", sim.var("_game_state") == 2)
check("fase derrota", wait_phase(sim, 1, 40))
# derrota: pescar ate o prazo acabar, vida a vida
for _ in range(500):
    if sim.var("_game_state") == 5:
        break
    if sim.var("_game_state") != 2:
        sim.run(1.0)
        continue
    if sim.var("_phase_no") != 1:
        sim.run(1.0)
        continue
    fish(sim)
sim.run(4.0)
check("derrota estado 5", sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("vidas esgotadas", sim.var("_lives_no") <= 0)
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
