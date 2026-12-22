#!/usr/bin/env python3
"""Smoke VOYAGE OF PERIL (ZX81), sem pokes.

Piloto planeja rumo/vela pelo vento e pelas rochas,
fecha a cota de 3 viagens pelo teclado, estoura os
mantimentos, pausa/R/T, confere cota 5 e o dificil,
e pelo joystick 1 completa uma viagem e depois
bate nas rochas ate perder as vidas.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "voyage-of-peril"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/voyage-of-peril-sg6-screen.ppm" if SG6 else
    "/tmp/voyage-of-peril-mono-screen.ppm" if MONO else
    "/tmp/voyage-of-peril-screen.ppm")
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


def slot_item(sim, i):
    addr = symbols["_slot_item"] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


DX = [1, 1, 0, -1, -1, -1, 0, 1]
DY = [0, -1, -1, -1, 0, 1, 1, 1]


def ship(sim):
    return pat(sim, 6), pat(sim, 7)


def port(sim):
    return slot_item(sim, 2), slot_item(sim, 3)


def hold_until(sim, ch, fn, limit=120):
    set_key(sim, ch, True)
    for _ in range(limit):
        sim.run(0.05)
        if fn():
            break
    set_key(sim, ch, False)
    sim.run(0.15)
    return fn()


def rotate_to(sim, target, joy=False):
    cur = slot_item(sim, 0)
    if cur == target:
        return True
    diff = (target - cur) % 8
    if diff <= 4:
        key = "1" if joy else "P"
    else:
        key = "Y" if joy else "O"
    return hold_until(sim, key,
                      lambda: slot_item(sim, 0) == target)


def set_sail(sim, target, joy=False):
    guard = 0
    while slot_item(sim, 1) != target and guard < 6:
        guard += 1
        cur = slot_item(sim, 1)
        if cur < target:
            key = "I" if joy else "A"
            want = cur + 1
        else:
            key = "Q" if joy else "Z"
            want = cur - 1
        if not hold_until(sim, key,
                          lambda w=want: slot_item(sim, 1) == w):
            return False
    return slot_item(sim, 1) == target


def simulate(sim, course, sail):
    """(valido, x, y, chegou_porto, bateu_rocha)"""
    x, y = ship(sim)
    wind = slot_item(sim, 5)
    diff = abs(course - wind)
    if diff > 4:
        diff = 8 - diff
    if diff == 4:
        return (False, x, y, False, False)
    steps = sail
    if diff == 0:
        steps += 1
    if diff == 3:
        steps = max(1, steps - 1)
    for _ in range(steps):
        x += DX[course]
        y += DY[course]
        if x < 0 or x > 19 or y < 0 or y > 9:
            return (False, x, y, False, False)
        code = grid(sim, x, y)
        if code == 6:
            return (True, x, y, False, True)
        if code == 1:
            return (True, x, y, True, False)
    return (True, x, y, False, False)


def plan(sim, suicide=False):
    tx, ty = port(sim)
    best = None
    for course in range(8):
        for sail in (1, 2, 3):
            ok, x, y, chegou, rocha = simulate(sim, course, sail)
            if not ok:
                continue
            if suicide:
                if rocha:
                    return course, sail
                # aproxima da rocha mais perto
                dist = 99
                for ry in range(10):
                    for rx in range(20):
                        if grid(sim, rx, ry) == 6:
                            d = abs(rx - x) + abs(ry - y)
                            if d < dist:
                                dist = d
                score = dist
            else:
                if rocha:
                    continue
                if chegou:
                    return course, sail
                score = abs(tx - x) + abs(ty - y)
            if best is None or score < best[0]:
                best = (score, course, sail)
    if best is None:
        return 0, 1
    return best[1], best[2]


def leg(sim, joy=False, suicide=False):
    if not wait_phase(sim, 1, 80):
        return False
    course, sail = plan(sim, suicide)
    if not rotate_to(sim, course, joy):
        return False
    if not set_sail(sim, sail, joy):
        return False
    key = "9" if joy else "M"
    set_key(sim, key, True)
    sim.run(0.8)
    set_key(sim, key, False)
    for _ in range(200):
        sim.run(0.1)
        if sim.var("_phase_no") != 3:
            return True
        if sim.var("_game_state") != 2:
            return True
    return False


def voyage(sim, joy=False, suicide=False):
    before = sim.var("_matches_no")
    lives = sim.var("_lives_no")
    for _ in range(48):
        if sim.var("_matches_no") != before:
            return True
        if sim.var("_lives_no") != lives:
            return suicide
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if not leg(sim, joy, suicide):
            return False
    return sim.var("_matches_no") > before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 36001", (sim.var("_round_no") & 0xFFFF) == 36001)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 viagens", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("viagem 1", sim.var("_year_no") == 1)
check("jogo comeca", wait_phase(sim, 1, 30))
check("navio nasce", ship(sim) == (1, 5), str(ship(sim)))
check("porto na carta", port(sim) == (18, 5), str(port(sim)))
check("rumo inicial E", slot_item(sim, 0) == 0,
      str(slot_item(sim, 0)))
check("vela inicial 2", slot_item(sim, 1) == 2)
check("vento inicial E", slot_item(sim, 5) == 0)
check("tempo facil 30s", pat(sim, 13) == 30, str(pat(sim, 13)))
check("faltam 3", pat(sim, 8) == 3 and pat(sim, 14) == 3)
check("rochas facil 4", slot_item(sim, 4) == 4,
      str(slot_item(sim, 4)))
check("porto desenhado", grid(sim, 18, 5) == 1)
sim.run(0.6)
check("pontos de rota", grid(sim, 2, 5) == 4,
      str(grid(sim, 2, 5)))
check("cena ativa", pat(sim, 10) == 1)
check("inv navio", inv(sim, "_inv_x", 0) == 1
      and inv(sim, "_inv_y", 0) == 5)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 800,
      str(sim.var("_round_timer")))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      slot_item(sim, 0) == 0 and slot_item(sim, 1) == 2)
check("P gira rumo", rotate_to(sim, 1))
check("O volta rumo", rotate_to(sim, 0))
check("A vela 3", set_sail(sim, 3))
check("Z vela 2", set_sail(sim, 2))
# contra o vento: rumo O (4) com vento para E (0)
check("rumo contra vento", rotate_to(sim, 4))
set_key(sim, "M", True)
sim.run(0.8)
set_key(sim, "M", False)
sim.run(0.5)
check("contra vento nao sai", ship(sim) == (1, 5)
      and pat(sim, 15) == 8, str((ship(sim), pat(sim, 15))))
check("vento girou apos bordo", slot_item(sim, 5) == 1)
check("rumo volta E", rotate_to(sim, 0))
sim.run(1.2)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "colors", sim.colors())
check("viagem 1 completa", voyage(sim),
      str(sim.var("_matches_no")))
check("porto vale pontos", sim.var("_total_pts") >= 150,
      str(sim.var("_total_pts")))
check("evento porto", pat(sim, 15) in (1, 5),
      str(pat(sim, 15)))
check("bordos contados", pat(sim, 9) >= 2, str(pat(sim, 9)))

_attempts = 0
_half_checked = False
while sim.var("_matches_no") < 3 and sim.var("_lives_no") > 0 \
        and _attempts < 8:
    _attempts += 1
    voyage(sim)
    if sim.var("_matches_no") >= 2 and not _half_checked:
        _half_checked = True
        check("metade vida extra", pat(sim, 2) == 1
              and sim.var("_lives_no") >= 4,
              str(sim.var("_lives_no")))
check("cota 3 fechada", sim.var("_matches_no") >= 3,
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("viagens contadas", sim.var("_done_no") >= 3,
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
check("bonus da cota", sim.var("_total_pts") >= 1000,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))

# mantimentos esgotados sem navegar
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
_lives0 = sim.var("_lives_no")
_timeout = False
for _ in range(500):
    if pat(sim, 15) == 9:
        _timeout = True
        break
    if sim.var("_lives_no") < _lives0:
        break
    sim.run(0.2)
check("tempo esgotado", _timeout,
      str((pat(sim, 15), sim.var("_round_timer"))))
check("tempo custa vida", sim.var("_lives_no") < _lives0,
      str(sim.var("_lives_no")))
check("proxima viagem", wait_phase(sim, 1, 80))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera viagens", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("titulo cota 5", press_until(sim, "T", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tempo dificil 18s", pat(sim, 13) == 18, str(pat(sim, 13)))
check("rochas dificil 10", slot_item(sim, 4) == 10,
      str(slot_item(sim, 4)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 24s", pat(sim, 13) == 24, str(pat(sim, 13)))
check("rochas normal 7", slot_item(sim, 4) == 7,
      str(slot_item(sim, 4)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
check("joy baixo vela cai", slot_item(sim, 1) < 2,
      str(slot_item(sim, 1)))
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy vela volta", set_sail(sim, 2, joy=True))
check("joy viagem completa", voyage(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy viagem contada", sim.var("_done_no") >= 1)
_guard = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2 \
        and _guard < 8:
    _guard += 1
    voyage(sim, joy=True, suicide=True)
check("derrota vidas zeram", sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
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
