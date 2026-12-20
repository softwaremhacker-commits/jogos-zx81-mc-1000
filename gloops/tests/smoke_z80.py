#!/usr/bin/env python3
"""Smoke test do GLOOPS num emulador Z80.

Troca declarada da sequencia 53: Barbarian nao tem
edicao ZX81 confirmada (Palace 1987; Spectrum 48K,
C64, CPC, BBC, Electron, Amiga, ST, Apple II, MS-DOS)
e entra Gloops (Quicksilva, 1983, ZX81 16K): pilulas
de 10 pontos, fantasmas, pilula de poder com
fantasma a 100, 10 labirintos e velocidade 0 a 9.
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
$80 simulados, IRQ 368 Hz, matriz digitada de
verdade, mesmo roteiro nas tres versoes (CG6, RG6,
SG6 pelo datasheet; EMU1000 nao renderiza SG6).
Roteiro: titulo, A gira o labirinto, S a velocidade
(ate 9, fantasmas lentos), ajuda, inicio pelo
teclado, piloto BFS que so le variaveis/celulas e
aperta teclas: come pilula de poder, caca um
fantasma, limpa o labirinto e sobe de nivel; em
maquina fresca, ficar parado perde as 3 vidas;
joystick em maquina fresca (Q = baixo do joystick
1) comendo pilulas. Requer o modulo z80 e Pillow:
python3 -m venv /tmp/z80venv && /tmp/z80venv/bin/pip
install z80 pillow, e rodar com esse python."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "gloops"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gloops-sg6-screen.ppm" if SG6 else
    "/tmp/gloops-mono-screen.ppm" if MONO else
    "/tmp/gloops-screen.ppm")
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
             "_level", "_games", "_maze_no",
             "_speed_no", "_lives", "_dots_left",
             "_dots_eaten", "_power_eaten",
             "_ghosts_eaten", "_deaths",
             "_player_x", "_player_y", "_want_dir",
             "_power_timer", "_end_reason",
             "_maze_cells", "_ghost_x", "_ghost_y",
             "_frame_no", "_control_joystick_mode",
             "_ticks", "__BSS_END_head"):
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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


COLS, ROWS = 15, 18
DIRS = [(1, 0), (-1, 0), (0, 1), (0, -1)]
KEYS_KB = ["P", "O", "A", "I"]      # dir esq baixo cima
KEYS_JOY = ["1", "Y", "Q", "I"]


def cells(sim):
    base = symbols["_maze_cells"]
    return [sim.m.memory[base + i] for i in range(COLS * ROWS)]


def ghosts(sim):
    gx = [sim.var("_ghost_x") if i == 0 else
          sim.m.memory[symbols["_ghost_x"] + 2 * i]
          | (sim.m.memory[symbols["_ghost_x"] + 2 * i + 1] << 8)
          for i in range(4)]
    gy = [sim.m.memory[symbols["_ghost_y"] + 2 * i]
          | (sim.m.memory[symbols["_ghost_y"] + 2 * i + 1] << 8)
          for i in range(4)]
    return list(zip(gx, gy))


def bfs_first_step(sim, targets, avoid_ghosts=True):
    """Primeiro passo (direcao) do BFS ate um alvo."""
    grid = cells(sim)
    px, py = sim.var("_player_x"), sim.var("_player_y")
    danger = set()
    if avoid_ghosts and sim.var("_power_timer") <= 0:
        for gx, gy in ghosts(sim):
            for dx in range(-2, 3):
                for dy in range(-2, 3):
                    if abs(dx) + abs(dy) <= 2:
                        danger.add((gx + dx, gy + dy))
    from collections import deque
    prev = {(px, py): None}
    queue = deque([(px, py)])
    goal = None
    while queue:
        x, y = queue.popleft()
        if (x, y) in targets and (x, y) != (px, py):
            goal = (x, y)
            break
        for d, (dx, dy) in enumerate(DIRS):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < COLS and 0 <= ny < ROWS):
                continue
            if grid[ny * COLS + nx] == 1:
                continue
            if (nx, ny) in prev:
                continue
            if (nx, ny) in danger:
                continue
            prev[(nx, ny)] = ((x, y), d)
            queue.append((nx, ny))
    if goal is None:
        return None
    node = goal
    step = None
    while prev[node] is not None:
        node, step = prev[node]
    return step


def hold(sim, ch, sec=0.2):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def pilot_step(sim, targets, keys, avoid=True):
    step = bfs_first_step(sim, targets, avoid)
    if step is None and avoid:
        step = bfs_first_step(sim, targets, False)
    if step is None:
        sim.run(0.15)
        return False
    hold(sim, keys[step])
    return True


def targets_of(sim, kinds):
    grid = cells(sim)
    return {(i % COLS, i // COLS)
            for i, c in enumerate(grid) if c in kinds}



def check_dir(sim, ch, want, label):
    for _ in range(8):
        hold(sim, ch, 0.2)
        if sim.var("_want_dir") == want:
            break
    check("%s %s mira direcao %d" % (label, ch, want),
          sim.var("_want_dir") == want,
          "want=%d" % sim.var("_want_dir"))

check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sim.var("_maze_no") == 0
      and sim.var("_speed_no") == 4
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
sim.run(0.5)
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("A", 0.45); sim.run(0.45)
check("A escolhe o labirinto 1",
      sim.var("_maze_no") == 1
      and sim.var("_game_state") == 0)
for _ in range(9):
    sim.press("A", 0.45); sim.run(0.45)
check("A gira os 10 labirintos de volta ao 0",
      sim.var("_maze_no") == 0,
      "lab=%d" % sim.var("_maze_no"))
sim.press("S", 0.45); sim.run(0.45)
check("S muda a velocidade 4-5",
      sim.var("_speed_no") == 5)
for _ in range(4):
    sim.press("S", 0.45); sim.run(0.45)
check("S ate velocidade 9 (fantasmas lentos)",
      sim.var("_speed_no") == 9,
      "vel=%d" % sim.var("_speed_no"))
sim.press("H", 0.5); sim.run(0.8)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.4); sim.run(0.6)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.3); sim.run(3.5)
check("inicio teclado: nivel 1, 3 vidas, labirinto cheio",
      sim.var("_game_state") == 2
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_dots_left") > 50
      and sim.var("_control_joystick_mode") == 0,
      "pilulas=%d" % sim.var("_dots_left"))
save_images(sim, PPM, PREVIEW)
# direcoes pelo teclado
for ch, want in (("Q", 2), ("P", 0), ("O", 1), ("I", 3)):
    check_dir(sim, ch, want, "tecla")

# piloto: pilula de poder e cacada ao fantasma
for _ in range(600):
    if sim.var("_ghosts_eaten") >= 1:
        break
    if sim.var("_game_state") != 2:
        sim.run(0.3)
        continue
    if sim.var("_power_timer") > 40:
        pilot_step(sim, set(ghosts(sim)), KEYS_KB,
                   avoid=False)
    else:
        pilot_step(sim, targets_of(sim, (3,)), KEYS_KB)
check("piloto come pilula de poder",
      sim.var("_power_eaten") >= 1,
      "poder=%d" % sim.var("_power_eaten"))
check("piloto caca um fantasma no poder",
      sim.var("_ghosts_eaten") >= 1,
      "fantasmas=%d pontos=%d"
      % (sim.var("_ghosts_eaten"), sim.var("_score")))

# piloto: limpar o labirinto
for _ in range(4500):
    if sim.var("_level") >= 2:
        break
    if sim.var("_game_state") != 2:
        break
    if sim.var("_power_timer") > 60:
        pilot_step(sim, set(ghosts(sim)), KEYS_KB,
                   avoid=False)
    else:
        pilot_step(sim, targets_of(sim, (2, 3)), KEYS_KB)
sim.run(3.0)   # fanfarra e redesenho do novo labirinto
print("  piloto: nivel=%d lab=%d pilulas=%d mortes=%d "
      "pontos=%d" % (sim.var("_level"), sim.var("_maze_no"),
                     sim.var("_dots_eaten"),
                     sim.var("_deaths"), sim.var("_score")))
check("piloto limpa o labirinto e sobe de nivel",
      sim.var("_level") >= 2
      and sim.var("_maze_no") == 1
      and sim.var("_dots_left") > 50,
      "nivel=%d lab=%d restantes=%d"
      % (sim.var("_level"), sim.var("_maze_no"),
         sim.var("_dots_left")))
check("pontuacao das pilulas e fantasmas",
      sim.var("_score") >= sim.var("_dots_eaten") * 10
      and sim.var("_score") >= 100,
      "pontos=%d pilulas=%d"
      % (sim.var("_score"), sim.var("_dots_eaten")))
sim.run(1.5)
check("tela de jogo com cores (preview salvo)",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))

# maquina fresca: parado, os fantasmas vencem
hard = Sim()
hard.run(3.0)
hard.press("M", 0.3); hard.run(3.5)
check("maquina fresca comeca com 3 vidas",
      hard.var("_game_state") == 2
      and hard.var("_lives") == 3)
for _ in range(240):
    if hard.var("_game_state") == 4:
        break
    hard.run(1.0)
print("  passivo: mortes=%d vidas=%d estado=%d"
      % (hard.var("_deaths"), hard.var("_lives"),
         hard.var("_game_state")))
check("parado perde as 3 vidas e o jogo acaba",
      hard.var("_game_state") == 4
      and hard.var("_deaths") == 3
      and hard.var("_lives") <= 0
      and hard.var("_end_reason") == 1)
for _ in range(5):
    if hard.var("_game_state") == 0:
        break
    hard.press("M", 0.45); hard.run(0.6)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

# joystick em maquina fresca
joy = Sim()
joy.run(3.0)
joy.press("9", 0.3); joy.run(3.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3)
for ch, want in (("Q", 2), ("1", 0), ("Y", 1), ("I", 3)):
    check_dir(joy, ch, want, "joystick")
for _ in range(300):
    if joy.var("_dots_eaten") >= 5:
        break
    if joy.var("_game_state") != 2:
        break
    pilot_step(joy, targets_of(joy, (2, 3)), KEYS_JOY)
check("joystick come pilulas no labirinto",
      joy.var("_dots_eaten") >= 5,
      "pilulas=%d pontos=%d"
      % (joy.var("_dots_eaten"), joy.var("_score")))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d/%d" % (sim.direction_violations,
                    hard.direction_violations,
                    joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
