#!/usr/bin/env python3
"""Smoke ZEDMAN (substituto de John Carpenter's Toxic Commando, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: habilidade A/2, ajuda, inicio pelo teclado, Z=baixo, comer pontos, sinal do canto, comer fantasma, perder vidas ate o fim, titulo, inicio pelo joystick com Q=baixo e comer ponto. Navegacao por BFS sobre o labirinto conhecido, lendo posicoes da memoria."""
import re
import sys
from collections import deque
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "zedman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/zedman-sg6-screen.ppm" if SG6 else
    "/tmp/zedman-mono-screen.ppm" if MONO else
    "/tmp/zedman-screen.ppm")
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
             "_player_x", "_player_y", "_deaths",
             "_kills_no", "_dots_left", "_dots_eaten",
             "_time_left", "_phase_no", "_end_reason",
             "_control_joystick_mode", "_guard_x",
             "_guard_y", "_guard_state", "_ticks",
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

MAZE = [
    "###################",
    "#$.......#.......$#",
    "#.##.###.#.###.##.#",
    "#.................#",
    "#.##.#.#####.#.##.#",
    "#....#...#...#....#",
    "####.###.#.###.####",
    "####.#.......#.####",
    "####.#.##-##.#.####",
    ".......#GGG#.......",
    "####.#.#####.#.####",
    "####.#.......#.####",
    "####.#.#####.#.####",
    "#........#........#",
    "#.##.###.#.###.##.#",
    "#$..#....M....#..$#",
    "##.#.#.##.##.#.#.##",
    "#....#...#...#....#",
    "###################",
]


def maze_char(x, y):
    if y < 0 or y >= 19:
        return "#"
    x %= 19
    if x == 9 and y in (13, 14, 16, 17):
        return "."
    return MAZE[y][x]


def blocked(x, y):
    return maze_char(x, y) in "#-"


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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def hold_only(self, ch):
        self.pressed = {line: 0 for line in range(8)}
        if ch:
            line, mask = KEY_POS[ch]
            self.pressed[line] = mask

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def var_at(self, name, idx):
        addr = symbols[name] + idx * 2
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


def check(name, cond):
    checks.append((name, bool(cond)))
    print(("OK  " if cond else "FALHOU ") + name)


KEYS_KB = {(0, -1): "A", (0, 1): "Z", (-1, 0): "O", (1, 0): "P"}
KEYS_JOY = {(0, -1): "I", (0, 1): "Q", (-1, 0): "Y", (1, 0): "1"}


class Pilot:
    def __init__(self, sim):
        self.sim = sim
        self.dots = set()
        self.power = set()
        self.reset_dots()

    def reset_dots(self):
        self.dots = {(x, y) for y in range(19) for x in range(19)
                     if maze_char(x, y) == "."}
        self.power = {(x, y) for y in range(19) for x in range(19)
                      if maze_char(x, y) == "$"}

    def pos(self):
        return (self.sim.var("_player_x"),
                self.sim.var("_player_y"))

    def ghosts(self):
        return [(self.sim.var_at("_guard_x", i),
                 self.sim.var_at("_guard_y", i),
                 self.sim.var_at("_guard_state", i))
                for i in range(4)]

    def observe(self):
        p = self.pos()
        self.dots.discard(p)
        self.power.discard(p)

    def wait_phase(self, max_iter=200):
        for _ in range(max_iter):
            if self.sim.var("_phase_no") == 0:
                return True
            if self.sim.var("_game_state") != 2:
                return False
            self.sim.run(0.1)
            self.observe()
        return self.sim.var("_phase_no") == 0

    def bfs_first(self, targets, avoid):
        start = self.pos()
        if start in targets:
            return None
        danger = set()
        if avoid and self.sim.var("_time_left") == 0:
            for gx, gy, gs in self.ghosts():
                if gs == 2:
                    danger.add((gx, gy))
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        danger.add(((gx + dx) % 19, gy + dy))
        prev = {start: None}
        q = deque([start])
        while q:
            x, y = q.popleft()
            for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0)):
                nx, ny = (x + dx) % 19, y + dy
                if (nx, ny) in prev or blocked(nx, ny):
                    continue
                if (nx, ny) in danger and (nx, ny) not in targets:
                    continue
                prev[(nx, ny)] = (x, y)
                if (nx, ny) in targets:
                    node = (nx, ny)
                    while prev[node] != start:
                        node = prev[node]
                    return (node[0] - start[0]
                            if abs(node[0] - start[0]) <= 1
                            else (1 if start[0] == 18 else -1),
                            node[1] - start[1])
                q.append((nx, ny))
        return "sem-rota"

    def goto(self, targets_fn, keys, avoid=True, max_iter=2500,
             done_fn=None):
        for _ in range(max_iter):
            self.observe()
            if done_fn and done_fn():
                self.sim.hold_only(None)
                return True
            if self.sim.var("_game_state") != 2:
                self.sim.hold_only(None)
                return bool(done_fn and done_fn())
            if self.sim.var("_phase_no") != 0:
                self.sim.hold_only(None)
                self.sim.run(0.1)
                continue
            targets = targets_fn()
            if self.pos() in targets and not done_fn:
                self.sim.hold_only(None)
                return True
            step = self.bfs_first(targets, avoid)
            if step is None:
                # ja na celula-alvo: deixa a colisao resolver
                self.sim.hold_only(None)
                self.sim.run(0.1)
                continue
            if step == "sem-rota":
                # espera os fantasmas sairem do caminho
                self.sim.hold_only(None)
                self.sim.run(0.15)
                continue
            self.sim.hold_only(keys[step])
            self.sim.run(0.04)
        self.sim.hold_only(None)
        return bool(done_fn and done_fn())


def wait_state(sim, state, max_iter=120):
    for _ in range(max_iter):
        if sim.var("_game_state") == state:
            return True
        sim.run(0.1)
    return sim.var("_game_state") == state


def main():
    sim = Sim()
    pilot = Pilot(sim)
    sim.run(3.0)
    check("porta de video", sim.video_mode == EXPECT_PORT)
    check("titulo estado 0", sim.var("_game_state") == 0)
    check("habilidade inicial 3", sim.var("_skill_mode") == 3)
    save_images(sim, PPM, PREVIEW_TITLE)
    sim.press("A")
    check("A sobe habilidade", sim.var("_skill_mode") == 4)
    sim.press("2")
    sim.press("2")
    sim.press("2")
    check("2 desce habilidade ate 1",
          sim.var("_skill_mode") == 1)
    sim.press("H")
    check("ajuda estado 1", wait_state(sim, 1))
    sim.press("M")
    check("ajuda volta ao titulo", wait_state(sim, 0))

    # teclado
    sim.press("M")
    check("M comeca no teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("3 vidas e labirinto cheio",
          sim.var("_lives") == 3 and sim.var("_dots_left") > 150)
    pilot.reset_dots()
    check("fase pronta libera", pilot.wait_phase())
    sim.hold_only("Z")
    for _ in range(60):
        sim.run(0.05)
        pilot.observe()
        if sim.var("_player_y") > 15:
            break
    sim.hold_only(None)
    check("Z desce o rato", sim.var("_player_y") > 15)

    ok = pilot.goto(lambda: set(pilot.dots), KEYS_KB,
                    done_fn=lambda: sim.var("_dots_eaten") >= 8)
    check("come 8 pontos pelo teclado",
          ok and sim.var("_score") >= 80)
    sim.run(0.6)  # assenta o quadro antes do preview
    colors = sim.colors()
    if MONO:
        check("mono preto sobre branco", colors[1] > colors[0])
    else:
        check("cores na tela",
              sum(1 for c in colors if c > 0) >= 3)
    save_images(sim, PPM, PREVIEW)

    # sinal do canto e fantasma comestivel
    ate_ghost = False
    for _attempt in range(4):
        pilot.goto(lambda: set(pilot.power), KEYS_KB,
                   done_fn=lambda: sim.var("_time_left") > 0)
        if sim.var("_time_left") <= 0:
            continue
        pilot.goto(
            lambda: {(gx, gy) for gx, gy, gs in pilot.ghosts()
                     if gs == 2},
            KEYS_KB, avoid=False,
            done_fn=lambda: sim.var("_kills_no") >= 1
            or sim.var("_time_left") <= 0)
        if sim.var("_kills_no") >= 1:
            ate_ghost = True
            break
    check("sinal torna fantasma comestivel e come um",
          ate_ghost)

    # perder vidas ate o fim
    deaths0 = sim.var("_deaths")
    pilot.goto(
        lambda: {(gx, gy) for gx, gy, gs in pilot.ghosts()
                 if gs == 2},
        KEYS_KB, avoid=False, max_iter=4000,
        done_fn=lambda: sim.var("_deaths") > deaths0
        or sim.var("_game_state") == 3)
    check("fantasma pega o rato",
          sim.var("_deaths") > deaths0
          or sim.var("_game_state") == 3)
    pilot.goto(
        lambda: {(gx, gy) for gx, gy, gs in pilot.ghosts()
                 if gs == 2},
        KEYS_KB, avoid=False, max_iter=8000,
        done_fn=lambda: sim.var("_game_state") == 3)
    check("fim de jogo sem vidas",
          sim.var("_game_state") == 3 and sim.var("_lives") <= 0)
    sim.run(3.0)  # deixa a tela de fim terminar de desenhar
    sim.press("T")
    check("T volta ao titulo", wait_state(sim, 0))

    # joystick
    sim.press("9")
    check("fogo comeca no joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    pilot.reset_dots()
    pilot.wait_phase()
    sim.hold_only("Q")
    for _ in range(60):
        sim.run(0.05)
        pilot.observe()
        if sim.var("_player_y") > 15:
            break
    sim.hold_only(None)
    check("Q e baixo do joystick 1", sim.var("_player_y") > 15)
    ok = pilot.goto(lambda: set(pilot.dots), KEYS_JOY,
                    done_fn=lambda: sim.var("_dots_eaten") >= 3)
    check("come pontos pelo joystick",
          ok and sim.var("_score") > 0)
    sim.press("T")
    check("T sai do jogo joystick", wait_state(sim, 0))
    check("AY reg7 sem violacao de direcao",
          sim.direction_violations == 0)
    check("BSS abaixo de $4000",
          symbols["__BSS_END_head"] < 0x4000)

    passed = sum(1 for _n, c in checks if c)
    print("SMOKE %s: %d/%d verificacoes"
          % (BIN, passed, len(checks)))
    sys.exit(0 if passed == len(checks) else 1)


if __name__ == "__main__":
    main()
