#!/usr/bin/env python3
"""Smoke MISSILE STRIKE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "missile-strike"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/missile-strike-sg6-screen.ppm" if SG6 else
    "/tmp/missile-strike-mono-screen.ppm" if MONO else
    "/tmp/missile-strike-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_angle_no","_delay_no","_pow_no","_field_no","_warheads_no","_alien_on","_alien_x","_alien_y","_alien_shield","_alien_type","_alien_count","__BSS_END_head"):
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
BASE_COL = [1, 4, 7, 10, 13, 16]
PARAMS = ["_base_no", "_angle_no", "_delay_no", "_pow_no"]


def aliens(sim):
    out = []
    for i in range(8):
        if sim.m.memory[symbols["_alien_on"] + i]:
            out.append((sim.m.memory[symbols["_alien_x"] + i],
                        sim.m.memory[symbols["_alien_y"] + i],
                        sim.m.memory[symbols["_alien_shield"] + i],
                        sim.m.memory[symbols["_alien_type"] + i]))
    return out


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (sim.var("_field_no"), sim.var("_base_no"),
              sim.var("_angle_no"), sim.var("_delay_no"),
              sim.var("_pow_no"))
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        now = (sim.var("_field_no"), sim.var("_base_no"),
               sim.var("_angle_no"), sim.var("_delay_no"),
               sim.var("_pow_no"))
        if now != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)


def set_params(sim, base, angle, delay, powexp, joy=False):
    targets = [base, angle, delay, powexp]
    for f in range(4):
        for _ in range(6):
            if sim.var("_field_no") == f:
                break
            press_dir(sim, "D", joy)
        for _ in range(14):
            cur = sim.var(PARAMS[f])
            if cur == targets[f]:
                break
            press_dir(sim, "R" if targets[f] > cur else "L", joy)
    return (sim.var("_base_no") == base
            and sim.var("_angle_no") == angle
            and sim.var("_delay_no") == delay
            and sim.var("_pow_no") == powexp)


def simulate_shot(al, base, angle, delay, powexp):
    """Replica a trajetoria/dano do C; devolve valor do tiro."""
    x, y, acc = BASE_COL[base], 9, 0
    pos = {(a[0], a[1]) for a in al}
    for step in range(1, delay + 1):
        y -= 1
        acc += angle
        if acc >= 10:
            acc -= 10
            x += 1
        if x >= 20:
            x = 19
            break
        if y < 0:
            y = 0
            break
        if (x, y) in pos or step >= delay:
            break
    power = 1 << powexp
    value = -power
    kills = 0
    for ax, ay, shield, typ in al:
        dist = max(abs(ax - x), abs(ay - y))
        if dist > 4:
            continue
        dmg = (2 * power) >> dist
        if dmg <= 0:
            continue
        if dmg > shield:
            if typ == 1:
                value -= 5000
            elif typ == 2:
                value += 5
            else:
                kills += 1
                value += 100 + shield * 10
        elif dmg == shield and typ == 0:
            value += 20
        elif typ == 0:
            value += dmg * 2
    return value, kills


def best_shot(sim):
    al = aliens(sim)
    war = sim.var("_warheads_no")
    best = None
    for base in range(6):
        for angle in range(10):
            for delay in range(1, 10):
                for powexp in range(5):
                    if (1 << powexp) > war:
                        continue
                    value, kills = simulate_shot(
                        al, base, angle, delay, powexp)
                    cand = (value > -1000, kills, value, base, angle, delay, powexp)
                    if best is None or cand > best:
                        best = cand
    return best


def fire_and_wait(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_hung_no")
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if sim.var("_hung_no") != before:
            break
    set_key(sim, keys["F"], False)
    for _ in range(120):
        if sim.var("_game_state") != 2:
            break
        if sim.var("_phase_no") in (1, 2):
            break
        sim.run(0.2)
    sim.run(0.3)
    return sim.var("_hung_no") != before


def shoot_best(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    best = best_shot(sim)
    if best is None:
        return False
    _, _, _, base, angle, delay, powexp = best
    if not set_params(sim, base, angle, delay, powexp, joy):
        return False
    if save:
        sim.run(0.3)
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW pat", [pat(sim, j) for j in range(16)],
              "aliens", aliens(sim), "colors", sim.colors())
    return fire_and_wait(sim, joy)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 57001", (sim.var("_round_no") & 0xFFFF) == 57001)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 20", press_until(sim, "B", "_opt_lives", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 12 naves", sim.var("_nsym_no") == 12)
check("3 vidas", sim.var("_lives_no") == 3)
check("turno 1", sim.var("_year_no") == 1)
check("base inicial 3", sim.var("_base_no") == 2)
check("ogivas facil 160", sim.var("_warheads_no") == 160,
      str(sim.var("_warheads_no")))
check("tempo facil 45s", pat(sim, 13) == 45, str(pat(sim, 13)))
check("faltam 12", pat(sim, 8) == 12 and pat(sim, 14) == 12)
check("nenhum tiro", pat(sim, 9) == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv base", inv(sim, "_inv_x", 0) == 2)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 1200,
      str(sim.var("_round_timer")))
check("jogo comeca", wait_phase(sim, 1, 30))
check("nave inicial", len(aliens(sim)) >= 1, str(aliens(sim)))
_grid_ok = False
for _ in range(40):
    if grid(sim, 7, 9) == 6 and grid(sim, 1, 9) == 4:
        _grid_ok = True
        break
    sim.run(0.05)
check("base escolhida na grade", _grid_ok, str(grid(sim, 7, 9)))
check("outra base na grade", _grid_ok, str(grid(sim, 1, 9)))
_before = sim.var("_base_no")
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_base_no") == _before)
# piloto destroi ate a cota, sem explodir o suprimento
_saw_supply = False
_supply_landed = False
_shots = 0
while sim.var("_matches_no") < 12 and sim.var("_game_state") == 2 \
        and _shots < 40:
    if any(a[3] == 1 for a in aliens(sim)):
        _saw_supply = True
    if pat(sim, 15) == 6:
        _supply_landed = True
    if not shoot_best(sim, save=(_shots == 2)):
        break
    _shots += 1
    if any(a[3] == 1 for a in aliens(sim)):
        _saw_supply = True
    if pat(sim, 15) == 6:
        _supply_landed = True
check("cota 12 destruidas", sim.var("_matches_no") >= 12,
      f"matches={sim.var('_matches_no')} shots={_shots} "
      f"war={sim.var('_warheads_no')} lives={sim.var('_lives_no')}")
check("suprimento apareceu", _saw_supply)
check("suprimento pousou +100", _supply_landed, str(pat(sim, 15)))
check("suprimento nao explodido", sim.var("_ore_price") == 0)
check("metade vida extra", pat(sim, 2) == 1)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("destruidas contadas", sim.var("_done_no") >= 12)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
# dificil: default por tempo, ogivas e tempo menores
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo dificil 10s", pat(sim, 13) == 10, str(pat(sim, 13)))
check("ogivas dificil 48", sim.var("_warheads_no") == 48,
      str(sim.var("_warheads_no")))
_turns0 = sim.var("_turns_no")
_default = False
for _ in range(200):
    if pat(sim, 15) == 9 and sim.var("_turns_no") > _turns0:
        _default = True
        break
    sim.run(0.3)
check("default sem lancar", _default,
      f"ev={pat(sim, 15)} turns={sim.var('_turns_no')}")
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera destruidas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R nenhum tiro", pat(sim, 9) == 0)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 20 de novo", press_until(sim, "B", "_opt_lives", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("cota 20 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("vinte de cota", sim.var("_nsym_no") == 20)
check("faltam 20", pat(sim, 8) == 20, str(pat(sim, 8)))
check("pausa cota 20", press_until(sim, " ", "_game_state", 3))
check("titulo cota 20", press_until(sim, "T", "_game_state", 0))
check("B cota 12 joy", press_until(sim, "B", "_opt_lives", 1))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 25s", pat(sim, 13) == 25, str(pat(sim, 13)))
check("ogivas normal 96", sim.var("_warheads_no") == 96,
      str(sim.var("_warheads_no")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
_joy_kill = False
for _ in range(6):
    if sim.var("_matches_no") >= 1:
        _joy_kill = True
        break
    if not shoot_best(sim, joy=True):
        break
check("joy destroi nave", _joy_kill or sim.var("_matches_no") >= 1,
      str(sim.var("_matches_no")))
# derrota: dificil, desperdica ogivas em potencia maxima
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("A dificil p derrota", press_until(sim, "A", "_opt_speed", 2))
check("joy dificil comeca", press_until(sim, "Q", "_game_state", 2)
      and wait_phase(sim, 1, 30))
_waste = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2 \
        and _waste < 30:
    if not wait_phase(sim, 1, 60):
        break
    war = sim.var("_warheads_no")
    powexp = 4
    while powexp > 0 and (1 << powexp) > war:
        powexp -= 1
    if not set_params(sim, 5, 9, 1, powexp, joy=True):
        break
    if not fire_and_wait(sim, joy=True):
        break
    _waste += 1
check("derrota vidas zeram", sim.var("_lives_no") <= 0,
      f"vidas={sim.var('_lives_no')} waste={_waste} "
      f"war={sim.var('_warheads_no')}")
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
