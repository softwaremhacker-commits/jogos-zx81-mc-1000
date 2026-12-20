#!/usr/bin/env python3
"""Smoke SMAUG (ZX81), sem pokes: opcoes, ajuda, Q inerte, parede, piloto junta o ouro pelos aneis, cota acorda o dragao, golpes ate matar, derrota pelo dragao no dificil, pausa, recomecar, cota 10, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "smaug"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/smaug-sg6-screen.ppm" if SG6 else
    "/tmp/smaug-mono-screen.ppm" if MONO else
    "/tmp/smaug-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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




def is_wall(cx, cy):
    if cx <= 0 or cx >= 15 or cy <= 0 or cy >= 10:
        return True
    if cx == 2 and 2 <= cy <= 8 and cy != 5:
        return True
    if cx == 13 and 2 <= cy <= 8 and cy != 5:
        return True
    if cy == 2 and 2 <= cx <= 13 and cx != 8:
        return True
    if cy == 8 and 2 <= cx <= 13 and cx != 7:
        return True
    if cx == 5 and 4 <= cy <= 6 and cy != 5:
        return True
    if cx == 10 and 4 <= cy <= 6 and cy != 5:
        return True
    if cy == 4 and 5 <= cx <= 10 and cx != 7:
        return True
    if cy == 6 and 5 <= cx <= 10 and cx != 8:
        return True
    return False


def golds(sim):
    n = sim.var("_nsym_no")
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i))
            for i in range(n) if inv(sim, "_inv_on", i)]


def hero(sim):
    return pat(sim, 0), pat(sim, 1)


def dragon(sim):
    return pat(sim, 6), pat(sim, 7)


def bfs(sim, targets, avoid_dragon=True):
    start = hero(sim)
    if start in targets:
        return []
    prev = {start: None}
    queue = [start]
    drag = dragon(sim)
    while queue:
        cur = queue.pop(0)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nxt = (cur[0] + dx, cur[1] + dy)
            if nxt in prev or is_wall(*nxt):
                continue
            if avoid_dragon and nxt == drag \
                    and nxt not in targets:
                continue
            prev[nxt] = cur
            if nxt in targets:
                path = []
                node = nxt
                while prev[node] is not None:
                    path.append(node)
                    node = prev[node]
                path.reverse()
                return path
            queue.append(nxt)
    return None


KEYS = {"L": ("O", "Y"), "R": ("P", "1"),
        "U": ("A", "I"), "D": ("Z", "Q")}


def go_path(sim, path, joy=False):
    for target in path:
        for _ in range(60):
            cur = hero(sim)
            if cur == target:
                break
            if sim.var("_game_state") != 2:
                return False
            if sim.var("_phase_no") != 1:
                return False
            dx = target[0] - cur[0]
            dy = target[1] - cur[1]
            if abs(dx) + abs(dy) != 1:
                return False
            want = "R" if dx > 0 else "L" if dx < 0 \
                else "D" if dy > 0 else "U"
            for d, pair in KEYS.items():
                set_key(sim, pair[1 if joy else 0],
                        d == want)
            sim.run(0.02)
        else:
            for pair in KEYS.values():
                set_key(sim, pair[1 if joy else 0], False)
            return hero(sim) == target
    for pair in KEYS.values():
        set_key(sim, pair[1 if joy else 0], False)
    sim.run(0.05)
    return True


def go_to(sim, targets, joy=False, avoid_dragon=True):
    path = bfs(sim, targets, avoid_dragon)
    if path is None:
        return False
    return go_path(sim, path, joy)


def collect_until(sim, target, joy=False):
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            return True
        rest = golds(sim)
        if not rest:
            return False
        # pilha mais perto pelo caminho real
        best = None
        for g in rest:
            path = bfs(sim, [g])
            if path is not None and (best is None
                                     or len(path) < len(best)):
                best = path
        if best is None or not go_path(sim, best, joy):
            return False
        sim.run(0.1)
    return sim.var("_matches_no") >= target


def adjacent_dragon(sim):
    hx, hy = hero(sim)
    dx, dy = dragon(sim)
    return abs(hx - dx) + abs(hy - dy) == 1


def strike(sim, joy=False):
    hold(sim, "9" if joy else "M", 0.45 if joy else 0.15)
    sim.run(0.4)


def kill_dragon(sim):
    for _ in range(60):
        if pat(sim, 10) <= 0:
            return True
        if sim.var("_phase_no") != 1:
            return pat(sim, 10) <= 0
        if adjacent_dragon(sim):
            before = pat(sim, 10)
            strike(sim)
            if pat(sim, 10) < before:
                sim.run(0.5)
                continue
            sim.run(0.5)
            continue
        dx, dy = dragon(sim)
        targets = [(dx + 1, dy), (dx - 1, dy),
                   (dx, dy + 1), (dx, dy - 1)]
        targets = [t for t in targets
                   if not is_wall(*t)]
        if not go_to(sim, targets):
            sim.run(0.3)
    return pat(sim, 10) <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 20204", sim.var("_round_no") == 20204)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, "/tmp/smaug-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 6", sim.var("_nsym_no") == 6)
check("seis pilhas", len(golds(sim)) == 6)
check("tocha 180", sim.var("_time_left") >= 175,
      str(sim.var("_time_left")))
check("3 vidas", sim.var("_lives_no") == 3)
check("dragao dorme na camara",
      pat(sim, 14) == 0 and dragon(sim) == (8, 5))
check("vida dragao normal 3", pat(sim, 10) == 3)
check("heroi na entrada", hero(sim) == (1, 1))
tap_fast(sim, "Q")
sim.run(0.3)
check("Q inerte no teclado",
      hero(sim) == (1, 1) and pat(sim, 4) == 0)
hold(sim, "A", 0.4)
sim.run(0.2)
check("parede barra o heroi", hero(sim) == (1, 1))
hold(sim, "P", 0.35)
sim.run(0.2)
check("P direita", pat(sim, 0) > 1, str(hero(sim)))
hold(sim, "O", 0.6)
sim.run(0.2)
check("O esquerda volta", pat(sim, 0) == 1,
      str(hero(sim)))
hold(sim, "Z", 0.35)
sim.run(0.2)
check("Z desce", pat(sim, 1) > 1, str(hero(sim)))
hold(sim, "A", 0.6)
sim.run(0.2)
check("A sobe volta", hero(sim) == (1, 1),
      str(hero(sim)))
strike(sim)
check("balanco no ar nao fere",
      sim.var("_peeks_no") >= 1
      and sim.var("_done_no") == 0
      and pat(sim, 10) == 3)
check("junta 2 ouros", collect_until(sim, 2),
      "ouro=%d" % sim.var("_matches_no"))
check("ouro vale +50",
      sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
sim.run(0.4)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("fecha a cota 6", collect_until(sim, 6),
      "ouro=%d vidas=%d" % (sim.var("_matches_no"),
                            sim.var("_lives_no")))
check("cota acorda o dragao", pat(sim, 14) == 1)
check("mata o dragao", kill_dragon(sim),
      "vida=%d golpes=%d vidas=%d"
      % (pat(sim, 10), sim.var("_done_no"),
         sim.var("_lives_no")))
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da vitoria",
      sim.var("_total_pts") > 600,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n")
sim.run(0.5)
check("novo jogo dificil",
      sim.var("_game_state") == 2
      and sim.var("_phase_no") == 1)
check("tocha dificil 120",
      sim.var("_time_left") >= 115,
      str(sim.var("_time_left")))
check("vida dragao dificil 4", pat(sim, 10) == 4)
dx, dy = dragon(sim)
targets = [(dx + 1, dy), (dx - 1, dy),
           (dx, dy + 1), (dx, dy - 1)]
targets = [t for t in targets if not is_wall(*t)]
check("chega perto do dragao", go_to(sim, targets),
      str(hero(sim)))
strike(sim)
check("sem cota nao fere",
      pat(sim, 10) == 4 and sim.var("_done_no") == 0)
check("golpe acorda o dragao", pat(sim, 14) == 1)
ok = True
for _ in range(12):
    if sim.var("_lives_no") <= 0:
        break
    if sim.var("_phase_no") != 1:
        break
    before = sim.var("_lives_no")
    # espera a invulnerabilidade pos-queda passar
    for _ in range(40):
        if pat(sim, 5) == 0:
            break
        sim.run(0.2)
    # anda para cima do dragao ate ser pego
    for _ in range(8):
        if sim.var("_lives_no") < before:
            break
        if sim.var("_phase_no") != 1:
            break
        if not go_to(sim, [dragon(sim)],
                     avoid_dragon=False):
            sim.run(0.3)
        sim.run(0.2)
    if sim.var("_lives_no") >= before \
            and sim.var("_phase_no") == 1:
        ok = False
        break
check("vidas zeradas pelo dragao",
      ok and sim.var("_lives_no") == 0,
      "vidas=%d quedas=%d" % (sim.var("_lives_no"),
                              pat(sim, 12)))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota",
      press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n")
sim.run(0.5)
check("jogo recomeca", sim.var("_phase_no") == 1)
check("junta 1 ouro pausa", collect_until(sim, 1))
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R")
sim.run(0.3)
check("R zera ouro", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R dragao inteiro e dormindo",
      pat(sim, 10) == 3 and pat(sim, 14) == 0)
check("R heroi na entrada", hero(sim) == (1, 1))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 10 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n")
sim.run(0.5)
check("cota 10 jogo", sim.var("_phase_no") == 1)
check("dez de cota", sim.var("_nsym_no") == 10)
check("dez pilhas", len(golds(sim)) == 10)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 6 joy", sim.var("_opt_lives") == 1)
tap(sim, "9")
sim.run(0.5)
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy inicio", hero(sim) == (1, 1))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.6)
check("joy baixo pat4 e heroi",
      pat(sim, 4) == 1 and pat(sim, 1) > 1,
      str(hero(sim)))
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy junta ouro", collect_until(sim, 1, joy=True),
      "ouro=%d" % sim.var("_matches_no"))
strike(sim, joy=True)
check("joy fogo balanca",
      sim.var("_peeks_no") >= 1,
      "peeks=%d hero=%s" % (sim.var("_peeks_no"),
                            hero(sim)))
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
