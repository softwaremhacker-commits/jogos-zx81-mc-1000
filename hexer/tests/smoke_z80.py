#!/usr/bin/env python3
"""Smoke HEXER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hexer"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hexer-sg6-screen.ppm" if SG6 else
    "/tmp/hexer-mono-screen.ppm" if MONO else
    "/tmp/hexer-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_bank_no","_debt_no","_goal_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_phrase_txt","__BSS_END_head"):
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


def cursor(sim):
    return (pat(sim, 6), pat(sim, 7))


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = cursor(sim)
    set_key(sim, keys[d], True)
    for _ in range(50):
        sim.run(0.03)
        if cursor(sim) != before or sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[d], False)
    sim.run(0.05)


def phrase(sim):
    addr = symbols["_phrase_txt"]
    out = []
    for i in range(32):
        b = sim.m.memory[addr + i]
        if b == 0:
            break
        out.append(chr(b))
    return "".join(out)


def goto_letter(sim, ch, joy=False):
    idx = ord(ch) - 65
    col, row = idx % 13, idx // 13
    for _ in range(30):
        cx, cy = cursor(sim)
        if cx == col and cy == row:
            return True
        if cy != row:
            press_dir(sim, "D", joy)
        elif (col - cx) % 13 <= 6:
            press_dir(sim, "R", joy)
        else:
            press_dir(sim, "L", joy)
    return cursor(sim) == (col, row)


def pick(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.3)
    set_key(sim, keys["F"], True)
    sim.run(0.35)
    set_key(sim, keys["F"], False)
    sim.run(0.4)


def board(sim):
    return [grid(sim, i, 0) for i in range(16)]


def goto_pos(sim, idx, joy=False):
    for _ in range(40):
        cx = pat(sim, 6)
        if cx == idx:
            return True
        if (idx - cx) % 16 <= 8:
            press_dir(sim, "R", joy)
        else:
            press_dir(sim, "L", joy)
    return pat(sim, 6) == idx


def optimal_pair(sim):
    b = board(sim)
    for a in range(16):
        if b[a] != a and b[b[a]] == a:
            return a, b[a]
    for a in range(16):
        if b[a] != a:
            return a, b.index(a)
    return None


def bad_pair(sim):
    b = board(sim)
    inc = [i for i in range(16) if b[i] != i]
    for a in inc:
        for c in inc:
            if c > a and b[c] != a and b[a] != c:
                return a, c
    return optimal_pair(sim)


def wait_turn(sim, limit=200):
    for _ in range(limit):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_phase_no") == 1 and sim.var("_game_state") == 2:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == 1


def play_turn(sim, joy=False, bad=False):
    if not wait_turn(sim):
        return False
    if sim.var("_game_state") != 2:
        return True
    pair = bad_pair(sim) if bad else optimal_pair(sim)
    if pair is None:
        return wait_turn(sim)
    a, c = pair
    if grid(sim, 17, 0) != 0:
        if not goto_pos(sim, grid(sim, 17, 0) - 1, joy):
            return False
        pick(sim, joy)
    if not goto_pos(sim, a, joy):
        return False
    pick(sim, joy)
    if grid(sim, 17, 0) != a + 1:
        pick(sim, joy)
    if not goto_pos(sim, c, joy):
        return False
    pick(sim, joy)
    if grid(sim, 17, 0) != 0 and sim.var("_phase_no") == 1:
        pick(sim, joy)
    return wait_turn(sim)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 6071", sim.var("_round_no") == 6071)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 36", press_until(sim, "B", "_opt_lives", 0))
check("B cota 24", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 24 pontos", sim.var("_nsym_no") == 24)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("hung rodada 1", sim.var("_hung_no") == 1)
check("cursor pos 0", cursor(sim) == (0, 0), str(cursor(sim)))
check("pontos voce zero", sim.var("_slot_no") == 0 and pat(sim, 13) == 0)
_b = board(sim)
check("fileira permutacao", sorted(_b) == list(range(16)), str(_b))
check("nenhum no lugar", all(_b[i] != i for i in range(16)), str(_b))
check("certos zero", sim.var("_weight_no") == 0 and sim.var("_limit_no") == 16)
check("faltam 24", pat(sim, 8) == 24 and pat(sim, 14) == 24)
check("sem rodadas suas", sim.var("_ore_no") == 0)
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv cursor", inv(sim, "_inv_x", 0) == 0 and inv(sim, "_inv_y", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
check("grid cursor", grid(sim, 16, 0) == 0)
check("grid sem marca", grid(sim, 17, 0) == 0)
check("grid pontos zero", grid(sim, 18, 0) == 0 and grid(sim, 19, 0) == 0)
check("grid certos zero", grid(sim, 20, 0) == 0)
check("frase fileira", len(phrase(sim)) == 16, phrase(sim))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = cursor(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor(sim) == _before, str(cursor(sim)))
# marca e cancela sem custo
pick(sim)
check("marca posicao", grid(sim, 17, 0) == 1 and pat(sim, 15) == 9,
      str((grid(sim, 17, 0), pat(sim, 15))))
pick(sim)
check("cancela marca", grid(sim, 17, 0) == 0 and sim.var("_matches_no") == 0)
check("piloto turno 1", play_turn(sim), str(sim.var("_matches_no")))
check("ponto de duelo", sim.var("_matches_no") >= 1, str(sim.var("_matches_no")))
check("placar do ponto", sim.var("_total_pts") >= 40, str(sim.var("_total_pts")))
check("cpu jogou", sim.var("_turns_no") >= 2, str(sim.var("_turns_no")))
# preview com marca visivel
_pair = optimal_pair(sim)
if _pair is not None and sim.var("_phase_no") == 1:
    goto_pos(sim, _pair[0])
    pick(sim)
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "fileira", phrase(sim), "cursor", cursor(sim),
      "colors", sim.colors())
check("preview salvo", True)
if grid(sim, 17, 0) != 0:
    pick(sim)
_half_ok = False
_turns = 0
while (sim.var("_matches_no") < 24 or sim.var("_done_no") < 2) and sim.var("_game_state") == 2 and _turns < 80:
    if not play_turn(sim):
        break
    _turns += 1
    if sim.var("_matches_no") >= 12 and pat(sim, 2) == 1:
        _half_ok = True
check("piloto cota 24", sim.var("_matches_no") >= 24, str(sim.var("_matches_no")))
check("metade vida extra", _half_ok and sim.var("_lives_no") >= 3,
      str(sim.var("_lives_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("rodadas fechadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("rodadas suas", sim.var("_ore_no") >= 1, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
sim.run(1.0)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("rodada nova 1", sim.var("_hung_no") == 1 and sim.var("_matches_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera pontos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 36 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 36 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("36 de cota", sim.var("_nsym_no") == 36)
check("faltam 36", pat(sim, 8) == 36, str(pat(sim, 8)))
check("pausa cota 36", press_until(sim, " ", "_game_state", 3))
check("titulo cota 36", press_until(sim, "T", "_game_state", 0))
check("B cota 24 joy", press_until(sim, "B", "_opt_lives", 1))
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
_joy_turns = 0
while sim.var("_done_no") < 1 and sim.var("_game_state") == 2 and _joy_turns < 40:
    if not play_turn(sim, joy=True):
        break
    _joy_turns += 1
check("joy piloto rodada", sim.var("_done_no") >= 1, str(sim.var("_done_no")))
check("joy pontos", sim.var("_matches_no") >= 1, str(sim.var("_matches_no")))
check("joy pausa", press_until(sim, " ", "_game_state", 3))
check("joy titulo", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("derrota comeca", press_until(sim, "\n", "_game_state", 2))
_bad_turns = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2 and _bad_turns < 200:
    if not play_turn(sim, bad=True):
        break
    _bad_turns += 1
check("derrota vidas zeram", sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento vida", pat(sim, 15) == 3, str(pat(sim, 15)))
check("vidas perdidas 3", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
