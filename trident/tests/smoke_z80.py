#!/usr/bin/env python3
"""Smoke TRIDENT (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "trident"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/trident-sg6-screen.ppm" if SG6 else
    "/tmp/trident-mono-screen.ppm" if MONO else
    "/tmp/trident-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ncats_no","_board_no","_card_state","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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
DIRS = {"L": (-1, 0), "R": (1, 0), "U": (0, -1), "D": (0, 1)}
REV = {"L": "R", "R": "L", "U": "D", "D": "U"}


def tap_move(sim, ch):
    # move_cool de 8 quadros: toque
    # mais longo que o do molde
    hold(sim, ch, 0.3)
    sim.run(1.4)


def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            # setup_round marca a fase
            # antes de desenhar o campo:
            # espera o desenho assentar
            sim.run(1.6)
            return sim.var("_phase_no") == t
        sim.run(0.5)
    return sim.var("_phase_no") == t


def board_vals(sim, name, n=20):
    out = []
    for k in range(n):
        addr = symbols[name] + k * 2
        v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def board(sim):
    return board_vals(sim, "_board_no", 12)


SIN100 = [0,2,3,5,7,9,10,12,14,16,17,19,21,22,24,26,28,29,31,33,
          34,36,37,39,41,42,44,45,47,48,50,52,53,54,56,57,59,60,
          62,63,64,66,67,68,69,71,72,73,74,75,77,78,79,80,81,82,
          83,84,85,86,87,87,88,89,90,91,91,92,93,93,94,95,95,96,
          96,97,97,97,98,98,98,99,99,99,99,100,100,100,100,100,100]


def simulate(angle, speed, tx, wind):
    """Espelha a fisica do C; devolve (acertou, impacto)."""
    x, y = 7 * 64, 37 * 64
    vx = speed * SIN100[90 - angle] // 25
    vy = -(speed * SIN100[angle] // 25)
    for f in range(1, 300):
        if f % 3 == 0:
            vx += wind
        vy += 12
        x += vx
        y += vy
        lx, ly = x // 64, y // 64
        if tx <= lx <= tx + 3 and 34 <= ly <= 39:
            return True, lx
        if ly >= 40:
            return (tx - 1 <= lx <= tx + 4), lx
        if lx > 63:
            return False, 63
        if lx < 0:
            return False, 0
    return False, -1


def solution(tx, wind):
    best = None
    for angle in range(20, 76):
        for speed in range(28, 81):
            hit, imp = simulate(angle, speed, tx, wind)
            if not hit:
                continue
            plateau = 0
            for da in (-1, 0, 1):
                for ds in (-1, 0, 1):
                    h2, _ = simulate(angle + da, speed + ds, tx, wind)
                    if h2:
                        plateau += 1
            score = (plateau, -abs(imp - (tx + 1)))
            if best is None or score > best[0]:
                best = (score, angle, speed)
    return best[1], best[2]


def drive(sim, var, target, key_up, key_down):
    for _ in range(40):
        cur = sim.var(var)
        if cur == target:
            return True
        key = key_up if target > cur else key_down
        set_key(sim, key, True)
        for _ in range(300):
            sim.run(0.01)
            now = sim.var(var)
            if (target > cur and now >= target) or \
               (target < cur and now <= target):
                break
        set_key(sim, key, False)
        sim.run(0.35)
    return sim.var(var) == target


def fire(sim, joy=False):
    key = "9" if joy else "M"
    if not wait_phase(sim, 1, 80):
        return False
    before = sim.var("_ore_no")
    set_key(sim, key, True)
    for _ in range(200):
        sim.run(0.02)
        if sim.var("_ore_no") > before:
            break
    set_key(sim, key, False)
    sim.run(0.3)
    return sim.var("_ore_no") > before


def shoot_hit(sim, joy=False):
    if not wait_phase(sim, 1, 80):
        return False
    b = board(sim)
    angle, speed = solution(b[0], b[1])
    if joy:
        ok = drive(sim, "_cursor_x", angle, "1", "Y")
        ok = drive(sim, "_cursor_y", speed, "I", "Q") and ok
    else:
        ok = drive(sim, "_cursor_x", angle, "P", "O")
        ok = drive(sim, "_cursor_y", speed, "A", "Z") and ok
    if not ok:
        return False
    before = sim.var("_matches_no")
    if not fire(sim, joy):
        return False
    for _ in range(160):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") == 1:
            return False
        sim.run(0.05)
    return sim.var("_matches_no") > before


def pilot_to(sim, target, joy=False):
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if not shoot_hit(sim, joy):
            return False
    return sim.var("_matches_no") >= target


def waste_until_dead(sim):
    guard = 0
    while sim.var("_lives_no") > 0 and \
            sim.var("_game_state") == 2 and guard < 40:
        guard += 1
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        if not wait_phase(sim, 1, 80):
            continue
        drive(sim, "_cursor_x", 15, "P", "O")
        drive(sim, "_cursor_y", 25, "A", "Z")
        fire(sim)
        for _ in range(120):
            if sim.var("_phase_no") in (1, 2):
                break
            sim.run(0.05)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 31401", sim.var("_round_no") == 31401)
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
check("cota 6 alvos", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("alvo 1", sim.var("_year_no") == 1)
check("fase mira", sim.var("_phase_no") == 1)
check("municao facil 8", sim.var("_limit_no") == 8 and sim.var("_weight_no") == 8)
check("angulo inicial 45", sim.var("_cursor_x") == 45)
check("forca inicial 50", sim.var("_cursor_y") == 50)
check("sem tiros", sim.var("_ore_no") == 0)
check("faltam 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("cena ativa", pat(sim, 10) == 1)
_b = board(sim)
check("alvo facil na faixa", 26 <= _b[0] <= 44, str(_b))
check("vento facil fraco", -2 <= _b[1] <= 2, str(_b))
check("mira facil 6 pontos", _b[9] == 6, str(_b))
check("distancia confere", sim.var("_ncats_no") == _b[0] - 7, str(_b))
check("torre na grade", grid(sim, _b[0] // 3, 5) == 3)
check("bandeira na grade", grid(sim, _b[0] // 3, 4) == 5)
check("canhao na grade", grid(sim, 1, 6) == 2)
check("chao na grade", sum(1 for x in range(20) if grid(sim, x, 7) == 1) == 20)
check("cota nao cumprida", pat(sim, 5) == 0)
_a, _s = solution(_b[0], _b[1])
check("solucao existe", simulate(_a, _s, _b[0], _b[1])[0], str((_a, _s, _b)))
sim.run(0.35)
for _w in range(60):
    if sim.var("_hud_dirty") == 0:
        break
    sim.run(0.05)
sim.run(0.23)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "board", _b, "colors", sim.colors())
check("preview jogo salvo", True)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_ore_no") == 0 and sim.var("_cursor_x") == 45)
check("O diminui angulo", drive(sim, "_cursor_x", 40, "P", "O"))
check("evento ajuste", pat(sim, 15) == 9, str(pat(sim, 15)))
check("P aumenta angulo", drive(sim, "_cursor_x", 45, "P", "O"))
check("Z diminui forca", drive(sim, "_cursor_y", 45, "A", "Z"))
check("A aumenta forca", drive(sim, "_cursor_y", 50, "A", "Z"))
# tiro curto de proposito: angulo 15, forca 25
drive(sim, "_cursor_x", 15, "P", "O")
drive(sim, "_cursor_y", 25, "A", "Z")
check("dispara curto", fire(sim))
check("evento disparo", pat(sim, 15) in (4, 10), str(pat(sim, 15)))
check("volta a mira", wait_phase(sim, 1, 80))
_b = board(sim)
check("impacto curto", _b[6] < _b[0], str(_b))
check("evento erro", pat(sim, 15) == 10, str(pat(sim, 15)))
check("municao gasta", sim.var("_weight_no") == 7)
check("tiro contado", sim.var("_ore_no") == 1 and _b[5] == 1)
check("ainda 3 vidas", sim.var("_lives_no") == 3)
check("acerta depois", shoot_hit(sim))
check("1 acerto", sim.var("_matches_no") >= 1)
check("acerto vale pontos", sim.var("_total_pts") >= 25, str(sim.var("_total_pts")))
check("piloto ate metade", pilot_to(sim, 3), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4,
      str(sim.var("_lives_no")))
check("piloto ate cota", pilot_to(sim, 6), str(sim.var("_matches_no")))
sim.run(1.0)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("acertos contados", sim.var("_done_no") >= 6, str(sim.var("_done_no")))
check("tiros contados", sim.var("_ore_no") >= 7, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
sim.run(1.5)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 600, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and sim.var("_phase_no") == 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem tiros", sim.var("_ore_no") == 0 and pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("B cota 6 normal", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("normal jogo", press_until(sim, "\n", "_game_state", 2))
check("municao normal 6", sim.var("_limit_no") == 6, str(sim.var("_limit_no")))
_b = board(sim)
check("alvo normal na faixa", 30 <= _b[0] <= 52, str(_b))
check("vento normal medio", -4 <= _b[1] <= 4, str(_b))
check("mira normal 3 pontos", _b[9] == 3, str(_b))
check("acerta normal", shoot_hit(sim))
check("pausa normal", press_until(sim, " ", "_game_state", 3))
check("titulo normal", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2))
check("municao dificil 4", sim.var("_limit_no") == 4, str(sim.var("_limit_no")))
_b = board(sim)
check("alvo dificil longe", 34 <= _b[0] <= 56, str(_b))
check("vento dificil forte", -6 <= _b[1] <= 6, str(_b))
check("sem mira dificil", _b[9] == 0, str(_b))
check("acerta dificil", shoot_hit(sim))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A nivel facil 2", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("municao facil joy", sim.var("_limit_no") == 8)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy acerta alvo", shoot_hit(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy acerto contado", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("jogo p derrota", press_until(sim, "\n", "_game_state", 2))
check("derrota vidas zeram", waste_until_dead(sim), str(sim.var("_lives_no")))
check("evento sem municao", pat(sim, 15) == 11, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy acerta de novo", shoot_hit(sim, joy=True),
      str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
