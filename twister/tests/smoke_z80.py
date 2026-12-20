"""Smoke TWISTER (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "twister"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/twister-sg6-screen.ppm" if SG6 else
    "/tmp/twister-mono-screen.ppm" if MONO else
    "/tmp/twister-screen.ppm")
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
             "_px_no", "_py_no", "_mx_no", "_my_no",
             "_dist_no", "_goal_no", "_crashes_no",
             "_moves_no", "_scrolls_no", "_width_no",
             "_wins_no", "_losses_no",
             "_illegal_no", "_end_reason",
             "_best_no", "_control_joystick_mode",
             "_ev_char", "__BSS_END_head"):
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


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[base + i * 2] | \
            (sim.m.memory[base + i * 2 + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


GW, GH = 30, 18


def steer(sim, left, right, max_sec=120):
    """Dirige seguindo o centro da pista
    (le posicoes, sem pokes) ate o fim."""
    t = 0.0
    while sim.var("_game_state") == 2 and t < max_sec:
        px, mx = sim.var("_px_no"), sim.var("_mx_no")
        if px < mx:
            hold(sim, right, 0.12)
        elif px > mx:
            hold(sim, left, 0.12)
        else:
            sim.run(0.12)
        t += 0.12
    return sim.var("_game_state") == 5


sim = Sim(); sim.run(3.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/twister-title.ppm",
            PREVIEW_TITLE)

# opcoes ate o mais facil: lento (A x3),
# pista larga 13 (Z x3), meta 50 (2 x3)
tap_fast(sim, "A")
check("A rapido", sim.var("_diff_opt") == 2)
tap_fast(sim, "A"); tap_fast(sim, "A")
check("A lento", sim.var("_diff_opt") == 0)
tap_fast(sim, "Z")
check("Z largura 9", sim.var("_mode_opt") == 2)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z pista larga", sim.var("_mode_opt") == 0)
tap_fast(sim, "2")
check("2 meta 140", sim.var("_first_opt") == 2)
tap_fast(sim, "2"); tap_fast(sim, "2")
check("2 meta 50", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(2.0)
check("teclado comeca",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("meta 50 largura 6",
      sim.var("_goal_no") == 50
      and sim.var("_width_no") == 6)
px0 = sim.var("_px_no")
hold(sim, "Q", 0.6); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_px_no") == px0)
hold(sim, "P", 0.5); sim.run(0.3)
check("P dirige a direita",
      sim.var("_px_no") > px0,
      "px=%d" % sim.var("_px_no"))
hold(sim, "O", 0.5); sim.run(0.3)
check("O dirige a esquerda",
      sim.var("_moves_no") > 0)
sim.run(3.0)
check("pista rola e distancia anda",
      sim.var("_dist_no") > 0
      and sim.var("_scrolls_no") > 0,
      "dist=%d" % sim.var("_dist_no"))
check("posicoes validas",
      0 <= sim.var("_px_no") < GW
      and 0 <= sim.var("_mx_no") < GW)
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
check("pista desenhada",
      sum(counts[1:]) > 500 if not MONO
      else counts[0] > 500, str(counts))

check("dirige ate a meta sem pokes",
      steer(sim, "O", "P"),
      "dist=%d saidas=%d"
      % (sim.var("_dist_no"), sim.var("_crashes_no")))
check("vitoria registrada",
      sim.var("_end_reason") == 1
      and sim.var("_wins_no") == 1
      and sim.var("_dist_no") >= 50)
check("recorde de pontos",
      sim.var("_best_no") > 0
      and sim.var("_score") == sim.var("_best_no"),
      "best=%d" % sim.var("_best_no"))

sim.run(2.0)
tap_fast(sim, "M"); sim.run(2.0)
check("M volta ao titulo apos fim",
      sim.var("_game_state") == 0)
tap_fast(sim, "M"); sim.run(2.0)
check("nova partida", sim.var("_game_state") == 2
      and sim.var("_games") == 2)
hold(sim, "T", 1.0); sim.run(1.0)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 1.0); sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: fogo comeca, 1 direita, Y esquerda
sim2 = Sim(); sim2.run(3.0)
tap_fast(sim2, "9"); sim2.run(2.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
px0 = sim2.var("_px_no")
hold(sim2, "1", 0.5); sim2.run(0.3)
check("joy 1 direita", sim2.var("_px_no") > px0)
px0 = sim2.var("_px_no")
hold(sim2, "Y", 0.5); sim2.run(0.3)
check("joy Y esquerda", sim2.var("_px_no") < px0)
px0 = sim2.var("_px_no")
hold(sim2, "O", 0.6); sim2.run(0.3)
check("O inerte no joystick",
      sim2.var("_px_no") == px0)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
