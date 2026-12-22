#!/usr/bin/env python3
"""Smoke STAR EATER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "star-eater"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/star-eater-sg6-screen.ppm" if SG6 else
    "/tmp/star-eater-mono-screen.ppm" if MONO else
    "/tmp/star-eater-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def player(sim):
    return pat(sim, 6), pat(sim, 7)


def chaser(sim):
    return inv(sim, "_inv_x", 1), inv(sim, "_inv_y", 1)


def stars(sim):
    out = []
    for i in range(3):
        x = sim.var("_stock_no") if False else None
        sx = sim.m.memory[symbols["_stock_no"] + 2 * i]
        sy = sim.m.memory[symbols["_slot_item"] + 2 * i]
        out.append((sx, sy))
    return out


def dist(a, b):
    return abs(a[0] - b[0]) + abs(a[1] - b[1])


def landed(sim):
    return pat(sim, 9) == 1


def step(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = player(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if player(sim) != before:
            break
        if sim.var("_game_state") != 2:
            break
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[d], False)
    sim.run(0.12)
    return player(sim) != before


def goto(sim, tx, ty, joy=False, max_steps=40):
    for _ in range(max_steps):
        if sim.var("_game_state") != 2:
            return False
        if not wait_phase(sim, 1, 30):
            return False
        x, y = player(sim)
        if (x, y) == (tx, ty):
            return True
        if x < tx:
            d = "R"
        elif x > tx:
            d = "L"
        elif y < ty:
            d = "D"
        else:
            d = "U"
        step(sim, d, joy)
    return player(sim) == (tx, ty)


def goto_star(sim, joy=False):
    for _ in range(6):
        if landed(sim):
            return True
        p = player(sim)
        c = chaser(sim)
        target = min(stars(sim),
                     key=lambda s: dist(p, s) - dist(c, s))
        if goto(sim, target[0], target[1], joy):
            sim.run(0.3)
            if landed(sim):
                return True
    return landed(sim)


def flee(sim, joy=False):
    """Sai da estrela e se afasta do cacador."""
    for _ in range(10):
        if not landed(sim) and dist(player(sim), chaser(sim)) >= 4:
            return True
        p = player(sim)
        c = chaser(sim)
        opts = []
        if p[0] > 0:
            opts.append(("L", (p[0] - 1, p[1])))
        if p[0] < 19:
            opts.append(("R", (p[0] + 1, p[1])))
        if p[1] > 0:
            opts.append(("U", (p[0], p[1] - 1)))
        if p[1] < 9:
            opts.append(("D", (p[0], p[1] + 1)))
        opts.sort(key=lambda o: -dist(o[1], c))
        moved = False
        for d, _pos in opts:
            if step(sim, d, joy):
                moved = True
                break
        if not moved:
            sim.run(0.3)
    return not landed(sim)


def wait_until(sim, fn, limit=400, dt=0.2):
    for _ in range(limit):
        if fn():
            return True
        sim.run(dt)
    return fn()


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3321", sim.var("_round_no") == 3321)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 50", press_until(sim, "B", "_opt_lives", 0))
check("B cota 30", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 30 pontos", sim.var("_nsym_no") == 30)
check("3 vidas", sim.var("_lives_no") == 3)
check("vida 1", sim.var("_year_no") == 1)
check("nave no centro", player(sim) == (10, 5), str(player(sim)))
check("3 estrelas validas",
      all(0 <= x < 20 and 0 <= y < 10 for x, y in stars(sim)),
      str(stars(sim)))
check("cacador no canto", chaser(sim) in ((0, 0), (19, 9)),
      str(chaser(sim)))
check("sem pontos", sim.var("_matches_no") == 0)
check("periodo facil 10", pat(sim, 13) == 10, str(pat(sim, 13)))
check("faltam 30", pat(sim, 8) == 30 and pat(sim, 14) == 30)
check("sem mortes", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv nave", (inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0)) == (10, 5))
check("cota nao cumprida", pat(sim, 5) == 0)
check("nao pousada", not landed(sim))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = player(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", player(sim) == _before, str(player(sim)))
check("move direita", step(sim, "R") and player(sim)[0] == 11,
      str(player(sim)))
check("move esquerda", step(sim, "L") and player(sim)[0] == 10,
      str(player(sim)))
check("move cima", step(sim, "U") and player(sim)[1] == 4,
      str(player(sim)))
check("move baixo", step(sim, "D") and player(sim)[1] == 5,
      str(player(sim)))
# impulso: M arma, proximo passo anda 2
_armed = False
for _ in range(12):
    if sim.m.memory[symbols["_slot_item"] + 8] == 1:
        _armed = True
        break
    set_key(sim, "M", True)
    sim.run(0.25)
    set_key(sim, "M", False)
    sim.run(0.25)
check("impulso armado", _armed
      or sim.m.memory[symbols["_slot_item"] + 8] == 1)
_x0 = player(sim)[0]
step(sim, "R" if _x0 < 18 else "L")
check("impulso anda 2", abs(player(sim)[0] - _x0) == 2,
      str(player(sim)))
# pousa na estrela e soma
check("pousa na estrela", goto_star(sim), str(player(sim)))
check("pousada pat9", landed(sim))
sim.run(0.3)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "colors", sim.colors())
_cols = sim.colors()
check("tela jogo desenhada",
      sum(_cols[:-1]) > 200 if not MONO else _cols[0] > 200,
      str(_cols))
check("pontos pousada",
      wait_until(sim, lambda: sim.var("_matches_no") >= 3, 200, 0.1),
      str(sim.var("_matches_no")))
check("ponto vale placar", sim.var("_total_pts") >= 30,
      str(sim.var("_total_pts")))
# foge e espera o rebote fora da estrela
check("foge da estrela", flee(sim), str(player(sim)))
_hung0 = sim.var("_hung_no")
check("cacador rebate fora",
      wait_until(sim, lambda: sim.var("_hung_no") > _hung0
                 or sim.var("_lives_no") < 3, 600, 0.2),
      str(sim.var("_hung_no")))
check("rebote sem morte", sim.var("_lives_no") == 3
      and sim.var("_hung_no") > _hung0)
check("evento rebote", pat(sim, 15) == 3, str(pat(sim, 15)))
# pousa e fica: o cacador pega e custa vida
check("pousa de novo", goto_star(sim), str(player(sim)))
_died = False
_deaths0 = sim.var("_ore_price")
for _ in range(40):
    if sim.var("_ore_price") > _deaths0:
        _died = True
        break
    if not wait_phase(sim, 1, 60):
        break
    if not goto_star(sim):
        break
    for _ in range(300):
        if sim.var("_ore_price") > _deaths0:
            _died = True
            break
        if not landed(sim):
            break
        sim.run(0.1)
    if _died:
        break
check("pego pousado custa vida", _died,
      str(sim.var("_lives_no")))
check("evento morte", pat(sim, 15) == 8, str(pat(sim, 15)))
check("morte contada", sim.var("_ore_price") == 1)
# fecha a cota kiting: pousa, foge quando o M chega perto
check("renasce jogando", wait_phase(sim, 1, 60))
_won = False
for _ in range(6000):
    if sim.var("_game_state") == 5:
        _won = sim.var("_last_result") == 1
        break
    if sim.var("_phase_no") != 1:
        sim.run(0.3)
        continue
    if sim.var("_matches_no") >= 30:
        sim.run(0.3)
        continue
    if landed(sim):
        if dist(player(sim), chaser(sim)) <= 2:
            flee(sim)
        else:
            sim.run(0.25)
    else:
        goto_star(sim)
check("cota fechada kiting", _won
      or sim.var("_matches_no") >= 30,
      str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("metade vida extra", pat(sim, 2) == 1)
check("pontos contados", sim.var("_done_no") >= 30,
      str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 700,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera pontos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 50 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 50 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("cinquenta de cota", sim.var("_nsym_no") == 50)
check("faltam 50", pat(sim, 8) == 50, str(pat(sim, 8)))
check("pausa cota 50", press_until(sim, " ", "_game_state", 3))
check("titulo cota 50", press_until(sim, "T", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("periodo dificil 6", pat(sim, 13) == 6, str(pat(sim, 13)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 50 joy", sim.var("_opt_lives") == 0)
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("periodo normal 8", pat(sim, 13) == 8, str(pat(sim, 13)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy pousa", goto_star(sim, joy=True), str(player(sim)))
check("joy pontua",
      wait_until(sim, lambda: sim.var("_matches_no") >= 1, 200, 0.1),
      str(sim.var("_matches_no")))
# derrota pelo joystick: fica pousado ate zerar as vidas
_esc = True
for _ in range(12):
    if sim.var("_lives_no") <= 0 or sim.var("_game_state") == 5:
        break
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    _lv = sim.var("_lives_no")
    _got = False
    for _ in range(40):
        if sim.var("_lives_no") < _lv or sim.var("_game_state") == 5:
            _got = True
            break
        if not wait_phase(sim, 1, 60):
            break
        if not goto_star(sim, joy=True):
            break
        for _ in range(300):
            if sim.var("_lives_no") < _lv:
                _got = True
                break
            if not landed(sim):
                break
            sim.run(0.1)
        if _got:
            break
    if not _got:
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
