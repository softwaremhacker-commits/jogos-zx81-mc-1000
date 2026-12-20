"""Smoke GOMOKU (ZX81: ZXzine n.11, 2025, tabuleiro 10x10). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, cursor, Q inerte, pedra e resposta da CPU, casa ocupada, pausa, linha de cinco contra a CPU facil lendo o tabuleiro (replanejando se ela bloquear), vitoria detectada, joystick 1 Q=baixo e fogo poe pedra."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "gomoku"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gomoku-sg6-screen.ppm" if SG6 else
    "/tmp/gomoku-mono-screen.ppm" if MONO else
    "/tmp/gomoku-screen.ppm")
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
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x", "_guard_x",
             "_treasure_y", "_treasure_state", "_guard_y",
             "_guard_state", "_cell_state", "_grid_cells", "_speed_opt", "_cross_no", "_reveal_no", "_landed_no", "__BSS_END_head"):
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def grid(sim):
    base = symbols["_grid_cells"]
    return [sim.m.memory[base + i] for i in range(225)]


def board(sim):
    n = sim.var("_level_no")
    g = grid(sim)
    return n, [g[y * 15 + x] for y in range(n)
               for x in range(n)]


def step_dir(sim, ch):
    """Segura a tecla ate o cursor mudar de casa."""
    x0, y0 = sim.var("_player_x"), sim.var("_player_y")
    set_key(sim, ch, True)
    for _ in range(140):
        sim.run(0.05)
        if sim.var("_player_x") != x0 or sim.var("_player_y") != y0:
            break
        if sim.var("_game_state") != 2:
            break
    set_key(sim, ch, False)
    sim.run(0.12)
    return (sim.var("_player_x"), sim.var("_player_y")) != (x0, y0)


def move_to(sim, tx, ty):
    for _ in range(40):
        x, y = sim.var("_player_x"), sim.var("_player_y")
        if (x, y) == (tx, ty):
            return True
        if x < tx:
            step_dir(sim, "P")
        elif x > tx:
            step_dir(sim, "O")
        elif y < ty:
            step_dir(sim, "Z")
        else:
            step_dir(sim, "A")
    return (sim.var("_player_x"),
            sim.var("_player_y")) == (tx, ty)


def place(sim, tx, ty):
    """Move o cursor e poe a pedra; espera a CPU."""
    if not move_to(sim, tx, ty):
        return False
    before = sim.var("_hits_no")
    tap_fast(sim, "M")
    for _ in range(60):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_phase_no") == 0 and \
                sim.var("_hits_no") > before:
            break
        sim.run(0.1)
    sim.run(0.3)
    return sim.var("_hits_no") > before


def windows(n):
    for y in range(n):
        for x in range(n):
            for dx, dy in ((1, 0), (0, 1), (1, 1), (1, -1)):
                cells = [(x + dx * i, y + dy * i)
                         for i in range(5)]
                if all(0 <= cx < n and 0 <= cy < n
                       for cx, cy in cells):
                    yield cells


def plan_move(sim):
    """Bloqueia quatro da CPU; senao joga na
    janela de cinco mais promissora (so leitura)."""
    n, b = board(sim)
    best = None
    best_key = None
    for cells in windows(n):
        vals = [b[cy * n + cx] for cx, cy in cells]
        if vals.count(2) == 4 and vals.count(0) == 1:
            return cells[vals.index(0)], True
        if vals.count(2) == 0 and vals.count(0) > 0:
            key = (vals.count(1),)
            if best_key is None or key > best_key:
                best_key = key
                best = cells[vals.index(0)]
    return best, False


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
save_images(sim, "/tmp/gomoku-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A CPU medio", sim.var("_skill_mode") == 1)
tap_fast(sim, "A")
check("A CPU forte", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A CPU facil", sim.var("_skill_mode") == 0)
tap_fast(sim, "B")
check("B tabuleiro 13", sim.var("_level_no") == 13
      and sim.var("_players_mode") == 1)
tap_fast(sim, "B")
check("B tabuleiro 15", sim.var("_level_no") == 15)
tap_fast(sim, "B")
check("B tabuleiro 10", sim.var("_level_no") == 10)
tap_fast(sim, "2")
check("2 CPU sai ligada", sim.var("_speed_opt") == 1)
tap_fast(sim, "2")
check("2 voce sai", sim.var("_speed_opt") == 0)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("tabuleiro 10 vazio sua vez",
      sim.var("_level_no") == 10
      and sim.var("_time_left") == 0
      and sim.var("_phase_no") == 0
      and board(sim)[1].count(0) == 100)
check("cursor no centro",
      sim.var("_player_x") == 5
      and sim.var("_player_y") == 5)

x0 = sim.var("_player_x")
step_dir(sim, "P")
check("P cursor direita", sim.var("_player_x") > x0)
x0 = sim.var("_player_x")
step_dir(sim, "O")
check("O cursor esquerda", sim.var("_player_x") < x0)
y0 = sim.var("_player_y")
step_dir(sim, "A")
check("A cursor cima", sim.var("_player_y") < y0)
y0 = sim.var("_player_y")
step_dir(sim, "Z")
check("Z cursor baixo", sim.var("_player_y") > y0)

pos0 = (sim.var("_player_x"), sim.var("_player_y"))
tap_fast(sim, "Q"); sim.run(0.5)
check("Q inerte no teclado",
      (sim.var("_player_x"), sim.var("_player_y")) == pos0
      and sim.var("_hits_no") == 0)

check("M poe pedra e CPU responde",
      place(sim, 5, 5)
      and sim.var("_hits_no") == 1
      and sim.var("_shots_no") == 1
      and board(sim)[1].count(1) == 1
      and board(sim)[1].count(2) == 1,
      "voce=%d cpu=%d" % (sim.var("_hits_no"),
                          sim.var("_shots_no")))

# casa ocupada nao consome a vez
move_to(sim, 5, 5)
tap_fast(sim, "M"); sim.run(0.8)
check("casa ocupada recusada",
      sim.var("_hits_no") == 1
      and sim.var("_shots_no") == 1
      and sim.var("_phase_no") == 0)

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

# linha de cinco contra a CPU facil, lendo o
# tabuleiro e replanejando a cada bloqueio
placed = 0
blocked = 0
for _ in range(40):
    if sim.var("_game_state") == 5:
        break
    mv, is_block = plan_move(sim)
    if mv is None:
        break
    if place(sim, mv[0], mv[1]):
        placed += 1
        if is_block:
            blocked += 1
    if placed == 2:
        sim.run(0.37)
        save_images(sim, PPM, PREVIEW)
check("cinco em linha vence a facil",
      sim.var("_game_state") == 5
      and sim.var("_end_reason") == 1
      and sim.var("_kills_no") == 1,
      "estado=%d fim=%d jogadas=%d bloqueios=%d" % (
          sim.var("_game_state"),
          sim.var("_end_reason"), placed, blocked))
n, b = board(sim)
check("tabuleiro consistente no fim",
      b.count(1) == sim.var("_hits_no")
      and b.count(2) == sim.var("_shots_no")
      and b.count(1) >= 5
      and sim.var("_score") >= 100,
      "voce=%d cpu=%d pts=%d" % (b.count(1),
                                 b.count(2),
                                 sim.var("_score")))
check("recorde guardado", sim.var("_hi_score") >= 100,
      str(sim.var("_hi_score")))
sim.run(1.0); tap(sim, "M"); sim.run(2.0)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
x0 = sim2.var("_player_x")
step_dir(sim2, "1")
check("joy dir move cursor", sim2.var("_player_x") > x0)
x0 = sim2.var("_player_x")
step_dir(sim2, "Y")
check("joy esq move cursor", sim2.var("_player_x") < x0)
y0 = sim2.var("_player_y")
step_dir(sim2, "I")
check("joy cima move cursor", sim2.var("_player_y") < y0)
y0 = sim2.var("_player_y")
step_dir(sim2, "Q")
check("joy baixo (Q) move cursor",
      sim2.var("_player_y") > y0)
tap_fast(sim2, "9")
for _ in range(60):
    if sim2.var("_phase_no") == 0 and \
            sim2.var("_hits_no") == 1:
        break
    sim2.run(0.1)
check("fogo poe pedra e CPU responde (joy)",
      sim2.var("_hits_no") == 1
      and sim2.var("_shots_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
