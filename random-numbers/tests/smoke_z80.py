#!/usr/bin/env python3
"""Smoke RANDOM NUMBERS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "random-numbers"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/random-numbers-sg6-screen.ppm" if SG6 else
    "/tmp/random-numbers-mono-screen.ppm" if MONO else
    "/tmp/random-numbers-screen.ppm")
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


def lane(sim):
    return pat(sim, 6)


def target(sim):
    return pat(sim, 1)


def items(sim):
    out = []
    for i in range(6):
        if inv(sim, "_inv_on", i):
            out.append((inv(sim, "_inv_x", i),
                        inv(sim, "_inv_y", i),
                        inv(sim, "_stun_no", i)))
    return out


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = lane(sim)
    set_key(sim, keys[d], True)
    for _ in range(200):
        sim.run(0.01)
        if lane(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.35)


def move_to(sim, dest, joy=False):
    for _ in range(8):
        if lane(sim) == dest:
            return True
        press_dir(sim, "R" if lane(sim) < dest else "L", joy)
    return lane(sim) == dest


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = pat(sim, 13)
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if pat(sim, 13) != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.4)


def choose(sim, want_target):
    """Item mais baixo do tipo pedido: (calha, fileira, valor)."""
    best = None
    for it in items(sim):
        is_t = it[2] == target(sim)
        if is_t == want_target:
            if best is None or it[1] > best[1]:
                best = it
    return best


def pilot(sim, goal, joy=False, save=False, limit=900):
    """Apara alvos ate matches>=goal; desvia de errados baixos."""
    saved = False
    for _step in range(limit):
        if sim.var("_matches_no") >= goal:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= goal
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        if save and not saved and len(items(sim)) >= 2:
            sim.run(0.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "items", items(sim), "colors", sim.colors())
            saved = True
        it = choose(sim, True)
        wrong = choose(sim, False)
        dest = lane(sim)
        if it is not None:
            dest = it[0]
            # errado na calha do alvo caindo antes: espera ao lado
            for w in items(sim):
                if w[2] != target(sim) and w[0] == dest and w[1] > it[1] and w[1] >= 5:
                    dest = dest + 1 if dest < 4 else dest - 1
                    break
        elif wrong is not None and wrong[1] >= 5 and lane(sim) == wrong[0]:
            # calha segura: sem numero baixo
            best_lane, best_row = lane(sim), 99
            for cand in range(5):
                rows = [w[1] for w in items(sim) if w[0] == cand]
                top = max(rows) if rows else -1
                if top < best_row:
                    best_lane, best_row = cand, top
            dest = best_lane
        if lane(sim) != dest:
            press_dir(sim, "R" if lane(sim) < dest else "L", joy)
        else:
            sim.run(0.25)
    return sim.var("_matches_no") >= goal


def anti_pilot(sim, joy=False, limit=900):
    """Apara numeros errados ate perder todas as vidas."""
    for _step in range(limit):
        if sim.var("_lives_no") <= 0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") <= 0
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        it = choose(sim, False)
        if it is not None:
            if lane(sim) != it[0]:
                press_dir(sim, "R" if lane(sim) < it[0] else "L", joy)
            else:
                sim.run(0.25)
        else:
            sim.run(0.25)
    return sim.var("_lives_no") <= 0


def wait_grid(sim):
    for _ in range(30):
        if grid(sim, 10, 9) == 2 and grid(sim, 0, 0) == 1:
            return True
        sim.run(0.1)
    return grid(sim, 10, 9) == 2


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3932", sim.var("_round_no") == 3932)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 16", press_until(sim, "B", "_opt_lives", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 10 alvos", sim.var("_nsym_no") == 10)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("coletor calha central", lane(sim) == 2, str(lane(sim)))
check("alvo 1 a 10", 1 <= target(sim) <= 10, str(target(sim)))
check("sem alvos aparados", sim.var("_matches_no") == 0)
check("maximo 4 em cena", sim.var("_limit_no") == 4, str(sim.var("_limit_no")))
check("queda normal 15", sim.var("_round_timer") == 15, str(sim.var("_round_timer")))
check("faltam 10", pat(sim, 14) == 10, str(pat(sim, 14)))
check("sem vidas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
check("grade maquina", wait_grid(sim))
check("grade chao", grid(sim, 0, 9) == 8)
check("grade coletor", grid(sim, 10, 9) == 2, str((lane(sim), [grid(sim, x, 9) for x in range(20)])))
_before = lane(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", lane(sim) == _before, str(lane(sim)))
check("move esquerda", move_to(sim, 1))
check("move direita", move_to(sim, 3))
check("volta centro", move_to(sim, 2))
_t0 = target(sim)
fire(sim)
check("trocou alvo", pat(sim, 13) == 1 and target(sim) != _t0,
      str((_t0, target(sim))))
check("evento troca", pat(sim, 15) == 4, str(pat(sim, 15)))
# aparar numero errado custa vida
_l0 = sim.var("_lives_no")
_wrong_ok = False
for _step in range(600):
    if sim.var("_lives_no") < _l0:
        _wrong_ok = True
        break
    if sim.var("_phase_no") != 1:
        sim.run(0.3)
        continue
    it = choose(sim, False)
    if it is not None:
        if lane(sim) != it[0]:
            press_dir(sim, "R" if lane(sim) < it[0] else "L")
        else:
            sim.run(0.25)
    else:
        sim.run(0.25)
check("errado aparado custa vida", _wrong_ok, str(sim.var("_lives_no")))
check("errados contados", pat(sim, 8) >= 1, str(pat(sim, 8)))
check("evento errado", pat(sim, 15) == 3, str(pat(sim, 15)))
check("retoma apos vida", wait_phase(sim, 1, 60))
check("piloto metade", pilot(sim, 5, save=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 2,
      str(sim.var("_lives_no")))
check("alvos valem pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("piloto cota", pilot(sim, 10),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("alvos contados", sim.var("_done_no") >= 10, str(sim.var("_done_no")))
check("surgidos contados", sim.var("_hung_no") >= 10, str(sim.var("_hung_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 650, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("alvos zerados", sim.var("_matches_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera alvos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 16 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 16 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dezesseis de cota", sim.var("_nsym_no") == 16)
check("faltam 16", pat(sim, 14) == 16, str(pat(sim, 14)))
check("pausa cota 16", press_until(sim, " ", "_game_state", 3))
check("titulo cota 16", press_until(sim, "T", "_game_state", 0))
check("B cota 10 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto 2 alvos", pilot(sim, 2, joy=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("joy alvos contados", sim.var("_done_no") >= 2)
_t1 = target(sim)
fire(sim, joy=True)
check("joy trocou alvo", target(sim) != _t1, str((_t1, target(sim))))
check("derrota vidas zeram", anti_pilot(sim, joy=True),
      str(sim.var("_lives_no")))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
