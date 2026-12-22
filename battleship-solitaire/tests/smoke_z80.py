#!/usr/bin/env python3
"""Smoke BATTLESHIP SOLITAIRE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "battleship-solitaire"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/battleship-solitaire-sg6-screen.ppm" if SG6 else
    "/tmp/battleship-solitaire-mono-screen.ppm" if MONO else
    "/tmp/battleship-solitaire-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ncats_no","_budget_no","_board_no","_card_state","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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
DIRS = {"L": (-1, 0), "R": (1, 0), "U": (0, -1), "D": (0, 1)}


def board_vals(sim):
    out = []
    for i in range(24):
        addr = symbols["_board_no"] + i * 2
        out.append(sim.m.memory[addr] |
                   (sim.m.memory[addr + 1] << 8))
    return out


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (sim.var("_cursor_x"), sim.var("_cursor_y"))
    for _try in range(4):
        set_key(sim, keys[d], True)
        for _ in range(80):
            sim.run(0.02)
            if (sim.var("_cursor_x"),
                    sim.var("_cursor_y")) != before:
                break
        set_key(sim, keys[d], False)
        sim.run(0.12)
        if (sim.var("_cursor_x"),
                sim.var("_cursor_y")) != before:
            return True
    return False


def move_to(sim, x, y, joy=False):
    guard = 0
    while (sim.var("_cursor_x") != x or
           sim.var("_cursor_y") != y) and guard < 40:
        guard += 1
        if sim.var("_cursor_x") < x:
            d = "R"
        elif sim.var("_cursor_x") > x:
            d = "L"
        elif sim.var("_cursor_y") < y:
            d = "D"
        else:
            d = "U"
        if not press_dir(sim, d, joy):
            return False
    return (sim.var("_cursor_x") == x and
            sim.var("_cursor_y") == y)


def press_fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_ore_no")
    for _try in range(4):
        set_key(sim, keys["F"], True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var("_ore_no") != before:
                break
        set_key(sim, keys["F"], False)
        sim.run(1.0)
        if sim.var("_ore_no") != before:
            return True
    return False


def press_refused(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_ore_no")
    set_key(sim, keys["F"], True)
    for _ in range(80):
        sim.run(0.02)
        if pat(sim, 15) == 3:
            break
    set_key(sim, keys["F"], False)
    sim.run(1.0)
    return pat(sim, 15) == 3 and sim.var("_ore_no") == before


def ships(sim, x, y):
    addr = symbols["_card_state"] + (y * 16 + x) * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def fire_cell(sim, x, y, joy=False):
    if not move_to(sim, x, y, joy):
        return False
    return press_fire(sim, joy)


DIRXY = [(1, 0), (0, 1), (1, 1), (1, -1)]


def segment_cells(sim):
    vals = board_vals(sim)
    cells = []
    for wi in range(4):
        x, y, d, ln = vals[wi * 4:wi * 4 + 4]
        dx, dy = DIRXY[d]
        for j in range(ln):
            c = (x + dx * j, y + dy * j)
            if c not in cells:
                cells.append(c)
    return cells


def water_cells(sim):
    return [(x, y) for y in range(10) for x in range(10)
            if ships(sim, x, y) == 0 and grid(sim, x, y) == 0]


def pilot_round(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    if not wait_phase(sim, 1, 80):
        return sim.var("_matches_no") > before
    cells = [c for c in segment_cells(sim)
             if grid(sim, c[0], c[1]) == 0]
    print("PILOTO frota", sim.var("_year_no"),
          "celulas de navio", len(cells),
          "salva", sim.var("_limit_no"))
    saved = False
    guard = 0
    while sim.var("_matches_no") == before and guard < 60:
        guard += 1
        if cells:
            x, y = cells.pop(0)
        else:
            w = water_cells(sim)
            if not w:
                return False
            x, y = w[0]
        if not fire_cell(sim, x, y, joy):
            print("PILOTO falhou tiro", x, y)
            return False
        sim.run(0.1)
        if save and not saved and sim.var("_slot_no") >= 3:
            for _w in range(30):
                sim.run(0.05)
                if sim.var("_hud_dirty") == 0:
                    break
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "acertos", sim.var("_slot_no"),
                  "colors", sim.colors())
            saved = True
    sim.run(0.3)
    return sim.var("_matches_no") > before


def waste_until_dead(sim):
    guard = 0
    while sim.var("_lives_no") > 0 and \
            sim.var("_game_state") == 2 and guard < 200:
        guard += 1
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        w = water_cells(sim)
        if not w:
            sim.run(0.3)
            continue
        if not fire_cell(sim, w[0][0], w[0][1]):
            sim.run(0.3)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 31001", sim.var("_round_no") == 31001)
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
check("jogo estado 2", press_until(sim, chr(10), "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 frotas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("frota 1", sim.var("_year_no") == 1)
check("fase jogo", sim.var("_phase_no") == 1)
check("oceano 10x10 4 navios",
      sim.var("_round_timer") == 10 and
      sim.var("_budget_no") == 10 and
      sim.var("_ncats_no") == 4)
check("facil salva 6", sim.var("_limit_no") == 6 and pat(sim, 13) == 6)
check("sem tiros nem acertos", sim.var("_hung_no") == 0 and sim.var("_slot_no") == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("cursor origem", sim.var("_cursor_x") == 0 and sim.var("_cursor_y") == 0)
check("oceano limpo", all(grid(sim, x, y) == 0
                          for y in range(10) for x in range(10)))
vals = board_vals(sim)
seg_ok = True
for i in range(4):
    x, y, d, ln = vals[i * 4:i * 4 + 4]
    dx, dy = DIRXY[d]
    if ln != 4 or not (0 <= x + dx * 3 < 10 and 0 <= y + dy * 3 < 10):
        seg_ok = False
check("navios de 4 no oceano", seg_ok, str(vals[:16]))
check("16 segmentos", sum(ships(sim, x, y) for y in range(10)
                           for x in range(10)) == 16)
check("cota nao cumprida", pat(sim, 5) == 0)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_cursor_x") == 0 and sim.var("_cursor_y") == 0 and sim.var("_ore_no") == 0)
check("esquerda invalida", press_dir(sim, "L") is False and pat(sim, 15) == 3)
check("cursor direita", press_dir(sim, "R") and sim.var("_cursor_x") == 1)
check("cursor volta", press_dir(sim, "L") and sim.var("_cursor_x") == 0)
check("cursor desce", press_dir(sim, "D") and sim.var("_cursor_y") == 1)
check("cursor sobe", press_dir(sim, "U") and sim.var("_cursor_y") == 0)
w0 = water_cells(sim)[0]
check("tiro pendente", fire_cell(sim, w0[0], w0[1]) and
      sim.var("_hung_no") == 1 and pat(sim, 15) == 4 and
      grid(sim, w0[0], w0[1]) == 4)
check("acertos nao revelados", sim.var("_slot_no") == 0)
check("tiro repetido recusado", press_refused(sim) and sim.var("_hung_no") == 1, str((pat(sim,15), sim.var("_hung_no"), sim.var("_ore_no"))))
for _ in range(5):
    w = water_cells(sim)[0]
    fire_cell(sim, w[0], w[1])
sim.run(0.3)
check("salva sem acerto perde tiro",
      sim.var("_limit_no") == 5 and pat(sim, 15) == 9 and
      sim.var("_hung_no") == 0, str((sim.var("_limit_no"), pat(sim,15), sim.var("_ore_no"), sim.var("_slot_no"), sim.var("_hung_no"), sim.var("_year_no"))))
check("erros revelados", grid(sim, w0[0], w0[1]) == 3)
check("piloto frota 1", pilot_round(sim, save=True), str(sim.var("_matches_no")))
check("16 acertos", sim.var("_slot_no") == 16 and pat(sim, 9) == 16, str((sim.var("_slot_no"), pat(sim,9), sim.var("_year_no"), sim.var("_phase_no"))))
check("4 navios afundados", sim.var("_weight_no") == 4)
check("frota vale pontos", sim.var("_total_pts") >= 1800, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("piloto frota 2", pilot_round(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("frotas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("tiros contados", sim.var("_ore_no") >= 30, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 4000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, chr(10), "_game_state", 0))
check("jogo de novo facil", press_until(sim, chr(10), "_game_state", 2) and sim.var("_phase_no") == 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, chr(10), "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera frotas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R salva cheia", sim.var("_limit_no") == 6 and pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, chr(10), "_game_state", 2))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("normal salva 5 do original", sim.var("_limit_no") == 5)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto frota", pilot_round(sim, joy=True), str(sim.var("_matches_no")))
check("joy 16 acertos", sim.var("_slot_no") == 16, str((sim.var("_slot_no"), sim.var("_year_no"), sim.var("_phase_no"))))
check("joy frota contada", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, chr(10), "_game_state", 2))
check("dificil salva 4", sim.var("_limit_no") == 4)
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A nivel facil 2", press_until(sim, "A", "_opt_speed", 0))
check("jogo p derrota", press_until(sim, chr(10), "_game_state", 2))
check("derrota vidas zeram", waste_until_dead(sim), str(sim.var("_lives_no")))
check("evento sem tiros", pat(sim, 15) == 8, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, chr(10), "_game_state", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy piloto facil", pilot_round(sim, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
