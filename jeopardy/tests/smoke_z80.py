"""Smoke JEOPARDY (memoria) (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "jeopardy"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jeopardy-sg6-screen.ppm" if SG6 else
    "/tmp/jeopardy-mono-screen.ppm" if MONO else
    "/tmp/jeopardy-screen.ppm")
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
             "_mode_opt", "_first_opt", "_phase_no",
             "_cursor_no", "_first_pick",
             "_pairs_no", "_errors_no", "_flips_no",
             "_goal_no", "_memo_left", "_cards_up",
             "_id_sum", "_wild_no", "_end_reason",
             "_wins_no", "_losses_no", "_illegal_no",
             "_board", "_card_state",
             "_control_joystick_mode",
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
    base = symbols["_board"]
    out = []
    for i in range(45):
        v = sim.m.memory[base + i * 2] | \
            (sim.m.memory[base + i * 2 + 1] << 8)
        out.append(v)
    return out


def goto(sim, idx, joy=False):
    # move cursor ate idx com O/P/A/Z ou Y/1/I/Q
    for _ in range(30):
        cur = sim.var("_cursor_no")
        if cur == idx:
            return True
        cc, cr = cur % 9, cur // 9
        tc, tr = idx % 9, idx // 9
        if cc != tc:
            right = (tc - cc) % 9 <= 4
            hold(sim, ("1" if right else "Y") if joy
                 else ("P" if right else "O"), 0.22)
        else:
            down = (tr - cr) % 5 <= 2
            hold(sim, ("Q" if down else "I") if joy
                 else ("Z" if down else "A"), 0.22)
        sim.run(0.25)
    return sim.var("_cursor_no") == idx


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/jeopardy-title.ppm", PREVIEW_TITLE)

# opcoes: A meta 6/10/14/18/22 (default mode 1=10)
tap_fast(sim, "A"); check("A meta 14", sim.var("_mode_opt") == 2)
tap_fast(sim, "A"); tap_fast(sim, "A")
check("A meta 22", sim.var("_mode_opt") == 4)
tap_fast(sim, "A"); check("A meta 6", sim.var("_mode_opt") == 0)
# Z tempo (default 1=10s)
tap_fast(sim, "Z"); check("Z tempo 15", sim.var("_diff_opt") == 2)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z tempo 6", sim.var("_diff_opt") == 0)
# 2 erros (default 1=8)
tap_fast(sim, "2"); check("2 erros 12", sim.var("_first_opt") == 2)
tap_fast(sim, "2"); tap_fast(sim, "2")
check("2 erros 4", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(1.5)
check("teclado comeca memorizando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_phase_no") == 0)
check("meta 6 aplicada", sim.var("_goal_no") == 6)
b = board(sim)
check("45 cartas: 22 pares + coringa",
      sorted(b) == sorted([i for i in range(22)
                           for _ in (0, 1)] + [22])
      and sim.var("_id_sum") == 484,
      "soma=%d" % sim.var("_id_sum"))
sim.run(1.0); save_images(sim, PPM, PREVIEW)

hold(sim, "Q", 0.4); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_cursor_no") == 0
      and sim.var("_phase_no") == 0)

tap_fast(sim, "M"); sim.run(0.5)   # encerra memorizacao
check("M vira as cartas p/ baixo",
      sim.var("_phase_no") == 1)

# erro deliberado: duas cartas diferentes, sem coringa
i1 = next(i for i in range(45) if b[i] != 22)
i2 = next(i for i in range(45)
          if b[i] != 22 and b[i] != b[i1])
check("cursor chega na 1a carta", goto(sim, i1))
tap_fast(sim, "M"); sim.run(0.4)
check("1a carta virada",
      sim.var("_first_pick") == i1
      and sim.var("_flips_no") == 1)
ill0 = sim.var("_illegal_no")
tap_fast(sim, "M"); sim.run(0.4)
check("revirar aberta recusado",
      sim.var("_illegal_no") > ill0
      and sim.var("_first_pick") == i1)
check("cursor chega na 2a carta", goto(sim, i2))
tap_fast(sim, "M"); sim.run(1.5)
check("erro conta e penaliza",
      sim.var("_errors_no") == 1
      and sim.var("_pairs_no") == 0
      and sim.var("_score") == 0
      and sim.var("_phase_no") == 1,
      "erros=%d pontos=%d" % (sim.var("_errors_no"),
                              sim.var("_score")))

# acerta pares lendo o tabuleiro ate a meta 6
done = set()
for _ in range(8):
    if sim.var("_game_state") != 2:
        break
    b = board(sim)
    val = next(v for v in range(22) if v not in done)
    done.add(val)
    idx = [i for i in range(45) if b[i] == val]
    goto(sim, idx[0]); tap_fast(sim, "M"); sim.run(0.4)
    goto(sim, idx[1]); tap_fast(sim, "M"); sim.run(1.5)
check("meta de 6 pares vence",
      sim.var("_pairs_no") == 6
      and sim.var("_game_state") == 5
      and sim.var("_end_reason") == 1,
      "pares=%d estado=%d" % (sim.var("_pairs_no"),
                              sim.var("_game_state")))
check("pontos 600-25+500=1075",
      sim.var("_score") == 1075
      and sim.var("_hi_score") == 1075,
      "pontos=%d" % sim.var("_score"))
check("12 cartas casadas abertas",
      sim.var("_cards_up") == 12)
check("vitoria registrada",
      sim.var("_wins_no") == 1
      and sim.var("_losses_no") == 0)

tap_fast(sim, "M"); sim.run(1.0)
check("M volta ao titulo apos fim",
      sim.var("_game_state") == 0)
tap_fast(sim, "M"); sim.run(1.0)
tap_fast(sim, "M"); sim.run(0.5)
check("nova partida jogando",
      sim.var("_game_state") == 2
      and sim.var("_phase_no") == 1
      and sim.var("_pairs_no") == 0)
tap_fast(sim, "T"); sim.run(0.3)
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.3)
check("pausa volta", sim.var("_game_state") == 2)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# derrota por erros: meta 6, limite 4 -> 5 erros perde
sim3 = Sim(); sim3.run(2.0)
for _ in range(4):
    tap_fast(sim3, "A")     # meta 6
for _ in range(3):
    tap_fast(sim3, "2")     # erros 4
tap_fast(sim3, "M"); sim3.run(1.0)
tap_fast(sim3, "M"); sim3.run(0.5)
b = board(sim3)
plain = [i for i in range(45) if b[i] != 22]
for k in range(5):
    a = plain[k * 2]
    c = next(i for i in plain if b[i] != b[a])
    goto(sim3, a); tap_fast(sim3, "M"); sim3.run(0.4)
    goto(sim3, c); tap_fast(sim3, "M"); sim3.run(1.5)
check("estourar erros perde",
      sim3.var("_errors_no") == 5
      and sim3.var("_game_state") == 5
      and sim3.var("_end_reason") == 2
      and sim3.var("_losses_no") == 1,
      "erros=%d estado=%d" % (sim3.var("_errors_no"),
                              sim3.var("_game_state")))

sim2 = Sim(); sim2.run(2.0)
tap_fast(sim2, "9"); sim2.run(1.5)
check("joystick comeca memorizando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_phase_no") == 0)
tap_fast(sim2, "9"); sim2.run(0.5)  # fogo vira p/ baixo
check("joy fogo encerra memorizacao",
      sim2.var("_phase_no") == 1)
b = board(sim2)
wild = b.index(22)
other = next(i for i in range(45) if i != wild)
check("joy cursor chega no coringa",
      goto(sim2, wild, joy=True),
      "cursor=%d alvo=%d" % (sim2.var("_cursor_no"), wild))
tap_fast(sim2, "9"); sim2.run(0.4)
goto(sim2, other, joy=True)
tap_fast(sim2, "9"); sim2.run(1.5)
check("coringa casa com qualquer carta",
      sim2.var("_pairs_no") == 1
      and sim2.var("_wild_no") == 1
      and sim2.var("_score") == 100,
      "pares=%d pontos=%d" % (sim2.var("_pairs_no"),
                              sim2.var("_score")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
