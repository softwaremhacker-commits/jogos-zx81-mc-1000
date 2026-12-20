#!/usr/bin/env python3
"""Smoke KNIGHT S TOUR (ZX81/TS1000, SYNC vol.4 n.2 1984; troca de Simon ja convertido). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, cursor, inicio, movimento invalido, valido, dica, desfazer, pausa, recomecar, passeio 5x5 completo via dicas, trava em 5 casas e joystick com desfazer pelo fogo."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "knights-tour"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/knights-tour-sg6-screen.ppm" if SG6 else
    "/tmp/knights-tour-mono-screen.ppm" if MONO else
    "/tmp/knights-tour-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_board_n","_size_opt","_dicas_opt","_knight_x","_knight_y","_cursor_x","_cursor_y","_visited_no","_moves_no","_undos_no","_hints_no","_wins_no","_losses_no","_best_no","_closed_flag","_stuck_flag","_started_flag","_hint_x","_hint_y","_total_pts","_points_no","_last_result","_cell_ord","_path_x","_path_y","_ev_char","_ticks","__BSS_END_head"):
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


def node_text(sim, i):
    base = symbols["_node_text"] + i * 32
    out = b""
    for k in range(32):
        b = sim.m.memory[base + k]
        if b == 0:
            break
        out += bytes([b])
    return out.decode("ascii", "replace")


def mem_str(sim, name, n=32):
    base = symbols[name]
    out = b""
    for k in range(n):
        b = sim.m.memory[base + k]
        if b == 0:
            break
        out += bytes([b])
    return out.decode("ascii", "replace")


def move_to(sim, x, y):
    while sim.var("_cursor_x") < x:
        tap_fast(sim, "P")
    while sim.var("_cursor_x") > x:
        tap_fast(sim, "O")
    while sim.var("_cursor_y") < y:
        tap_fast(sim, "Z")
    while sim.var("_cursor_y") > y:
        tap_fast(sim, "A")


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
save_images(sim, "/tmp/knights-title.ppm", PREVIEW_TITLE)
check("padrao 8x8 com dicas",
      sim.var("_board_n") == 8
      and sim.var("_dicas_opt") == 1)

tap_fast(sim, "A")
check("A tabuleiro 6x6", sim.var("_board_n") == 6)
tap_fast(sim, "A")
check("A tabuleiro 5x5", sim.var("_board_n") == 5)
tap_fast(sim, "A")
check("A volta p/ 8x8", sim.var("_board_n") == 8)
tap_fast(sim, "B")
check("B dicas nao", sim.var("_dicas_opt") == 0)
tap_fast(sim, "B")
check("B dicas sim", sim.var("_dicas_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca escolhendo inicio",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_started_flag") == 0
      and sim.var("_cursor_x") == 4
      and sim.var("_cursor_y") == 4)
tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_cursor_x") == 4
      and sim.var("_cursor_y") == 4
      and sim.var("_visited_no") == 0)
move_to(sim, 3, 3)
check("cursor O/A sobe-esquerda",
      sim.var("_cursor_x") == 3
      and sim.var("_cursor_y") == 3)
move_to(sim, 4, 4)
check("cursor P/Z volta ao centro",
      sim.var("_cursor_x") == 4
      and sim.var("_cursor_y") == 4)
tap_slow(sim, "M")
check("inicio confirmado no centro",
      sim.var("_started_flag") == 1
      and sim.var("_knight_x") == 4
      and sim.var("_knight_y") == 4
      and sim.var("_visited_no") == 1
      and sim.var("_total_pts") == 10
      and sim.m.memory[symbols["_cell_ord"] + 4 * 8 + 4] == 1)

move_to(sim, 5, 4)
tap_slow(sim, "M")
check("movimento que nao e L recusado",
      sim.var("_visited_no") == 1
      and sim.var("_knight_x") == 4)
move_to(sim, 6, 5)
for _ in range(5):
    if sim.var("_visited_no") == 2:
        break
    tap_slow(sim, "M")
check("movimento em L aceito",
      sim.var("_visited_no") == 2
      and sim.var("_moves_no") == 1
      and sim.var("_knight_x") == 6
      and sim.var("_knight_y") == 5
      and sim.var("_total_pts") == 20)
move_to(sim, 4, 4)
tap_slow(sim, "M")
check("casa visitada recusada",
      sim.var("_visited_no") == 2
      and sim.var("_knight_x") == 6)

for _ in range(5):
    if sim.var("_hint_x") >= 0:
        break
    tap_fast(sim, "D")
sim.run(0.5)
check("dica marca casa e move cursor",
      sim.var("_hints_no") == 1
      and sim.var("_hint_x") == sim.var("_cursor_x")
      and sim.var("_hint_y") == sim.var("_cursor_y"))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
for _ in range(5):
    if sim.var("_visited_no") == 3:
        break
    tap_slow(sim, "M")
check("dica confirmada visita casa",
      sim.var("_visited_no") == 3)
for _ in range(5):
    if sim.var("_visited_no") == 2:
        break
    tap_fast(sim, "U")
sim.run(0.5)
check("U desfaz",
      sim.var("_visited_no") == 2
      and sim.var("_undos_no") == 1
      and sim.var("_knight_x") == 6
      and sim.var("_knight_y") == 5)

for _ in range(5):
    if sim.var("_game_state") == 3:
        break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2:
        break
    tap_fast(sim, "\n")
sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)
for _ in range(5):
    if sim.var("_visited_no") == 0:
        break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca",
      sim.var("_visited_no") == 0
      and sim.var("_started_flag") == 0
      and sim.var("_game_state") == 2)

# passeio completo 5x5 seguindo as dicas
for _ in range(6):
    if sim.var("_game_state") == 0:
        break
    tap_fast(sim, "T")
sim.run(0.5)
check("pausa T volta ao titulo",
      sim.var("_game_state") == 0)
for _ in range(6):
    if sim.var("_board_n") == 5:
        break
    tap_fast(sim, "A")
check("tabuleiro 5x5 p/ passeio",
      sim.var("_board_n") == 5)
tap(sim, "M"); sim.run(1.0)
move_to(sim, 0, 0)
tap_slow(sim, "M")
check("inicio no canto 5x5",
      sim.var("_visited_no") == 1
      and sim.var("_knight_x") == 0
      and sim.var("_knight_y") == 0)
for _ in range(60):
    if sim.var("_game_state") != 2:
        break
    tap_slow(sim, "D")
    tap_slow(sim, "M")
sim.run(1.0)
check("passeio 5x5 completo via dicas",
      sim.var("_visited_no") == 25
      and sim.var("_game_state") == 5
      and sim.var("_last_result") == 1
      and sim.var("_wins_no") == 1
      and sim.var("_best_no") == 25
      and sim.var("_total_pts") == 450,
      "vis=%d st=%d pts=%d wins=%d" % (
          sim.var("_visited_no"),
          sim.var("_game_state"),
          sim.var("_total_pts"),
          sim.var("_wins_no")))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# trava: 0,0 2,1 1,3 3,2 4,0 sem saida
tap(sim, "M"); sim.run(0.5)
tap(sim, "M"); sim.run(1.0)
move_to(sim, 0, 0)
tap_slow(sim, "M")
for (x, y) in [(2, 1), (1, 3), (3, 2), (4, 0)]:
    move_to(sim, x, y)
    tap_slow(sim, "M")
sim.run(0.5)
check("sem saida encerra com derrota",
      sim.var("_visited_no") == 5
      and sim.var("_game_state") == 5
      and sim.var("_last_result") == 2
      and sim.var("_losses_no") == 1
      and sim.var("_stuck_flag") == 1,
      "vis=%d st=%d k=%d,%d" % (
          sim.var("_visited_no"),
          sim.var("_game_state"),
          sim.var("_knight_x"),
          sim.var("_knight_y")))

# joystick: direcoes + fogo, desfazer pelo fogo
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_cursor_x") == 4
      and sim2.var("_cursor_y") == 4)
def joy_to(x, y):
    while sim2.var("_cursor_x") < x:
        tap_fast(sim2, "1")
    while sim2.var("_cursor_x") > x:
        tap_fast(sim2, "Y")
    while sim2.var("_cursor_y") < y:
        tap_fast(sim2, "Q")
    while sim2.var("_cursor_y") > y:
        tap_fast(sim2, "I")


joy_to(3, 3)
joy_to(4, 4)
check("joy direcoes voltam ao centro",
      sim2.var("_cursor_x") == 4
      and sim2.var("_cursor_y") == 4)
tap_slow(sim2, "9")
check("joy fogo confirma inicio",
      sim2.var("_visited_no") == 1
      and sim2.var("_knight_x") == 4,
      "vis=%d undos=%d k=%d,%d cur=%d,%d" % (
          sim2.var("_visited_no"),
          sim2.var("_undos_no"),
          sim2.var("_knight_x"),
          sim2.var("_knight_y"),
          sim2.var("_cursor_x"),
          sim2.var("_cursor_y")))
joy_to(6, 5)
tap_slow(sim2, "9")
check("joy fogo move em L",
      sim2.var("_visited_no") == 2
      and sim2.var("_knight_x") == 6
      and sim2.var("_knight_y") == 5)
for _ in range(5):
    if sim2.var("_visited_no") == 1:
        break
    tap_slow(sim2, "9")
check("joy fogo na casa do cavalo desfaz",
      sim2.var("_visited_no") == 1
      and sim2.var("_undos_no") == 1
      and sim2.var("_knight_x") == 4,
      "vis=%d undos=%d k=%d,%d cur=%d,%d" % (
          sim2.var("_visited_no"),
          sim2.var("_undos_no"),
          sim2.var("_knight_x"),
          sim2.var("_knight_y"),
          sim2.var("_cursor_x"),
          sim2.var("_cursor_y")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
