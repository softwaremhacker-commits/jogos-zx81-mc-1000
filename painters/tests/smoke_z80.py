#!/usr/bin/env python3
"""Smoke PAINTERS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "painters"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/painters-sg6-screen.ppm" if SG6 else
    "/tmp/painters-mono-screen.ppm" if MONO else
    "/tmp/painters-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_pdir_no","_edir_no","_ppaint_no","_cpaint_no","_target_no","_tea_no","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","__BSS_END_head"):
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
DIR_KEY = {1: "R", 2: "L", 3: "D", 4: "U"}
DX = {1: 1, 2: -1, 3: 0, 4: 0}
DY = {1: 0, 2: 0, 3: 1, 4: -1}


def ppos(sim):
    return inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0)


def cpos(sim):
    return inv(sim, "_inv_x", 1), inv(sim, "_inv_y", 1)


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys[DIR_KEY[d]], True)
    sim.run(0.25)
    set_key(sim, keys[DIR_KEY[d]], False)


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.5)
    set_key(sim, keys["F"], False)
    sim.run(0.3)


def free(sim, x, y):
    return 0 <= x < 20 and 0 <= y < 10 and grid(sim, x, y) == 0


def pilot(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    lives0 = sim.var("_lives_no")
    saved = False
    for _ in range(3000):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_lives_no") < lives0:
            return False
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        if save and not saved and sim.var("_ppaint_no") >= 25:
            sim.run(1.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "ppaint", sim.var("_ppaint_no"),
                  "cpaint", sim.var("_cpaint_no"),
                  "colors", sim.colors())
            saved = True
        x, y = ppos(sim)
        cur = sim.var("_pdir_no")
        best, best_score = 0, -1
        for d in (1, 2, 3, 4):
            nx, ny = x + DX[d], y + DY[d]
            if not free(sim, nx, ny):
                continue
            exits = sum(1 for e in (1, 2, 3, 4)
                        if free(sim, nx + DX[e], ny + DY[e]))
            score_d = exits * 10 + (3 if d == cur else 0)
            if score_d > best_score:
                best, best_score = d, score_d
        if best and best != cur:
            press_dir(sim, best, joy)
        sim.run(0.08)
    return sim.var("_matches_no") > before


def die(sim, joy=False):
    """Reverte o pincel sobre a propria tinta."""
    if not wait_phase(sim, 1, 60):
        return False
    sim.run(0.6)
    lives0 = sim.var("_lives_no")
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(40):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        cur = sim.var("_pdir_no")
        rev = {1: "L", 2: "R", 3: "U", 4: "D"}.get(cur)
        if rev:
            set_key(sim, keys[rev], True)
            sim.run(0.3)
            set_key(sim, keys[rev], False)
        sim.run(0.15)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 34501", sim.var("_round_no") == 34501 - 65536)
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
check("cota 2 salas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("sala 1", sim.var("_year_no") == 1)
check("pincel jogador pos", ppos(sim) == (1, 5), str(ppos(sim)))
check("pincel rival pos", cpos(sim) == (18, 4), str(cpos(sim)))
check("direcoes iniciais", sim.var("_pdir_no") == 1 and sim.var("_edir_no") == 2)
check("casas iniciais", sim.var("_ppaint_no") == 1 and sim.var("_cpaint_no") == 1)
check("meta 35", sim.var("_target_no") == 35 and pat(sim, 13) == 35)
check("grade pincel jogador", grid(sim, 1, 5) == 3, str(grid(sim, 1, 5)))
check("grade pincel rival", grid(sim, 18, 4) == 4, str(grid(sim, 18, 4)))
check("grade movel", grid(sim, 5, 2) == 5, str(grid(sim, 5, 2)))
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem demissoes", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
hold(sim, "Q", 0.3)
check("Q inerte no teclado", sim.var("_pdir_no") == 1, str(sim.var("_pdir_no")))
sim.run(0.8)
check("pintou casas", sim.var("_ppaint_no") > 1, str(sim.var("_ppaint_no")))
check("10 pts por casa", sim.var("_total_pts") == (sim.var("_ppaint_no") - 1) * 10,
      str((sim.var("_total_pts"), sim.var("_ppaint_no"))))
check("rival pintou", sim.var("_cpaint_no") > 1, str(sim.var("_cpaint_no")))
fire(sim)
check("pausa do cha", sim.var("_tea_no") == 1 and pat(sim, 15) == 4)
_frozen = (sim.var("_ppaint_no"), sim.var("_cpaint_no"))
sim.run(1.2)
check("cha congela os dois",
      (sim.var("_ppaint_no"), sim.var("_cpaint_no")) == _frozen,
      str((sim.var("_ppaint_no"), sim.var("_cpaint_no"))))
fire(sim)
check("cha volta", sim.var("_tea_no") == 0 and pat(sim, 15) == 6)
check("piloto sala 1", pilot(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_ppaint_no"), sim.var("_cpaint_no"))))
check("sala vale pontos", sim.var("_total_pts") >= 500, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3, str(sim.var("_lives_no")))
check("piloto sala 2", pilot(sim),
      str((sim.var("_matches_no"), sim.var("_ppaint_no"), sim.var("_cpaint_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("salas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("casas contadas", sim.var("_ore_no") >= 40, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("casas novas", sim.var("_ppaint_no") >= 1 and sim.var("_matches_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera salas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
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
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto sala", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_ppaint_no"), sim.var("_cpaint_no"))))
check("joy sala contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not die(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento demitido", pat(sim, 15) == 8, str(pat(sim, 15)))
check("demissoes contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
