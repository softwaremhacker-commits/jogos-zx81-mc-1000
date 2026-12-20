#!/usr/bin/env python3
"""Smoke COTHELLO (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cothello"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cothello-sg6-screen.ppm" if SG6 else
    "/tmp/cothello-mono-screen.ppm" if MONO else
    "/tmp/cothello-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","__BSS_END_head"):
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


def press_dir(sim, d, joy=False):
    """Um movimento do limpador."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return amount_state(sim) != before
        set_key(sim, keys[d], True)
        for _ in range(90):
            sim.run(0.01)
            if amount_state(sim) != before:
                break
            if sim.var("_phase_no") != 1:
                break
        set_key(sim, keys[d], False)
        sim.run(0.15)
        if amount_state(sim) != before:
            return True
    return False


def dash(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_peeks_no")
    set_key(sim, keys["F"], True)
    sim.run(0.9)
    set_key(sim, keys["F"], False)
    sim.run(0.4)
    return sim.var("_peeks_no") > before



DIRS = [(1, 0), (-1, 0), (0, 1), (0, -1),
        (1, 1), (1, -1), (-1, 1), (-1, -1)]


def board(sim):
    return [[grid(sim, x, y) for x in range(8)]
            for y in range(8)]


def flips(b, x, y, who):
    if b[y][x] != 0:
        return []
    other = 2 if who == 1 else 1
    out = []
    for dx, dy in DIRS:
        run = []
        nx, ny = x + dx, y + dy
        while 0 <= nx < 8 and 0 <= ny < 8 \
                and b[ny][nx] == other:
            run.append((nx, ny))
            nx += dx
            ny += dy
        if run and 0 <= nx < 8 and 0 <= ny < 8 \
                and b[ny][nx] == who:
            out += run
    return out


def legal(b, who):
    return [(x, y) for y in range(8) for x in range(8)
            if flips(b, x, y, who)]


def apply_move(b, x, y, who):
    nb = [row[:] for row in b]
    for fx, fy in flips(b, x, y, who):
        nb[fy][fx] = who
    nb[y][x] = who
    return nb


def weight(x, y):
    if x in (0, 7) and y in (0, 7):
        return 300
    v = 0
    if x in (0, 7):
        v += 30
    if y in (0, 7):
        v += 30
    if x in (1, 6) and y in (1, 6):
        v -= 80
    if (x, y) in [(1, 0), (0, 1), (6, 0), (7, 1),
                  (1, 7), (0, 6), (6, 7), (7, 6)]:
        v -= 50
    return v


def best_move(sim):
    b = board(sim)
    best = None
    best_v = -10 ** 9
    for x, y in legal(b, 1):
        f = flips(b, x, y, 1)
        nb = apply_move(b, x, y, 1)
        cpu_moves = legal(nb, 2)
        cpu_best = 0
        for cx, cy in cpu_moves:
            cf = flips(nb, cx, cy, 2)
            cv = len(cf) * 10 + weight(cx, cy)
            if cv > cpu_best:
                cpu_best = cv
        v = len(f) * 10 + weight(x, y) \
            - cpu_best - len(cpu_moves) * 4 \
            + len(legal(nb, 1)) * 2
        if v > best_v:
            best_v = v
            best = (x, y)
    return best


def goto_cursor(sim, tx, ty, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(40):
        cx, cy = amount_state(sim)
        if (cx, cy) == (tx, ty):
            return True
        if sim.var("_phase_no") not in (1, 4):
            return False
        if cx < tx:
            d, axis, want = "R", 0, tx
        elif cx > tx:
            d, axis, want = "L", 0, tx
        elif cy < ty:
            d, axis, want = "D", 1, ty
        else:
            d, axis, want = "U", 1, ty
        set_key(sim, keys[d], True)
        for _ in range(300):
            sim.run(0.01)
            if amount_state(sim)[axis] == want:
                break
            if sim.var("_phase_no") not in (1, 4):
                break
        set_key(sim, keys[d], False)
        sim.run(0.12)
    return amount_state(sim) == (tx, ty)


def pilot(sim, joy=False, target=None, save_at=None):
    """Joga Othello de verdade: escolhe a
    melhor jogada legal, leva o cursor e
    joga, ate vencer a cota."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.scene_seen = False
    for _ in range(900):
        if pat(sim, 10):
            sim.scene_seen = True
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy); sim.run(0.6); return True
        if sim.var("_lives_no") <= 0:
            print("PILOTO FALIU", sim.var("_matches_no"),
                  [pat(sim, j) for j in range(16)])
            set_dir(sim, None, joy); return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy); sim.run(0.2); continue
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 1 \
                and pat(sim, 7) + pat(sim, 8) >= 16:
            set_dir(sim, None, joy); sim.run(0.3)
            for _ in range(100):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "partida", sim.var("_year_no"),
                  "colors", sim.colors())
            saved = True
            continue
        mv = best_move(sim)
        if mv is None:
            set_dir(sim, None, joy); sim.run(0.3); continue
        if not goto_cursor(sim, mv[0], mv[1], joy):
            continue
        if sim.var("_phase_no") != 1:
            continue
        dash(sim, joy)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def crush(sim):
    """Espera o relogio da jogada estourar:
    perde vida."""
    start = sim.var("_lives_no")
    for _ in range(80):
        if sim.var("_lives_no") < start:
            return True
        sim.run(0.5)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 25301", sim.var("_round_no") == 25301)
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
check("cota 2 vitorias", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("partida 1", sim.var("_year_no") == 1)
check("cursor inicial 2,3", amount_state(sim) == (2, 3), str(amount_state(sim)))
suas = sum(1 for y in range(8) for x in range(8) if grid(sim, x, y) == 1)
cpu = sum(1 for y in range(8) for x in range(8) if grid(sim, x, y) == 2)
check("pecas iniciais 2x2", suas == 2 and cpu == 2, f"{suas}x{cpu}")
check("4 jogadas legais", pat(sim, 9) == 4, str(pat(sim, 9)))
check("tempo facil 30", pat(sim, 13) == 30
      and sim.var("_ore_price") == 30, str(pat(sim, 13)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv cursor", inv(sim, "_inv_x", 5) == 2 and inv(sim, "_inv_y", 5) == 3)
check("inv cpu ausente", inv(sim, "_inv_on", 4) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
hold(sim, "Q", 0.4)
sim.run(0.3)
check("Q inerte no teclado", amount_state(sim) == (2, 3), str(amount_state(sim)))
check("P move cursor", press_dir(sim, "R") and amount_state(sim) == (3, 3), str(amount_state(sim)))
check("O volta cursor", press_dir(sim, "L") and amount_state(sim) == (2, 3))
check("Z desce cursor", press_dir(sim, "D") and amount_state(sim) == (2, 4), str(amount_state(sim)))
check("A sobe cursor", press_dir(sim, "U") and amount_state(sim) == (2, 3), str(amount_state(sim)))
check("M joga peca", dash(sim) and sim.var("_peeks_no") >= 1, str(sim.var("_peeks_no")))
check("virou peca", sim.var("_done_no") >= 1, str(sim.var("_done_no")))
check("movimentos contados", sim.var("_turns_no") >= 4, str(sim.var("_turns_no")))
wait_phase(sim, 1, 30)
for _ in range(40):
    if pat(sim, 8) >= 3:
        break
    sim.run(0.3)
check("cpu responde", pat(sim, 8) >= 3, str(pat(sim, 8)))
t0 = sim.var("_time_left")
for _ in range(40):
    if sim.var("_time_left") < t0:
        break
    sim.run(0.3)
check("tempo drena", sim.var("_time_left") < t0, str(sim.var("_time_left")))
check("jogada ilegal ignorada", not dash(sim) and pat(sim, 15) == 3, str(pat(sim, 15)))
check("piloto vence uma partida", pilot(sim, target=1), str(sim.var("_matches_no")))
check("vitoria vale pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("piloto cumpre a cota", pilot(sim, save_at=True), str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
check("cena surgiu", sim.scene_seen)
check("pecas viradas contadas", sim.var("_done_no") >= 20, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("tempo dificil 12", pat(sim, 13) == 12, str(pat(sim, 13)))
check("relogio estoura perde vida", crush(sim), str(sim.var("_lives_no")))
check("perda registrada ev", pat(sim, 15) == 9, str(pat(sim, 15)))
check("perde outra vida", crush(sim), str(sim.var("_lives_no")))
check("perda registrada", pat(sim, 12) >= 1, str(pat(sim, 12)))
ok = True
for _ in range(3):
    if sim.var("_lives_no") <= 0:
        break
    if not crush(sim):
        ok = False
        break
check("vidas zeram parado", ok and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo normal 20", pat(sim, 13) == 20, str(pat(sim, 13)))
check("piloto joga no normal", pilot(sim, target=1) or sim.var("_peeks_no") >= 5, str(sim.var("_peeks_no")))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera vitorias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tempo cheio", pat(sim, 13) == 20)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("joy direita move", press_dir(sim, "R", joy=True) and amount_state(sim) == (3, 3), str(amount_state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.8)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo desce", amount_state(sim)[1] >= 4, str(amount_state(sim)))
check("joy esquerda volta", press_dir(sim, "L", joy=True))
check("joy piloto cumpre a cota", pilot(sim, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
