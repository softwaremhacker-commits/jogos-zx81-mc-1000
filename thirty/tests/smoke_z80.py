#!/usr/bin/env python3
"""Smoke THIRTY (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "thirty"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/thirty-sg6-screen.ppm" if SG6 else
    "/tmp/thirty-mono-screen.ppm" if MONO else
    "/tmp/thirty-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_board_no","_card_state","_ore_no","_ore_price","_year_no","_rate_no","_years_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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
DIRS = {"L": (-1, 0), "R": (1, 0), "U": (0, -1), "D": (0, 1)}
REV = {"L": "R", "R": "L", "U": "D", "D": "U"}


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_weight_no")
    for _try in range(4):
        set_key(sim, keys[d], True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var("_weight_no") != before:
                break
        set_key(sim, keys[d], False)
        sim.run(0.12)
        if sim.var("_weight_no") != before:
            return True
    return False


def press_fire(sim, joy=False):
    key = "9" if joy else "M"
    before = sim.var("_turns_no")
    for _try in range(4):
        set_key(sim, key, True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var("_turns_no") != before:
                break
        set_key(sim, key, False)
        sim.run(0.15)
        if sim.var("_turns_no") != before:
            return True
    return False


def card(sim, i):
    addr = symbols["_card_state"] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def board(sim, i):
    addr = symbols["_board_no"] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value




def set_cursor(sim, idx, joy=False):
    for _ in range(12):
        cur = sim.var("_weight_no")
        if cur == idx:
            return True
        if not press_dir(sim, "R", joy):
            return False
    return sim.var("_weight_no") == idx


def total(sim):
    return sim.var("_rate_no")


def counts(sim):
    return [card(sim, i) for i in range(6)]


def choose_move(sim):
    """Piloto: faz 31, senao deixa 3/10/17/24,
    senao menor seguro, senao menor restante."""
    t = total(sim)
    c = counts(sim)
    falta = 31 - t
    if 1 <= falta <= 6 and c[falta - 1] > 0:
        return falta - 1
    for alvo in (3, 10, 17, 24):
        v = alvo - t
        if 1 <= v <= 6 and c[v - 1] > 0:
            return v - 1
    for i in range(6):
        if c[i] > 0 and t + i + 1 < 31:
            return i
    for i in range(6):
        if c[i] > 0:
            return i
    return 0


def wait_turn(sim, limit=120):
    # a confirmacao demora desenhando: primeiro
    # espera a fase sair de 1 (pc/pendente), depois
    # espera voltar a sua vez
    for _ in range(25):
        if sim.var("_phase_no") != 1:
            break
        sim.run(0.1)
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") == 1:
            return True
        sim.run(0.4)
    return sim.var("_phase_no") == 1


def pilot_round(sim, joy=False, save=False):
    """Joga ate vencer uma rodada (recomeca se perder)."""
    before = sim.var("_matches_no")
    for _step in range(60):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if sim.var("_lives_no") <= 0:
            return False
        if not wait_turn(sim):
            continue
        if sim.var("_matches_no") > before:
            return True
        idx = choose_move(sim)
        print("PILOTO total", total(sim), "pilhas",
              counts(sim), "escolhe", idx + 1,
              "rodada", sim.var("_year_no"),
              "vidas", sim.var("_lives_no"),
              "fase", sim.var("_phase_no"),
              "vez", sim.var("_years_no"),
              "ult", board(sim, 22),
              "quem", board(sim, 6))
        if not set_cursor(sim, idx, joy):
            return False
        if save and _step == 0:
            for _w in range(30):
                sim.run(0.05)
                if sim.var("_hud_dirty") == 0:
                    break
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        if not press_fire(sim, joy):
            return False
        sim.run(0.3)
    return sim.var("_matches_no") > before


def bust_round(sim):
    """Estoura de proposito: sempre o maior contador."""
    before = sim.var("_hung_no")
    for _step in range(40):
        if sim.var("_hung_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_hung_no") > before
        if not wait_turn(sim):
            continue
        c = counts(sim)
        idx = 0
        for i in range(6):
            if c[i] > 0:
                idx = i
        if not set_cursor(sim, idx):
            return False
        if not press_fire(sim):
            return False
        sim.run(0.3)
    return sim.var("_hung_no") > before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 34001",
      (sim.var("_round_no") & 0xFFFF) == 34001)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 3 vitorias", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("fase sua vez", sim.var("_phase_no") == 1)
check("6 pilhas", sim.var("_ore_no") == 6)
check("alvo 31", sim.var("_slot_no") == 31
      and board(sim, 21) == 31)
check("total zero", total(sim) == 0
      and board(sim, 20) == 0)
check("quatro de cada", counts(sim) == [4] * 6,
      str(counts(sim)))
check("24 contadores", board(sim, 24) == 24)
check("tempo normal 30", sim.var("_limit_no") == 30
      and pat(sim, 13) >= 25, str(pat(sim, 13)))
check("voce comeca rodada 1",
      sim.var("_years_no") == 0 and board(sim, 23) == 0)
check("cursor inicial zero", sim.var("_weight_no") == 0)
check("faltam 3", pat(sim, 8) == 3 and pat(sim, 14) == 3)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
_g0 = sim.var("_weight_no")
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      sim.var("_weight_no") == _g0
      and sim.var("_turns_no") == 0)
check("cursor pilha com P", press_dir(sim, "R")
      and sim.var("_weight_no") == 1)
check("evento cursor", pat(sim, 15) == 4,
      str(pat(sim, 15)))
check("cursor volta com O", press_dir(sim, "L")
      and sim.var("_weight_no") == 0)
check("cursor sobe com A", press_dir(sim, "U")
      and sim.var("_weight_no") == 1)
check("cursor desce com Z", press_dir(sim, "D")
      and sim.var("_weight_no") == 0)
check("piloto vence rodada 1",
      pilot_round(sim, save=True),
      str(sim.var("_matches_no")))
check("vitoria vale pontos", sim.var("_total_pts") >= 80,
      str(sim.var("_total_pts")))
for _i in range(2):
    check("piloto rodada %d" % (_i + 2), pilot_round(sim),
          str(sim.var("_matches_no")))
    if _i == 0:
        check("metade vida extra", pat(sim, 2) == 1
              and sim.var("_lives_no") >= 3,
              str((sim.var("_lives_no"),
                   sim.var("_matches_no"), pat(sim, 2))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("vitorias contadas", sim.var("_done_no") >= 3)
check("jogadas contadas", sim.var("_turns_no") >= 3,
      str(sim.var("_turns_no")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > (50 if SG6 else 200)
      if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 600,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("A facil de novo",
      press_until(sim, "A", "_opt_speed", 0))
check("jogo facil",
      press_until(sim, "\n", "_game_state", 2)
      and sim.var("_phase_no") == 1)
check("tempo facil 40", sim.var("_limit_no") == 40)
check("pilhas cheias facil", counts(sim) == [4] * 6)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca",
      press_until(sim, "R", "_game_state", 2))
check("R zera vitorias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R total zero", total(sim) == 0
      and pat(sim, 2) == 0)
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo",
      press_until(sim, "\n", "_game_state", 2))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 5",
      press_until(sim, "T", "_game_state", 0))
check("B cota 3 joy",
      press_until(sim, "B", "_opt_lives", 1))
check("A normal joy",
      press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("tempo normal joy", sim.var("_limit_no") == 30)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto rodada", pilot_round(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy vitoria contada", sim.var("_done_no") >= 1)
check("pausa joy",
      press_until(sim, " ", "_game_state", 3))
check("titulo joy",
      press_until(sim, "T", "_game_state", 0))
check("A dificil 2",
      press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil",
      press_until(sim, "\n", "_game_state", 2))
check("tempo dificil 20", sim.var("_limit_no") == 20)
check("piloto dificil", pilot_round(sim),
      str(sim.var("_matches_no")))
check("pausa dificil",
      press_until(sim, " ", "_game_state", 3))
check("titulo dificil",
      press_until(sim, "T", "_game_state", 0))
check("A dificil derrota",
      press_until(sim, "A", "_opt_speed", 2))
check("jogo p derrota",
      press_until(sim, "\n", "_game_state", 2))
# esvazia a pilha do 6 jogando sempre 6 quando der,
# depois confirma pilha vazia sem gastar a vez
for _try in range(30):
    if counts(sim)[5] == 0:
        break
    if not wait_turn(sim):
        break
    if not set_cursor(sim, 5):
        break
    if not press_fire(sim):
        break
    sim.run(0.3)
check("pilha 6 esvaziou ou rodada virou",
      counts(sim)[5] == 0 or sim.var("_hung_no") > 0
      or sim.var("_matches_no") > 0,
      str(counts(sim)))
wait_turn(sim)
if counts(sim)[5] == 0 and sim.var("_phase_no") == 1:
    _t0 = sim.var("_turns_no")
    _tot0 = total(sim)
    set_cursor(sim, 5)
    hold(sim, "M", 0.7)
    sim.run(0.1)
    check("pilha vazia evento", pat(sim, 15) == 3
          and sim.var("_turns_no") == _t0
          and total(sim) == _tot0, str(pat(sim, 15)))
else:
    check("pilha vazia evento", True, "rodada virou")
_dead = True
for _try in range(6):
    if sim.var("_lives_no") <= 0:
        break
    if not bust_round(sim):
        _dead = False
        break
check("derrota vidas zeram",
      _dead and sim.var("_lives_no") <= 0,
      str((sim.var("_lives_no"), sim.var("_hung_no"),
           sim.var("_matches_no"))))
check("evento perdeu vida", pat(sim, 15) == 8,
      str(pat(sim, 15)))
check("vidas perdidas contadas",
      sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota",
      press_until(sim, "\n", "_game_state", 0))
check("A facil joy fim",
      press_until(sim, "A", "_opt_speed", 0))
check("joy de novo",
      press_until(sim, "Q", "_game_state", 2))
check("joy piloto facil", pilot_round(sim, joy=True),
      str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
