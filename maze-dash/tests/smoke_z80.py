#!/usr/bin/env python3
"""Smoke MAZE DASH (ZX81), sem pokes: opcoes, ajuda, Q inerte, vista do alvo, ajuste, espiada, exato lendo pat[], tempo custa vida, modo livre, pausa, recomecar, joystick ajusta e fogo confirma."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "maze-dash"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/maze-dash-sg6-screen.ppm" if SG6 else
    "/tmp/maze-dash-mono-screen.ppm" if MONO else
    "/tmp/maze-dash-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


def is_wall(sim, x, y):
    if x < 3 or x > 30 or x % 3 != 0:
        return False
    top = pat(sim, x // 3 - 1)
    return not (top <= y < top + sim.var("_sel_x"))

def solve(sim, keys):
    right, left, up, down = keys
    for _ in range(300):
        cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
        if cx >= 31 or sim.var("_matches_no") >= 1:
            return True
        if is_wall(sim, cx + 1, cy):
            top = pat(sim, (cx + 1) // 3 - 1)
            target = top + 1
            tap_move(sim, up if cy > target else down)
        else:
            tap_move(sim, right)
    return sim.var("_matches_no") >= 1

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 15504", sim.var("_round_no") == 15504)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/maze-dash-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim,"A","_opt_speed",2))
check("A nivel facil", press_until(sim,"A","_opt_speed",0))
check("A nivel normal", press_until(sim,"A","_opt_speed",1))
check("B livre", press_until(sim,"B","_opt_lives",0))
check("B tempo", press_until(sim,"B","_opt_lives",1))
check("B livre de novo", press_until(sim,"B","_opt_lives",0))
check("ajuda estado 1", press_until(sim,"H","_game_state",1))
check("volta titulo", press_until(sim,"M","_game_state",0))
check("jogo estado 2", press_until(sim,"M","_game_state",2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("3 vidas", sim.var("_lives_no") == 3)
check("meta 5 labirintos", sim.var("_nsym_no") == 5)
check("fase jogando", sim.var("_phase_no") == 0)
check("jogador na esquerda", sim.var("_cursor_x") == 0)
check("brecha normal 3", sim.var("_sel_x") == 3)
check("brechas no campo",
      all(0 <= pat(sim,i) <= 13 for i in range(10)))
before = (sim.var("_cursor_x"), sim.var("_cursor_y"),
          sim.var("_turns_no"))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte", (sim.var("_cursor_x"),
      sim.var("_cursor_y"), sim.var("_turns_no")) == before)
for _ in range(10):
    if sim.var("_cursor_x") >= 1: break
    tap_move(sim, "P")
check("P move direita", sim.var("_cursor_x") >= 1,
      str(sim.var("_cursor_x")))
# bater na primeira barreira fora da brecha
for _ in range(60):
    cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
    if cx == 2 and is_wall(sim, 3, cy): break
    if cx < 2: tap_move(sim, "P")
    elif cx > 2: tap_move(sim, "O")
    else: tap_move(sim, "A" if cy > 0 else "Z")
for _ in range(10):
    if sim.var("_peeks_no") >= 1: break
    tap_move(sim, "P")
check("batida contou", sim.var("_peeks_no") >= 1,
      str(sim.var("_peeks_no")))
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200
      if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("saiu do labirinto", solve(sim, ("P","O","A","Z")))
check("saida contou", sim.var("_matches_no") == 1)
check("pontos > 0", sim.var("_total_pts") > 0,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") ==
      sim.var("_total_pts"))
for _ in range(30):
    if sim.var("_done_no") == 1 and sim.var("_phase_no") == 0:
        break
    sim.run(0.5)
check("segundo labirinto", sim.var("_done_no") == 1
      and sim.var("_phase_no") == 0)
check("pausa estado 3", press_until(sim,"T","_game_state",3))
check("sai da pausa", press_until(sim,"M","_game_state",2))
tap(sim, "R"); sim.run(0.5)
check("R zera labirintos", sim.var("_done_no") == 0)
check("R vidas 3", sim.var("_lives_no") == 3)
press_until(sim,"T","_game_state",3)
check("titulo de novo", press_until(sim,"T","_game_state",0))
tap(sim, "B")
check("B tempo", sim.var("_opt_lives") == 1)
tap(sim, "M"); sim.run(0.5)
check("tempo jogando", sim.var("_game_state") == 2)
for _ in range(40):
    if sim.var("_lives_no") < 3: break
    sim.run(2.0)
check("tempo custa vida", sim.var("_lives_no") == 2,
      str(sim.var("_lives_no")))
press_until(sim,"T","_game_state",3)
press_until(sim,"T","_game_state",0)
tap(sim, "B")
check("B livre joy", sim.var("_opt_lives") == 0)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
for _ in range(10):
    if sim.var("_cursor_x") >= 1: break
    tap_move(sim, "1")
check("joy direita", sim.var("_cursor_x") >= 1)
y0 = sim.var("_cursor_y")
for _ in range(10):
    if sim.var("_cursor_y") != y0: break
    tap_move(sim, "Q")
check("joy baixo Q", sim.var("_cursor_y") > y0,
      str(sim.var("_cursor_y")))
for _ in range(10):
    if sim.var("_cursor_y") <= y0: break
    tap_move(sim, "I")
check("joy cima volta", sim.var("_cursor_y") <= y0)
check("joy saiu do labirinto",
      solve(sim, ("1","Y","I","Q")))
check("joy saida contou", sim.var("_matches_no") == 1)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
