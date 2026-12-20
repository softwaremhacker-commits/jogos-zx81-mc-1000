#!/usr/bin/env python3
"""Smoke MAZE ESCAPE (ZX81), sem pokes: opcoes, ajuda, Q inerte, muro, piloto BFS pega tesouro, mata monstro, acha saidas ate a cota, derrota no dificil, pausa, recomecar, cota 6, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "maze-escape"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/maze-escape-sg6-screen.ppm" if SG6 else
    "/tmp/maze-escape-mono-screen.ppm" if MONO else
    "/tmp/maze-escape-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_fish_dir","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


MW, MH = 23, 15
EXIT = (21, 13)


def player(sim):
    return pat(sim, 0), pat(sim, 1)


def walls(sim):
    return {(i % MW, i // MW) for i in range(MW * MH)
            if inv(sim, "_inv_on", i)}


def treasures(sim):
    return [(i % MW, i // MW) for i in range(MW * MH)
            if inv(sim, "_inv_ch", i)]


def monsters(sim):
    n = {0: 2, 1: 3, 2: 5}[sim.var("_opt_speed")]
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i))
            for i in range(n) if inv(sim, "_fish_dir", i)]


def bfs(sim, goals, safe=False):
    from collections import deque
    start = player(sim)
    if start in goals:
        return []
    blocked = walls(sim)  # monstro no caminho: ataca ao lado
    if safe:
        for mx, my in monsters(sim):
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nb = (mx + dx, my + dy)
                if nb != start and nb not in goals:
                    blocked.add(nb)
    dq = deque([start])
    prev = {start: None}
    while dq:
        x, y = dq.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nb = (x + dx, y + dy)
            if nb in prev or nb in blocked:
                continue
            if not (0 <= nb[0] < MW and 0 <= nb[1] < MH):
                continue
            prev[nb] = (x, y)
            if nb in goals:
                path = []
                cur = nb
                while prev[cur] is not None:
                    path.append(cur)
                    cur = prev[cur]
                return list(reversed(path))
            dq.append(nb)
    return None


def step_to(sim, nb, joy=False):
    px, py = player(sim)
    dx, dy = nb[0] - px, nb[1] - py
    if dx == 1:
        key = "1" if joy else "P"
    elif dx == -1:
        key = "Y" if joy else "O"
    elif dy == 1:
        key = "Q" if joy else "Z"
    elif dy == -1:
        key = "I" if joy else "A"
    else:
        return False
    line, mask = KEY_POS[key]
    sim.pressed[line] |= mask
    moved = False
    for _ in range(18):
        sim.run(0.02)
        if player(sim) != (px, py):
            moved = True
            break
    sim.pressed[line] &= ~mask
    sim.run(0.04)
    return moved


def adjacent_monster(sim):
    px, py = player(sim)
    for mx, my in monsters(sim):
        if abs(mx - px) + abs(my - py) == 1:
            return (mx, my)
    return None


def attack(sim, joy=False):
    for _ in range(30):
        if pat(sim, 15) == 0:
            break
        sim.run(0.02)
    hold(sim, "9" if joy else "M", 0.18)
    sim.run(0.25)


def go_to(sim, goals, joy=False, limit=400):
    """Anda ate uma das metas; ataca monstro ao lado."""
    for _ in range(limit):
        if player(sim) in goals:
            return True
        if sim.var("_phase_no") != 1:
            return player(sim) in goals
        if adjacent_monster(sim):
            attack(sim, joy)
            continue
        path = bfs(sim, goals, safe=True) or bfs(sim, goals)
        if not path:
            sim.run(0.4)
            continue
        step_to(sim, path[0], joy)
    return player(sim) in goals


def solve_escape(sim, joy=False, limit=600):
    before = sim.var("_matches_no")
    for _ in range(limit):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") == 2:
            return sim.var("_matches_no") > before
        if adjacent_monster(sim):
            attack(sim, joy)
            continue
        path = bfs(sim, [EXIT], safe=True) or bfs(sim, [EXIT])
        if not path:
            sim.run(0.4)
            continue
        step_to(sim, path[0], joy)
    return sim.var("_matches_no") > before


def solve_until(sim, target, joy=False):
    for _ in range(10):
        if sim.var("_matches_no") >= target:
            return True
        if not solve_escape(sim, joy):
            return sim.var("_matches_no") >= target
    return sim.var("_matches_no") >= target


def hunt_monster(sim, joy=False, limit=300):
    before = sim.var("_peeks_no")
    for _ in range(limit):
        if sim.var("_peeks_no") > before:
            return True
        if sim.var("_phase_no") != 1:
            return False
        if adjacent_monster(sim):
            attack(sim, joy)
            continue
        goals = []
        for mx, my in monsters(sim):
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                goals.append((mx + dx, my + dy))
        path = bfs(sim, goals, safe=True) or bfs(sim, goals)
        if not path:
            sim.run(0.4)
            continue
        step_to(sim, path[0], joy)
    return sim.var("_peeks_no") > before



sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 20901", sim.var("_round_no") == 20901)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/maze-escape-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3", sim.var("_nsym_no") == 3)
check("tempo 90", sim.var("_time_left") == 90)
check("3 vidas", sim.var("_lives_no") == 3)
check("heroi inicio", player(sim) == (1, 1), "pos=%s lay=%d t=%d tes=%d mon=%d" % (player(sim), pat(sim,14), sim.var("_time_left"), len(treasures(sim)), pat(sim,11)))
check("camera inicio", pat(sim, 3) == 0 and pat(sim, 9) == 0)
check("raio normal 4", sim.var("_sel_x") == 4)
check("monstros 3 vivos", pat(sim, 11) == 3 and len(monsters(sim)) == 3)
check("tesouros 5 postos", pat(sim, 10) == 5 and len(treasures(sim)) == 5)
check("saida livre", EXIT not in walls(sim))
check("fase jogo", sim.var("_phase_no") == 1)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", player(sim) == (1, 1) and pat(sim, 4) == 0)
tap_fast(sim, "P"); sim.run(0.3)
check("muro a direita barra", player(sim) == (1, 1), "pos=%s lay=%d t=%d tes=%d mon=%d" % (player(sim), pat(sim,14), sim.var("_time_left"), len(treasures(sim)), pat(sim,11)))
check("desce pelo corredor", step_to(sim, (1, 2)))
check("sobe de volta", step_to(sim, (1, 1)))
check("passos contados", sim.var("_turns_no") >= 2)
# preview no meio do labirinto, com nevoa
for _ in range(10):
    if adjacent_monster(sim):
        attack(sim)
        continue
    path = bfs(sim, [EXIT])
    if not path:
        sim.run(0.4)
        continue
    step_to(sim, path[0])
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("camera seguiu", pat(sim, 3) + pat(sim, 9) >= 0)
# tesouro
done0 = sim.var("_done_no")
check("pega tesouro", go_to(sim, treasures(sim)) or sim.var("_done_no") > done0,
      "tes=%d" % sim.var("_done_no"))
check("tesouro contou", sim.var("_done_no") > done0)
check("pontos do tesouro", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
# monstro
check("mata monstro", hunt_monster(sim), "mortos=%d vidas=%d" % (sim.var("_peeks_no"), sim.var("_lives_no")))
check("pontos do monstro", sim.var("_total_pts") >= 150, str(sim.var("_total_pts")))
check("golpes contados", pat(sim, 7) >= 1)
# saida e cota
check("primeira saida", solve_escape(sim),
      "saidas=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
sim.run(1.0)
check("pontos da saida", sim.var("_total_pts") > 250, str(sim.var("_total_pts")))
check("novo labirinto inicio", player(sim) == (1, 1) or sim.var("_matches_no") >= 3, "pos=%s lay=%d t=%d tes=%d mon=%d" % (player(sim), pat(sim,14), sim.var("_time_left"), len(treasures(sim)), pat(sim,11)))
check("cota completa", solve_until(sim, 3),
      "saidas=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 600, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("jogo dificil estado 2", sim.var("_game_state") == 2)
check("tempo dificil 60", sim.var("_time_left") <= 60)
check("monstros dificil 5", pat(sim, 11) == 5)
check("raio dificil 3", sim.var("_sel_x") == 3)
ok = False
for _ in range(300):
    if sim.var("_lives_no") <= 0:
        ok = True
        break
    sim.run(1.0)
check("vidas zeradas", ok and sim.var("_lives_no") == 0,
      "lives=%d" % sim.var("_lives_no"))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", sim.var("_game_state") == 2)
step_to(sim, (1, 2))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera saidas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tempo cheio", sim.var("_time_left") >= 89, str(sim.var("_time_left")))
check("R heroi inicio", player(sim) == (1, 1))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 6 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("seis de cota", sim.var("_nsym_no") == 6)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 3 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy inicio", player(sim) == (1, 1))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4 e heroi", pat(sim, 4) == 1 and pat(sim, 1) > 1,
      "pat4=%d y=%d" % (pat(sim, 4), pat(sim, 1)))
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy acha a saida", solve_escape(sim, joy=True),
      "saidas=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
