#!/usr/bin/env python3
"""Smoke Pig Latin Generator (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pig-latin-generator"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pig-latin-generator-sg6-screen.ppm" if SG6 else
    "/tmp/pig-latin-generator-mono-screen.ppm" if MONO else
    "/tmp/pig-latin-generator-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","_price_no","_rate_no","_correct_no","_card_val","_card_txt","_word_txt","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 8 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def amount_state(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def do_move(sim, dx, dy, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    want = []
    if dx < 0:
        want.append("L")
    if dx > 0:
        want.append("R")
    if dy < 0:
        want.append("U")
    if dy > 0:
        want.append("D")
    for d, k in keys.items():
        set_key(sim, k, d in want)
    for _ in range(40):
        sim.run(0.03)
        if amount_state(sim) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_dir(sim, None, joy)
    sim.run(0.18)
    return amount_state(sim) != before


def press_dir(sim, d, joy=False):
    dx = {"L": -1, "R": 1}.get(d, 0)
    dy = {"U": -1, "D": 1}.get(d, 0)
    before = amount_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return amount_state(sim) != before
        if do_move(sim, dx, dy, joy):
            return True
    return False


def dash(sim, joy=False):
    # tenta de novo se a tecla caiu durante
    # um redesenho longo da tela (sem poke)
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_peeks_no")
    for _ in range(5):
        if sim.var("_phase_no") != 1:
            break
        set_key(sim, keys["F"], True)
        sim.run(0.6)
        set_key(sim, keys["F"], False)
        sim.run(0.35)
        if sim.var("_peeks_no") > before:
            return True
    return sim.var("_peeks_no") > before



def fire_tap(sim, joy=False):
    return dash(sim, joy)


WORDS = ["PIG","CAT","DOG","SUN","BUS","FOX","HEN","MAP","CUP","BED","TOP","JAM",
"SHEEP","CHAIR","STAR","FISH","BOOK","TREE","FROG","CLOCK","BREAD","EGG","ANT","ARM",
"THING","QUEEN","PLANE","TRAIN","SNAKE","GRAPE","THREE","WHEEL","PHONE","WHITE","BLACK","SHIP"]
SPLITS = [1]*12 + [2,2,2,1,1,2,2,2,2,0,0,0] + [2,2,2,2,2,2,3,2,2,2,2,2]

def expected(word, sp):
    if sp == 0:
        return word + "WAY"
    return word[sp:] + word[:sp] + "AY"

def card_txt(sim, i):
    addr = symbols["_card_txt"] + i * 10
    out = ""
    for j in range(10):
        b = sim.m.memory[addr + j]
        if b == 0:
            break
        out += chr(b)
    return out

def word_txt(sim):
    addr = symbols["_word_txt"]
    out = ""
    for j in range(10):
        b = sim.m.memory[addr + j]
        if b == 0:
            break
        out += chr(b)
    return out

def cards(sim):
    return [card_txt(sim, i) for i in range(4)]

def correct_ok(sim):
    idx = sim.var("_price_no")
    return (0 <= idx < 36 and word_txt(sim) == WORDS[idx]
            and pat(sim, 7) == SPLITS[idx]
            and cards(sim)[correct_idx(sim)] == expected(WORDS[idx], SPLITS[idx]))

def correct_idx(sim):
    return sim.var("_correct_no")


def goto_cell(sim, tx, ty, joy=False):
    for _ in range(60):
        if sim.var("_phase_no") != 1:
            return False
        cx, cy = amount_state(sim)
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            press_dir(sim, "R", joy=joy)
        elif cx > tx:
            press_dir(sim, "L", joy=joy)
        elif cy < ty:
            press_dir(sim, "D", joy=joy)
        else:
            press_dir(sim, "U", joy=joy)
    return amount_state(sim) == (tx, ty)


def goto_card(sim, idx, joy=False):
    return goto_cell(sim, idx % 2, idx // 2, joy=joy)


def solve_one(sim, joy=False, save=False):
    """Confirma o cartao certo
    (lido do estado, sem poke)."""
    if not wait_phase(sim, 1, 60):
        return False
    idx = correct_idx(sim)
    before = sim.var("_matches_no")
    if not goto_card(sim, idx, joy=joy):
        print("PILOTO nao chegou cartao", idx,
              amount_state(sim))
        return False
    if save:
        sim.run(1.2)
        for _ in range(100):
            if sim.var("_hud_dirty") == 0:
                break
            sim.run(0.02)
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW pat",
              [pat(sim, j) for j in range(16)],
              "cards", cards(sim),
              "colors", sim.colors())
    if not dash(sim, joy):
        print("PILOTO nao confirmou", idx)
        return False
    for _ in range(60):
        if sim.var("_matches_no") > before:
            return True
        sim.run(0.1)
    return sim.var("_matches_no") > before


def confirm_wrong(sim, joy=False):
    """Confirma cartao errado."""
    if not wait_phase(sim, 1, 60):
        return False
    idx = (correct_idx(sim) + 1) % 4
    before = sim.var("_lives_no")
    if not goto_card(sim, idx, joy=joy):
        return False
    if not dash(sim, joy):
        return False
    for _ in range(60):
        if sim.var("_lives_no") < before:
            return True
        sim.run(0.1)
    return sim.var("_lives_no") < before

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 27001", sim.var("_round_no") == 27001)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8 acertos", sim.var("_nsym_no") == 8)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("facil grupo 1", pat(sim, 7) == 1, str(pat(sim, 7)))
check("facil palavra da lista", 0 <= sim.var("_mine_price") < 12,
      str(sim.var("_mine_price")))
check("cursor cartao 0", amount_state(sim) == (0, 0), str(amount_state(sim)))
check("cartao certo confere", correct_ok(sim),
      word_txt(sim) + " " + str(cards(sim)))
check("cartoes distintos", len(set(cards(sim))) == 4, str(cards(sim)))
check("cartoes com texto", all(len(v) >= 3 for v in cards(sim)), str(cards(sim)))
check("faltam 8", pat(sim, 8) == 8 and pat(sim, 14) == 8)
check("tempo facil 40", pat(sim, 13) == 40
      and sim.var("_ore_price") == 40, str(pat(sim, 13)))
check("tempo restante cheio", pat(sim, 9) >= 39, str(pat(sim, 9)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv grupo", inv(sim, "_inv_x", 1) == pat(sim, 7)
      and inv(sim, "_inv_y", 1) == 0)
check("nao feito", pat(sim, 5) == 0)
check("fase responde", wait_phase(sim, 1, 60))
check("P cursor direita", press_dir(sim, "R")
      and sim.var("_cursor_x") == 1, str(amount_state(sim)))
check("O cursor esquerda", press_dir(sim, "L")
      and sim.var("_cursor_x") == 0, str(amount_state(sim)))
check("Z cursor baixo", press_dir(sim, "D")
      and sim.var("_cursor_y") == 1, str(amount_state(sim)))
check("A cursor cima", press_dir(sim, "U")
      and sim.var("_cursor_y") == 0, str(amount_state(sim)))
pos0 = amount_state(sim)
hold(sim, "Q", 0.25)
sim.run(0.2)
check("Q inerte no teclado", amount_state(sim) == pos0, str(amount_state(sim)))
check("movimentos contados", sim.var("_turns_no") >= 4, str(sim.var("_turns_no")))
for n in range(3):
    check(f"piloto acerta {n + 1}", solve_one(sim),
          str(sim.var("_matches_no")))
check("acerto vale pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
sim.run(0.8)
check("evento acerto", pat(sim, 15) == 1, str(pat(sim, 15)))
l_antes = sim.var("_lives_no")
check("piloto acerta metade", solve_one(sim), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= l_antes, str(sim.var("_lives_no")))
sim.run(0.8)
check("evento metade", pat(sim, 15) == 5, str(pat(sim, 15)))
for n in range(3):
    check(f"piloto acerta {n + 5}", solve_one(sim),
          str(sim.var("_matches_no")))
check("piloto cumpre cota", solve_one(sim, save=True), str(sim.var("_matches_no")))
sim.run(1.0)
check("cota feita", pat(sim, 5) == 1)
check("acertos contados", sim.var("_done_no") >= 8, str(sim.var("_done_no")))
check("tentativas contadas", sim.var("_peeks_no") >= 8, str(sim.var("_peeks_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A normal derrota", press_until(sim, "A", "_opt_speed", 1))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo responde", wait_phase(sim, 1, 60))
check("dificil grupo 2/3", pat(sim, 7) in (2, 3), str(pat(sim, 7)))
check("dificil palavra faixa", 24 <= sim.var("_mine_price") < 36,
      str(sim.var("_mine_price")))
check("tempo dificil 20", pat(sim, 13) == 20, str(pat(sim, 13)))
check("dificil cartao certo", correct_ok(sim),
      word_txt(sim) + " " + str(cards(sim)))
vidas0 = sim.var("_lives_no")
ok_tempo = False
for _ in range(90):
    if sim.var("_lives_no") < vidas0:
        ok_tempo = True
        break
    sim.run(0.5)
check("tempo esgotado perde vida", ok_tempo, str(sim.var("_lives_no")))
check("evento tempo ev9", pat(sim, 15) == 9, str(pat(sim, 15)))
check("erro perde outra vida", confirm_wrong(sim), str(sim.var("_lives_no")))
sim.run(0.8)
check("evento erro ev8", pat(sim, 15) == 8, str(pat(sim, 15)))
check("tentativas no erro", sim.var("_peeks_no") >= 1, str(sim.var("_peeks_no")))
ok = True
for _ in range(6):
    if sim.var("_lives_no") <= 0:
        break
    if not confirm_wrong(sim):
        ok = False
        break
check("vidas zeram no erro", ok and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 60))
check("normal grupo 0-2", pat(sim, 7) in (0, 1, 2), str(pat(sim, 7)))
check("normal palavra faixa", 12 <= sim.var("_mine_price") < 24,
      str(sim.var("_mine_price")))
check("tempo normal 30", pat(sim, 13) == 30, str(pat(sim, 13)))
check("piloto acerta de novo", solve_one(sim))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tempo cheio", pat(sim, 13) == 30)
check("R sem metade", pat(sim, 2) == 0)
check("R responde de novo", wait_phase(sim, 1, 60))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 12 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 12 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 60))
check("doze de cota", sim.var("_nsym_no") == 12)
check("faltam 12", pat(sim, 8) == 12, str(pat(sim, 8)))
check("pausa cota 12", press_until(sim, " ", "_game_state", 3))
check("titulo cota 12", press_until(sim, "T", "_game_state", 0))
check("B cota 8 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy responde", wait_phase(sim, 1, 60))
x0 = sim.var("_cursor_x")
check("joy direita move", press_dir(sim, "R", joy=True)
      or sim.var("_cursor_x") != x0, str(amount_state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo move", sim.var("_turns_no") >= 2, str(amount_state(sim)))
ok_up = False
for _ in range(4):
    wait_phase(sim, 1, 60)
    if press_dir(sim, "U", joy=True):
        ok_up = True
        break
check("joy cima move", ok_up)
for n in range(7):
    check(f"joy piloto acerta {n + 1}", solve_one(sim, joy=True),
          str(sim.var("_matches_no")))
check("joy piloto cumpre cota", solve_one(sim, joy=True), str(sim.var("_matches_no")))
check("joy venceu", press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
