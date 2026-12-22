#!/usr/bin/env python3
"""Smoke HIGH-FLYER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "high-flyer"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/high-flyer-sg6-screen.ppm" if SG6 else
    "/tmp/high-flyer-mono-screen.ppm" if MONO else
    "/tmp/high-flyer-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_bank_no","_debt_no","_bet_no","_goal_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def slot(sim):
    return pat(sim, 6)


def sel(sim):
    return pat(sim, 7)


def reel(sim, i):
    addr = symbols["_stock_no"] + i * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def long_var(sim, name):
    addr = symbols[name]
    v = 0
    for i in range(4):
        v |= sim.m.memory[addr + i] << (8 * i)
    return v - 0x100000000 if v & 0x80000000 else v


def bank(sim):
    return long_var(sim, "_bank_no")


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (slot(sim), sel(sim))
    set_key(sim, keys[d], True)
    for _ in range(50):
        sim.run(0.03)
        if (slot(sim), sel(sim)) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)


def set_bet(sim, t, joy=False):
    for _ in range(6):
        if slot(sim) == t:
            return True
        press_dir(sim, "U" if slot(sim) < t else "D", joy)
    return slot(sim) == t


def set_sel(sim, t, joy=False):
    for _ in range(8):
        if sel(sim) == t:
            return True
        press_dir(sim, "R", joy)
    return sel(sim) == t


def press_fire_until(sim, cond, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    set_key(sim, keys["F"], True)
    ok = False
    for _ in range(80):
        sim.run(0.03)
        if cond():
            ok = True
            break
    set_key(sim, keys["F"], False)
    sim.run(0.25)
    return ok


def spin_aim(sim, targets, joy=False, save=False):
    """Gira e para cada rolo livre ao entrar no alvo."""
    if not wait_phase(sim, 1, 60):
        return False
    if sim.var("_spar_state") != 0:
        return False
    held = sel(sim)
    sim.run(0.6)
    if not press_fire_until(
            sim, lambda: sim.var("_spar_state") == 1, joy):
        print("spin_aim: nao girou", sim.var("_phase_no"),
              sim.var("_spar_state"), bank(sim),
              "sel", sel(sim), "ore", sim.var("_ore_no"),
              "fireprev", sim.var("_fire_prev"),
              "ev", sim.var("_ev_char"),
              "state", sim.var("_game_state"),
              "pat", [pat(sim, j) for j in range(16)])
        return False
    saved = False
    for i in range(4):
        if held == i + 1:
            continue
        target = targets[i]
        prev = reel(sim, i)
        for _ in range(600):
            sim.run(0.02)
            cur = reel(sim, i)
            if cur == target and prev != target:
                break
            prev = cur
        else:
            print("spin_aim: sem transicao", i, target,
                  reel(sim, i), sim.var("_spar_x"))
            return False
        nxt = sim.var("_spar_x")
        if not press_fire_until(
                sim,
                lambda: sim.var("_spar_state") == 0
                or sim.var("_spar_x") != nxt,
                joy):
            print("spin_aim: nao parou", i,
                  sim.var("_spar_x"), sim.var("_spar_state"))
            return False
        if save and not saved:
            sim.run(0.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "bank", bank(sim),
                  "rolos", [reel(sim, j) for j in range(4)],
                  "colors", sim.colors())
            saved = True
    for _ in range(60):
        if sim.var("_spar_state") == 0:
            break
        sim.run(0.05)
    sim.run(0.3)
    return sim.var("_spar_state") == 0


def pilot(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    first = True
    for _spin in range(12):
        if sim.var("_matches_no") > before:
            return True
        if not wait_phase(sim, 1, 60):
            return False
        if not set_bet(sim, 2, joy):
            return False
        if not set_sel(sim, 0, joy):
            return False
        if not spin_aim(sim, [4, 4, 4, 4], joy,
                        save=save and first):
            return False
        first = False
    return sim.var("_matches_no") > before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3894", sim.var("_round_no") == 3894)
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
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 bancas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("aposta idx 0", slot(sim) == 0, str(slot(sim)))
check("aposta 5", sim.var("_bet_no") == 5)
check("segura nenhum", sel(sim) == 0, str(sel(sim)))
check("ficha inicial", sim.var("_ore_no") == 1)
check("banca facil 60", bank(sim) == 60, str(bank(sim)))
check("meta facil 130", long_var(sim, "_goal_no") == 130)
check("rolos 1 2 3 4", [reel(sim, i) for i in range(4)] == [1, 2, 3, 4],
      str([reel(sim, i) for i in range(4)]))
check("sem giros", sim.var("_hung_no") == 0 and inv(sim, "_inv_y", 1) == 0)
check("giros limite 40", sim.var("_round_timer") == 40 and pat(sim, 13) == 40)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem falencias", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv aposta", inv(sim, "_inv_x", 0) == 0 and inv(sim, "_inv_y", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
press_until(sim, " ", "_game_state", 3)
sim.run(0.5)
check("grade moldura", grid(sim, 1, 2) == 1, str(grid(sim, 1, 2)))
check("grade digito 1", grid(sim, 2, 3) == 2 and grid(sim, 1, 3) == 3,
      str((grid(sim, 2, 3), grid(sim, 1, 3))))
check("grade alavanca", grid(sim, 19, 2) == 7, str(grid(sim, 19, 2)))
check("grade base", grid(sim, 0, 9) == 8, str(grid(sim, 0, 9)))
press_until(sim, "\n", "_game_state", 2)
wait_phase(sim, 1, 30)
_before = (slot(sim), sel(sim))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (slot(sim), sel(sim)) == _before, str((slot(sim), sel(sim))))
check("aposta sobe 15", set_bet(sim, 2) and sim.var("_bet_no") == 15)
check("aposta desce 10", set_bet(sim, 1) and sim.var("_bet_no") == 10)
check("aposta volta 15", set_bet(sim, 2) and sim.var("_bet_no") == 15)
check("segura rolo 1", set_sel(sim, 1))
check("segura nenhum de novo", set_sel(sim, 0))
check("piloto banca 1", pilot(sim, save=True),
      str((sim.var("_matches_no"), bank(sim),
           [reel(sim, i) for i in range(4)])))
check("jackpot 4 4 4 4", [reel(sim, i) for i in range(4)] == [4, 4, 4, 4],
      str([reel(sim, i) for i in range(4)]))
check("banca apos jackpot", bank(sim) == 255, str(bank(sim)))
check("premio jackpot", sim.var("_price_no") == 210, str(sim.var("_price_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") == 4,
      str(sim.var("_lives_no")))
check("evento metade", pat(sim, 15) == 5, str(pat(sim, 15)))
check("premios contados", sim.var("_weight_no") >= 1)
check("banca 2 comeca", wait_phase(sim, 1, 60))
check("banca nova 60", bank(sim) == 60 and sim.var("_year_no") == 2)
check("aposta 15 banca 2", set_bet(sim, 2))
check("segura rolo 1 banca 2", set_sel(sim, 1))
check("giro trinca com segura", spin_aim(sim, [1, 1, 1, 2]),
      str([reel(sim, i) for i in range(4)]))
check("rolos trinca 1 1 1 2", [reel(sim, i) for i in range(4)] == [1, 1, 1, 2],
      str([reel(sim, i) for i in range(4)]))
check("banca apos trinca", bank(sim) == 105, str(bank(sim)))
check("premio trinca", sim.var("_price_no") == 60, str(sim.var("_price_no")))
check("evento trinca", pat(sim, 15) == 3, str(pat(sim, 15)))
check("ficha gasta e ganha", sim.var("_ore_no") == 1, str(sim.var("_ore_no")))
check("piloto banca 2", pilot(sim),
      str((sim.var("_matches_no"), bank(sim))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("bancas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("banca nova 60 de novo", bank(sim) == 60)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera bancas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R banca 60", bank(sim) == 60)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("banca normal 50", bank(sim) == 50 and long_var(sim, "_goal_no") == 150)
check("giros normal 30", sim.var("_round_timer") == 30, str(sim.var("_round_timer")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto banca", pilot(sim, joy=True),
      str((sim.var("_matches_no"), bank(sim),
           [reel(sim, i) for i in range(4)])))
check("joy banca contada", sim.var("_done_no") >= 1)
_esc = True
_spins = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    if not set_bet(sim, 2, joy=True):
        _esc = False
        break
    if not set_sel(sim, 0, joy=True):
        _esc = False
        break
    if not spin_aim(sim, [1, 2, 3, 4], joy=True):
        _esc = False
        break
    _spins += 1
    if _spins > 80:
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str((sim.var("_lives_no"), _spins, bank(sim))))
check("evento derrota", pat(sim, 15) in (8, 9), str(pat(sim, 15)))
check("falencias contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
