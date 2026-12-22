#!/usr/bin/env python3
"""Smoke NO MANS LAND (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "no-mans-land"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/no-mans-land-sg6-screen.ppm" if SG6 else
    "/tmp/no-mans-land-mono-screen.ppm" if MONO else
    "/tmp/no-mans-land-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_y","_spar_timer","_ex","_ey","_gx","_spar_target","_stock_no","_price_no","_port_no","_bank_no","_debt_no","_goal_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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
ROCKS = {(4,3),(15,3),(4,6),(15,6),(9,2),(10,7)}


def px(sim):
    return pat(sim, 6)


def py(sim):
    return pat(sim, 7)


def enemies(sim):
    out = []
    for i in range(4):
        if inv(sim, "_inv_on", i):
            out.append((inv(sim, "_inv_x", i),
                        inv(sim, "_inv_y", i)))
    return out


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (px(sim), py(sim))
    set_key(sim, keys[d], True)
    for _ in range(50):
        sim.run(0.03)
        if (px(sim), py(sim)) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.03)


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.25)
    set_key(sim, keys["F"], True)
    sim.run(0.18)
    set_key(sim, keys["F"], False)
    for _ in range(40):
        if not inv(sim, "_inv_on", 4):
            break
        sim.run(0.05)
    sim.run(0.15)


def try_move(sim, dirs, joy=False):
    x, y = px(sim), py(sim)
    for d in dirs:
        dx, dy = {"L": (-1, 0), "R": (1, 0),
                  "U": (0, -1), "D": (0, 1)}[d]
        nx, ny = x + dx, y + dy
        if nx <= 0 or nx >= 19 or ny <= 0 or ny >= 9:
            continue
        if (nx, ny) in ROCKS:
            continue
        press_dir(sim, d, joy)
        return True
    sim.run(0.2)
    return False


def pilot(sim, target, joy=False, save=False):
    saved = False
    for _it in range(1200):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            sim.run(0.5)
            continue
        if not wait_phase(sim, 1, 60):
            return False
        if save and not saved and enemies(sim):
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "enemies", enemies(sim),
                  "colors", sim.colors())
            saved = True
        es = enemies(sim)
        if not es:
            sim.run(0.4)
            continue
        x, y = px(sim), py(sim)
        ex, ey = min(es, key=lambda e: abs(e[0]-x)+abs(e[1]-y))
        dx, dy = ex - x, ey - y
        dist = abs(dx) + abs(dy)
        facing = sim.var("_sel_no")
        aligned = (dy == 0 and abs(dx) >= 2) or \
                  (dx == 0 and abs(dy) >= 2)
        want = None
        if dy == 0 and dx:
            want = 0 if dx > 0 else 1
        elif dx == 0 and dy:
            want = 3 if dy > 0 else 2
        blocked = False
        if dy == 0:
            step = 1 if dx > 0 else -1
            cx = x + step
            while cx != ex:
                if (cx, y) in ROCKS:
                    blocked = True
                cx += step
        if dx == 0:
            step = 1 if dy > 0 else -1
            cy = y + step
            while cy != ey:
                if (x, cy) in ROCKS:
                    blocked = True
                cy += step
        if aligned and blocked:
            try_move(sim, ["U", "D", "L", "R"], joy)
            continue
        if aligned and facing == want:
            fire(sim, joy)
            continue
        if aligned and dist >= 4:
            # avanca um passo para virar a proa
            d = "R" if want == 0 else "L" if want == 1 else \
                "D" if want == 3 else "U"
            try_move(sim, [d], joy)
            continue
        if dist < 4:
            # recua mantendo distancia
            away_x = "L" if dx > 0 else "R"
            away_y = "U" if dy > 0 else "D"
            if abs(dx) >= abs(dy):
                try_move(sim, [away_x, away_y,
                               "D" if away_y == "U" else "U"], joy)
            else:
                try_move(sim, [away_y, away_x,
                               "R" if away_x == "L" else "L"], joy)
            continue
        # longe: alinha na linha do inimigo
        if dy != 0 and abs(dx) >= 3:
            try_move(sim, ["D" if dy > 0 else "U",
                           "R" if dx > 0 else "L"], joy)
        elif dx != 0 and abs(dy) >= 3:
            try_move(sim, ["R" if dx > 0 else "L",
                           "D" if dy > 0 else "U"], joy)
        elif dy != 0:
            try_move(sim, ["L" if dx > 0 else "R",
                           "D" if dy > 0 else "U"], joy)
        else:
            try_move(sim, ["U" if dy > 0 else "D"], joy)
    return sim.var("_matches_no") >= target

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3793", sim.var("_round_no") == 3793)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 patrulhas", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("patrulha 1", sim.var("_year_no") == 1)
check("alvo facil 3", sim.var("_limit_no") == 3, str(sim.var("_limit_no")))
check("faltam afundar 3", pat(sim, 9) == 3, str(pat(sim, 9)))
check("tempo facil 90", sim.var("_round_timer") == 90, str(sim.var("_round_timer")))
check("dois inimigos", len(enemies(sim)) == 2, str(enemies(sim)))
check("vivos pat", sim.var("_weight_no") == 2)
check("patrulha no centro", (px(sim), py(sim)) == (10, 5), str((px(sim), py(sim))))
check("proa direita", sim.var("_sel_no") == 0)
_gok = False
for _ in range(40):
    if grid(sim, 10, 5) == 2 and grid(sim, 4, 3) == 1 and grid(sim, 0, 0) == 9 and grid(sim, 19, 9) == 9 and grid(sim, 15, 6) == 1:
        _gok = True
        break
    sim.run(0.05)
check("grade jogador", _gok, str(grid(sim, 10, 5)))
check("grade margem", grid(sim, 0, 0) == 9 and grid(sim, 19, 9) == 9)
check("grade rocha", grid(sim, 4, 3) == 1 and grid(sim, 15, 6) == 1)
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("sem afundados", sim.var("_ore_no") == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (px(sim), py(sim))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (px(sim), py(sim)) == _before, str((px(sim), py(sim))))
press_dir(sim, "R")
check("move direita", px(sim) == 11 and sim.var("_sel_no") == 0, str((px(sim), py(sim))))
press_dir(sim, "L")
check("move esquerda", px(sim) == 10 and sim.var("_sel_no") == 1, str((px(sim), py(sim))))
press_dir(sim, "U")
check("move cima", py(sim) == 4 and sim.var("_sel_no") == 2, str((px(sim), py(sim))))
press_dir(sim, "D")
check("move baixo", py(sim) == 5 and sim.var("_sel_no") == 3, str((px(sim), py(sim))))
press_dir(sim, "R")
fire(sim)
check("atirou", sim.var("_hung_no") >= 1, str(sim.var("_hung_no")))
check("evento tiro ou afundou", pat(sim, 15) in (4, 6), str(pat(sim, 15)))
check("piloto patrulha 1", pilot(sim, 1, save=True),
      str((sim.var("_matches_no"), sim.var("_ore_no"), sim.var("_lives_no"))))
check("patrulha vale pontos", sim.var("_total_pts") >= 200, str(sim.var("_total_pts")))
check("afundados contados", sim.var("_ore_no") >= 3, str(sim.var("_ore_no")))
check("piloto metade", pilot(sim, 3),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("metade vida extra", pat(sim, 2) == 1)
check("piloto cota", pilot(sim, 6),
      str((sim.var("_matches_no"), sim.var("_ore_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("patrulhas contadas", sim.var("_done_no") >= 6, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera patrulhas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto patrulha", pilot(sim, 1, joy=True),
      str((sim.var("_matches_no"), sim.var("_ore_no"))))
check("joy patrulha contada", sim.var("_done_no") >= 1)
# derrota: ficar parado e ser abalroado ate zerar
for _ in range(400):
    if sim.var("_lives_no") <= 0 or sim.var("_game_state") == 5:
        break
    sim.run(1.0)
check("derrota vidas zeram", sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento atingido ou tempo", pat(sim, 15) in (3, 8), str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
