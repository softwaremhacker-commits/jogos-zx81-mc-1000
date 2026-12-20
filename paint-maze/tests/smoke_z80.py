"""Smoke PAINT-MAZE (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "paint-maze"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/paint-maze-sg6-screen.ppm" if SG6 else
    "/tmp/paint-maze-mono-screen.ppm" if MONO else
    "/tmp/paint-maze-screen.ppm")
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
             "_px_no", "_py_no", "_ex_no", "_ey_no",
             "_moves_no", "_illegal_no", "_wins_no",
             "_painted_no", "_total_no", "_lives_no",
             "_caught_no", "_board_no",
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


def board(sim):
    addr = symbols["_board_no"]
    out = []
    for i in range(144):
        v = sim.m.memory[addr + 2 * i] | (sim.m.memory[addr + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def step(sim, ch):
    # segura ate o jogo registrar 1 passo (ou
    # parede), solta e espera a cadencia passar
    before = sim.var("_moves_no") + sim.var("_illegal_no")
    for _ in range(30):
        hold(sim, ch, 0.07)
        if sim.var("_moves_no") + sim.var("_illegal_no") != before:
            break
    sim.run(0.9)


def traversal(b):
    # DFS com retrocesso: visita todo o piso
    floors = {(i % 16, i // 16) for i, v in enumerate(b) if v}
    seen = {(1, 1)}
    path = []
    stack = [(1, 1, iter([("O", -1, 0), ("P", 1, 0),
                          ("A", 0, -1), ("Z", 0, 1)]))]
    back = {("O",): "P", ("P",): "O", ("A",): "Z", ("Z",): "A"}
    while stack:
        x, y, it = stack[-1]
        advanced = False
        for ch, dx, dy in it:
            nx, ny = x + dx, y + dy
            if (nx, ny) in floors and (nx, ny) not in seen:
                seen.add((nx, ny))
                path.append(ch)
                stack.append((nx, ny, iter(
                    [("O", -1, 0), ("P", 1, 0),
                     ("A", 0, -1), ("Z", 0, 1)])))
                advanced = True
                break
        if not advanced:
            stack.pop()
            if stack:
                px, py = stack[-1][0], stack[-1][1]
                dx, dy = px - x, py - y
                path.append({(-1, 0): "O", (1, 0): "P",
                             (0, -1): "A", (0, 1): "Z"}[(dx, dy)])
    return path, seen, floors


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
save_images(sim, "/tmp/paint-maze-title.ppm", PREVIEW_TITLE)

tap(sim, "A")
check("A labirinto 2", sim.var("_mode_opt") == 1)
tap(sim, "A")
check("A labirinto 3", sim.var("_mode_opt") == 2)
tap(sim, "A")
check("A volta labirinto 1", sim.var("_mode_opt") == 0)
tap(sim, "Z")
check("Z nivel 2", sim.var("_diff_opt") == 1)
tap(sim, "Z"); tap(sim, "Z")
check("Z volta nivel 1", sim.var("_diff_opt") == 0)
tap_fast(sim, "2")
check("2 borrao desligado", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(1.0)
b = board(sim)
check("jogo comeca",
      sim.var("_game_state") == 2
      and sim.var("_px_no") == 1
      and sim.var("_py_no") == 1
      and sim.var("_painted_no") == 1
      and sim.var("_lives_no") == 3,
      "total=%d" % sim.var("_total_no"))
check("labirinto com piso e parede",
      sim.var("_total_no") > 40
      and b.count(0) > 40 and b[1 * 16 + 1] == 2)
path, seen, floors = traversal(b)
check("todo piso alcancavel",
      seen == floors and len(path) > 50,
      "path=%d piso=%d" % (len(path), len(floors)))

mv0 = sim.var("_moves_no")
hold(sim, "Q", 0.6); sim.run(0.3)
check("Q inerte no teclado", sim.var("_moves_no") == mv0)
step(sim, "O")
check("parede conta ilegal e nao anda",
      sim.var("_px_no") == 1
      and sim.var("_illegal_no") >= 1)

tap_fast(sim, "T"); sim.run(0.5)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 0.8); sim.run(1.0)
check("pausa volta ao jogo", sim.var("_game_state") == 2)

for ch in path[:18]:
    step(sim, ch)
sim.run(0.5)
check("pintou andando",
      sim.var("_painted_no") > 5
      and sim.var("_moves_no") >= 18,
      "pintado=%d mov=%d" % (sim.var("_painted_no"),
                             sim.var("_moves_no")))
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
check("labirinto desenhado",
      counts[0] > 500 if MONO
      else counts[1] + counts[3] > 200, str(counts))

for ch in path[18:]:
    step(sim, ch)
    if sim.var("_game_state") == 5:
        break
sim.run(1.0)
check("pintou tudo e venceu",
      sim.var("_game_state") == 5
      and sim.var("_wins_no") == 1
      and sim.var("_painted_no") == sim.var("_total_no"),
      "pintado=%d/%d" % (sim.var("_painted_no"),
                         sim.var("_total_no")))
check("placar da vitoria", sim.var("_score") > 500,
      str(sim.var("_score")))

tap_fast(sim, "M"); sim.run(1.0)
check("M joga de novo zerado",
      sim.var("_game_state") == 2
      and sim.var("_moves_no") == 0
      and sim.var("_painted_no") == 1)
tap_fast(sim, "T"); sim.run(0.5)
tap_fast(sim, "T"); sim.run(1.0)
check("pausa T volta ao titulo",
      sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick com borrao ligado: fogo comeca,
# Y/1/I/Q movem, O inerte, borrao anda
sim2 = Sim(); sim2.run(3.0)
tap_fast(sim2, "9"); sim2.run(1.0)
check("joystick comeca com borrao",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_first_opt") == 1)
mv0 = sim2.var("_moves_no") + sim2.var("_illegal_no")
hold(sim2, "O", 0.6); sim2.run(0.3)
check("O inerte no joystick",
      sim2.var("_moves_no") + sim2.var("_illegal_no") == mv0)
step(sim2, "Y")
check("joy Y parede a esquerda",
      sim2.var("_px_no") == 1
      and sim2.var("_illegal_no") >= 1)
step(sim2, "1")
check("joy 1 direita", sim2.var("_px_no") == 2)
step(sim2, "I")
check("joy I parede acima", sim2.var("_py_no") == 1)
step(sim2, "Q")
check("joy Q baixo (parede aqui)",
      sim2.var("_py_no") == 1
      and sim2.var("_illegal_no") >= 3)
ex0, ey0 = sim2.var("_ex_no"), sim2.var("_ey_no")
sim2.run(6.0)
check("borrao se moveu",
      (sim2.var("_ex_no"), sim2.var("_ey_no")) != (ex0, ey0)
      or sim2.var("_caught_no") > 0,
      "borrao=%d,%d" % (sim2.var("_ex_no"),
                        sim2.var("_ey_no")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
