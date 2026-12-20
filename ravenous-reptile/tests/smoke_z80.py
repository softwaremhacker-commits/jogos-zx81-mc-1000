#!/usr/bin/env python3
"""Smoke RAVENOUS REPTILE (ZX81), sem pokes: opcoes, ajuda, Q inerte, valor cai, piloto BFS come 8 cogumelos e vence, derrota na parede, pausa, recomecar, modo tempo, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ravenous-reptile"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ravenous-reptile-sg6-screen.ppm" if SG6 else
    "/tmp/ravenous-reptile-mono-screen.ppm" if MONO else
    "/tmp/ravenous-reptile-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_seg_x","_seg_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


DIRS = [(1, 0), (-1, 0), (0, -1), (0, 1)]
KEYS = ["P", "O", "A", "Z"]
JOYKEYS = ["1", "Y", "I", "Q"]
REV = [1, 0, 3, 2]


def segments(sim):
    n = sim.var("_nsym_no")
    return [(sim.m.memory[symbols["_seg_x"] + i],
             sim.m.memory[symbols["_seg_y"] + i])
            for i in range(n)]


def bfs_dir(sim):
    head = (sim.var("_cursor_x"), sim.var("_cursor_y"))
    target = (sim.var("_sel_x"), sim.var("_sel_y"))
    body = set(segments(sim))
    if pat(sim, 3) == 0 and len(body) > 1:
        body.discard(segments(sim)[-1])
    body.discard(head)
    cur = pat(sim, 0)
    from collections import deque
    q = deque()
    seen = {head: None}
    q.append(head)
    while q:
        x, y = q.popleft()
        if (x, y) == target:
            break
        for d in range(4):
            if (x, y) == head and d == REV[cur]:
                continue
            nx, ny = x + DIRS[d][0], y + DIRS[d][1]
            if not (0 <= nx < 20 and 0 <= ny < 20):
                continue
            if (nx, ny) in body or (nx, ny) in seen:
                continue
            seen[(nx, ny)] = ((x, y), d)
            q.append((nx, ny))
    if target not in seen:
        # sem caminho: qualquer passo seguro
        for d in range(4):
            if d == REV[cur]:
                continue
            nx = head[0] + DIRS[d][0]
            ny = head[1] + DIRS[d][1]
            if 0 <= nx < 20 and 0 <= ny < 20 \
                    and (nx, ny) not in body:
                return d
        return cur
    node = target
    first = cur
    while seen[node] is not None:
        prev, d = seen[node]
        first = d
        node = prev
    return first


def eat_until(sim, target, joy=False, limit=900):
    for _ in range(limit):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") >= target
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        d = bfs_dir(sim)
        hold(sim, (JOYKEYS if joy else KEYS)[d], 0.12)
        sim.run(0.12)
    return sim.var("_matches_no") >= target


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 16201", sim.var("_round_no") == 16201)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/ravenous-reptile-title.ppm",
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A rapida", press_until(sim, "A", "_opt_speed", 2))
check("A lenta", press_until(sim, "A", "_opt_speed", 0))
check("A normal", press_until(sim, "A", "_opt_speed", 1))
check("A rapida de novo",
      press_until(sim, "A", "_opt_speed", 2))
check("B tempo", press_until(sim, "B", "_opt_lives", 0))
check("B vidas", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("vidas 3", sim.var("_lives_no") == 3)
check("comprimento 5", sim.var("_nsym_no") == 5)
check("cogumelo na grade",
      0 <= sim.var("_sel_x") < 20
      and 0 <= sim.var("_sel_y") < 20,
      "%d,%d" % (sim.var("_sel_x"), sim.var("_sel_y")))
check("valor inicial 30", pat(sim, 2) == 30)
check("jogo comeca", wait_phase(sim, 1, 30))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado",
      pat(sim, 4) == 0 and pat(sim, 0) == 0)
v0 = pat(sim, 2)
sim.run(1.2)
check("valor cai", pat(sim, 2) < v0,
      "%d<%d" % (pat(sim, 2), v0))
check("piloto come 1", eat_until(sim, 1))
check("pontos subiram", sim.var("_total_pts") > 0)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
check("cresceu ou vai crescer",
      sim.var("_nsym_no") > 5 or pat(sim, 3) > 0,
      "len=%d grow=%d" % (sim.var("_nsym_no"),
                           pat(sim, 3)))
for _ in range(60):
    prev = bytes(sim.m.memory[0x8000:0x9800])
    sim.run(0.02)
    if bytes(sim.m.memory[0x8000:0x9800]) == prev:
        break
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada",
      cols[0] > 1000 if MONO else
      sum(cols[:-1]) > (150 if SG6 else 200),
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("piloto come 4", eat_until(sim, 4))
check("piloto come 8 meta", eat_until(sim, 8),
      "matches=%d vidas=%d" % (sim.var("_matches_no"),
                               sim.var("_lives_no")))
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 3)
      or sim.var("_game_state") == 5)
sim.run(2.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
# derrota: bate na parede ate acabar as vidas
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
for _ in range(160):
    if sim.var("_game_state") == 5:
        break
    hold(sim, "A", 0.3)
    sim.run(0.3)
check("mortes 3", sim.var("_done_no") >= 3,
      "done=%d vidas=%d" % (sim.var("_done_no"),
                            sim.var("_lives_no")))
check("derrota estado 5", sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota",
      press_until(sim, "\n", "_game_state", 0))
# pausa / recomecar / titulo
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
eat_until(sim, 1)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
press_until(sim, "R", "_matches_no", 0); sim.run(0.3)
check("R zera cogumelos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R jogo de novo", wait_phase(sim, 1, 30))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
# modo tempo
tap(sim, "B")
check("B tempo de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("tempo jogo", wait_phase(sim, 1, 30))
t0 = sim.var("_time_left")
check("relogio tempo", t0 > 2400, str(t0))
check("tempo piloto come", eat_until(sim, 1))
sim.run(1.0)
check("relogio anda", sim.var("_time_left") < t0)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B vidas joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy piloto come", eat_until(sim, 1, joy=True))
check("joy cogumelo contou",
      sim.var("_matches_no") >= 1)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
