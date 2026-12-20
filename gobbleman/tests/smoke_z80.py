#!/usr/bin/env python3
"""Smoke test do GOBBLEMAN num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro: titulo,
ajuda, teclado nas quatro direcoes, pontos, pausa,
tunel com wrap, estrela magica, fantasma comido, nivel
completo, morte, fim de jogo e joystick (Q = baixo).
Posicoes/dots_left forcados por poke apenas para
encurtar encontro com fantasma, morte e fim de nivel.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "gobbleman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gobbleman-sg6-screen.ppm" if SG6 else
    "/tmp/gobbleman-mono-screen.ppm" if MONO else
    "/tmp/gobbleman-screen.ppm")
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
             "_lives", "_level", "_dots_left",
             "_dots_eaten", "_ghosts_eaten", "_deaths",
             "_frightened", "_player_x", "_player_y",
             "_want_dir", "_paused", "_frame_no",
             "_move_timer", "_ghost_timer",
             "_freeze_timer", "_msg_id",
             "_games", "_map_tiles", "_ghost_x",
             "_ghost_y", "_ghost_alive",
             "_control_joystick_mode", "_ticks",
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
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4                    # preto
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


MW, MH = 20, 14
DIRS = {"O": (-1, 0), "P": (1, 0), "I": (0, -1), "A": (0, 1)}


def tap(sim, ch, sec=0.14):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(sec / 2)


def pos(sim):
    return sim.var("_player_x"), sim.var("_player_y")


def tile(sim, x, y):
    return chr(sim.var_idx("_map_tiles", y * MW + x))


def bfs_step(sim, tx, ty):
    from collections import deque
    start = pos(sim)
    if start == (tx, ty):
        return None
    prev = {start: None}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for ch, (dx, dy) in DIRS.items():
            nx, ny = x + dx, y + dy
            if ny == 7 and nx < 0:
                nx = MW - 1
            if ny == 7 and nx >= MW:
                nx = 0
            n = (nx, ny)
            if n in prev or not (0 <= nx < MW and 0 <= ny < MH):
                continue
            if tile(sim, nx, ny) == "#":
                continue
            if (nx, ny) != (tx, ty) and (nx, ny) in {
                    (sim.var_idx("_ghost_x", i),
                     sim.var_idx("_ghost_y", i))
                    for i in range(4)
                    if sim.var_idx("_ghost_alive", i)}:
                continue
            prev[n] = (x, y, ch)
            if n == (tx, ty):
                q.clear()
                break
            q.append(n)
    if (tx, ty) not in prev:
        return False
    node = (tx, ty)
    while prev[node][0:2] != start:
        node = prev[node][0:2]
    return prev[node][2]


def go_to(sim, tx, ty, limit=400, stop_level=None):
    for _ in range(limit):
        if pos(sim) == (tx, ty):
            return True
        if stop_level is not None and sim.var("_level") != stop_level:
            return True
        if sim.var("_game_state") != 2:
            return False
        step = bfs_step(sim, tx, ty)
        if step is None:
            return True
        if step is False:
            sim.run(0.3)
            continue
        tap(sim, step)
    return pos(sim) == (tx, ty)


def open_neighbor(sim):
    px, py = pos(sim)
    for ch, (dx, dy) in DIRS.items():
        nx, ny = px + dx, py + dy
        if ny == 7 and nx < 0:
            nx = MW - 1
        if ny == 7 and nx >= MW:
            nx = 0
        if 0 <= nx < MW and 0 <= ny < MH and tile(sim, nx, ny) != "#":
            return ch, nx, ny
    return None


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.9)
sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7)
sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7)
sim.run(1.2)
check("inicio teclado: 3 vidas nivel 1 labirinto cheio",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_level") == 1 and sim.var("_dots_left") > 100
      and sim.var("_control_joystick_mode") == 0,
      "estado=%d vd=%d nv=%d pontos=%d pos=%s" % (
          sim.var("_game_state"), sim.var("_lives"),
          sim.var("_level"), sim.var("_dots_left"), pos(sim)))
x0 = pos(sim)[0]
tap(sim, "P"); sim.run(0.5)
check("P move direita", pos(sim)[0] > x0, "%d->%s" % (x0, pos(sim)))
x0 = pos(sim)[0]
for _ in range(15):
    tap(sim, "O")
    if pos(sim)[0] < x0:
        break
check("O move esquerda", pos(sim)[0] < x0, "%d->%s" % (x0, pos(sim)))
check("volta a casa inicial", go_to(sim, 9, 11), str(pos(sim)))
tap(sim, "I"); sim.run(0.4)
check("I sobe", pos(sim) == (9, 10), str(pos(sim)))
tap(sim, "A"); sim.run(0.4)
check("A desce", pos(sim)[1] == 11, str(pos(sim)))
check("pontos comidos valem 10",
      sim.var("_dots_eaten") >= 1 and sim.var("_score") >= 10,
      "comidos=%d sc=%d" % (sim.var("_dots_eaten"),
                            sim.var("_score")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
sim.press("\n", 0.7); sim.run(0.6)
p0 = pos(sim)
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and pos(sim) == p0, str(pos(sim)))
sim.press("\n", 0.7); sim.run(0.6)
check("ENTER retoma", sim.var("_paused") == 0)
check("chega a boca do tunel", go_to(sim, 0, 7), str(pos(sim)))
seen_wrap = False
for _ in range(40):
    tap(sim, "O", 0.07)
    sim.run(0.05)
    if pos(sim)[0] >= 16 and pos(sim)[1] == 7:
        seen_wrap = True
        break
check("tunel atravessa para o outro lado", seen_wrap, str(pos(sim)))
check("estrela magica assusta fantasmas",
      go_to(sim, 1, 11) and sim.var("_frightened") > 0,
      "pos=%s susto=%d sc=%d" % (pos(sim), sim.var("_frightened"),
                                 sim.var("_score")))
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# fantasma comido: posicao forcada so p/ encurtar o encontro
ge0 = sim.var("_ghosts_eaten")
for _ in range(12):
    if sim.var("_ghosts_eaten") > ge0:
        break
    nb = open_neighbor(sim)
    if not nb:
        break
    ch, nx, ny = nb
    sim.poke_idx("_ghost_x", 0, nx)
    sim.poke_idx("_ghost_y", 0, ny)
    sim.poke("_ghost_timer", 0)
    sim.poke("_move_timer", 3)
    sim.poke("_freeze_timer", 0)
    sim.poke("_frightened", 240)
    tap(sim, ch)
    sim.run(0.6)
check("fantasma assustado e comido (+200)",
      sim.var("_ghosts_eaten") > ge0,
      "comidos=%d sc=%d" % (sim.var("_ghosts_eaten"),
                            sim.var("_score")))
# nivel completo: dots_left forcado p/ encurtar
sim.poke("_dots_left", 1)
dots = [(x, y) for y in range(MH) for x in range(MW)
        if tile(sim, x, y) == "."]
px, py = pos(sim)
dots.sort(key=lambda c: abs(c[0] - px) + abs(c[1] - py))
go_to(sim, dots[0][0], dots[0][1], stop_level=1)
for _ in range(20):
    if sim.var("_level") == 2 and sim.var("_dots_left") > 100:
        break
    sim.run(0.3)
check("comer o ultimo ponto sobe de nivel",
      sim.var("_level") == 2 and sim.var("_dots_left") > 100,
      "nv=%d pontos=%d" % (sim.var("_level"),
                           sim.var("_dots_left")))
# morte: fantasma forcado na casa da frente
sim.run(1.5)
vd0 = sim.var("_lives")
for _ in range(12):
    if sim.var("_lives") < vd0:
        break
    nb = open_neighbor(sim)
    if not nb:
        break
    ch, nx, ny = nb
    sim.poke_idx("_ghost_x", 0, nx)
    sim.poke_idx("_ghost_y", 0, ny)
    sim.poke("_ghost_timer", 0)
    sim.poke("_move_timer", 3)
    sim.poke("_freeze_timer", 0)
    sim.poke("_frightened", 0)
    tap(sim, ch)
    sim.run(0.8)
check("fantasma pega e tira vida",
      sim.var("_lives") == vd0 - 1 and sim.var("_deaths") >= 1,
      "vd %d->%d" % (vd0, sim.var("_lives")))
sim.run(1.5)
sim.poke("_lives", 1)
for _ in range(12):
    if sim.var("_game_state") == 4:
        break
    nb = open_neighbor(sim)
    if not nb:
        break
    ch, nx, ny = nb
    sim.poke_idx("_ghost_x", 0, nx)
    sim.poke_idx("_ghost_y", 0, ny)
    sim.poke("_ghost_timer", 0)
    sim.poke("_move_timer", 3)
    sim.poke("_freeze_timer", 0)
    sim.poke("_frightened", 0)
    tap(sim, ch)
    sim.run(0.8)
check("sem vidas e fim de jogo",
      sim.var("_game_state") == 4 and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "sc=%d recorde=%d" % (sim.var("_score"),
                            sim.var("_hi_score")))
for _ in range(6):
    sim.press("M", 0.5); sim.run(0.5)
    if sim.var("_game_state") == 0:
        break
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("nova partida", sim.var("_game_state") == 2
      and sim.var("_lives") == 3 and sim.var("_level") == 1
      and sim.var("_score") < 100,
      "sc=%d" % sim.var("_score"))
sim.press("T", 0.7); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.2)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3)
tap(joy, "1"); joy.run(0.5)
check("joystick direita", joy.var("_want_dir") == 1,
      "want=%d pos=%s" % (joy.var("_want_dir"), pos(joy)))
for _ in range(15):
    tap(joy, "Y")
    if joy.var("_want_dir") == 2:
        break
check("joystick esquerda", joy.var("_want_dir") == 2)
for _ in range(15):
    tap(joy, "I")
    if joy.var("_want_dir") == 8:
        break
check("joystick sobe", joy.var("_want_dir") == 8)
for _ in range(15):
    tap(joy, "Q")
    if joy.var("_want_dir") == 4:
        break
check("joystick desce (Q)", joy.var("_want_dir") == 4)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
