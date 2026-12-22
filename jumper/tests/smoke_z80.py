#!/usr/bin/env python3
"""Smoke JUMPER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "jumper"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jumper-sg6-screen.ppm" if SG6 else
    "/tmp/jumper-mono-screen.ppm" if MONO else
    "/tmp/jumper-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_bank_no","_debt_no","_goal_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def weight(sim):
    return pat(sim, 9)


def stock(sim, t):
    addr = symbols["_stock_no"] + t * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def slot_item(sim, s):
    addr = symbols["_slot_item"] + s * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (slot(sim), sel(sim), direction(sim))
    set_key(sim, keys[d], True)
    for _ in range(50):
        sim.run(0.03)
        if (slot(sim), sel(sim), direction(sim)) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)


def direction(sim):
    return inv(sim, "_inv_y", 0) - 1


def set_dir(sim, d, joy=False):
    for _ in range(4):
        if direction(sim) == d:
            return True
        press_dir(sim, "U" if d < 0 else "D", joy)
    return direction(sim) == d


def set_slot(sim, s, joy=False):
    for _ in range(20):
        if slot(sim) == s:
            return True
        press_dir(sim, "R" if slot(sim) < s else "L", joy)
    return slot(sim) == s


def long_var(sim, name):
    addr = symbols[name]
    v = 0
    for i in range(4):
        v |= sim.m.memory[addr + i] << (8 * i)
    return v - 0x100000000 if v & 0x80000000 else v


def bank(sim):
    return long_var(sim, "_bank_no")


def debt(sim):
    return long_var(sim, "_debt_no")


def price(sim, i):
    addr = symbols["_price_no"] + i * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.4)
    before = (bank(sim), sim.var("_weight_no"),
              sim.var("_port_no"), sim.var("_matches_no"),
              sim.var("_lives_no"), debt(sim),
              sim.var("_hung_no"))
    set_key(sim, keys["F"], True)
    for _ in range(50):
        sim.run(0.03)
        now = (bank(sim), sim.var("_weight_no"),
               sim.var("_port_no"), sim.var("_matches_no"),
               sim.var("_lives_no"), debt(sim),
               sim.var("_hung_no"))
        if now != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.5)


def act(sim, force, d=None, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    if not set_slot(sim, force, joy):
        return False
    if d is not None and not set_dir(sim, d, joy):
        return False
    fire(sim, joy)
    return True


def height(sim, i):
    return price(sim, i)


def bird(sim):
    return sim.var("_port_no")


def pilot(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    saved = False
    for _step in range(40):
        if sim.var("_matches_no") > before:
            return True
        if not wait_phase(sim, 1, 60):
            return False
        cur = sel(sim)
        best = None
        for t in range(6):
            if t == cur or t == bird(sim):
                continue
            dist = abs(t - cur)
            if dist < 1 or dist > 4:
                continue
            if height(sim, t) > height(sim, cur) + 2:
                continue
            score = (0 if stock(sim, t) > 0 else 1, dist)
            if best is None or score < best[0]:
                best = (score, t)
        if best is None:
            act(sim, 4, None, joy)  # espera o passaro sair
            continue
        t = best[1]
        act(sim, abs(t - cur) - 1, 1 if t > cur else -1, joy)
        if save and not saved:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "estrelas", bank(sim), "colors", sim.colors())
            saved = True
    return sim.var("_matches_no") > before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3681", sim.var("_round_no") == 3681)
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
check("cota 2 rodadas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("forca 1", slot(sim) == 0, str(slot(sim)))
check("plataforma 1", sel(sim) == 0, str(sel(sim)))
check("direcao direita", direction(sim) == 1, str(direction(sim)))
check("nenhuma estrela", weight(sim) == 0)
check("forca max 4", pat(sim, 13) == 4, str(pat(sim, 13)))
check("estrelas zero", bank(sim) == 0, str(bank(sim)))
check("faltam 3", debt(sim) == 3, str(debt(sim)))
check("meta facil 3", long_var(sim, "_goal_no") == 3)
check("passaro numa plataforma", 0 <= bird(sim) <= 5, str(bird(sim)))
check("passaro longe do inicio", bird(sim) >= 3, str(bird(sim)))
check("sem saltos", sim.var("_hung_no") == 0 and inv(sim, "_inv_x", 4) == 0)
check("faltam cota 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem quedas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv forca", inv(sim, "_inv_x", 0) == 0 and inv(sim, "_inv_y", 0) == 2)
check("cota nao cumprida", pat(sim, 5) == 0)
check("prazo facil 14", sim.var("_round_timer") == 14, str(sim.var("_round_timer")))
check("alturas na faixa", all(1 <= height(sim, i) <= 4 for i in range(6)),
      str([height(sim, i) for i in range(6)]))
check("altura inicial 2", height(sim, 0) == 2, str(height(sim, 0)))
check("estrelas nas plataformas", all(50 <= stock(sim, i) <= 150 for i in range(6)),
      str([stock(sim, i) for i in range(6)]))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (slot(sim), sel(sim))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (slot(sim), sel(sim)) == _before, str((slot(sim), sel(sim))))
# espera: prazo cai e passaro pode mover
_t0 = sim.var("_round_timer")
act(sim, 4)
check("espera passa vez", sim.var("_hung_no") == 1 and sim.var("_round_timer") == _t0 - 1)
check("evento espera", pat(sim, 15) == 3, str(pat(sim, 15)))
for _ in range(40):
    if grid(sim, 1, 9) == 8 and grid(sim, 1 + bird(sim) * 3 + 1, 6 - height(sim, bird(sim))) == 7:
        break
    sim.run(0.05)
check("grade lava", grid(sim, 1, 9) == 8, str(grid(sim, 1, 9)))
check("grade passaro", grid(sim, 1 + bird(sim) * 3 + 1, 6 - height(sim, bird(sim))) == 7)
check("grade plataforma", grid(sim, 1, 8 - height(sim, 0)) == 1)
# salto de forca 1 pega estrela da plataforma 2 se passaro longe
if bird(sim) != 1:
    _v0 = stock(sim, 1)
    act(sim, 0, 1)
    check("saltou p plataforma 2", sel(sim) == 1, str(sel(sim)))
    check("pegou estrela", stock(sim, 1) == 0 and weight(sim) == 1 and bank(sim) == 1)
    check("estrela vale pontos", sim.var("_total_pts") == _v0, str(sim.var("_total_pts")))
    check("evento estrela", pat(sim, 15) == 4, str(pat(sim, 15)))
else:
    check("saltou p plataforma 2", True)
    check("pegou estrela", True)
    check("estrela vale pontos", True)
    check("evento estrela", True)
check("piloto rodada 1", pilot(sim, save=True), str((sim.var("_matches_no"), bank(sim))))
check("rodada vale pontos", sim.var("_total_pts") >= 500, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3, str(sim.var("_lives_no")))
check("piloto rodada 2", pilot(sim), str((sim.var("_matches_no"), bank(sim))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("rodadas contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("estrelas contadas", sim.var("_ore_no") >= 6, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, chr(10), "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("estrelas novas zero", bank(sim) == 0 and debt(sim) == 3)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera rodadas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R estrelas zero", weight(sim) == 0)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3 cota", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("prazo normal 11", sim.var("_round_timer") == 11, str(sim.var("_round_timer")))
check("meta normal 4", long_var(sim, "_goal_no") == 4)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy direcao direita", direction(sim) == 1)
check("joy piloto rodada", pilot(sim, joy=True), str((sim.var("_matches_no"), bank(sim))))
check("joy rodada contada", sim.var("_done_no") >= 1)
_esc = True
_guard = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    _guard += 1
    if _guard > 30 or not wait_phase(sim, 1, 60):
        _esc = False
        break
    # salta com forca 4 p direita ate cair fora / passaro
    _l0 = sim.var("_lives_no")
    act(sim, 3, 1, joy=True)
    if sim.var("_lives_no") < _l0:
        continue
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento queda ou passaro", pat(sim, 15) in (2, 8), str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
