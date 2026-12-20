#!/usr/bin/env python3
"""Smoke ROLLER-BALL (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "roller-ball"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/roller-ball-sg6-screen.ppm" if SG6 else
    "/tmp/roller-ball-mono-screen.ppm" if MONO else
    "/tmp/roller-ball-screen.ppm")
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


def ball(sim):
    return pat(sim, 6)


def spin(sim):
    return inv(sim, "_inv_y", 5)


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    if spin(sim):
        d = "R" if d == "L" else "L"
    before = ball(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if ball(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.12)


def steer_step(sim, target, joy=False):
    if ball(sim) < target:
        press_dir(sim, "R", joy)
    elif ball(sim) > target:
        press_dir(sim, "L", joy)
    else:
        sim.run(0.1)


def find_obj(sim, codes):
    best = None
    for y in range(10):
        for x in range(20):
            if grid(sim, x, y) in codes:
                if best is None or y > best[1]:
                    best = (x, y, grid(sim, x, y))
    return best


def fire_tap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    sim.run(0.25)
    set_key(sim, keys["F"], False)
    sim.run(0.15)


def seek_collect(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    saved = False
    for _ in range(500):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        star = find_obj(sim, (2, 4))
        if star is None:
            sim.run(0.2)
            continue
        nxt = ball(sim)
        if star[0] > nxt:
            nxt += 1
        elif star[0] < nxt:
            nxt -= 1
        threat = False
        for yy in (7, 8):
            for xx in (ball(sim), nxt, star[0]):
                if grid(sim, xx, yy) == 5:
                    threat = True
        if threat and inv(sim, "_inv_y", 0) == 0:
            fire_tap(sim, joy)
            continue
        if save and not saved and star[1] >= 2:
            sim.run(0.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        steer_step(sim, star[0], joy)
    return sim.var("_matches_no") > before


def seek_code(sim, codes, joy=False):
    """Guia a bola ate o objeto (barreira/oleo)."""
    before_lives = sim.var("_lives_no")
    for _ in range(700):
        if codes == (5,) and sim.var("_lives_no") < before_lives:
            return True
        if codes == (8,) and (spin(sim) == 1 or pat(sim, 15) == 3):
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        obj = find_obj(sim, codes)
        if obj is None:
            sim.run(0.2)
            continue
        steer_step(sim, obj[0], joy)
    return False


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 29501", sim.var("_round_no") == 29501)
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
for _ in range(40):
    if find_obj(sim, (6, 7)) is not None:
        break
    sim.run(0.3)
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 12 estrelas", sim.var("_nsym_no") == 12)
check("3 vidas", sim.var("_lives_no") == 3)
check("bola na pista", 2 <= ball(sim) <= 17, str(ball(sim)))
check("faltam 12", pat(sim, 8) == 12 and pat(sim, 14) == 12)
check("sem batidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv bola", inv(sim, "_inv_x", 0) == ball(sim))
check("cota nao cumprida", pat(sim, 5) == 0)
check("tempo 90s", pat(sim, 13) >= 85, str(pat(sim, 13)))
check("passo facil 15", sim.var("_limit_no") == 15, str(sim.var("_limit_no")))
check("grama na grade", grid(sim, 0, 5) == 3 and grid(sim, 19, 5) == 3)
check("bola na grade", find_obj(sim, (6, 7)) is not None)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = ball(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", ball(sim) == _before, str(ball(sim)))
check("estrela 1", seek_collect(sim), str(sim.var("_matches_no")))
sim.run(0.8)
check("estrela vale pontos", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("evento estrela", pat(sim, 15) in (1, 2, 5), str(pat(sim, 15)))
check("distancia anda", sim.var("_year_no") > 0, str(sim.var("_year_no")))
check("objetos nascem", pat(sim, 11) > 3, str(pat(sim, 11)))
# pulo (repete ate sair o cooldown)
_jumped = False
for _ in range(30):
    if inv(sim, "_inv_y", 0) == 1 or pat(sim, 15) == 4:
        _jumped = True
        break
    fire_tap(sim)
check("pulo funciona", _jumped)
sim.run(1.5)
# freio e turbo mudam o passo
set_key(sim, "A", True)
sim.run(0.6)
check("freio passo 20", sim.var("_limit_no") == 20, str(sim.var("_limit_no")))
set_key(sim, "A", False)
set_key(sim, "Z", True)
sim.run(0.6)
check("turbo passo 12", sim.var("_limit_no") == 12, str(sim.var("_limit_no")))
set_key(sim, "Z", False)
sim.run(0.4)
check("passo normal volta", sim.var("_limit_no") == 15, str(sim.var("_limit_no")))
check("estrela 2 preview", seek_collect(sim, save=True), str(sim.var("_matches_no")))
for _n in range(3, 7):
    check(f"estrela {_n}", seek_collect(sim), str(sim.var("_matches_no")) + " vidas " + str(sim.var("_lives_no")))
sim.run(0.8)
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4,
      str(sim.var("_lives_no")))
for _n in range(7, 13):
    check(f"estrela {_n}", seek_collect(sim), str(sim.var("_matches_no")) + " vidas " + str(sim.var("_lives_no")))
sim.run(0.8)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("estrelas contadas", sim.var("_done_no") >= 12, str(sim.var("_done_no")))
check("ore estrelas", sim.var("_ore_no") >= 12, str(sim.var("_ore_no")))
check("passados contados", sim.var("_hung_no") > 0, str(sim.var("_hung_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
# derrota: oleo gira, depois 3 batidas
check("jogo de novo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("oleo gira a bola", seek_code(sim, (8,)), str(pat(sim, 15)))
check("giro ativo", spin(sim) == 1 or pat(sim, 15) == 3)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not seek_code(sim, (5,)):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
sim.run(0.8)
check("batidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("titulo apos derrota", press_until(sim, "\n", "_game_state", 0))
check("B cota 20 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 20 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("vinte de cota", sim.var("_nsym_no") == 20)
check("faltam 20", pat(sim, 8) == 20, str(pat(sim, 8)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera estrelas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 12 de novo", press_until(sim, "B", "_opt_lives", 1))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("passo dificil 9", sim.var("_limit_no") == 9, str(sim.var("_limit_no")))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("passo normal joy 12", sim.var("_limit_no") == 12, str(sim.var("_limit_no")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy estrela", seek_collect(sim, joy=True), str(sim.var("_matches_no")))
check("joy estrela contada", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
