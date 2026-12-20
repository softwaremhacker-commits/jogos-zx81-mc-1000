#!/usr/bin/env python3
"""Smoke LE MANS (ZX81), sem pokes: opcoes, ajuda, Q inerte, freio, piloto completa voltas pelos checkpoints ate a cota, derrota batendo no dificil, pausa, recomecar, cota 6, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "le-mans"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/le-mans-sg6-screen.ppm" if SG6 else
    "/tmp/le-mans-mono-screen.ppm" if MONO else
    "/tmp/le-mans-screen.ppm")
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



# Rota do piloto: reta de baixo (y6, fugindo do
# cone em 8,7), lado direito x12 (cone em 13,4),
# reta de cima y2 (cone em 7,1), lado esquerdo
# x3 (cone em 2,4) e largada em (4,6).
ROUTE = [(3, 6), (12, 6), (12, 2), (3, 2), (3, 6),
         (4, 6)]
KEYS_KB = {0: "P", 1: "A", 2: "O", 3: "Z"}
KEYS_JOY = {0: "1", 1: "I", 2: "Y", 3: "Q"}


def car(sim):
    return pat(sim, 0), pat(sim, 1)


class Pilot:
    def __init__(self, sim, joy=False):
        self.sim = sim
        self.joy = joy
        self.wp = 0
        self.lives = sim.var("_lives_no")

    def step(self):
        sim = self.sim
        if sim.var("_lives_no") != self.lives:
            self.lives = sim.var("_lives_no")
            self.wp = {0: 0, 1: 2, 2: 3, 3: 4}[pat(sim, 3)]
        x, y = car(sim)
        wx, wy = ROUTE[self.wp]
        if (x, y) == (wx, wy):
            self.wp = (self.wp + 1) % len(ROUTE)
            wx, wy = ROUTE[self.wp]
        if y == wy and x != wx:
            want = 0 if wx > x else 2
        elif x == wx and y != wy:
            want = 3 if wy > y else 1
        else:
            # fora da faixa: primeiro entra na
            # faixa do waypoint (evita os cones)
            want = 3 if wy > y else 1
        if pat(sim, 13) != want:
            key = (KEYS_JOY if self.joy else KEYS_KB)[want]
            line, mask = KEY_POS[key]
            sim.pressed[line] |= mask
            for _ in range(25):
                sim.run(0.02)
                if pat(sim, 13) == want:
                    break
            sim.pressed[line] &= ~mask
        else:
            sim.run(0.05)

    def until(self, pred, limit=4000):
        for _ in range(limit):
            if pred():
                return True
            if self.sim.var("_phase_no") != 1:
                return pred()
            self.step()
        return pred()


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 21002", sim.var("_round_no") == 21002)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, "/tmp/le-mans-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 3", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("carro na largada", car(sim)[1] == 7
      and pat(sim, 13) == 0, "pos=%s dir=%d"
      % (car(sim), pat(sim, 13)))
check("periodo facil 8", sim.var("_sel_x") == 8)
check("par facil 18", sim.var("_sel_y") == 18)
check("checkpoint inicial", pat(sim, 3) == 0)
check("fase jogo", sim.var("_phase_no") == 1)
pilot = Pilot(sim)
for _ in range(25):
    pilot.step()
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("carro andou", sim.var("_turns_no") >= 3,
      "passos=%d pos=%s" % (sim.var("_turns_no"), car(sim)))
tap_fast(sim, "Q"); sim.run(0.2)
check("Q inerte no teclado", pat(sim, 13) == 0
      and pat(sim, 4) == 0, "dir=%d pat4=%d"
      % (pat(sim, 13), pat(sim, 4)))
set_key(sim, "M", True)
freio = False
for _ in range(50):
    sim.run(0.02)
    if pat(sim, 9) == 1:
        freio = True
        break
check("freio M apertado", freio)
set_key(sim, "M", False)
sim.run(0.35)
check("freio solto", pat(sim, 9) == 0)
check("checkpoint 1",
      pilot.until(lambda: sim.var("_done_no") >= 1),
      "cp=%d pos=%s vidas=%d" % (sim.var("_done_no"),
      car(sim), sim.var("_lives_no")))
check("pontos do checkpoint", sim.var("_total_pts") >= 25,
      str(sim.var("_total_pts")))
check("checkpoint 2",
      pilot.until(lambda: sim.var("_done_no") >= 2))
check("checkpoint 3",
      pilot.until(lambda: sim.var("_done_no") >= 3))
check("primeira volta",
      pilot.until(lambda: sim.var("_matches_no") >= 1),
      "voltas=%d vidas=%d pos=%s"
      % (sim.var("_matches_no"), sim.var("_lives_no"),
         car(sim)))
check("pontos da volta", sim.var("_total_pts") > 250,
      str(sim.var("_total_pts")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
check("cota completa",
      pilot.until(lambda: sim.var("_matches_no") >= 3),
      "voltas=%d vidas=%d batidas=%d"
      % (sim.var("_matches_no"), sim.var("_lives_no"),
         sim.var("_peeks_no")))
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 900,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("jogo dificil estado 2", sim.var("_game_state") == 2)
check("periodo dificil 4", sim.var("_sel_x") == 4)
check("par dificil 10", sim.var("_sel_y") == 10)
ok = False
for _ in range(300):
    if sim.var("_lives_no") <= 0:
        ok = True
        break
    sim.run(1.0)
check("vidas zeradas batendo",
      ok and sim.var("_lives_no") == 0
      and sim.var("_peeks_no") >= 3,
      "lives=%d batidas=%d" % (sim.var("_lives_no"),
      sim.var("_peeks_no")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota",
      press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A facil de novo", sim.var("_opt_speed") == 0)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", sim.var("_game_state") == 2)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera voltas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R checkpoint zero", pat(sim, 3) == 0)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 6 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("seis de cota", sim.var("_nsym_no") == 6)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 3 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
baixo = False
for _ in range(40):
    sim.run(0.02)
    if pat(sim, 13) == 3 and pat(sim, 4) == 1:
        baixo = True
        break
sim.pressed[line] &= ~mask
sim.run(0.3)
check("joy baixo pat4 e direcao", baixo,
      "pat4=%d dir=%d" % (pat(sim, 4), pat(sim, 13)))
jpilot = Pilot(sim, joy=True)
check("joy completa a volta",
      jpilot.until(lambda: sim.var("_matches_no") >= 1),
      "voltas=%d vidas=%d pos=%s"
      % (sim.var("_matches_no"), sim.var("_lives_no"),
         car(sim)))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
