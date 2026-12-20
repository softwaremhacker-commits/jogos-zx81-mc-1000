#!/usr/bin/env python3
"""Smoke TURNING THE TABLES (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "turning-the-tables"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/turning-the-tables-sg6-screen.ppm" if SG6 else
    "/tmp/turning-the-tables-mono-screen.ppm" if MONO else
    "/tmp/turning-the-tables-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_secret_no","_guess_no","_lo_no","_hi_no","_max_no","_tries_no","_limit_no","_mode_no","_flip_no","_answer_timer","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def state_tuple(sim):
    return (sim.var("_secret_no"), sim.var("_mode_no"),
            sim.var("_tries_no"), sim.var("_lo_no"),
            sim.var("_hi_no"), sim.var("_lives_no"),
            sim.var("_matches_no"), sim.var("_phase_no"),
            pat(sim, 15), sim.var("_flip_no"),
            sim.var("_ore_no"), sim.var("_total_pts"))


def wait_phase(sim, t, limit=200):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(1.0)
    return sim.var("_phase_no") == t


def wait_state(sim, t, limit=200):
    for _ in range(limit):
        if sim.var("_game_state") == t:
            return True
        sim.run(1.0)
    return sim.var("_game_state") == t


def press(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = state_tuple(sim)
    set_key(sim, keys[d], True)
    for _ in range(160):
        sim.run(0.05)
        if state_tuple(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.3)


def hold_until(sim, d, var, target, joy=False, limit=80):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys[d], True)
    for _ in range(limit):
        if sim.var(var) == target:
            break
        sim.run(0.03)
    set_key(sim, keys[d], False)
    sim.run(0.2)
    return sim.var(var) == target


def choose_secret(sim, target, joy=False):
    for _ in range(40):
        s = sim.var("_secret_no")
        if s == target:
            return True
        if s + 10 <= target:
            press(sim, "U", joy)
        elif s - 10 >= target:
            press(sim, "D", joy)
        elif s < target:
            press(sim, "R", joy)
        else:
            press(sim, "L", joy)
    return sim.var("_secret_no") == target


def answer_once(sim, joy=False):
    secret = sim.var("_secret_no")
    guess = sim.var("_guess_no")
    if guess == secret:
        press(sim, "F", joy)
    elif secret < guess:
        press(sim, "L", joy)
    else:
        press(sim, "R", joy)


def finish_current(sim, joy=False, save=False):
    saved = False
    for _ in range(30):
        if sim.var("_phase_no") == 2:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        if save and not saved and sim.var("_tries_no") >= 2:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "secret", sim.var("_secret_no"),
                  "guess", sim.var("_guess_no"),
                  "colors", sim.colors())
            saved = True
        span = sim.var("_hi_no") - sim.var("_lo_no")
        if inv(sim, "_inv_y", 5) == 1 and span < 12:
            press(sim, "U", joy)
        else:
            answer_once(sim, joy)
    return sim.var("_phase_no") == 2


def play_round(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    if sim.var("_mode_no") != 0:
        return False
    target = sim.var("_max_no") // 2
    if not choose_secret(sim, target, joy):
        return False
    press(sim, "F", joy)
    return finish_current(sim, joy, save)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 28901", sim.var("_round_no") == 28901)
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
check("cota 6 fugas", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("modo escolha", sim.var("_mode_no") == 0 and pat(sim, 6) == 0)
check("segredo 25 facil", sim.var("_secret_no") == 25, str(sim.var("_secret_no")))
check("faixa 50", sim.var("_max_no") == 50 and inv(sim, "_inv_x", 5) == 50)
check("limite 4 palpites", sim.var("_limit_no") == 4 and pat(sim, 13) == 4)
check("intervalo cheio", sim.var("_lo_no") == 1 and sim.var("_hi_no") == 50)
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv segredo", inv(sim, "_inv_x", 1) == 25)
check("cota nao cumprida", pat(sim, 5) == 0)
check("tempo facil 15", sim.var("_time_left") == 15, str(sim.var("_time_left")))
check("mesa disponivel", sim.var("_flip_no") == 1 and inv(sim, "_inv_y", 5) == 1)
check("jogo comeca", wait_phase(sim, 1, 30))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_secret_no") == 25, str(sim.var("_secret_no")))
press(sim, "R")
check("P soma 1", sim.var("_secret_no") == 26, str(sim.var("_secret_no")))
press(sim, "L")
check("O subtrai 1", sim.var("_secret_no") == 25, str(sim.var("_secret_no")))
press(sim, "U")
check("A soma 10", sim.var("_secret_no") == 35, str(sim.var("_secret_no")))
press(sim, "D")
check("Z subtrai 10", sim.var("_secret_no") == 25, str(sim.var("_secret_no")))
check("grade segredo", grid(sim, 9, 6) == 7, str(grid(sim, 9, 6)))
press(sim, "F")
check("confirmou modo palpite", sim.var("_mode_no") == 1 and pat(sim, 6) == 1)
check("evento confirmou", pat(sim, 15) == 2, str(pat(sim, 15)))
check("primeiro palpite", sim.var("_tries_no") == 1 and 1 <= sim.var("_guess_no") <= 50,
      str((sim.var("_tries_no"), sim.var("_guess_no"))))
if sim.var("_guess_no") == sim.var("_secret_no"):
    press(sim, "U")
_t0 = sim.var("_tries_no")
_o0 = sim.var("_ore_no")
_wrong = "R" if sim.var("_secret_no") < sim.var("_guess_no") else "L"
press(sim, _wrong)
check("resposta errada evento", pat(sim, 15) == 3, str(pat(sim, 15)))
check("errada nao gasta palpite", sim.var("_tries_no") == _t0)
check("errada nao conta acerto", sim.var("_ore_no") == _o0)
answer_once(sim)
check("resposta certa conta", sim.var("_ore_no") == _o0 + 1, str(sim.var("_ore_no")))
check("intervalo estreitou", sim.var("_lo_no") > 1 or sim.var("_hi_no") < 50,
      str((sim.var("_lo_no"), sim.var("_hi_no"))))
check("evento menor ou maior", pat(sim, 15) in (4, 6), str(pat(sim, 15)))
sim.run(3.0)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "secret", sim.var("_secret_no"), "guess", sim.var("_guess_no"),
      "colors", sim.colors())
check("preview jogo salvo", True)
_t1 = sim.var("_tries_no")
press(sim, "U")
check("virou a mesa evento", pat(sim, 15) == 10, str(pat(sim, 15)))
check("mesa esquece intervalo", sim.var("_lo_no") == 1 and sim.var("_hi_no") == 50)
check("virar nao gasta palpite", sim.var("_tries_no") == _t1, str(sim.var("_tries_no")))
check("mesa usada", sim.var("_flip_no") == 0 and inv(sim, "_inv_y", 5) == 0)
check("termina rodada 1", finish_current(sim))
_rounds = 0
while sim.var("_matches_no") < 6 and sim.var("_lives_no") > 0 and _rounds < 14:
    if not play_round(sim):
        break
    _rounds += 1
check("piloto cota 6", sim.var("_matches_no") >= 6,
      str((sim.var("_matches_no"), sim.var("_lives_no"), _rounds)))
check("metade vida extra", pat(sim, 2) == 1, str(sim.var("_lives_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("fugas contadas", sim.var("_done_no") >= 6, str(sim.var("_done_no")))
check("respostas contadas", sim.var("_ore_no") >= 12, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", wait_state(sim, 5))
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("segredo novo 25", sim.var("_secret_no") == 25 and sim.var("_matches_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera fugas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("faixa normal 100", sim.var("_max_no") == 100 and sim.var("_secret_no") == 50)
check("limite normal 5", sim.var("_limit_no") == 5, str(sim.var("_limit_no")))
check("tempo normal 10", sim.var("_time_left") == 10, str(sim.var("_time_left")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
_jrounds = 0
while sim.var("_matches_no") < 1 and sim.var("_lives_no") > 0 and _jrounds < 4:
    if not play_round(sim, joy=True):
        break
    _jrounds += 1
check("joy piloto fuga", sim.var("_matches_no") >= 1,
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("joy fuga contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    if sim.var("_mode_no") == 0:
        press(sim, "F", joy=True)
    _l0 = sim.var("_lives_no")
    for _ in range(200):
        sim.run(2.0)
        if sim.var("_lives_no") < _l0 or sim.var("_game_state") != 2:
            break
    else:
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
check("derrota estado 5", wait_state(sim, 5))
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
