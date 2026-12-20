"""Smoke 23 BRICKS (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "23-bricks"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/23-bricks-sg6-screen.ppm" if SG6 else
    "/tmp/23-bricks-mono-screen.ppm" if MONO else
    "/tmp/23-bricks-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_games", "_frame_no", "_diff_opt",
             "_mode_opt", "_first_opt",
             "_bricks_no", "_turn_no", "_sel_no",
             "_last_no", "_moves_no", "_illegal_no",
             "_wins_no", "_losses_no", "_taken1_no",
             "_taken2_no", "_winner_no", "_board_no",
             "_control_joystick_mode", "_ev_char",
             "__BSS_END_head"):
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
    hold(sim, ch, 0.45); sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.35); sim.run(0.6)



def set_sel(sim, n):
    for _ in range(40):
        if sim.var("_sel_no") == n:
            break
        ch = "P" if sim.var("_sel_no") < n else "O"
        hold(sim, ch, 0.07)
    sim.run(0.6)


def wait_turn(sim):
    for _ in range(30):
        if sim.var("_game_state") != 2:
            return
        if sim.var("_turn_no") == 0:
            return
        sim.run(0.5)


sim = Sim(); sim.run(3.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho",
      counts[0] > 200 if MONO
      else counts[1] + counts[3] > 100, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/23-bricks-title.ppm", PREVIEW_TITLE)

tap(sim, "A")
check("A modo 2 jogadores", sim.var("_mode_opt") == 1)
tap(sim, "A")
check("A volta CPU", sim.var("_mode_opt") == 0)
tap(sim, "Z")
check("Z nivel 2", sim.var("_diff_opt") == 1)
tap(sim, "Z"); tap(sim, "Z")
check("Z volta nivel 1", sim.var("_diff_opt") == 0)
tap_fast(sim, "2")
check("2 CPU comeca", sim.var("_first_opt") == 0)
tap_fast(sim, "2")
check("2 voce comeca", sim.var("_first_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(1.0)
check("jogo comeca 23 tijolos",
      sim.var("_game_state") == 2
      and sim.var("_bricks_no") == 23
      and sim.var("_turn_no") == 0
      and sim.var("_sel_no") == 1)
hold(sim, "Q", 0.6); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_bricks_no") == 23
      and sim.var("_sel_no") == 1)
set_sel(sim, 3)
check("P escolhe 3", sim.var("_sel_no") == 3)
set_sel(sim, 1)
check("O escolhe 1", sim.var("_sel_no") == 1)
il0 = sim.var("_illegal_no")
hold(sim, "O", 0.5); sim.run(0.5)
check("O no minimo e ilegal",
      sim.var("_sel_no") == 1
      and sim.var("_illegal_no") > il0)

tap_fast(sim, "T"); sim.run(0.5)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 0.8); sim.run(1.0)
check("pausa volta ao jogo", sim.var("_game_state") == 2)

# jogo otimo: deixar 21,17,13,9,5,1
preview_done = False
for _ in range(30):
    if sim.var("_game_state") != 2:
        break
    wait_turn(sim)
    if sim.var("_game_state") != 2:
        break
    b = sim.var("_bricks_no")
    if not preview_done and b <= 19:
        sim.run(1.0)
        save_images(sim, PPM, PREVIEW)
        preview_done = True
    n = (b - 1) % 4
    if n == 0:
        n = 1
    set_sel(sim, n)
    tap_fast(sim, "M"); sim.run(0.5)
    wait_turn(sim)
sim.run(1.0)
check("cpu tirou o ultimo e perdeu",
      sim.var("_game_state") == 5
      and sim.var("_bricks_no") == 0
      and sim.var("_winner_no") == 0
      and sim.var("_wins_no") == 1,
      "mov=%d" % sim.var("_moves_no"))
check("placar da vitoria", sim.var("_score") >= 100,
      str(sim.var("_score")))
check("preview de jogo salvo", preview_done)
counts = sim.colors()
check("pilha desenhada no preview",
      counts[0] > 200 if MONO
      else counts[1] + counts[3] > 100, str(counts))

tap_fast(sim, "M"); sim.run(1.0)
check("M joga de novo zerado",
      sim.var("_game_state") == 2
      and sim.var("_bricks_no") == 23
      and sim.var("_moves_no") == 0)
tap_fast(sim, "M"); sim.run(0.5)
wait_turn(sim)
check("tirou e cpu respondeu",
      sim.var("_bricks_no") < 22
      and sim.var("_turn_no") == 0,
      "tijolos=%d" % sim.var("_bricks_no"))
tap_fast(sim, "R"); sim.run(1.0)
check("R recomeca", sim.var("_bricks_no") == 23
      and sim.var("_moves_no") == 0)
tap_fast(sim, "T"); sim.run(0.5)
tap_fast(sim, "T"); sim.run(1.0)
check("pausa T volta ao titulo",
      sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: fogo comeca, Y/1 escolhem,
# O inerte, Q inerte, fogo tira
sim2 = Sim(); sim2.run(3.0)
tap_fast(sim2, "9"); sim2.run(1.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_bricks_no") == 23)
hold(sim2, "O", 0.6); sim2.run(0.3)
check("O inerte no joystick",
      sim2.var("_sel_no") == 1)
for _ in range(40):
    if sim2.var("_sel_no") == 2:
        break
    hold(sim2, "1", 0.07)
sim2.run(0.6)
check("joy 1 escolhe 2", sim2.var("_sel_no") == 2)
hold(sim2, "Q", 0.6); sim2.run(0.3)
check("joy Q nao tira nem escolhe",
      sim2.var("_sel_no") == 2
      and sim2.var("_bricks_no") == 23)
for _ in range(40):
    if sim2.var("_sel_no") == 1:
        break
    hold(sim2, "Y", 0.07)
sim2.run(0.6)
check("joy Y escolhe 1", sim2.var("_sel_no") == 1)
tap_fast(sim2, "9"); sim2.run(0.5)
check("fogo tira 1", sim2.var("_bricks_no") == 22
      and sim2.var("_turn_no") == 1)
wait_turn(sim2)
check("cpu respondeu no joystick",
      sim2.var("_bricks_no") < 22
      and sim2.var("_turn_no") == 0)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
