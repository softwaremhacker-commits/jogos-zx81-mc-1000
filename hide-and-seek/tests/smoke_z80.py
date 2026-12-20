#!/usr/bin/env python3
"""Smoke HIDE AND SEEK (TS1000/ZX81, Treasure Hunt). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, mover, dica, ja procurou, pausa, recomecar, achar todos e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hide-and-seek"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hide-and-seek-sg6-screen.ppm" if SG6 else
    "/tmp/hide-and-seek-mono-screen.ppm" if MONO else
    "/tmp/hide-and-seek-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_amigos_no","_amigos_opt","_dicas_opt","_player_x","_player_y","_hidden_x","_hidden_y","_searches_no","_found_no","_left_no","_misses_no","_tries_no","_wins_no","_best_no","_total_pts","_points_no","_last_result","_hint_dist","_searched","_ev_char","_ticks","__BSS_END_head"):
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



def goto(sim, tx, ty, keys=("O", "P", "A", "Z")):
    for _ in range(30):
        x, y = sim.var("_player_x"), sim.var("_player_y")
        if x == tx and y == ty:
            return True
        if x < tx: tap_fast(sim, keys[1])
        elif x > tx: tap_fast(sim, keys[0])
        elif y < ty: tap_fast(sim, keys[3])
        else: tap_fast(sim, keys[2])
    return sim.var("_player_x") == tx and sim.var("_player_y") == ty

def search(sim, key="M"):
    before = sim.var("_searches_no")
    for _ in range(5):
        if sim.var("_searches_no") > before:
            break
        tap_slow(sim, key)
    sim.run(0.3)
    return sim.var("_searches_no") == before + 1

def empty_cell(sim):
    hx, hy = sim.var("_hidden_x"), sim.var("_hidden_y")
    for y in range(5):
        for x in range(8):
            if not (x == hx and y == hy):
                if sim.m.memory[symbols["_searched"] + (y*8+x)*2] == 0:
                    return x, y
    return None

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
save_images(sim, "/tmp/hide-and-seek-title.ppm", PREVIEW_TITLE)
check("padrao 3 amigos com rumo",
      sim.var("_amigos_no") == 3 and sim.var("_dicas_opt") == 0)
check("A 4 amigos", until(sim, "_amigos_no", 4, "A"))
check("A 2 amigos", until(sim, "_amigos_no", 2, "A"))
check("A volta p/ 3", until(sim, "_amigos_no", 3, "A"))
check("B sem rumo", until(sim, "_dicas_opt", 1, "B"))
check("B com rumo", until(sim, "_dicas_opt", 0, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_player_x") == 0
      and sim.var("_player_y") == 0
      and sim.var("_left_no") == 3
      and sim.var("_tries_no") == 24
      and sim.var("_searches_no") == 0)
tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_player_x") == 0 and sim.var("_player_y") == 0
      and sim.var("_searches_no") == 0)
check("P move direita", goto(sim, 1, 0))
check("Z move baixo", goto(sim, 1, 1))
check("A move cima", goto(sim, 1, 0))
check("O move esquerda", goto(sim, 0, 0))

# procura em lugar vazio: dica e tentativas
ex, ey = empty_cell(sim)
check("vai ao vazio", goto(sim, ex, ey))
check("busca conta", search(sim))
hx, hy = sim.var("_hidden_x"), sim.var("_hidden_y")
check("dica distancia certa",
      sim.var("_misses_no") == 1
      and sim.var("_tries_no") == 23
      and sim.var("_hint_dist") == abs(hx-ex) + abs(hy-ey),
      "hint=%d" % sim.var("_hint_dist"))
tap_slow(sim, "M")
check("ja procurou nao gasta",
      sim.var("_searches_no") == 1
      and sim.var("_tries_no") == 23)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)

for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "\n")
sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)
for _ in range(5):
    if sim.var("_searches_no") == 0: break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca",
      sim.var("_searches_no") == 0
      and sim.var("_left_no") == 3
      and sim.var("_tries_no") == 24
      and sim.var("_total_pts") == 0
      and sim.var("_game_state") == 2)

# partida completa: 2 amigos (le o escondido, sem poke)
for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, "T")
for _ in range(5):
    if sim.var("_game_state") == 0: break
    tap_fast(sim, "T")
check("pausa T volta ao titulo", sim.var("_game_state") == 0)
check("A ate 2 amigos", until(sim, "_amigos_no", 2, "A"))
tap(sim, "M"); sim.run(1.0)
check("completa comeca com 2",
      sim.var("_game_state") == 2 and sim.var("_left_no") == 2)
for _ in range(2):
    goto(sim, sim.var("_hidden_x"), sim.var("_hidden_y"))
    search(sim)
sim.run(1.0)
check("partida completa vence com bonus",
      sim.var("_left_no") == 0
      and sim.var("_found_no") == 2
      and sim.var("_searches_no") == 2
      and sim.var("_game_state") == 5
      and sim.var("_last_result") == 1
      and sim.var("_wins_no") == 1
      and sim.var("_best_no") == 2
      and sim.var("_points_no") == 14 * 20
      and sim.var("_total_pts") == 400 + sim.var("_points_no"),
      "left=%d st=%d pts=%d" % (sim.var("_left_no"),
          sim.var("_game_state"), sim.var("_total_pts")))
check("AY reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: move nas 4 direcoes, fogo procura
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_player_x") == 0
      and sim2.var("_left_no") == 3)
check("joy direita/baixo Q",
      goto(sim2, 2, 2, keys=("Y", "1", "I", "Q")))
check("joy esquerda/cima",
      goto(sim2, 0, 0, keys=("Y", "1", "I", "Q")))
goto(sim2, sim2.var("_hidden_x"), sim2.var("_hidden_y"),
     keys=("Y", "1", "I", "Q"))
check("joy fogo procura e acha", search(sim2, "9")
      and sim2.var("_found_no") == 1
      and sim2.var("_total_pts") == 200)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
