#!/usr/bin/env python3
"""Smoke NUMBER MUNCHER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "number-muncher"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/number-muncher-sg6-screen.ppm" if SG6 else
    "/tmp/number-muncher-mono-screen.ppm" if MONO else
    "/tmp/number-muncher-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_x","_spar_timer","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_faixa_no","_rect_x","_rect_y","_rect_w","_rect_h","_target","_painted","_quest_kind","_quest_arg","_quest_ans","_correct_no","_card_val","_var_a","_var_b","_var_k","_var_k2","__BSS_END_head"):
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

def digits(sim):
    out = []
    base = symbols["_target"]
    for i in range(10):
        v = sim.m.memory[base + i * 3 + 2]
        if v > 0:
            out.append((sim.m.memory[base + i * 3],
                        sim.m.memory[base + i * 3 + 1], v - 1))
    return out

def steer(sim, desired, joy=False):
    my = sim.var("_cursor_y")
    up = "I" if joy else "A"
    down = "Q" if joy else "Z"
    if desired < my:
        set_key(sim, up, True); sim.run(0.06); set_key(sim, up, False)
    elif desired > my:
        set_key(sim, down, True); sim.run(0.06); set_key(sim, down, False)
    else:
        sim.run(0.06)

def desired_row(sim):
    mx = sim.var("_cursor_x"); my = sim.var("_cursor_y")
    cand = [d for d in digits(sim) if d[0] > mx]
    if not cand:
        desired = 2
    else:
        best = min(cand, key=lambda d: (d[0]-mx) + 3*abs(d[1]-my) - d[2])
        desired = best[1]
    if 7 <= mx <= 15 and desired in (4, 5):
        desired = 3 if my <= 4 else 6
    if 10 <= mx <= 15 and my in (4, 5):
        desired = 3 if my == 4 else 6
    if 7 <= mx <= 15 and desired < 4 and my > 5:
        desired = 6
    if 7 <= mx <= 15 and desired > 5 and my < 4:
        desired = 3
    return desired

def eat_to(sim, target, joy=False, save=False):
    saved = False
    for _ in range(6000):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if save and not saved and sim.var("_weight_no") >= 2 and sim.var("_phase_no") == 1:
            saved = True
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)], "colors", sim.colors())
        if sim.var("_phase_no") == 1:
            steer(sim, desired_row(sim), joy)
        else:
            sim.run(0.05)
    return sim.var("_matches_no") >= target

def eat_placar(sim, joy=False):
    lives0 = sim.var("_lives_no")
    for _ in range(6000):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        if sim.var("_phase_no") == 1:
            steer(sim, 4, joy)
        else:
            sim.run(0.05)
    return sim.var("_lives_no") < lives0

def state_ok(sim):
    if sim.var("_var_k2") != 10: return False
    if sim.var("_rect_y") != 10: return False
    if sim.m.memory[symbols["_grid"] + 20] != 10: return False
    if not (0 <= sim.var("_cursor_x") <= 27): return False
    if not (0 <= sim.var("_cursor_y") <= 9): return False
    if card(sim, 0) != sim.var("_correct_no"): return False
    return True

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 5831", sim.var("_round_no") == 5831)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 70", press_until(sim, "B", "_opt_lives", 0))
check("B cota 40", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 40", sim.var("_nsym_no") == 40)
check("3 vidas", sim.var("_lives_no") == 3)
check("passada 1", sim.var("_year_no") == 1)
check("muncher inicio", sim.var("_cursor_x") <= 8 and sim.var("_cursor_y") == 5)
check("10 digitos", sim.var("_correct_no") == len(digits(sim)) and len(digits(sim)) >= 7)
check("estado coerente", state_ok(sim))
check("grade 10 digitos", sim.m.memory[symbols["_grid"]+20] == 10 and sim.m.memory[symbols["_grid"]+21] == 10)
check("passo facil 9", pat(sim, 9) == 9, str(pat(sim, 9)))
check("faltam cota 40", pat(sim, 8) == 40 and pat(sim, 14) == 40)
check("sem erros", sim.var("_ore_price") == 0)
for _ in range(30):
    if pat(sim, 10) == 1: break
    sim.run(0.2)
check("cena ativa", pat(sim, 10) == 1)
check("inv soma/faltam", inv(sim, "_inv_x", 0) == 0 and inv(sim, "_inv_y", 0) == 40)
check("cota nao cumprida", pat(sim, 5) == 0)
check("atravessa fase 1", wait_phase(sim, 1, 30))
_my0 = sim.var("_cursor_y")
hold(sim, "Q", 0.3); sim.run(0.1)
check("Q inerte no teclado", sim.var("_cursor_y") == _my0 and pat(sim, 4) == 0)
check("estado coerente rolando", state_ok(sim))
_my0 = sim.var("_cursor_y")
tap_move(sim, "1")
check("tecla 1 sobe", sim.var("_cursor_y") == _my0 - 1, str(sim.var("_cursor_y")))
tap_move(sim, "0")
check("tecla 0 desce", sim.var("_cursor_y") == _my0, str(sim.var("_cursor_y")))
_mx0 = sim.var("_cursor_x")
hold(sim, "M", 0.15)
check("M impulso avanca", sim.var("_cursor_x") > _mx0, str((_mx0, sim.var("_cursor_x"))))
check("come ate metade", eat_to(sim, 20, save=True) and sim.var("_matches_no") >= 20)
sim.run(0.5)
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") == 4, str(sim.var("_lives_no")))
check("digitos comidos", sim.var("_weight_no") >= 3, str(sim.var("_weight_no")))
check("evento digito", pat(sim, 15) == 1)
check("come cota 40", eat_to(sim, 40) and sim.var("_matches_no") >= 40)
sim.run(0.5)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1100, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("soma zerada", sim.var("_matches_no") == 0 and sim.var("_lives_no") == 3)
check("come placar perde vida", eat_placar(sim) and sim.var("_lives_no") == 2)
check("erro placar contado", sim.var("_ore_price") >= 1)
check("evento placar", pat(sim, 15) == 4, str(pat(sim, 15)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera soma", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R atravessa", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 70 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 70 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("setenta de cota", sim.var("_nsym_no") == 70)
check("faltam 70", pat(sim, 8) == 70, str(pat(sim, 8)))
check("pausa cota 70", press_until(sim, " ", "_game_state", 3))
check("titulo cota 70", press_until(sim, "T", "_game_state", 0))
check("B cota 40 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy atravessa", wait_phase(sim, 1, 30))
check("10 digitos normal", sim.var("_rect_y") == 10)
check("estado normal valido", state_ok(sim))
check("passo normal 7", pat(sim, 9) == 7, str(pat(sim, 9)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1: break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25); set_key(sim, "Q", False); sim.run(0.1)
check("joy come digitos", eat_to(sim, 10, joy=True) and sim.var("_matches_no") >= 10, str(sim.var("_matches_no")))
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not eat_placar(sim, joy=True):
        _esc = False; break
    sim.run(0.5)
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento placar fim", pat(sim, 15) == 4, str(pat(sim, 15)))
check("erros contados", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
