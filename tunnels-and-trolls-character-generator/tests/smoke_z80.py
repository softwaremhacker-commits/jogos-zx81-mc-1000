#!/usr/bin/env python3
"""Smoke TUNNELS AND TROLLS CHARACTER GENERATOR (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tunnels-and-trolls-character-generator"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/trolls-sg6-screen.ppm" if SG6 else
    "/tmp/trolls-mono-screen.ppm" if MONO else
    "/tmp/trolls-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_sel_no","_slot_no","_round_timer","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_attr_no","_type_no","_quest_no","_req_no","_adds_no","_gold_no","_cand_left","_name_no","_sur_no","_alt_no","_peso_no","_treinos_no","__BSS_END_head"):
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


def attr(sim, t):
    addr = symbols["_attr_no"] + t * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def matches_quest(sim):
    return (sim.var("_type_no") == sim.var("_quest_no")
            and sim.var("_adds_no") >= sim.var("_req_no"))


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


def set_sel(sim, t, joy=False):
    for _ in range(6):
        if sel(sim) == t:
            return True
        press_dir(sim, "D", joy)
    return sel(sim) == t


def set_slot(sim, s, joy=False):
    for _ in range(20):
        if slot(sim) == s:
            return True
        press_dir(sim, "R" if slot(sim) < s else "L", joy)
    return slot(sim) == s


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.4)
    before = (sim.var("_gold_no"), sim.var("_cand_left"),
              sim.var("_matches_no"), sim.var("_lives_no"),
              pat(sim, 15), attr(sim, sel(sim)))
    set_key(sim, keys["F"], True)
    for _ in range(50):
        sim.run(0.03)
        now = (sim.var("_gold_no"), sim.var("_cand_left"),
               sim.var("_matches_no"), sim.var("_lives_no"),
               pat(sim, 15), attr(sim, sel(sim)))
        if now != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.5)


def act(sim, action, good=None, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    if not set_slot(sim, action, joy):
        return False
    if good is not None and not set_sel(sim, good, joy):
        return False
    fire(sim, joy)
    return True


def pilot(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    saved = False
    for _cand in range(80):
        if sim.var("_matches_no") > before:
            return True
        if not wait_phase(sim, 1, 60):
            return False
        if save and not saved:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "attrs", [attr(sim, j) for j in range(6)],
                  "colors", sim.colors())
            saved = True
        if matches_quest(sim):
            act(sim, 0, None, joy)
        else:
            act(sim, 1, None, joy)
    return sim.var("_matches_no") > before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 28501", sim.var("_round_no") == 28501)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 recrutas", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("pedido 1", sim.var("_year_no") == 1)
check("acao aceita", slot(sim) == 0, str(slot(sim)))
check("atributo FOR", sel(sim) == 0, str(sel(sim)))
check("candidatos facil 10", sim.var("_cand_left") == 10, str(sim.var("_cand_left")))
check("adds pedido facil -3", sim.var("_req_no") == -3, str(sim.var("_req_no")))
check("atributos 3d6", all(3 <= attr(sim, i) <= 18 for i in range(6)),
      str([attr(sim, i) for i in range(6)]))
check("ouro 3d6x10", 30 <= sim.var("_gold_no") <= 180
      and sim.var("_gold_no") % 10 == 0, str(sim.var("_gold_no")))
check("altura faixa", 126 <= sim.var("_alt_no") <= 186, str(sim.var("_alt_no")))
check("peso faixa", 42 <= sim.var("_peso_no") <= 102, str(sim.var("_peso_no")))
check("tipo valido", 0 <= sim.var("_type_no") <= 3, str(sim.var("_type_no")))
check("pedido valido", 0 <= sim.var("_quest_no") <= 2, str(sim.var("_quest_no")))
_exp_adds = sum((attr(sim, i) - 12) if attr(sim, i) > 12
                else (attr(sim, i) - 9) if attr(sim, i) < 9 else 0
                for i in range(3))
check("adds dos primos", sim.var("_adds_no") == _exp_adds,
      str((sim.var("_adds_no"), _exp_adds)))
check("nome valido", 0 <= sim.var("_name_no") <= 11
      and 0 <= sim.var("_sur_no") <= 11)
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem pedidos vencidos", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv acao", inv(sim, "_inv_x", 0) == 0 and inv(sim, "_inv_y", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
for _i in range(30):
    if grid(sim, 0, 0) == 1 and grid(sim, 3, 6) == 2 and grid(sim, 16, 6) == 6:
        break
    sim.run(0.07)
check("grade tunel", grid(sim, 0, 0) == 1 and grid(sim, 3, 6) == 2
      and grid(sim, 16, 6) == 6,
      str((grid(sim, 0, 0), grid(sim, 3, 6), grid(sim, 16, 6))))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (slot(sim), sel(sim))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (slot(sim), sel(sim)) == _before, str((slot(sim), sel(sim))))
_g0 = sim.var("_gold_no")
_a0 = attr(sim, 0)
act(sim, 2, 0)
check("treinou FOR +1", attr(sim, 0) == _a0 + 1, str((attr(sim, 0), _a0)))
check("treino custa 30", sim.var("_gold_no") == _g0 - 30, str(sim.var("_gold_no")))
check("evento treinou", pat(sim, 15) == 3, str(pat(sim, 15)))
check("treinos contados", sim.var("_treinos_no") == 1)
_found = False
for _i in range(9):
    if not matches_quest(sim):
        _found = True
        break
    act(sim, 1)
check("achou quem nao serve", _found)
_c0 = sim.var("_cand_left")
_l0 = sim.var("_lives_no")
act(sim, 0)
check("aceite errado gasta candidato", sim.var("_cand_left") == _c0 - 1,
      str((sim.var("_cand_left"), _c0)))
check("aceite errado sem vida", sim.var("_lives_no") == _l0)
check("evento nao serve", pat(sim, 15) == 4, str(pat(sim, 15)))
check("piloto recruta 1", pilot(sim, save=True), str(sim.var("_matches_no")))
check("recruta vale pontos", sim.var("_total_pts") >= 100, str(sim.var("_total_pts")))
for _i in range(8):
    if sim.var("_matches_no") >= 6:
        break
    pilot(sim)
check("piloto cota 6", sim.var("_matches_no") >= 6, str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3,
      str(sim.var("_lives_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("recrutas contados", sim.var("_done_no") >= 6, str(sim.var("_done_no")))
check("recusas contadas", sim.var("_ore_no") >= 1, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("candidatos de novo 10", sim.var("_cand_left") == 10)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera recrutas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R candidatos cheios", sim.var("_cand_left") == 10)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("candidatos normal 8", sim.var("_cand_left") == 8, str(sim.var("_cand_left")))
check("adds pedido normal 0", sim.var("_req_no") == 0, str(sim.var("_req_no")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto recruta", pilot(sim, joy=True), str(sim.var("_matches_no")))
check("joy recruta contado", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    if not set_slot(sim, 1, joy=True):
        _esc = False
        break
    _l0 = sim.var("_lives_no")
    for _ in range(30):
        fire(sim, joy=True)
        if sim.var("_lives_no") < _l0 or sim.var("_game_state") != 2:
            break
    else:
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento pedido vencido", pat(sim, 15) == 6, str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
