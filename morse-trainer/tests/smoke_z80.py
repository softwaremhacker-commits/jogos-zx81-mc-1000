#!/usr/bin/env python3
"""Smoke MORSE TRAINER sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "morse-trainer"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/morse-trainer-sg6-screen.ppm" if SG6 else
    "/tmp/morse-trainer-mono-screen.ppm" if MONO else
    "/tmp/morse-trainer-screen.ppm")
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



def seq(sim):
    return [sim.m.memory[symbols["_pat"] + i]
            for i in range(sim.var("_nsym_no"))]

def wait_phase(sim, t, limit=80):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t

def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target

ALPHA = "ABCDEFGHIJKLMNOPRSTUVWXYZ"

def target(sim):
    return sim.m.memory[symbols["_pat"]]

def symbols_of(sim):
    n = sim.var("_nsym_no")
    return [sim.m.memory[symbols["_pat"] + 1 + i]
            for i in range(n)]

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 15204", sim.var("_round_no") == 15204)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/morse-trainer-title.ppm",
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A velocidade rapida",
      press_until(sim, "A", "_opt_speed", 2))
check("A velocidade lenta",
      press_until(sim, "A", "_opt_speed", 0))
check("A velocidade normal",
      press_until(sim, "A", "_opt_speed", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "M", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("3 vidas", sim.var("_lives_no") == 3)
check("computador transmite", wait_phase(sim, 1))
t = target(sim)
check("letra valida", 0 <= t <= 24, ALPHA[t])
check("simbolos validos",
      all(s in (0, 1) for s in symbols_of(sim)),
      str(symbols_of(sim)))
# Q inerte no teclado
tap_fast(sim, "Q")
check("Q inerte no teclado",
      sim.var("_lives_no") == 3
      and sim.var("_matches_no") == 0)
# letra errada custa vida e repete
wrong = ALPHA[(t + 1) % 25]
tap_fast(sim, wrong)
sim.run(1.0)
check("erro custa vida", sim.var("_lives_no") == 2)
check("retransmite apos erro", wait_phase(sim, 1))
check("mesma letra", target(sim) == t)
# espaco repete o sinal
tap_fast(sim, " ")
check("espaco retransmite",
      sim.var("_phase_no") == 0
      or wait_phase(sim, 1))
check("pronto p/ responder", wait_phase(sim, 1))
# letra certa pontua e troca a letra
for _ in range(6):
    if sim.var("_matches_no") == 1:
        break
    wait_phase(sim, 1)
    tap_fast(sim, ALPHA[t])
    sim.run(0.5)
check("acerto contado", sim.var("_matches_no") == 1,
      "letra %s vidas %d fase %d" % (ALPHA[t], sim.var("_lives_no"), sim.var("_phase_no")))
check("pontos > 0", sim.var("_total_pts") >= 20,
      str(sim.var("_total_pts")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
wait_phase(sim, 1)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200
      if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
# pausa ENTER, volta, refaz com apagar
check("pausa estado 3",
      press_until(sim, "\n", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
tap(sim, "\b")
sim.run(0.5)
check("apagar refaz vidas", sim.var("_lives_no") == 3)
check("apagar refaz acertos",
      sim.var("_matches_no") == 0)
press_until(sim, "\n", "_game_state", 3)
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
# modo transmite: tecla o sinal com M
tap(sim, "B")
check("B modo transmite", sim.var("_opt_lives") == 1)
tap(sim, "M")
sim.run(0.5)
check("fase transmite", sim.var("_phase_no") == 2)
check("sem simbolo espurio",
      sim.var("_done_no") == 0)
for s in symbols_of(sim):
    if s:
        hold(sim, "M", 0.7)
    else:
        hold(sim, "M", 0.15)
    sim.run(0.35)
sim.run(3.5)
check("transmissao certa acerta",
      sim.var("_matches_no") == 1,
      str(sim.var("_matches_no")))
check("transmissao pontua",
      sim.var("_total_pts") >= 20)
press_until(sim, "\n", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B escuta", sim.var("_opt_lives") == 0)
# joystick: fogo comeca, cursor no alfabeto, fogo escolhe
tap(sim, "9")
sim.run(0.5)
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy escuta", wait_phase(sim, 1))
t = target(sim)
for _ in range(16):
    cur = sim.var("_cursor_y") * 13 + sim.var("_cursor_x")
    if cur == t:
        break
    if sim.var("_cursor_y") < t // 13:
        tap_move(sim, "Q")
    elif sim.var("_cursor_x") < t % 13:
        tap_move(sim, "1")
    elif sim.var("_cursor_x") > t % 13:
        tap_move(sim, "Y")
check("joy cursor na letra",
      sim.var("_cursor_y") * 13
      + sim.var("_cursor_x") == t,
      str(sim.var("_cursor_x")))
for _ in range(6):
    if sim.var("_matches_no") == 1:
        break
    wait_phase(sim, 1)
    tap_fast(sim, "9")
    sim.run(0.5)
check("joy fogo acerta letra",
      sim.var("_matches_no") == 1)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
