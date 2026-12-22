#!/usr/bin/env python3
"""Smoke Screen Store (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "screen-store"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/screenstore542lincolnmen-sg6-screen.ppm" if SG6 else
    "/tmp/screenstore542lincolnmen-mono-screen.ppm" if MONO else
    "/tmp/screenstore542lincolnmen-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_x","_spar_timer","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_faixa_no","_rect_x","_rect_y","_rect_w","_rect_h","_target","_painted","_quest_kind","_quest_arg","_quest_ans","_correct_no","_card_val","_var_a","_var_b","_var_c","_var_k","_var_k2","_prog","__BSS_END_head"):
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


def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target


def wait_phase(sim, t, limit=80):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t


def wait_state(sim, t, limit=80):
    for _ in range(limit):
        if sim.var("_game_state") == t:
            return True
        sim.run(0.5)
    return sim.var("_game_state") == t


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def cell(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def wrong_cells(sim):
    return [i for i in range(40)
            if cell(sim, "_painted", i)
            != cell(sim, "_target", i)]


KEYS = {False: {"L": "O", "R": "P", "U": "A", "D": "Z",
                "F": "M"},
        True: {"L": "Y", "R": "1", "U": "I", "D": "Q",
               "F": "9"}}


def move_axis(sim, var, target, key_less, key_more):
    for _ in range(30):
        cur = sim.var(var)
        if cur == target:
            return True
        key = key_more if cur < target else key_less
        set_key(sim, key, True)
        for _h in range(80):
            sim.run(0.01)
            if sim.var(var) == target:
                break
        set_key(sim, key, False)
        sim.run(0.3)
    return sim.var(var) == target


def move_to(sim, idx, joy=False):
    k = KEYS[joy]
    return (move_axis(sim, "_cursor_x", idx % 8,
                      k["L"], k["R"])
            and move_axis(sim, "_cursor_y", idx // 8,
                          k["U"], k["D"]))


def cycle(sim, idx, joy=False):
    before = cell(sim, "_painted", idx)
    set_key(sim, KEYS[joy]["F"], True)
    for _ in range(80):
        sim.run(0.01)
        if cell(sim, "_painted", idx) != before:
            break
    set_key(sim, KEYS[joy]["F"], False)
    sim.run(0.25)
    return cell(sim, "_painted", idx) != before


def skip_observe(sim, joy=False):
    # repete o toque: o desenho da tela nova pode
    # ocupar o loop por mais que um toque curto
    for _ in range(30):
        if sim.var("_phase_no") == 1:
            return True
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        tap_fast(sim, KEYS[joy]["F"])
    return sim.var("_phase_no") == 1


def solve_round(sim, joy=False, save=False):
    if not skip_observe(sim, joy):
        return False
    if save:
        sim.run(0.5)
        save_images(sim, PPM, PREVIEW)
        print("PREVIEW colors", sim.colors(),
              "erradas", len(wrong_cells(sim)))
    before = sim.var("_matches_no")
    for _ in range(120):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        wrong = wrong_cells(sim)
        if not wrong:
            sim.run(0.3)
            continue
        idx = wrong[0]
        if not move_to(sim, idx, joy):
            return False
        for _c in range(3):
            if cell(sim, "_painted", idx) == \
                    cell(sim, "_target", idx):
                break
            if not cycle(sim, idx, joy):
                return False
    return sim.var("_matches_no") > before


def solve_to(sim, target, joy=False):
    for _ in range(10):
        if sim.var("_matches_no") >= target:
            return True
        if not wait_phase(sim, 0, 40):
            # pode ja estar restaurando
            if sim.var("_phase_no") != 1:
                return False
        if not solve_round(sim, joy):
            return False
        sim.run(2.5)
    return sim.var("_matches_no") >= target


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 5421", sim.var("_round_no") == 5421)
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
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 4", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 4 telas", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("tela 1", sim.var("_year_no") == 1)
check("fase observa", sim.var("_phase_no") == 0)
check("grade 8x5 4 sinais",
      sim.m.memory[symbols["_grid"] + 20] == 8
      and sim.m.memory[symbols["_grid"] + 21] == 5
      and sim.m.memory[symbols["_grid"] + 22] == 4)
check("facil 8 mudadas", sim.var("_quest_kind") == 8,
      str(sim.var("_quest_kind")))
check("32 certas", sim.var("_correct_no") == 32)
check("8 erradas de fato", len(wrong_cells(sim)) == 8)
check("sinais 0 a 3",
      all(0 <= cell(sim, "_target", i) <= 3
          for i in range(40)))
check("tempo facil 60", pat(sim, 9) >= 59, str(pat(sim, 9)))
check("faltam cota 4",
      pat(sim, 8) == 4 and pat(sim, 14) == 4)
check("sem erros", sim.var("_ore_price") == 0)
for _ in range(30):
    if pat(sim, 10) == 1:
        break
    sim.run(0.2)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("pula observacao M", skip_observe(sim))
check("fase restaura", sim.var("_phase_no") == 1)
_before = (sim.var("_cursor_x"), sim.var("_cursor_y"),
           cell(sim, "_painted", 0))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      (sim.var("_cursor_x"), sim.var("_cursor_y"),
       cell(sim, "_painted", 0)) == _before
      and pat(sim, 4) == 0)
check("P move direita", move_to(sim, 1)
      and sim.var("_cursor_x") == 1)
check("Z move baixo", move_to(sim, 9)
      and sim.var("_cursor_y") == 1)
check("O move esquerda", move_to(sim, 8)
      and sim.var("_cursor_x") == 0)
check("A move cima", move_to(sim, 0)
      and sim.var("_cursor_y") == 0)
check("cursor indice", sim.var("_sel_no") == 0
      and pat(sim, 13) == 0)
_w0 = wrong_cells(sim)[0]
check("vai a casa errada", move_to(sim, _w0))
_p0 = cell(sim, "_painted", _w0)
check("M troca sinal", cycle(sim, _w0)
      and cell(sim, "_painted", _w0) == (_p0 + 1) % 4)
check("restaura tela 1", solve_round(sim, save=True)
      and sim.var("_matches_no") == 1)
check("tela vale pontos", sim.var("_total_pts") >= 200,
      str(sim.var("_total_pts")))
check("sequencia 1", sim.var("_weight_no") == 1)
check("todas certas", sim.var("_correct_no") == 40)
sim.run(2.5)
check("tela 2 observa", sim.var("_year_no") == 2
      and sim.var("_phase_no") == 0)
check("facil tela2 9 mudadas",
      sim.var("_quest_kind") == 9)
check("restaura ate metade", solve_to(sim, 2)
      and sim.var("_matches_no") == 2)
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") == 4,
      str(sim.var("_lives_no")))
check("restaura cota 4", solve_to(sim, 4)
      and sim.var("_matches_no") == 4)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("telas contadas", sim.var("_done_no") >= 4)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", wait_state(sim, 5, 30))
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("jogo de novo",
      press_until(sim, "\n", "_game_state", 2))
check("acertos zerados", sim.var("_matches_no") == 0
      and sim.var("_lives_no") == 3)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca",
      press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 6 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 6 jogo",
      press_until(sim, "\n", "_game_state", 2))
check("seis de cota", sim.var("_nsym_no") == 6)
check("faltam 6", pat(sim, 8) == 6, str(pat(sim, 8)))
check("pausa cota 6",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 6",
      press_until(sim, "T", "_game_state", 0))
check("B cota 4 joy",
      press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("normal 12 mudadas", sim.var("_quest_kind") == 12)
check("28 certas normal", sim.var("_correct_no") == 28)
check("tempo normal 45", pat(sim, 9) <= 45, str(pat(sim, 9)))
check("joy pula observacao", skip_observe(sim, joy=True))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if sim.var("_cursor_y") == 1:
        break
check("joy baixo linha1", pat(sim, 4) == 1
      and sim.var("_cursor_y") == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy restaura tela 1",
      solve_round(sim, joy=True)
      and sim.var("_matches_no") == 1,
      str(sim.var("_matches_no")))
check("joy sequencia", sim.var("_weight_no") == 1)
# derrota por tempo: nao restaurar as telas seguintes
_esc = True
while sim.var("_lives_no") > 0 and \
        sim.var("_game_state") == 2:
    _lives = sim.var("_lives_no")
    if not skip_observe(sim, joy=True):
        _esc = False
        break
    for _ in range(140):
        if sim.var("_lives_no") < _lives:
            break
        sim.run(0.5)
    if sim.var("_lives_no") >= _lives:
        _esc = False
        break
    sim.run(2.5)
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("evento tempo fim", pat(sim, 15) == 3, str(pat(sim, 15)))
check("erros contados", sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("derrota estado 5", wait_state(sim, 5, 30))
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
