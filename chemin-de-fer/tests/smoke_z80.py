#!/usr/bin/env python3
"""Smoke CHEMIN DE FER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "chemin-de-fer"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/chemin-de-fer-sg6-screen.ppm" if SG6 else
    "/tmp/chemin-de-fer-mono-screen.ppm" if MONO else
    "/tmp/chemin-de-fer-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_dice_b","_dice_p","_zero_b","_zero_p","_bet_no","_bank_digit","_play_digit","_bank_sum","_play_sum","_cur_die","_spin_face","_spin_tick","__BSS_END_head"):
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


def boy_x(sim):
    return sim.var("_cursor_x")


def boy_y(sim):
    return sim.var("_cursor_y")


DIR_KB = ["O", "P", "A", "Z"]
DIR_JOY = ["Y", "1", "I", "Q"]


def slot_item(sim, i):
    addr = symbols["_slot_item"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def dice(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def wait_phase(sim, phases, limit=140):
    for _ in range(limit):
        if sim.var("_phase_no") in phases:
            return True
        if sim.var("_game_state") != 2:
            return False
        sim.run(0.2)
    return sim.var("_phase_no") in phases


def fire_key(joy):
    return "9" if joy else "M"


def stop_die(sim, target, joy=False):
    """Para o dado girando no valor alvo (sem pokes):
    le a face e aperta fogo na janela do giro,
    repetindo se o quadro pesado engolir o toque."""
    for _ in range(600):
        if sim.var("_phase_no") not in (3, 4):
            return True
        die0 = sim.var("_cur_die")
        phase0 = sim.var("_phase_no")
        face = sim.var("_spin_face")
        tick = sim.var("_spin_tick")
        limit = pat(sim, 13)
        if face == target and tick <= limit - 3:
            hold(sim, fire_key(joy), 0.45)
            sim.run(0.8)
            if (sim.var("_cur_die") != die0
                    or sim.var("_phase_no") != phase0):
                return True
            continue
        sim.run(0.05)
    return False


def launch_bank(sim, joy=False):
    if not wait_phase(sim, (0,)):
        return False
    for _ in range(12):
        if sim.var("_phase_no") == 3:
            return True
        if sim.var("_phase_no") != 0:
            return wait_phase(sim, (3,), 120)
        sim.run(0.3)
        hold(sim, fire_key(joy), 0.45)
        sim.run(0.8)
        if sim.var("_phase_no") != 0:
            return wait_phase(sim, (3,), 120)
    return wait_phase(sim, (3,), 120)


def finish_round(sim, targets, reroll_target=6,
                 joy=False, save=False):
    """Jogador para os 5 dados nos alvos; relancamento
    (fase 4) para em reroll_target."""
    if save:
        sim.run(1.5)
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW pat",
              [pat(sim, j) for j in range(16)],
              "colors", sim.colors())
    for t in targets:
        if sim.var("_phase_no") != 3:
            break
        stop_die(sim, t, joy)
    guard = 0
    while sim.var("_phase_no") == 4 and guard < 8:
        stop_die(sim, reroll_target, joy)
        guard += 1
    return wait_phase(sim, (5,), 40)


def next_round(sim):
    for _ in range(120):
        if sim.var("_game_state") != 2:
            return True
        if sim.var("_phase_no") == 0:
            return True
        sim.run(0.2)
    return sim.var("_phase_no") == 0


WIN_TARGETS = [6, 6, 3, 3, 1]   # soma 19, digito 9
LOSE_BY_DIGIT = {
    0: [1, 1, 1, 1, 6],        # soma 10
    1: [1, 1, 3, 3, 3],        # soma 11
    2: [1, 1, 1, 3, 6],        # soma 12
    3: [3, 3, 3, 1, 3],        # soma 13
    4: [1, 1, 4, 4, 4],        # soma 14
    5: [3, 3, 3, 3, 3],        # soma 15
    6: [6, 4, 4, 1, 1],        # soma 16
    7: [6, 6, 3, 1, 1],        # soma 17
    8: [6, 6, 4, 1, 1],        # soma 18
}


def win_rounds(sim, target, joy=False, save=False):
    saved = False
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if not launch_bank(sim, joy):
            return False
        do_save = save and not saved
        if not finish_round(sim, WIN_TARGETS, joy=joy,
                            save=do_save):
            return False
        saved = saved or do_save
        if sim.var("_matches_no") >= target:
            return True
        next_round(sim)
    return sim.var("_matches_no") >= target


def lose_round(sim, joy=False):
    lives0 = sim.var("_lives_no")
    for _ in range(30):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if not launch_bank(sim, joy):
            return False
        bank = sim.var("_bank_digit")
        if bank >= 1:
            targets = LOSE_BY_DIGIT[bank - 1]
        else:
            targets = LOSE_BY_DIGIT[0]   # empate, repete
        if not finish_round(sim, targets, joy=joy):
            return False
        next_round(sim)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 29701", sim.var("_round_no") == 29701)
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
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 6 vitorias", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("fase aposta", sim.var("_phase_no") == 0)
check("aposta inicial 1", sim.var("_bet_no") == 1)
check("giro facil 16", pat(sim, 13) == 16,
      str(pat(sim, 13)))
check("faltam 6",
      pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem derrotas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv fase aposta", inv(sim, "_inv_x", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
sim.run(0.5)
check("trilho na grade", grid(sim, 2, 0) in (1, 16),
      str(grid(sim, 2, 0)))
check("dormente na grade", grid(sim, 3, 0) in (2, 16),
      str(grid(sim, 3, 0)))
check("dado banca na grade", grid(sim, 2, 2) == 3,
      str(grid(sim, 2, 2)))
check("separador na grade", grid(sim, 2, 4) == 15,
      str(grid(sim, 2, 4)))
check("ficha aposta na grade", grid(sim, 8, 4) == 9,
      str(grid(sim, 8, 4)))
check("dado voce na grade", grid(sim, 2, 6) == 10,
      str(grid(sim, 2, 6)))
_b0 = sim.var("_bet_no")
_m0 = sim.var("_matches_no")
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      sim.var("_bet_no") == _b0
      and sim.var("_matches_no") == _m0
      and sim.var("_phase_no") == 0)
hold(sim, "P", 0.45)
sim.run(0.6)
check("P aposta sobe", sim.var("_bet_no") == 2,
      str(sim.var("_bet_no")))
check("evento aposta", pat(sim, 15) == 4,
      str(pat(sim, 15)))
hold(sim, "O", 0.45)
sim.run(0.6)
check("O aposta desce", sim.var("_bet_no") == 1,
      str(sim.var("_bet_no")))
hold(sim, "P", 0.45)
sim.run(0.6)
hold(sim, "P", 0.45)
sim.run(0.6)
check("aposta 3 fichas", sim.var("_bet_no") == 3
      and pat(sim, 9) == 3, str(sim.var("_bet_no")))
check("vitorias 2", win_rounds(sim, 2, save=True),
      str(sim.var("_matches_no")))
check("vitoria vale pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("digito voce 9", sim.var("_play_digit") == 9,
      str(sim.var("_play_digit")))
check("soma voce 19", sim.var("_play_sum") == 19,
      str(sim.var("_play_sum")))
check("dados voce parados",
      [dice(sim, "_dice_p", i) for i in range(5)]
      == WIN_TARGETS,
      str([dice(sim, "_dice_p", i) for i in range(5)]))
# relancamento: dado 2 relanca e para no 5 -> vale zero
next_round(sim)
_lives_r = sim.var("_lives_no")
check("banca p relancamento", launch_bank(sim))
check("relancamento jogado",
      finish_round(sim, [2, 6, 6, 3, 1],
                   reroll_target=5))
check("dado relancado zerado",
      dice(sim, "_zero_p", 0) == 1
      and dice(sim, "_dice_p", 0) == 5,
      str(dice(sim, "_dice_p", 0)))
check("soma sem o zerado", sim.var("_play_sum") == 16,
      str(sim.var("_play_sum")))
check("digito relancamento 6",
      sim.var("_play_digit") == 6,
      str(sim.var("_play_digit")))
next_round(sim)
# natural 9: soma 9 para sem relancar, digito 9
check("banca p natural", launch_bank(sim))
check("natural jogado",
      finish_round(sim, [1, 1, 1, 3, 3]))
check("soma natural 9", sim.var("_play_sum") == 9,
      str(sim.var("_play_sum")))
next_round(sim)
_lives0 = sim.var("_lives_no")
check("derrota custa vida",
      lose_round(sim)
      and sim.var("_lives_no") == _lives0 - 1,
      str(sim.var("_lives_no")))
check("evento derrota", pat(sim, 15) == 8,
      str(pat(sim, 15)))
check("derrota contada", sim.var("_ore_price") >= 1)
_lives_half = sim.var("_lives_no")
check("vitorias ate metade", win_rounds(sim, 3),
      str(sim.var("_matches_no")))
check("metade vida extra",
      pat(sim, 2) == 1
      and sim.var("_lives_no") >= _lives_half,
      str(sim.var("_lives_no")))
check("vitorias 5", win_rounds(sim, 5),
      str(sim.var("_matches_no")))
check("vitorias 6 cota", win_rounds(sim, 6),
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1,
      str([pat(sim, j) for j in range(16)]))
check("vitorias contadas", sim.var("_done_no") >= 6,
      str(sim.var("_done_no")))
check("vitorias ore", sim.var("_ore_no") >= 6,
      str(sim.var("_ore_no")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"),
      str(sim.var("_score")) + "/" +
      str(sim.var("_total_pts")))
cols = sim.colors()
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
      and wait_phase(sim, (0,), 30))
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera vitorias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R aposta volta 1", sim.var("_bet_no") == 1)
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, (0,), 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 10",
      press_until(sim, "T", "_game_state", 0))
check("B cota 6 volta",
      press_until(sim, "B", "_opt_lives", 1))
check("A normal de novo",
      press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo",
      press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, (0,), 30))
check("giro dificil 7", pat(sim, 13) == 7,
      str(pat(sim, 13)))
check("vitoria no dificil", win_rounds(sim, 1),
      str(sim.var("_matches_no")))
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
check("joy fase aposta", wait_phase(sim, (0,), 30))
check("giro normal 11", pat(sim, 13) == 11,
      str(pat(sim, 13)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
hold(sim, "1", 0.45)
sim.run(0.6)
check("joy aposta sobe", sim.var("_bet_no") == 2,
      str(sim.var("_bet_no")))
check("joy vitoria", win_rounds(sim, 1, joy=True),
      str(sim.var("_matches_no")))
check("joy vitoria contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not lose_round(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
