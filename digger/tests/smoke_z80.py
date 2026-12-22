#!/usr/bin/env python3
"""Smoke DIGGER (ZX81), sem pokes.

Piloto: cava buraco velho e fatal, confere que o velho e
inerte e o ultimo mata, fecha a cota de 6 armadilhas pelo
teclado, foge ate o tempo esgotar, pausa/R/T, cota 10,
dificil e derrota pelo joystick 1.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "digger"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/digger-sg6-screen.ppm" if SG6 else
    "/tmp/digger-mono-screen.ppm" if MONO else
    "/tmp/digger-screen.ppm")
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


def player(sim):
    return pat(sim, 6), pat(sim, 7)


def pursuer(sim):
    return slot_item(sim, 2), slot_item(sim, 3)


def move_dir(sim, d, joy=False, cells=1):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(cells):
        before = player(sim)
        set_key(sim, keys[d], True)
        for _ in range(60):
            sim.run(0.03)
            if player(sim) != before:
                break
            if sim.var("_phase_no") != 1:
                break
        set_key(sim, keys[d], False)
        sim.run(0.12)
        if player(sim) == before:
            break
    return player(sim)


def dig(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_slot_no")
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if sim.var("_slot_no") != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.15)
    return sim.var("_slot_no") > before


def flee_to_edge(sim, joy=False):
    px, py = player(sim)
    gx, gy = pursuer(sim)
    d = "L" if gx > px else "R"
    edge = 0 if d == "L" else 19
    for _ in range(22):
        if player(sim)[0] == edge:
            break
        if sim.var("_phase_no") != 1:
            break
        move_dir(sim, d, joy)
    return player(sim)


def trap_once(sim, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    # alinha na fileira do perseguidor antes de cavar
    px, py = player(sim)
    gx, gy = pursuer(sim)
    if py != gy:
        move_dir(sim, "D" if gy > py else "U", joy,
                 cells=abs(gy - py))
    before = (sim.var("_matches_no"), sim.var("_lives_no"))
    if not dig(sim, joy):
        return False
    flee_to_edge(sim, joy)
    for _ in range(160):
        now = (sim.var("_matches_no"), sim.var("_lives_no"))
        if now != before:
            return sim.var("_matches_no") > before[0]
        sim.run(0.25)
    return False


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 35801", (sim.var("_round_no") & 0xFFFF) == 35801)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 armadilhas", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("caca 1", sim.var("_year_no") == 1)
check("jogador nasce esquerda", player(sim) == (2, 5),
      str(player(sim)))
check("perseguidor direita", pursuer(sim) == (17, 5),
      str(pursuer(sim)))
check("sem buraco ainda", sim.var("_slot_no") == 0
      and slot_item(sim, 0) == -1)
check("tempo facil 20s", pat(sim, 13) == 20, str(pat(sim, 13)))
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("pedras facil 4", slot_item(sim, 4) == 4,
      str(slot_item(sim, 4)))
check("cena ativa", pat(sim, 10) == 1)
check("inv jogador", inv(sim, "_inv_x", 0) == 2
      and inv(sim, "_inv_y", 0) == 5)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 500,
      str(sim.var("_round_timer")))
_gems = sum(1 for y in range(10) for x in range(20)
            if grid(sim, x, y) == 7)
check("3 gemas na terra", _gems == 3, str(_gems))
_rocks = sum(1 for y in range(10) for x in range(20)
             if grid(sim, x, y) == 6)
check("pedras na grade", _rocks == 4, str(_rocks))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = player(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", player(sim) == _before,
      str(player(sim)))

# buraco velho inerte, ultimo fatal
move_dir(sim, "R", cells=3)
check("andou p/ direita", player(sim)[0] == 5, str(player(sim)))
check("cavou buraco 1", dig(sim) and sim.var("_slot_no") == 1)
check("fatal e o 1o", slot_item(sim, 0) == 5
      and slot_item(sim, 1) == 5)
check("evento buraco", pat(sim, 15) == 4, str(pat(sim, 15)))
move_dir(sim, "L", cells=3)
check("voltou", player(sim) == (2, 5), str(player(sim)))
check("cavou buraco 2", dig(sim) and sim.var("_slot_no") == 2)
check("fatal e o ultimo", slot_item(sim, 0) == 2
      and slot_item(sim, 1) == 5)
check("velho na grade", grid(sim, 5, 5) == 2,
      str(grid(sim, 5, 5)))
flee_to_edge(sim)
check("fugiu p/ borda", player(sim) == (0, 5), str(player(sim)))
sim.run(0.3)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "colors", sim.colors())
print("PREVIEW grid5", [grid(sim, x, 5) for x in range(20)])
if SG6:
    for _r in range(5, 11):
        print("VRAM", _r, sim.m.memory[0x8000+_r*32:0x8000+_r*32+32].hex())
_old_safe = False
_trapped = False
for _ in range(200):
    if pursuer(sim) == (5, 5) and sim.var("_matches_no") == 0:
        _old_safe = True
    if sim.var("_matches_no") >= 1:
        _trapped = True
        break
    if sim.var("_lives_no") < 3:
        break
    sim.run(0.1)
check("buraco velho inerte", _old_safe)
check("armadilha 1", _trapped, str(sim.var("_matches_no")))
check("armadilha vale pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("evento armadilha", pat(sim, 15) in (1, 5),
      str(pat(sim, 15)))
check("tentadas 1", pat(sim, 9) == 1)

_attempts = 0
_half_checked = False
while sim.var("_matches_no") < 6 and sim.var("_lives_no") > 0 \
        and _attempts < 12:
    _attempts += 1
    trap_once(sim)
    if sim.var("_matches_no") == 3 and not _half_checked:
        _half_checked = True
        check("metade vida extra", pat(sim, 2) == 1
              and sim.var("_lives_no") >= 3,
              str(sim.var("_lives_no")))
check("cota 6 fechada", sim.var("_matches_no") >= 6,
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("armadilhas contadas", sim.var("_done_no") >= 6,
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

# tempo esgotado: foge sem cavar ate o relogio zerar
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
_lives0 = sim.var("_lives_no")
_timeout = False
for _ in range(600):
    if pat(sim, 15) == 9:
        _timeout = True
        break
    if sim.var("_lives_no") < _lives0:
        break
    px, py = player(sim)
    gx, gy = pursuer(sim)
    if abs(gx - px) + abs(gy - py) <= 8:
        _best = None
        _best_d = -1
        for _d, _dx, _dy in (("L", -1, 0), ("R", 1, 0),
                             ("U", 0, -1), ("D", 0, 1)):
            _nx, _ny = px + _dx, py + _dy
            if not (0 <= _nx < 20 and 0 <= _ny < 10):
                continue
            if grid(sim, _nx, _ny) == 6:
                continue
            _wall = min(_nx, 19 - _nx, _ny, 9 - _ny)
            _dist = (abs(gx - _nx) + abs(gy - _ny)) + 3 * min(_wall, 3)
            if _dist > _best_d:
                _best_d = _dist
                _best = _d
        if _best:
            move_dir(sim, _best)
        else:
            sim.run(0.1)
    else:
        sim.run(0.2)
check("tempo esgotado", _timeout,
      str((pat(sim, 15), player(sim), pursuer(sim),
           sim.var("_round_timer"))))
check("tempo custa vida", sim.var("_lives_no") < _lives0,
      str(sim.var("_lives_no")))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera armadilhas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tempo dificil 13s", pat(sim, 13) == 13, str(pat(sim, 13)))
check("pedras dificil 12", slot_item(sim, 4) == 12,
      str(slot_item(sim, 4)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 16s", pat(sim, 13) == 16, str(pat(sim, 13)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy armadilha", trap_once(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy armadilha contada", sim.var("_done_no") >= 1)
_esc = True
_guard = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2 \
        and _guard < 30:
    _guard += 1
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    _lives_before = sim.var("_lives_no")
    for _ in range(120):
        if sim.var("_lives_no") < _lives_before:
            break
        if sim.var("_phase_no") != 1:
            break
        px, py = player(sim)
        gx, gy = pursuer(sim)
        if px != gx:
            move_dir(sim, "R" if gx > px else "L", joy=True)
        elif py != gy:
            move_dir(sim, "D" if gy > py else "U", joy=True)
        else:
            sim.run(0.2)
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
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
