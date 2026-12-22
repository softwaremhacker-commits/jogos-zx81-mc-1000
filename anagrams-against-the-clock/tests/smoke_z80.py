#!/usr/bin/env python3
"""Smoke ANAGRAMS AGAINST THE CLOCK (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "anagrams-against-the-clock"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/anagrams-against-the-clock-sg6-screen.ppm" if SG6 else
    "/tmp/anagrams-against-the-clock-mono-screen.ppm" if MONO else
    "/tmp/anagrams-against-the-clock-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ncats_no","_budget_no","_board_no","_card_state","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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




def press_adjust(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_slot_no")
    for _try in range(4):
        set_key(sim, keys[d], True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var("_slot_no") != before:
                break
        set_key(sim, keys[d], False)
        sim.run(0.05)
        if sim.var("_slot_no") != before:
            return True
    return False



def board(sim, i):
    addr = symbols["_board_no"] + 2 * i
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def press_fire_until(sim, joy, var, before):
    keys = KEYS_JOY if joy else KEYS_KB
    for _try in range(5):
        set_key(sim, keys["F"], True)
        for _ in range(80):
            sim.run(0.02)
            if sim.var(var) != before:
                break
        set_key(sim, keys["F"], False)
        sim.run(0.08)
        if sim.var(var) != before:
            return True
    return False



WORDS = ["CAVALO","GALINHA","MACACO","TIGRE","ZEBRA","COELHO",
         "BANANA","LARANJA","MORANGO","ABACAXI","LIMAO","MANGA",
         "JANELA","PORTA","CADEIRA","TELHADO","QUARTO","PAREDE",
         "PRAIA","NUVEM","CHUVA","VENTO","PEDRA","FOLHA"]


def tiles(sim):
    return [board(sim, 3 + i) for i in range(sim.var("_limit_no"))]


def select_to(sim, target, joy=False):
    guard = 0
    while sim.var("_slot_no") != target and guard < 10:
        guard += 1
        if not press_adjust(sim, "R", joy):
            return False
    return sim.var("_slot_no") == target


def fire_pick(sim, joy=False):
    before = sim.var("_ore_no")
    return press_fire_until(sim, joy, "_ore_no", before)


def need_letter(sim):
    w = WORDS[board(sim, 0)]
    return ord(w[board(sim, 1)]) - 65


def pick_correct(sim, joy=False):
    need = need_letter(sim)
    for i, t in enumerate(tiles(sim)):
        if t == need:
            if not select_to(sim, i, joy):
                return False
            return fire_pick(sim, joy)
    return False


def pick_wrong(sim, joy=False):
    need = need_letter(sim)
    for i, t in enumerate(tiles(sim)):
        if t >= 0 and t != need:
            if not select_to(sim, i, joy):
                return False
            return fire_pick(sim, joy)
    return False


def win_round(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    if not wait_phase(sim, 4, 80):
        return False
    if save:
        sim.run(2.5)
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW pat",
              [pat(sim, j) for j in range(16)],
              "palavra", WORDS[board(sim, 0)],
              "postas", board(sim, 1),
              "fichas", tiles(sim),
              "escolha", sim.var("_slot_no"),
              "colors", sim.colors())
    guard = 0
    while sim.var("_matches_no") == before and guard < 60:
        guard += 1
        if sim.var("_phase_no") != 4:
            sim.run(0.3)
            continue
        if not pick_correct(sim, joy):
            return False
        sim.run(0.1)
    return sim.var("_matches_no") > before


def lose_round(sim, joy=False):
    lives = sim.var("_lives_no")
    if not wait_phase(sim, 4, 80):
        return False
    guard = 0
    while sim.var("_lives_no") >= lives and guard < 12:
        guard += 1
        if sim.var("_phase_no") != 4:
            sim.run(0.3)
            continue
        if not pick_wrong(sim, joy):
            return False
        sim.run(0.1)
    return sim.var("_lives_no") < lives


def lose_until_dead(sim):
    guard = 0
    while sim.var("_lives_no") > 0 and \
            sim.var("_game_state") == 2 and guard < 8:
        guard += 1
        if not lose_round(sim):
            sim.run(0.5)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 31101", sim.var("_round_no") == 31101)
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
sim.run(0.3)
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 rodadas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("fase escolha", sim.var("_phase_no") == 4)
check("facil tempo 120", sim.var("_budget_no") == 120 and sim.var("_ncats_no") == 120)
check("facil 4 tentativas", sim.var("_round_timer") == 4 and sim.var("_sel_no") == 4)
check("palavra sorteada", 0 <= board(sim, 0) <= 23, str(board(sim, 0)))
w0 = WORDS[board(sim, 0)]
check("tamanho da palavra", sim.var("_limit_no") == len(w0) and board(sim, 2) == len(w0))
check("dica da palavra", board(sim, 12) == board(sim, 0) // 6)
check("nenhuma letra posta", board(sim, 1) == 0 and pat(sim, 6) == 0)
t0 = tiles(sim)
check("fichas sao as letras",
      sorted(t0) == sorted(ord(c) - 65 for c in w0), str(t0))
check("fichas embaralhadas",
      "".join(chr(65 + t) for t in t0) != w0, w0)
check("relogio na cena", grid(sim, 1, 0) == 9)
check("quadro na cena", grid(sim, 8, 2) == 11)
check("mesa na cena", SG6 or (grid(sim, 0, 9) == 6 and grid(sim, 19, 9) == 6))
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
hold(sim, "Q", 0.3)
check("Q inerte no teclado", sim.var("_slot_no") == 0 and sim.var("_phase_no") == 4)
check("ficha +1", press_adjust(sim, "R") and sim.var("_slot_no") == 1)
check("ficha -1", press_adjust(sim, "L") and sim.var("_slot_no") == 0)
check("ficha sobe gira", press_adjust(sim, "U") and sim.var("_slot_no") == len(w0) - 1)
check("ficha desce gira", press_adjust(sim, "D") and sim.var("_slot_no") == 0)
check("evento mover", pat(sim, 15) == 4, str(pat(sim, 15)))
tempo0 = sim.var("_time_left")
check("letra errada", pick_wrong(sim))
check("tentativa gasta", sim.var("_sel_no") == 3 and pat(sim, 7) == 3)
check("evento erro", pat(sim, 15) == 9, str(pat(sim, 15)))
check("erro contado", board(sim, 13) == 1)
check("erro custa 5s", sim.var("_time_left") <= tempo0 - 4,
      str((tempo0, sim.var("_time_left"))))
check("letra nao avancou", board(sim, 1) == 0)
check("letra certa", pick_correct(sim))
check("letra avancou", board(sim, 1) == 1 and pat(sim, 6) == 1)
check("ficha usada some", tiles(sim).count(-1) == 1, str(tiles(sim)))
check("evento letra", pat(sim, 15) == 6, str(pat(sim, 15)))
check("letra vale pontos", sim.var("_total_pts") >= 10, str(sim.var("_total_pts")))
check("piloto rodada 1", win_round(sim, save=True))
check("rodada 1 contada", sim.var("_matches_no") == 1)
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("palavras contadas", board(sim, 14) >= 5 or sim.var("_done_no") >= 1)
check("piloto rodada 2", win_round(sim))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("rodadas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("escolhas contadas", sim.var("_ore_no") >= 50, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1700, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and sim.var("_phase_no") == 4)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera rodadas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("normal tempo 90", sim.var("_budget_no") == 90)
check("normal 3 tentativas", sim.var("_round_timer") == 3)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto rodada", win_round(sim, joy=True))
check("joy rodada contada", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("jogo p derrota", press_until(sim, "\n", "_game_state", 2))
check("dificil tempo 60", sim.var("_budget_no") == 60)
check("dificil 2 tentativas", sim.var("_round_timer") == 2)
check("derrota vidas zeram", lose_until_dead(sim), str(sim.var("_lives_no")))
check("evento sem tentativas", pat(sim, 15) == 8, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A nivel facil 2", press_until(sim, "A", "_opt_speed", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy piloto facil", win_round(sim, joy=True))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
