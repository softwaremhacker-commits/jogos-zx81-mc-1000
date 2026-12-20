"""Smoke MARBLES (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "marbles"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/marbles-sg6-screen.ppm" if SG6 else
    "/tmp/marbles-mono-screen.ppm" if MONO else
    "/tmp/marbles-screen.ppm")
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
             "_turn_no", "_accuse_no", "_answer_no",
             "_ev_char", "_p1_thrown",
             "_p2_thrown", "__BSS_END_head"):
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


SLOT = [5, 2, 1, 0, -5, 0, 1, 2, 5]


def wait_until(sim, fn, tries=80):
    for _ in range(tries):
        if fn(sim):
            return True
        sim.run(1.0)
    return fn(sim)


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
save_images(sim, "/tmp/marbles-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A 2 jogadores", sim.var("_mode_opt") == 2)
tap_fast(sim, "A")
check("A demonstracao 0", sim.var("_mode_opt") == 0)
tap_fast(sim, "A")
check("A volta a 1 jogador", sim.var("_mode_opt") == 1)
tap_fast(sim, "Z")
check("Z 25 bolinhas", sim.var("_diff_opt") == 2)
tap_fast(sim, "Z")
check("Z 5 bolinhas", sim.var("_diff_opt") == 0)
tap_fast(sim, "2")
check("2 rapido desligado", sim.var("_first_opt") == 0)
tap_fast(sim, "2")
check("2 rapido ligado", sim.var("_first_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(2.0)
check("teclado comeca",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("placar zerado, 5 bolinhas, vez do jogador",
      sim.var("_turn_no") == 0
      and sim.var("_accuse_no") == 0
      and sim.var("_goal_no") == 5
      and sim.var("_width_no") == 0
      and sim.var("_px_no") == 2)
hold(sim, "Q", 0.6); sim.run(0.3)
check("Q inerte no teclado", sim.var("_px_no") == 2)
tap_fast(sim, "P")
check("P move calha", sim.var("_px_no") == 3)
tap_fast(sim, "O")
check("O volta calha", sim.var("_px_no") == 2)
tap_fast(sim, "O"); tap_fast(sim, "O")
check("calha na ponta esquerda", sim.var("_px_no") == 0)
il0 = sim.var("_illegal_no")
tap_fast(sim, "O")
check("calha nao passa da ponta",
      sim.var("_px_no") == 0
      and sim.var("_illegal_no") > il0)
tap_fast(sim, "P"); tap_fast(sim, "P")
check("calha de volta ao meio", sim.var("_px_no") == 2)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
check("tabuleiro desenhado",
      counts[0] > 500 if MONO
      else counts[1] + counts[3] > 200, str(counts))

tap_fast(sim, "T"); sim.run(0.5)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 0.8); sim.run(1.0)
check("pausa volta a mira", sim.var("_game_state") == 2)

hold(sim, "M", 0.35)
landed = None
for _ in range(60):
    sim.run(0.3)
    if (sim.var("_game_state") == 7
            and sim.var("_width_no") == 0):
        landed = (sim.var("_scrolls_no"),
                  sim.var("_my_no"),
                  sim.var("_turn_no"))
        break
check("lancamento conta e cai numa casa",
      sim.var("_dist_no") >= 1 and landed is not None,
      str(landed))
if landed:
    check("pontos da casa conferem",
          0 <= landed[0] <= 8
          and landed[1] == SLOT[landed[0]]
          and landed[2] == landed[1])
else:
    check("pontos da casa conferem", False)

# joga a partida inteira: lanca na vez do jogador,
# o computador lanca sozinho na vez dele
for _ in range(240):
    if sim.var("_game_state") == 5:
        break
    if (sim.var("_game_state") == 2
            and sim.var("_width_no") == 0):
        tap_fast(sim, "M")
    else:
        sim.run(1.0)
check("partida termina", sim.var("_game_state") == 5,
      "st=%d p1=%d p2=%d" % (sim.var("_game_state"),
                             sim.var("_p1_thrown"),
                             sim.var("_p2_thrown")))
check("5 bolinhas de cada um",
      sim.var("_p1_thrown") == 5
      and sim.var("_p2_thrown") == 5
      and sim.var("_dist_no") == 10)
check("6 pinos por bolinha",
      sim.var("_crashes_no") == 60,
      str(sim.var("_crashes_no")))
t1, t2 = sim.var("_turn_no"), sim.var("_accuse_no")
want = 0 if t1 > t2 else 1 if t2 > t1 else -1
check("vencedor coerente com placar",
      sim.var("_answer_no") == want,
      "%d x %d" % (t1, t2))
check("placar dentro do possivel",
      -25 <= t1 <= 25 and -25 <= t2 <= 25)

sim.run(2.0)
tap_fast(sim, "M"); sim.run(2.0)
check("M joga de novo zerado",
      sim.var("_game_state") == 2
      and sim.var("_turn_no") == 0
      and sim.var("_p1_thrown") == 0)
tap_fast(sim, "T"); sim.run(0.5)
tap_fast(sim, "T"); sim.run(1.0)
check("pausa T volta ao titulo",
      sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: fogo comeca/lanca, 1/Y calha, O/Q inertes
sim2 = Sim(); sim2.run(3.0)
tap_fast(sim2, "9"); sim2.run(2.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_fast(sim2, "1")
check("joy 1 move calha", sim2.var("_px_no") == 3)
tap_fast(sim2, "Y")
check("joy Y volta calha", sim2.var("_px_no") == 2)
hold(sim2, "O", 0.6); sim2.run(0.3)
check("O inerte no joystick", sim2.var("_px_no") == 2)
tap_fast(sim2, "Q")
check("joy Q nao move calha", sim2.var("_px_no") == 2)
tap_fast(sim2, "9")
check("joy fogo lanca", sim2.var("_dist_no") >= 1)
check("joy bolinha cai",
      wait_until(sim2,
                 lambda s: s.var("_p1_thrown") >= 1))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
