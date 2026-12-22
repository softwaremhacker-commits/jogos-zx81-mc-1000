#!/usr/bin/env python3
"""Smoke Postman Pat (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "postman-pat"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/postmanpat565condon-sg6-screen.ppm" if SG6 else
    "/tmp/postmanpat565condon-mono-screen.ppm" if MONO else
    "/tmp/postmanpat565condon-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_x","_spar_timer","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_faixa_no","_rect_x","_rect_y","_rect_w","_rect_h","_target","_painted","_quest_kind","_quest_arg","_quest_ans","_correct_no","_card_val","_var_a","_var_b","_var_c","_var_k","_var_k2","_card_str","_prog","_correct_str","_bingo_card","_bingo_mark","_call_list","_call_idx","_called_no","_remain_no","__BSS_END_head"):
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




def card(sim, i):
    addr = symbols["_card_val"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def cstr(sim, addr, n):
    raw = bytes(sim.m.memory[addr + j] for j in range(n))
    return raw.split(b"\0")[0].decode("ascii", "replace")


def prog_line(sim, i):
    return cstr(sim, symbols["_prog"] + i * 24, 24)


def card_str(sim, i):
    return cstr(sim, symbols["_card_str"] + i * 8, 8)



def coherent(sim):
    if sim.var("_quest_kind") != sim.m.memory[symbols["_grid"] + 10]:
        return False
    if sim.var("_quest_arg") not in (6, 9, 12):
        return False
    if sim.var("_correct_no") != sim.var("_quest_kind"):
        return False
    if sim.var("_var_b") != 6:
        return False
    if sim.var("_var_c") != sim.var("_nsym_no"):
        return False
    if sim.var("_var_k") != sim.var("_matches_no") + 1:
        return False
    if sim.var("_var_k2") != sim.var("_nsym_no"):
        return False
    if prog_line(sim, 0) != "ENTREGAS %d/%d" % (
            sim.var("_matches_no"), sim.var("_nsym_no")):
        return False
    if card(sim, 2) != sim.var("_matches_no"):
        return False
    if card(sim, 3) != sim.var("_ore_price"):
        return False
    if sim.m.memory[symbols["_grid"] + 3] != card(sim, 0):
        return False
    if sim.m.memory[symbols["_grid"] + 4] != card(sim, 1):
        return False
    return True


def move_v(sim, direction, joy=False):
    # direction -1 = sobe (fileira+1), +1 = desce
    if joy:
        key = "I" if direction < 0 else "Q"
    else:
        key = "A" if direction < 0 else "Z"
    hold(sim, key, 0.18)
    sim.run(0.2)


def move_h(sim, direction, joy=False):
    if joy:
        key = "Y" if direction < 0 else "1"
    else:
        key = "O" if direction < 0 else "P"
    hold(sim, key, 0.18)
    sim.run(0.2)


def car_cols(sim, lane):
    base = symbols["_grid"] + 40 + lane * 2
    return [sim.m.memory[base], sim.m.memory[base + 1]]


def danger_shift(sim, row, col):
    # menor numero de avancos dos carros ate um
    # carro visivel ocupar (row, col); 99 = longe
    if row < 1 or row > 6:
        return 99
    lane = row - 1
    direction = -1 if lane & 1 else 1
    for shift in range(0, 6):
        for c in car_cols(sim, lane):
            if (c + direction * shift) % 10 == col + 1:
                return shift
    return 99


def dest_score(sim, row, col):
    if col < 0 or col > 7 or row < 0 or row > 7:
        return -999
    d = danger_shift(sim, row, col)
    pen = 0
    if d == 0:
        pen = 200
    elif d == 1:
        pen = 90
    elif d == 2:
        pen = 30
    elif d == 3:
        pen = 8
    return row * 20 - pen


# autopiloto legitimo: carros visiveis, posicoes
# publicas em grid[40..]; escolhe o passo mais
# seguro rumo as casas do topo.
def autopilot_step(sim, joy=False):
    col = sim.var("_cursor_x")
    row = sim.var("_cursor_y")
    options = []
    options.append((dest_score(sim, row + 1, col) + 6, "up"))
    options.append((dest_score(sim, row, col - 1), "left"))
    options.append((dest_score(sim, row, col + 1), "right"))
    options.append((dest_score(sim, row - 1, col) - 4, "down"))
    options.append((dest_score(sim, row, col) - 3, "wait"))
    options.sort(key=lambda t: -t[0])
    act = options[0][1]
    if act == "up":
        move_v(sim, -1, joy)
    elif act == "down":
        move_v(sim, 1, joy)
    elif act == "left":
        move_h(sim, -1, joy)
    elif act == "right":
        move_h(sim, 1, joy)
    else:
        sim.run(0.15)


def play_until(sim, target, joy=False, save=False, limit=6000):
    saved = False
    for _ in range(limit):
        if save and not saved and sim.var("_matches_no") >= 2:
            saved = True
            sim.run(0.4)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_lives_no") <= 0:
            return False
        if sim.var("_game_state") != 2 \
                or sim.var("_phase_no") != 1:
            sim.run(0.2)
            continue
        autopilot_step(sim, joy)
    return sim.var("_matches_no") >= target


def seek_misses(sim, joy=True, limit=900):
    # entra na primeira faixa e espera o carro:
    # cada atropelo tira uma vida e volta a calcada
    for _ in range(limit):
        if sim.var("_lives_no") <= 0:
            return True
        if sim.var("_game_state") != 2 \
                or sim.var("_phase_no") != 1:
            sim.run(0.2)
            continue
        if sim.var("_cursor_y") == 0:
            move_v(sim, -1, joy)
        else:
            sim.run(0.2)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 5651", sim.var("_round_no") == 5651)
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
check("cota 6 entregas", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("calcada inicial 0", sim.var("_cursor_y") == 0)
check("coluna inicial 3", sim.var("_cursor_x") == 3)
check("grid 6 faixas 6 cota 3 vidas",
      sim.m.memory[symbols["_grid"] + 20] == 6
      and sim.m.memory[symbols["_grid"] + 21] == 6
      and sim.m.memory[symbols["_grid"] + 22] == 3)
check("jogo comeca", wait_phase(sim, 1, 30))
check("fileira coerente 0", coherent(sim)
      and sim.var("_quest_kind") == 0,
      str((sim.var("_quest_kind"), sim.var("_quest_arg"),
           prog_line(sim, 0))))
check("carros facil pat9 12", pat(sim, 9) == 12)
check("faltam cota 6",
      pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem atropelos", sim.var("_ore_price") == 0)
for _ in range(30):
    if pat(sim, 10) == 1:
        break
    sim.run(0.2)
check("cena ativa", pat(sim, 10) == 1)
check("inv entregas/faltam",
      inv(sim, "_inv_x", 0) == 0
      and inv(sim, "_inv_y", 0) == 6)
check("cota nao cumprida", pat(sim, 5) == 0)
_lane0 = sim.var("_cursor_y")
_before = (sim.var("_matches_no"), sim.var("_lives_no"))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      sim.var("_cursor_y") == _lane0
      and (sim.var("_matches_no"),
           sim.var("_lives_no")) == _before
      and pat(sim, 4) == 0)
move_h(sim, -1)
check("O esquerda", sim.var("_cursor_x") == 2,
      str(sim.var("_cursor_x")))
move_h(sim, 1)
check("P direita", sim.var("_cursor_x") == 3,
      str(sim.var("_cursor_x")))
for _ in range(80):
    if danger_shift(sim, 1, sim.var("_cursor_x")) >= 2:
        break
    sim.run(0.2)
move_v(sim, -1)
check("A sobe faixa", sim.var("_cursor_y") == _lane0 + 1,
      str((_lane0, sim.var("_cursor_y"))))
move_v(sim, 1)
check("Z desce faixa", sim.var("_cursor_y") == _lane0,
      str(sim.var("_cursor_y")))
check("indice segue fileira",
      sim.var("_sel_no") == sim.var("_cursor_y")
      and pat(sim, 13) == sim.var("_cursor_y"))
for _ in range(60):
    if sim.var("_year_no") >= 1:
        break
    autopilot_step(sim)
check("tempo de jogo avanca", sim.var("_year_no") >= 1,
      str(sim.var("_year_no")))
check("entrega 2 cartas", play_until(sim, 2)
      and sim.var("_matches_no") >= 2,
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("entrega vale pontos", sim.var("_total_pts") >= 200,
      str(sim.var("_total_pts")))
def coherent_wait(sim):
    for _ in range(30):
        if coherent(sim):
            return True
        sim.run(0.15)
    return coherent(sim)


check("fileira coerente", coherent_wait(sim),
      str((sim.var("_quest_kind"), sim.var("_quest_arg"),
           prog_line(sim, 0))))
check("metade da cota 3", play_until(sim, 3, save=True)
      and sim.var("_matches_no") >= 3,
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 2,
      str((pat(sim, 2), sim.var("_matches_no"),
           sim.var("_lives_no"))))
check("travessias contadas", sim.var("_done_no") >= 3,
      str(sim.var("_done_no")))
check("vence cota 6", play_until(sim, 6)
      and sim.var("_matches_no") >= 6,
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
sim.run(0.3)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("entregas contadas", sim.var("_matches_no") >= 6)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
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
check("bonus da cota", sim.var("_total_pts") >= 900,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("entregas zeradas", sim.var("_matches_no") == 0
      and sim.var("_lives_no") == 3)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca",
      press_until(sim, "R", "_game_state", 2))
check("R zera entregas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 10",
      press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy",
      press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("carros normal pat9 9", pat(sim, 9) == 9)
_lane0 = sim.var("_cursor_y")
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy baixo na calcada",
      sim.var("_cursor_y") == _lane0,
      str(sim.var("_cursor_y")))
for _ in range(80):
    if danger_shift(sim, 1, sim.var("_cursor_x")) >= 2:
        break
    sim.run(0.2)
move_v(sim, -1, joy=True)
check("joy sobe faixa", sim.var("_cursor_y") == _lane0 + 1,
      str(sim.var("_cursor_y")))
move_v(sim, 1, joy=True)
check("joy desce faixa", sim.var("_cursor_y") == _lane0,
      str(sim.var("_cursor_y")))
_col0 = sim.var("_cursor_x")
move_h(sim, -1, joy=True)
check("joy esquerda", sim.var("_cursor_x") < _col0,
      str((sim.var("_cursor_x"), _col0)))
move_h(sim, 1, joy=True)
check("joy direita", sim.var("_cursor_x") == _col0,
      str(sim.var("_cursor_x")))
check("derrota atropelos zeram vidas",
      seek_misses(sim, joy=True)
      and sim.var("_lives_no") <= 0,
      str((sim.var("_lives_no"), sim.var("_ore_price"),
           sim.var("_phase_no"), sim.var("_game_state"))))
check("atropelos contados", sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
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
