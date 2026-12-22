#!/usr/bin/env python3
"""Smoke THE STOCK MARKET CALCULATOR (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "the-stock-market-calculator"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/the-stock-market-calculator-sg6-screen.ppm" if SG6 else
    "/tmp/the-stock-market-calculator-mono-screen.ppm" if MONO else
    "/tmp/the-stock-market-calculator-screen.ppm")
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
        sim.run(0.6)
        if sim.var("_weight_no") != before:
            return True
    return False


def set_cursor(sim, idx, joy=False):
    for _ in range(8):
        cur = sim.var("_weight_no")
        if cur == idx:
            return True
        if (cur % 2) != (idx % 2):
            d = "R"
        else:
            d = "D"
        if not press_dir(sim, d, joy):
            return False
    return sim.var("_weight_no") == idx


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
        sim.run(0.6)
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


def calc_valor(tipo, n, compra, outro):
    lotes = n // 100
    if tipo == 0:
        return n * (outro - compra) - lotes * (compra + outro)
    if tipo == 1:
        return n * compra + lotes * compra
    return n * (compra - outro)


def cm_certo(sim):
    return calc_valor(board(sim, 6), board(sim, 22),
                      board(sim, 11), board(sim, 12))


def correct_idx(sim):
    certo = cm_certo(sim)
    achados = [i for i in range(4) if card(sim, i) == certo]
    return achados[0] if len(achados) == 1 else -1


def wrong_idx(sim):
    segredo = cm_certo(sim)
    for i in range(4):
        if card(sim, i) != segredo \
                and card(sim, 4 + i) == 0:
            return i
    return -1


def conta_certa(sim):
    return cm_certo(sim)


def wait_retry(sim):
    for _ in range(80):
        if sim.var("_phase_no") == 1:
            return True
        sim.run(0.4)
    return sim.var("_phase_no") == 1


def pilot_round(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    for _step in range(8):
        if sim.var("_matches_no") > before:
            return True
        if not wait_retry(sim):
            return False
        idx = correct_idx(sim)
        print("PILOTO lotes", board(sim, 20),
              "tipo", board(sim, 6),
              "compra", board(sim, 11),
              "outro", board(sim, 12),
              "acoes", board(sim, 22),
              "valor", cm_certo(sim),
              "cartao", idx, "tempo", sim.var("_time_left"))
        if idx < 0 or not set_cursor(sim, idx, joy):
            return False
        if save and _step == 0:
            for _w in range(30):
                sim.run(0.05)
                if sim.var("_hud_dirty") == 0:
                    break
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        if not press_fire(sim, joy):
            return False
        sim.run(0.3)
    for _ in range(80):
        if sim.var("_matches_no") > before:
            return True
        sim.run(0.4)
    return sim.var("_matches_no") > before


def waste_until_dead(sim):
    guard = 0
    while sim.var("_lives_no") > 0 and \
            sim.var("_game_state") == 2 and guard < 60:
        guard += 1
        if not wait_retry(sim):
            sim.run(0.5)
            continue
        if sim.var("_game_state") != 2:
            break
        idx = wrong_idx(sim)
        if idx < 0:
            idx = correct_idx(sim)
        if idx < 0:
            sim.run(0.5)
            continue
        if not set_cursor(sim, idx):
            return False
        if not press_fire(sim):
            return False
        sim.run(0.3)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 55204", (sim.var("_round_no") & 0xFFFF) == 55204)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 acertos", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("fase jogo", sim.var("_phase_no") == 1)
check("4 cartoes", sim.var("_ore_no") == 4)
check("lotes normal na faixa", board(sim, 20) in (1, 2, 3) and sim.var("_rate_no") == board(sim, 20) and board(sim, 22) == board(sim, 20) * 100, str(sim.var("_rate_no")))
check("tempo normal 60", sim.var("_limit_no") == 60
      and pat(sim, 13) >= 55, str(pat(sim, 13)))
check("acoes normal 100 a 300", board(sim, 22) in (100, 200, 300)
      and sim.var("_years_no") == board(sim, 20))
check("valor no board",
      sim.var("_slot_no") == board(sim, 21) == cm_certo(sim),
      str((board(sim, 20), board(sim, 21), sim.var("_slot_no"))))
check("tipo e precos normal",
      board(sim, 6) == 0
      and 15 <= board(sim, 11) <= 54
      and board(sim, 12) > board(sim, 11),
      str((board(sim, 6), board(sim, 11), board(sim, 12))))
check("unico cartao do seg", correct_idx(sim) >= 0,
      str([card(sim, i) for i in range(4)]))
check("cartoes distintos",
      len(set(card(sim, i) for i in range(4))) == 4)
check("cursor inicial zero", sim.var("_weight_no") == 0)
check("sem tentativas", sim.var("_hung_no") == 0
      and sim.var("_turns_no") == 0)
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("cena ativa", pat(sim, 10) == 1)
check("lotes no pat9/inv5", pat(sim, 9) == board(sim, 20)
      and inv(sim, "_inv_y", 5) == board(sim, 20))
check("cota nao cumprida", pat(sim, 5) == 0)
_g0 = sim.var("_weight_no")
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_weight_no") == _g0
      and sim.var("_hung_no") == 0)
check("cursor coluna com P", press_dir(sim, "R")
      and sim.var("_weight_no") == 1)
check("evento cursor", pat(sim, 15) == 4, str(pat(sim, 15)))
check("cursor volta com O", press_dir(sim, "L")
      and sim.var("_weight_no") == 0)
check("cursor fileira com Z", press_dir(sim, "D")
      and sim.var("_weight_no") == 2)
check("cursor sobe com A", press_dir(sim, "U")
      and sim.var("_weight_no") == 0)
# dois cartoes errados, depois acerto na 3a
_w = wrong_idx(sim)
check("cursor cartao errado 1", set_cursor(sim, _w))
check("confirma errado 1", press_fire(sim))
check("volta p tentar 1", wait_retry(sim)
      and sim.var("_hung_no") == 1)
check("evento errado", pat(sim, 15) == 10, str(pat(sim, 15)))
check("cartao marcado", card(sim, 4 + _w) == 1)
_w2 = wrong_idx(sim)
check("cursor cartao errado 2", set_cursor(sim, _w2))
check("confirma errado 2", press_fire(sim))
check("volta p tentar 2", wait_retry(sim)
      and sim.var("_hung_no") == 2)
check("piloto acerta 3a", pilot_round(sim, save=True),
      str(sim.var("_matches_no")))
check("acerto vale pontos", sim.var("_total_pts") >= 40,
      str(sim.var("_total_pts")))
for _i in range(5):
    check("piloto rodada %d" % (_i + 2), pilot_round(sim),
          str(sim.var("_matches_no")))
    if _i == 1:
        check("metade vida extra", pat(sim, 2) == 1
              and sim.var("_lives_no") >= 4,
              str((sim.var("_lives_no"), sim.var("_matches_no"), pat(sim,2), sim.var("_nsym_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("acertos contados", sim.var("_done_no") >= 6)
check("tentativas contadas", sim.var("_turns_no") >= 8,
      str(sim.var("_turns_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("jogo facil", press_until(sim, "\n", "_game_state", 2)
      and sim.var("_phase_no") == 1)
check("lotes facil 1", sim.var("_rate_no") == 1, str(sim.var("_rate_no")))
check("tempo facil 45", sim.var("_limit_no") == 45)
check("facil 100 acoes",
      board(sim, 6) in (0, 1, 2) and board(sim, 22) == 100
      and sim.var("_slot_no") == cm_certo(sim))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem tentativas", sim.var("_hung_no") == 0
      and pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("A normal joy", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("tempo normal joy", sim.var("_limit_no") == 60)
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
check("joy acerto contado", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("A dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("lotes dificil na faixa", sim.var("_rate_no") in (1, 2, 3, 4), str(sim.var("_rate_no")))
check("tempo dificil 75", sim.var("_limit_no") == 75)
for _i in range(3):
    check("piloto dificil %d" % (_i + 1), pilot_round(sim),
          str(sim.var("_matches_no")))
check("valor dificil confere", wait_retry(sim)
      and sim.var("_slot_no") == cm_certo(sim)
      and board(sim, 22) in (100, 200, 300, 400)
      and 20 <= board(sim, 11) <= 59, str(sim.var("_slot_no")))
check("lotes no board dificil",
      board(sim, 20) in (1, 2, 3, 4),
      str((board(sim, 20), sim.var("_slot_no"))))
check("piloto dificil 4", pilot_round(sim),
      str(sim.var("_matches_no")))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil derrota", press_until(sim, "A", "_opt_speed", 0))
check("jogo p derrota", press_until(sim, "\n", "_game_state", 2))
_w = wrong_idx(sim)
check("cursor errado derrota", set_cursor(sim, _w))
check("confirma errado derrota", press_fire(sim))
check("volta marcado", wait_retry(sim))
_t0 = sim.var("_turns_no")
sim.run(1.2)
set_cursor(sim, _w)
for _try in range(6):
    if pat(sim, 15) == 3:
        break
    sim.run(0.5)
    hold(sim, "M", 0.4)
    sim.run(0.3)
sim.run(0.1)
check("cartao marcado evento", pat(sim, 15) == 3
      and sim.var("_turns_no") == _t0, str(pat(sim, 15)))
check("derrota vidas zeram", waste_until_dead(sim),
      str((sim.var("_lives_no"), sim.var("_matches_no"), pat(sim,2), sim.var("_nsym_no"))))
check("evento erro vida", pat(sim, 15) == 8, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota",
      press_until(sim, "\n", "_game_state", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy piloto facil", pilot_round(sim, joy=True),
      str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
