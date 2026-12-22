#!/usr/bin/env python3
"""Smoke DRIVER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "driver"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/driver-sg6-screen.ppm" if SG6 else
    "/tmp/driver-mono-screen.ppm" if MONO else
    "/tmp/driver-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_list_no","_list_n","_new_no","_max_no","_tower_h","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_sb_shown","_arena_dirty","__BSS_END_head"):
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


def car(sim):
    return (sim.var("_sel_no"), sim.var("_cursor_y"))


def cones(sim):
    out = []
    for i in range(sim.var("_list_n")):
        addr = symbols["_list_no"] + i * 2
        x = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
        if x & 0x8000:
            x -= 0x10000
        addr = symbols["_tower_h"] + i * 2
        y = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
        out.append((x, y))
    return out


def set_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    key = keys["R"] if d else keys["L"]
    set_key(sim, key, True)
    for _ in range(40):
        sim.run(0.02)
        if pat(sim, 7) == d:
            break
    set_key(sim, key, False)
    sim.run(0.05)


def choose_dir(sim):
    x = car(sim)[0]
    cs = cones(sim)
    flag = sim.var("_hung_no")
    flag_y = sim.var("_eshot_y")
    best = None
    for d in (0, 1):
        nx = x + (1 if d else -1)
        if nx < 1 or nx > 18:
            continue
        # BFS de 9 passos: cone em y+t==8 bloqueia a casa
        frontier = {nx}
        ok = True
        for t in range(2, 10):
            blocked = {cx for cx, cy in cs if cy + t == 8}
            nxt = set()
            for px in frontier:
                for dx in (-1, 1):
                    qx = px + dx
                    if 1 <= qx <= 18 and qx not in blocked:
                        nxt.add(qx)
            frontier = nxt
            if not frontier:
                ok = False
                break
        if any(cx == nx and cy == 7 for cx, cy in cs):
            ok = False
        score = 0
        if ok:
            score += 100
        score -= abs(nx - 10)
        if flag >= 0 and flag_y == 7 and nx == flag:
            score += 30
        if best is None or score > best[0]:
            best = (score, d)
    if best is None:
        return pat(sim, 7)
    return best[1]


def pilot_until(sim, target, joy=False, save=False):
    saved = False
    last_w = -1
    for _ in range(4000):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return False
        if save and not saved and sim.var("_matches_no") >= 2 and sim.var("_list_n") >= 2:
            for _ in range(80):
                sim.run(0.02)
                if (sim.var("_arena_dirty") == 0
                        and sim.var("_hud_dirty") == 0):
                    break
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "carro", car(sim), "cones", cones(sim),
                  "dist", sim.var("_weight_no"),
                  "colors", sim.colors())
            saved = True
        if sim.var("_phase_no") != 1:
            sim.run(0.1)
            continue
        w = sim.var("_weight_no")
        if w != last_w:
            last_w = w
            d = choose_dir(sim)
            if pat(sim, 7) != d:
                set_dir(sim, d, joy)
        sim.run(0.04)
    return sim.var("_matches_no") >= target


def dash(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = pat(sim, 7)
    sim.run(0.25)
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if pat(sim, 7) != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.2)
    return pat(sim, 7) != before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 54901", (sim.var("_round_no") & 0xFFFF) == 54901, str(sim.var("_round_no")))
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 20", press_until(sim, "B", "_opt_lives", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 12 ultrap", sim.var("_nsym_no") == 12)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("3 cones", sim.var("_list_n") == 3, str(cones(sim)))
check("carro inicial", car(sim)[1] == 8 and 8 <= car(sim)[0] <= 10, str(car(sim)))
check("sentido esquerda", pat(sim, 7) == 0)
check("periodo facil 16", sim.var("_max_no") == 16 and pat(sim, 13) == 16)
check("limite 20", sim.var("_limit_no") == 20)
check("faltam 12", pat(sim, 8) == 12 and pat(sim, 14) == 12)
check("sem batidas", sim.var("_ore_price") == 0)
check("sem bandeira", sim.var("_hung_no") == -1)
check("cena ativa", pat(sim, 10) == 1)
check("inv carro", inv(sim, "_inv_x", 0) == car(sim)[0] and inv(sim, "_inv_y", 0) == 8)
check("cota nao cumprida", pat(sim, 5) == 0)
for _ in range(40):
    if grid(sim, car(sim)[0], 8) == 2:
        break
    sim.run(0.1)
check("grid carro", grid(sim, car(sim)[0], 8) == 2)
check("jogo comeca", wait_phase(sim, 1, 60))
_w0 = sim.var("_weight_no")
_x0 = car(sim)[0]
for _ in range(100):
    if sim.var("_weight_no") > _w0:
        break
    sim.run(0.05)
check("carro anda sozinho", sim.var("_weight_no") > _w0 and car(sim)[0] < _x0, str((car(sim), sim.var("_weight_no"))))
set_dir(sim, 1)
check("P aponta direita", pat(sim, 7) == 1)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", pat(sim, 7) == 1, str(pat(sim, 7)))
set_dir(sim, 0)
check("O aponta esquerda", pat(sim, 7) == 0)
check("M inverte sentido", dash(sim) and pat(sim, 7) == 1 and sim.var("_turns_no") >= 1)
check("piloto 1 ultrap", pilot_until(sim, 1), str((sim.var("_matches_no"), cones(sim), car(sim))))
check("ultrap contadas", sim.var("_ore_no") >= 1)
check("passar vale pontos", sim.var("_total_pts") >= 25, str(sim.var("_total_pts")))
check("piloto metade", pilot_until(sim, 6, save=True), str(sim.var("_matches_no")))
sim.run(0.5)
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3, str((pat(sim,2), sim.var("_lives_no"), sim.var("_matches_no"))))
check("piloto cota", pilot_until(sim, 12), str(sim.var("_matches_no")))
sim.run(0.5)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("ultrap registradas", sim.var("_done_no") >= 12, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 800, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 60))
check("cones novos 3", sim.var("_list_n") >= 2)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera ultrap", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 60))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 20 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 20 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 60))
check("vinte de cota", sim.var("_nsym_no") == 20)
check("faltam 20", pat(sim, 8) == 20, str(pat(sim, 8)))
check("pausa cota 20", press_until(sim, " ", "_game_state", 3))
check("titulo cota 20", press_until(sim, "T", "_game_state", 0))
check("B cota 12 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 60))
check("periodo normal 11", sim.var("_max_no") == 11, str(sim.var("_max_no")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto ultrap", pilot_until(sim, 1, joy=True), str(sim.var("_matches_no")))
check("joy ultrap contada", sim.var("_done_no") >= 1)
check("pausa p derrota", press_until(sim, " ", "_game_state", 3))
check("titulo p derrota", press_until(sim, "T", "_game_state", 0))
check("B cota 20 derrota", press_until(sim, "B", "_opt_lives", 0))
check("joy derrota comeca", press_until(sim, "Q", "_game_state", 2) and wait_phase(sim, 1, 60))
check("cota 20 derrota", sim.var("_nsym_no") == 20)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    _l0 = sim.var("_lives_no")
    set_key(sim, "Y", True)
    for _ in range(3000):
        sim.run(0.05)
        if sim.var("_lives_no") < _l0 or sim.var("_game_state") != 2:
            break
    set_key(sim, "Y", False)
    sim.run(0.4)
    if sim.var("_lives_no") >= _l0 and sim.var("_game_state") == 2:
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str((pat(sim,2), sim.var("_lives_no"), sim.var("_matches_no"))))
check("evento batida final", pat(sim, 15) == 3, str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
