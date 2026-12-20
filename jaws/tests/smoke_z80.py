#!/usr/bin/env python3
"""Smoke JAWS (ZX81 Pocket Book; troca do Telephone). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, teclas 5/6, pausa, recomecar, perseguir e pegar todos, mare 2 e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "jaws"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jaws-sg6-screen.ppm" if SG6 else
    "/tmp/jaws-mono-screen.ppm" if MONO else
    "/tmp/jaws-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_nad_no","_nad_opt","_veloc_opt","_level_no","_caught_no","_left_no","_moves_no","_shark_x","_shark_y","_shark_dx","_shark_dy","_swim_x","_swim_y","_swim_dx","_swim_dy","_swim_alive","_wins_no","_best_no","_total_pts","_points_no","_time_left","_ev_char","_ticks","__BSS_END_head"):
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


def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target


def wait_phase(sim, phase, limit=120):
    for _ in range(limit):
        if sim.var("_phase_no") == phase:
            return True
        sim.run(0.25)
    return sim.var("_phase_no") == phase


def pin(sim, frames, key="M"):
    """Assenta (arma a fase cega), segura
    a tecla ate o rabo atingir ~frames
    (leitura do comprimento, sem poke;
    o ritmo do simulador varia entre as
    versoes) e solta; espera revelar."""
    before = sim.var("_attempts_no")
    for _ in range(120):
        if sim.var("_arm_no") == 1:
            break
        sim.run(0.1)
    line, mask = KEY_POS[key]
    sim.pressed[line] |= mask
    for _ in range(400):
        if sim.var("_attempts_no") > before:
            break
        if sim.var("_tail_len") >= frames:
            break
        sim.run(0.05)
    sim.pressed[line] &= ~mask
    sim.run(0.4)
    return sim.var("_attempts_no") == before + 1

def arr(sim, name, i):
    addr = symbols[name] + 2 * i
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v

def chase(sim, keys, want_caught, limit=300):
    """Persegue o nadador vivo mais perto
    mudando o rumo (leitura, sem poke)."""
    for _ in range(limit):
        if sim.var("_caught_no") >= want_caught:
            return True
        if sim.var("_game_state") != 2:
            return False
        sx, sy = sim.var("_shark_x"), sim.var("_shark_y")
        best = None
        for i in range(sim.var("_nad_no")):
            if arr(sim, "_swim_alive", i):
                dx = arr(sim, "_swim_x", i) - sx
                dy = arr(sim, "_swim_y", i) - sy
                d = abs(dx) + abs(dy)
                if best is None or d < best[0]:
                    best = (d, dx, dy)
        if best is None:
            return sim.var("_caught_no") >= want_caught
        _, dx, dy = best
        if abs(dx) >= abs(dy):
            key = keys["R"] if dx > 0 else keys["L"]
        else:
            key = keys["D"] if dy > 0 else keys["U"]
        hold(sim, key, 0.25)
        sim.run(0.35)
    return sim.var("_caught_no") >= want_caught

KB = {"L": "O", "R": "P", "U": "A", "D": "Z"}
JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q"}

sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/jaws-title.ppm", PREVIEW_TITLE)
check("padrao 4 nadadores normal",
      sim.var("_nad_no") == 4
      and sim.var("_veloc_opt") == 1)
check("A 6 nadadores", until(sim, "_nad_no", 6, "A"))
check("A 8 nadadores", until(sim, "_nad_no", 8, "A"))
check("A volta p/ 4", until(sim, "_nad_no", 4, "A"))
check("B rapido", until(sim, "_veloc_opt", 2, "B"))
check("B lento", until(sim, "_veloc_opt", 0, "B"))
check("B normal", until(sim, "_veloc_opt", 1, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

for _ in range(10):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "M")
sim.run(0.3)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level_no") == 1
      and sim.var("_left_no") == 4
      and sim.var("_caught_no") == 0)
dirs = {(arr(sim, "_swim_dx", i), arr(sim, "_swim_dy", i))
        for i in range(4)}
check("4 direcoes distintas", len(dirs) == 4, str(dirs))

# Q inerte no teclado: rumo nao vira p/ baixo
hold(sim, "P", 0.4); sim.run(0.3)
hold(sim, "Q", 0.8); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_shark_dy") == 0
      and sim.var("_shark_dx") == 1)

# teclas 5/6/7/8 do original mudam o rumo
for _ in range(10):
    if sim.var("_shark_dy") == 1: break
    hold(sim, "6", 0.4); sim.run(0.3)
check("tecla 6 desce", sim.var("_shark_dy") == 1)
for _ in range(10):
    if sim.var("_shark_dx") == -1: break
    hold(sim, "5", 0.4); sim.run(0.3)
check("tecla 5 esquerda", sim.var("_shark_dx") == -1)

# pausa e recomeco
for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "\n")
sim.run(0.5)
check("pausa volta ao jogo", sim.var("_game_state") == 2)
for _ in range(5):
    if sim.var("_moves_no") == 0: break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca",
      sim.var("_level_no") == 1
      and sim.var("_caught_no") == 0
      and sim.var("_left_no") == 4
      and sim.var("_total_pts") == 0)

# pega o primeiro nadador perseguindo
check("pega 1o nadador", chase(sim, KB, 1),
      "pegos=%d" % sim.var("_caught_no"))
check("ponto do 1o",
      sim.var("_total_pts") >= 100
      and sim.var("_left_no") == 3)
sim.run(2.2)
save_images(sim, PPM, PREVIEW)

# pega todos: mare limpa com bonus
check("pega todos", chase(sim, KB, 4, limit=600),
      "pegos=%d pts=%d" % (sim.var("_caught_no"),
                           sim.var("_total_pts")))
for _ in range(40):
    if sim.var("_phase_no") == 3 or sim.var("_level_no") == 2:
        break
    sim.run(0.25)
check("mare limpa bonus",
      sim.var("_total_pts") > 400
      and sim.var("_wins_no") >= 1,
      "pts=%d" % sim.var("_total_pts"))
for _ in range(80):
    if sim.var("_level_no") == 2 and sim.var("_left_no") == 4:
        break
    sim.run(0.25)
check("mare 2 recomeca",
      sim.var("_level_no") == 2
      and sim.var("_left_no") == 4
      and sim.var("_game_state") == 2)
check("AY reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: direcoes perseguem e Q desce
sim2 = Sim()
sim2.run(2.0)
for _ in range(10):
    if sim2.var("_game_state") == 2: break
    tap_fast(sim2, "9")
sim2.run(0.3)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_left_no") <= 4)
for _ in range(10):
    if sim2.var("_shark_dy") == 1: break
    hold(sim2, "Q", 0.5); sim2.run(0.3)
check("joy baixo desce", sim2.var("_shark_dy") == 1)
check("joy pega nadador", chase(sim2, JOY, 1),
      "pegos=%d" % sim2.var("_caught_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
