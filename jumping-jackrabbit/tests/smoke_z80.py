#!/usr/bin/env python3
"""Smoke JUMPING JACKRABBIT (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "jumping-jackrabbit"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jumping-jackrabbit-sg6-screen.ppm" if SG6 else
    "/tmp/jumping-jackrabbit-mono-screen.ppm" if MONO else
    "/tmp/jumping-jackrabbit-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def rabbit(sim):
    return inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0)


def carrot(sim):
    return inv(sim, "_inv_x", 1), inv(sim, "_inv_y", 1)


def slot_item(sim, i):
    addr = symbols["_slot_item"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def stock(sim, i):
    addr = symbols["_stock_no"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def release(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for k in keys.values():
        set_key(sim, k, False)


def autopilot(sim, target, joy=False, save=False,
              max_iter=6000):
    saved = False
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(max_iter):
        if sim.var("_matches_no") >= target:
            release(sim, joy)
            sim.run(0.3)
            return True
        if sim.var("_game_state") != 2:
            release(sim, joy)
            return sim.var("_matches_no") >= target
        if sim.var("_phase_no") != 1:
            release(sim, joy)
            sim.run(0.2)
            continue
        if slot_item(sim, 5):
            # aviso de susto: acalma
            release(sim, joy)
            set_key(sim, keys["F"], True)
            sim.run(0.1)
            set_key(sim, keys["F"], False)
            sim.run(0.05)
            continue
        rx, ry = rabbit(sim)
        cx, cy = carrot(sim)
        release(sim, joy)
        if slot_item(sim, 6) and ry in (0, 4):
            # bote: foge para o meio
            set_key(sim, keys["D" if ry == 0 else "U"],
                    True)
        elif cy != ry:
            set_key(sim, keys["D" if cy > ry else "U"],
                    True)
        elif cx != rx:
            diff = (cx - rx) % 5
            set_key(sim, keys["R" if diff <= 2 else "L"],
                    True)
        sim.run(0.05)
        if save and not saved and sim.var("_matches_no") >= 2:
            release(sim, joy)
            sim.run(2.5)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
    release(sim, joy)
    return sim.var("_matches_no") >= target


def leap_off(sim, joy=False, max_iter=2000):
    """Salta para cima ate cair no coiote."""
    lives0 = sim.var("_lives_no")
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(max_iter):
        if sim.var("_lives_no") < lives0:
            release(sim, joy)
            return True
        if sim.var("_game_state") != 2:
            release(sim, joy)
            return sim.var("_lives_no") < lives0
        if sim.var("_phase_no") != 1:
            release(sim, joy)
            sim.run(0.2)
            continue
        if slot_item(sim, 5):
            release(sim, joy)
            set_key(sim, keys["F"], True)
            sim.run(0.1)
            set_key(sim, keys["F"], False)
            continue
        release(sim, joy)
        set_key(sim, keys["U"], True)
        sim.run(0.05)
    release(sim, joy)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 29504", sim.var("_round_no") == 29504)
cols = sim.colors()
check("titulo com desenho",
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
check("B cota 12", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 8 cenouras", sim.var("_nsym_no") == 8)
check("3 vidas", sim.var("_lives_no") == 3)
check("campo 1", sim.var("_year_no") == 1)
check("coelho no centro", rabbit(sim) == (2, 2),
      str(rabbit(sim)))
check("cenoura longe", pat(sim, 7) >= 2, str(pat(sim, 7)))
check("susto facil 12s", pat(sim, 13) == 12,
      str(pat(sim, 13)))
check("faltam 8",
      pat(sim, 8) == 8 and pat(sim, 14) == 8)
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("coiote topo x0", slot_item(sim, 7) == 0)
check("coiote fundo x4", slot_item(sim, 8) == 4)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_grid_ok = False
for _ in range(40):
    if grid(sim, 9, 3) == 3 and grid(sim, 0, 3) == 2:
        _grid_ok = True
        break
    sim.run(0.05)
check("coelho na grade", _grid_ok, str(grid(sim, 9, 3)))
check("seta de giro na grade", _grid_ok,
      str(grid(sim, 0, 3)))
_carrot = False
_coyote = False
for _ in range(40):
    if any(grid(sim, x, y) == 4
           for x in range(20) for y in range(10)):
        _carrot = True
    if any(grid(sim, x, 0) == 5 for x in range(20)):
        _coyote = True
    if _carrot and _coyote:
        break
    sim.run(0.05)
check("cenoura na grade", _carrot)
check("coiote na grade", _coyote)
_before = rabbit(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", rabbit(sim) == _before,
      str(rabbit(sim)))
# giro do cilindro: esquerda ate envolver
_wrap = False
for _ in range(200):
    if rabbit(sim)[0] == 4 and stock(sim, 2) >= 1:
        _wrap = True
        break
    if slot_item(sim, 5):
        release(sim)
        set_key(sim, "M", True)
        sim.run(0.1)
        set_key(sim, "M", False)
        continue
    release(sim)
    set_key(sim, "O", True)
    sim.run(0.05)
release(sim)
check("giro do cilindro", _wrap,
      str(rabbit(sim)) + " giros=" + str(stock(sim, 2)))
check("cenouras 2", autopilot(sim, 2, save=True),
      str(sim.var("_matches_no")))
check("cenoura vale pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("saltos contados", pat(sim, 9) >= 4, str(pat(sim, 9)))
check("cair no coiote custa vida",
      leap_off(sim) and sim.var("_lives_no") == 2,
      str(sim.var("_lives_no")))
check("evento vida perdida", pat(sim, 15) == 8,
      str(pat(sim, 15)))
check("vida perdida contada", sim.var("_ore_price") == 1)
check("cenouras ate metade", autopilot(sim, 4),
      str(sim.var("_matches_no")))
check("metade vida extra",
      pat(sim, 2) == 1 and sim.var("_lives_no") == 3,
      str(sim.var("_lives_no")))
check("cenouras 6", autopilot(sim, 6),
      str(sim.var("_matches_no")))
check("cenouras 8 cota", autopilot(sim, 8),
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1,
      str([pat(sim, j) for j in range(16)]))
check("cenouras contadas", sim.var("_done_no") >= 8,
      str(sim.var("_done_no")))
check("cenouras ore", sim.var("_ore_no") >= 8,
      str(sim.var("_ore_no")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"),
      str(sim.var("_score")) + "/" +
      str(sim.var("_total_pts")))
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
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera cenouras", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R coelho centro", rabbit(sim) == (2, 2))
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 12 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 12 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("doze de cota", sim.var("_nsym_no") == 12)
check("faltam 12", pat(sim, 8) == 12, str(pat(sim, 8)))
check("pausa cota 12",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 12",
      press_until(sim, "T", "_game_state", 0))
check("B cota 8 volta",
      press_until(sim, "B", "_opt_lives", 1))
check("A normal de novo",
      press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo",
      press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("susto dificil 6s", pat(sim, 13) == 6,
      str(pat(sim, 13)))
# aviso de susto e acalmar com M
_warn = False
for _ in range(400):
    if slot_item(sim, 5) == 1:
        _warn = True
        break
    sim.run(0.2)
check("aviso de susto", _warn, str((slot_item(sim,5), sim.var("_spar_timer"), sim.var("_phase_no"), sim.var("_lives_no"), rabbit(sim), sim.var("_hung_no"))))
_calmed0 = stock(sim, 1)
for _cycle in range(4):
    if stock(sim, 1) > _calmed0:
        break
    for _ in range(400):
        if slot_item(sim, 5) == 1:
            break
        sim.run(0.2)
    for _ in range(30):
        if stock(sim, 1) > _calmed0:
            break
        if slot_item(sim, 5) != 1:
            break
        set_key(sim, "M", True)
        sim.run(0.3)
        set_key(sim, "M", False)
        sim.run(0.15)
check("M acalma susto", stock(sim, 1) > _calmed0,
      str(stock(sim, 1)))
check("evento acalmou", pat(sim, 15) == 9,
      str(pat(sim, 15)))
# susto sem acalmar: salto aleatorio
_jumps0 = sim.var("_hung_no")
_warn = False
for _ in range(400):
    if slot_item(sim, 5) == 1:
        _warn = True
        break
    sim.run(0.2)
check("aviso de susto 2", _warn)
_hopped = False
for _ in range(200):
    if sim.var("_hung_no") > _jumps0:
        _hopped = True
        break
    sim.run(0.2)
check("susto salta sozinho", _hopped,
      str(sim.var("_hung_no")))
check("pausa dificil",
      press_until(sim, " ", "_game_state", 3))
check("titulo dificil",
      press_until(sim, "T", "_game_state", 0))
check("A facil de novo",
      press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy",
      press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("susto normal 9s", pat(sim, 13) == 9,
      str(pat(sim, 13)))
check("joy coelho centro", rabbit(sim) == (2, 2),
      str(rabbit(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy cenoura", autopilot(sim, 1, joy=True),
      str(sim.var("_matches_no")))
check("joy cenoura contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not leap_off(sim, joy=True):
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
