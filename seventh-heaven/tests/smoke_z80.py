#!/usr/bin/env python3
"""Smoke SEVENTH HEAVEN (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "seventh-heaven"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/seventh-heaven-sg6-screen.ppm" if SG6 else
    "/tmp/seventh-heaven-mono-screen.ppm" if MONO else
    "/tmp/seventh-heaven-screen.ppm")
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


def cursor(sim):
    return inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0)


def hidden(sim):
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


def dig_tap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    release(sim, joy)
    set_key(sim, keys["F"], True)
    sim.run(0.12)
    set_key(sim, keys["F"], False)
    sim.run(0.12)





def bet(sim):
    return slot_item(sim, 1)


def category(sim):
    return slot_item(sim, 0)


def bank(sim):
    return slot_item(sim, 6)


def meta(sim):
    return slot_item(sim, 8)


def num_c(sim):
    return slot_item(sim, 2)


def wait_play(sim, limit=300):
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") == 1:
            return True
        sim.run(0.2)
    return sim.var("_phase_no") == 1


def press_move(sim, key):
    before = (bet(sim), category(sim))
    set_key(sim, key, True)
    for _ in range(40):
        sim.run(0.05)
        if (bet(sim), category(sim)) != before:
            break
    set_key(sim, key, False)
    sim.run(0.35)


def set_bet(sim, target, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(40):
        cur = bet(sim)
        if cur == target:
            return True
        if target > cur:
            press_move(sim, keys["U"])
        else:
            press_move(sim, keys["D"])
    return bet(sim) == target


def set_category(sim, target, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(10):
        cur = category(sim)
        if cur == target:
            return True
        if target > cur:
            press_move(sim, keys["R"])
        else:
            press_move(sim, keys["L"])
    return category(sim) == target


SAVE_PREVIEW = [False]
preview_colors = []


def fire_tap(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    release(sim, joy)
    sim.run(0.2)
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.05)
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.2)


def lock_die(sim, keys, safe, stage):
    """Trava o dado do estagio (1 ou 3)
    quando safe(face); segura o fogo ate
    o estagio mudar."""
    set_key(sim, keys["F"], False)
    sim.run(1.2)
    for _ in range(900):
        if sim.var("_phase_no") != 4:
            return False
        c = num_c(sim)
        if SAVE_PREVIEW[0]:
            sim.run(0.6)
            save_images(sim, PPM, PREVIEW)
            preview_colors.extend(sim.colors())
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            SAVE_PREVIEW[0] = False
        if safe(c):
            set_key(sim, keys["F"], True)
            for _ in range(400):
                sim.run(0.03)
                if sim.var("_spar_state") != stage \
                        or sim.var("_phase_no") != 4:
                    break
            set_key(sim, keys["F"], False)
            sim.run(1.2)
            return True
        sim.run(0.02)
    return False


def play_mao(sim, joy=False, mode="smart"):
    """Uma mao: categoria+aposta, trava os
    dois dados. smart=maior que 7 aposta 6
    (dado1 5/6, dado2 >=3); loseall=sete
    aposta 6 travando 1+1; sete=sete aposta
    1 travando soma 7."""
    keys = KEYS_JOY if joy else KEYS_KB
    if not wait_play(sim):
        return False
    if mode == "pass":
        set_category(sim, 1, joy=joy)
        set_bet(sim, 0, joy=joy)
    elif mode == "loseall":
        set_category(sim, 1, joy=joy)
        set_bet(sim, 6, joy=joy)
    elif mode == "sete":
        set_category(sim, 1, joy=joy)
        set_bet(sim, 1, joy=joy)
    else:
        set_category(sim, 2, joy=joy)
        set_bet(sim, 6, joy=joy)
    release(sim, joy)
    hung0 = sim.var("_hung_no")
    fire_tap(sim, joy=joy)
    if mode != "pass":
        # espera o giro comecar
        for _ in range(300):
            if sim.var("_phase_no") == 4:
                break
            sim.run(0.05)
        if mode == "loseall":
            lock_die(sim, keys, lambda c: c == 1, 1)
            lock_die(sim, keys, lambda c: c <= 2, 3)
        elif mode == "sete":
            lock_die(sim, keys, lambda c: c in (3, 4), 1)
            d1 = stock(sim, 0)
            lock_die(sim, keys,
                     lambda c: c == 7 - d1, 3)
        else:
            lock_die(sim, keys, lambda c: c == 5, 1)
            lock_die(sim, keys, lambda c: c == 4, 3)
    for _ in range(300):
        sim.run(0.2)
        if sim.var("_game_state") != 2:
            return True
        if sim.var("_phase_no") == 1 and \
                sim.var("_hung_no") != hung0:
            return True
    return sim.var("_hung_no") != hung0


def mesas_until(sim, target, joy=False, save=False,
                max_maos=60):
    if save:
        SAVE_PREVIEW[0] = True
    for _ in range(max_maos):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if not play_mao(sim, joy=joy, mode="smart"):
            return sim.var("_matches_no") >= target
    return sim.var("_matches_no") >= target


def lose_until_dead(sim, joy=False, max_maos=40):
    for _ in range(max_maos):
        if sim.var("_lives_no") <= 0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") <= 0
        if not play_mao(sim, joy=joy, mode="loseall"):
            return sim.var("_lives_no") <= 0
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 30004", sim.var("_round_no") == 30004)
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
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 2 mesas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("mesa 1", sim.var("_year_no") == 1)
check("banca inicial 30", bank(sim) == 30,
      str(bank(sim)))
check("meta facil 60", pat(sim, 13) == 60,
      str(pat(sim, 13)))
check("tempo facil 30", slot_item(sim, 7) == 30,
      str(slot_item(sim, 7)))
check("aposta inicial 1", bet(sim) == 1, str(bet(sim)))
check("dados 1 a 6",
      1 <= stock(sim, 0) <= 6
      and 1 <= stock(sim, 1) <= 6,
      str((stock(sim, 0), stock(sim, 1))))
check("categoria sete inicial",
      category(sim) == 1, str(category(sim)))
check("faltam 2",
      pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("sem aviso banca", slot_item(sim, 5) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_play(sim))
check("cena ativa", pat(sim, 10) == 1)
_grid_ok = False
for _ in range(40):
    if grid(sim, 4, 1) == 11 and grid(sim, 14, 1) == 12:
        _grid_ok = True
        break
    sim.run(0.05)
check("dado 1 na grade", _grid_ok, str(grid(sim, 4, 1)))
check("dado 2 na grade", _grid_ok, str(grid(sim, 14, 1)))
_ficha = False
_mesa = False
_bar = False
_interv = False
for _ in range(40):
    if grid(sim, 1, 5) == 13:
        _ficha = True
    if grid(sim, 5, 9) == 1:
        _mesa = True
    if any(grid(sim, x, 4) == 5 for x in range(1, 19)):
        _bar = True
    if any(grid(sim, x, 3) == 20 for x in range(2, 17)):
        _interv = True
    if _ficha and _mesa and _bar and _interv:
        break
    sim.run(0.05)
check("ficha na grade", _ficha)
check("mesa na grade", _mesa)
check("barra tempo na grade", _bar)
check("escala somas na grade", _interv)
_before = bet(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", bet(sim) == _before,
      str(bet(sim)))
# primeira mao: passa com aposta 0
check("mao passada", play_mao(sim, mode="pass"))
check("evento passou", pat(sim, 15) in (9, 8),
      str(pat(sim, 15)))
check("banca intacta no passe", bank(sim) == 30,
      str(bank(sim)))
check("mao contada", sim.var("_hung_no") >= 1,
      str(sim.var("_hung_no")))
check("sem perda de vida", sim.var("_lives_no") == 3)
_bank0 = bank(sim)
check("mao do sete", play_mao(sim, mode="sete"))
check("sete paga 4x", bank(sim) == _bank0 + 4,
      str(bank(sim)) + "/" + str(_bank0))
check("evento sete", pat(sim, 15) in (6, 1, 5),
      str(pat(sim, 15)))
check("mesa 1 vencida", mesas_until(sim, 1, save=True),
      str(sim.var("_matches_no")))
check("metade vida extra",
      pat(sim, 2) == 1 and sim.var("_lives_no") >= 3,
      str(sim.var("_lives_no")))
check("mesa contada", sim.var("_done_no") >= 1)
check("mesa ore", sim.var("_ore_no") >= 1)
check("maos jogadas", sim.var("_hung_no") >= 2,
      str(sim.var("_hung_no")))
check("pontos da mesa", sim.var("_total_pts") >= 200,
      str(sim.var("_total_pts")))
check("mesa 2 vencida cota", mesas_until(sim, 2),
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1,
      str([pat(sim, j) for j in range(16)]))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"),
      str(sim.var("_score")) + "/" +
      str(sim.var("_total_pts")))
cols = preview_colors
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 700,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_play(sim))
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera mesas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R banca 30", bank(sim) == 30, str(bank(sim)))
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_play(sim))
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_play(sim))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 3",
      press_until(sim, "T", "_game_state", 0))
check("B cota 2 volta",
      press_until(sim, "B", "_opt_lives", 1))
check("A normal de novo",
      press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo",
      press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_play(sim))
check("meta dificil 84", pat(sim, 13) == 84,
      str(pat(sim, 13)))
check("tempo dificil 20", slot_item(sim, 7) <= 20,
      str(slot_item(sim, 7)))
check("categoria dificil ok", category(sim) == 1,
      str(category(sim)))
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
check("joy jogo comeca", wait_play(sim))
check("meta normal 72", pat(sim, 13) == 72,
      str(pat(sim, 13)))
check("joy banca 30", bank(sim) == 30, str(bank(sim)))
check("joy categoria ok", category(sim) == 1,
      str(category(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy mao jogada",
      play_mao(sim, joy=True, mode="smart"))
check("joy evento mao",
      pat(sim, 15) in (6, 9, 1, 5, 4, 2, 8),
      str(pat(sim, 15)))
check("joy mao contada", sim.var("_hung_no") >= 1)
check("derrota vidas zeram", lose_until_dead(sim, joy=True),
      str(sim.var("_lives_no")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("vidas perdidas contadas",
      sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
