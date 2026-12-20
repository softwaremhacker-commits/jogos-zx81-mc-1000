#!/usr/bin/env python3
"""Smoke HORROR HOUSE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "horror-house"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/horror-house-sg6-screen.ppm" if SG6 else
    "/tmp/horror-house-mono-screen.ppm" if MONO else
    "/tmp/horror-house-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_player_x","_player_y","_monster_x","_monster_y","_gold_x","_gold_y","_gold_on","_room_timer","_shout_cool","_stun_left","_gold_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def px(sim):
    return sim.var("_player_x")


def py(sim):
    return sim.var("_player_y")


def mx(sim):
    return sim.var("_monster_x")


def my(sim):
    return sim.var("_monster_y")


def wall(sim, x, y):
    if x < 0 or x > 19 or y < 0 or y > 9:
        return True
    return grid(sim, x, y) == 1


def bfs_dist(sim):
    from collections import deque
    dist = {(mx(sim), my(sim)): 0}
    q = deque([(mx(sim), my(sim))])
    while q:
        x, y = q.popleft()
        for dx, dy in DIRS.values():
            nx, ny = x + dx, y + dy
            if (nx, ny) in dist or wall(sim, nx, ny):
                continue
            dist[(nx, ny)] = dist[(x, y)] + 1
            q.append((nx, ny))
    return dist


def best_dir(sim, seek_gold=False):
    dist = bfs_dist(sim)
    best = None
    best_score = -999
    for d, (dx, dy) in DIRS.items():
        nx, ny = px(sim) + dx, py(sim) + dy
        if wall(sim, nx, ny):
            continue
        score = dist.get((nx, ny), 0) * 10
        exits = sum(1 for dx2, dy2 in DIRS.values()
                    if not wall(sim, nx + dx2, ny + dy2))
        score += exits * 2
        if seek_gold and sim.var("_gold_on"):
            gd = abs(nx - sim.var("_gold_x")) + abs(ny - sim.var("_gold_y"))
            score -= gd * 2
            if gd == 0:
                score += 60
        if score > best_score:
            best_score = score
            best = d
    return best


def step_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    if d is None:
        sim.run(0.15)
        return
    set_key(sim, keys[d], True)
    sim.run(0.15)
    set_key(sim, keys[d], False)


def release_dir(sim, joy=False):
    pass


def survive_room(sim, joy=False, save=False):
    before = sim.var("_matches_no")
    lives0 = sim.var("_lives_no")
    if not wait_phase(sim, 1, 60):
        return False
    saved = False
    for i in range(900):
        if sim.var("_matches_no") > before:
            release_dir(sim, joy)
            return True
        if sim.var("_lives_no") < lives0:
            release_dir(sim, joy)
            return False
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        if save and not saved and sim.var("_gold_on"):
            for _ in range(120):
                if sim.var("_room_timer") % 30 == 20:
                    break
                sim.run(0.05)
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        dist = abs(px(sim) - mx(sim)) + abs(py(sim) - my(sim))
        if dist <= 5 and sim.var("_shout_cool") == 0:
            keys = KEYS_JOY if joy else KEYS_KB
            tap_fast(sim, keys["F"])
        step_dir(sim, best_dir(sim, seek_gold=dist > 10), joy)
    return sim.var("_matches_no") > before


def get_caught(sim):
    lives0 = sim.var("_lives_no")
    if not wait_phase(sim, 1, 60):
        return False
    for _ in range(400):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_lives_no") < lives0
        sim.run(0.25)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 27801", sim.var("_round_no") == 27801)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 15", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8 salas", sim.var("_nsym_no") == 8)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("espiao inicio", px(sim) == 2 and py(sim) == 5, str((px(sim), py(sim))))
check("monstro longe", mx(sim) == 17, str((mx(sim), my(sim))))
check("faltam 8", pat(sim, 8) == 8 and pat(sim, 14) == 8)
check("sem pegadas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv espiao", inv(sim, "_inv_x", 0) == 2 and inv(sim, "_inv_y", 0) == 5)
check("inv monstro", inv(sim, "_inv_x", 1) == 17)
check("cota nao cumprida", pat(sim, 5) == 0)
check("tempo facil 30s", sim.var("_room_timer") > 800, str(sim.var("_room_timer")))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (px(sim), py(sim))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (px(sim), py(sim)) == _before, str((px(sim), py(sim))))
# move nas quatro direcoes
step_dir(sim, "R"); step_dir(sim, "R")
check("move direita", px(sim) > 2, str(px(sim)))
step_dir(sim, "U"); step_dir(sim, "U")
check("move cima", py(sim) < 5, str(py(sim)))
step_dir(sim, "L"); step_dir(sim, "L")
check("move esquerda", px(sim) <= 3, str(px(sim)))
step_dir(sim, "D"); step_dir(sim, "D")
check("move baixo", py(sim) >= 4, str(py(sim)))
for _ in range(20):
    if grid(sim, px(sim), py(sim)) == 2 and grid(sim, mx(sim), my(sim)) == 3:
        break
    sim.run(0.1)
check("grade espiao", grid(sim, px(sim), py(sim)) == 2, str((px(sim),py(sim),grid(sim,px(sim),py(sim)))))
check("grade monstro", grid(sim, mx(sim), my(sim)) == 3, str((mx(sim),my(sim),grid(sim,mx(sim),my(sim)))))
# grito paralisa o monstro
_m0 = (mx(sim), my(sim))
tap_fast(sim, "M")
check("grito evento", pat(sim, 15) == 6, str(pat(sim, 15)))
check("monstro paralisado", inv(sim, "_inv_y", 2) == 1 and sim.var("_stun_left") > 0,
      str(sim.var("_stun_left")))
check("grito recarrega", sim.var("_shout_cool") > 0)
sim.run(0.5)
check("monstro parado no grito", (mx(sim), my(sim)) == _m0, str((mx(sim), my(sim))))
# ouro cai e o piloto sobrevive as salas da cota
check("piloto sala 1", survive_room(sim, save=True), str(sim.var("_matches_no")))
check("sala vale pontos", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("evento sala/metade", pat(sim, 15) in (1, 5), str(pat(sim, 15)))
for n in range(2, 9):
    check("piloto sala %d" % n, survive_room(sim), str(sim.var("_matches_no")))
    if n == 4:
        check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 3,
              str(sim.var("_lives_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("salas contadas", sim.var("_done_no") >= 8, str(sim.var("_done_no")))
check("ouro contado", sim.var("_ore_no") == sim.var("_gold_no"))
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
# parado, o monstro pega
_lives0 = sim.var("_lives_no")
check("monstro pega parado", get_caught(sim), str(sim.var("_lives_no")))
check("perdeu vida", sim.var("_lives_no") < _lives0)
check("evento pego", pat(sim, 15) == 8, str(pat(sim, 15)))
check("pegada contada", sim.var("_ore_price") >= 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera salas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 15 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 15 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("quinze de cota", sim.var("_nsym_no") == 15)
check("faltam 15", pat(sim, 8) == 15, str(pat(sim, 8)))
check("pausa cota 15", press_until(sim, " ", "_game_state", 3))
check("titulo cota 15", press_until(sim, "T", "_game_state", 0))
check("B cota 8 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("tempo normal 25s", sim.var("_room_timer") <= 750, str(sim.var("_room_timer")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto sala", survive_room(sim, joy=True), str(sim.var("_matches_no")))
check("joy sala contada", sim.var("_done_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not get_caught(sim):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
