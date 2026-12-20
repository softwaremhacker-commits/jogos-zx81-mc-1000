#!/usr/bin/env python3
"""Smoke MUNCHER! (substituto de Super Smash Bros. Ultimate, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: piloto BFS observa jogador/fantasmas e dirige ate pontos e pilula, teclado e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "muncher"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/muncher-sg6-screen.ppm" if SG6 else
    "/tmp/muncher-mono-screen.ppm" if MONO else
    "/tmp/muncher-screen.ppm")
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
             "_time_left", "_target_x", "_end_reason",
             "_ghost_x", "_ghost_y",
             "_control_joystick_mode",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(0.85)



DIRS_KB = {(1, 0): "L", (-1, 0): "A",
           (0, 1): "S", (0, -1): "K"}
DIRS_JOY = {(1, 0): "1", (-1, 0): "Y",
            (0, 1): "Q", (0, -1): "I"}

MAZE = [
    "################", "#o..#......#..o#",
    "#.#.#.####.#.#.#", "#.#..........#.#",
    "#.###.#..#.###.#", "#.....#..#.....#",
    "###.#.#..#.#.###", "......#  #......",
    "###.#.####.#.###", "#.....#..#.....#",
    "#.###.#..#.###.#", "#.#..........#.#",
    "#.#.#.####.#.#.#", "#o..#......#..o#",
    "#......##......#", "################"]


def var_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def ghosts(sim):
    return [(var_at(sim, "_ghost_x", i),
             var_at(sim, "_ghost_y", i)) for i in range(4)]


def bfs_first_step(start, goals, danger):
    """Primeiro passo do caminho mais curto ate um
    objetivo, evitando casas perigosas (fantasmas)."""
    from collections import deque
    if start in goals:
        return None
    seen = {start}
    q = deque()
    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        nx, ny = (start[0] + dx) % 16, start[1] + dy
        if 0 <= ny < 16 and MAZE[ny][nx] != "#" \
                and (nx, ny) not in danger:
            q.append(((nx, ny), (dx, dy)))
            seen.add((nx, ny))
    while q:
        (x, y), first = q.popleft()
        if (x, y) in goals:
            return first
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = (x + dx) % 16, y + dy
            if 0 <= ny < 16 and MAZE[ny][nx] != "#" \
                    and (nx, ny) not in seen \
                    and (nx, ny) not in danger:
                seen.add((nx, ny))
                q.append(((nx, ny), first))
    return None


def danger_set(sim):
    danger = set()
    if sim.var("_time_left") > 0:
        return danger
    for gx, gy in ghosts(sim):
        for dx, dy in ((0, 0), (1, 0), (-1, 0),
                       (0, 1), (0, -1)):
            danger.add(((gx + dx) % 16, gy + dy))
    return danger


def drive(sim, dirs, goal_fn, max_iter=3000):
    """Dirige segurando a tecla da direcao escolhida
    pelo BFS a cada instante; so observa o estado."""
    held = None
    for _ in range(max_iter):
        if sim.var("_game_state") != 2:
            break
        if goal_fn(sim):
            break
        start = (sim.var("_player_x"), sim.var("_player_y"))
        goals = goal_fn.goals(sim)
        step = bfs_first_step(start, goals, danger_set(sim))
        if step is None:
            step = bfs_first_step(start, goals, set())
        key = dirs[step] if step else None
        if key != held:
            if held:
                line, mask = KEY_POS[held]
                sim.pressed[line] &= ~mask
            held = key
            if held:
                line, mask = KEY_POS[held]
                sim.pressed[line] |= mask
        sim.run(0.06)
    if held:
        line, mask = KEY_POS[held]
        sim.pressed[line] &= ~mask
    return goal_fn(sim)


_visited = {}


def dots_goals(sim):
    # objetivos: casas de ponto que o piloto ainda
    # nao viu o jogador ocupar (logo, nao comidas)
    seen = _visited.setdefault(id(sim), set())
    px, py = sim.var("_player_x"), sim.var("_player_y")
    seen.add((px, py))
    return {(x, y) for y in range(16) for x in range(16)
            if MAZE[y][x] in ".o" and (x, y) not in seen}


def goto_title(sim):
    for _ in range(6):
        if sim.var("_game_state") == 0:
            return True
        hold(sim, "T" if sim.var("_game_state") == 2 else "M", 0.9)
        sim.run(0.6)
    return sim.var("_game_state") == 0


def main():
    sim = Sim()
    sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X"
          % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"),
                PREVIEW_TITLE)
    tap(sim, "A"); sim.run(1.0); s2 = sim.var("_skill_mode")
    for _ in range(4):
        tap(sim, "A"); sim.run(0.4)
    check("A gira nivel 1-2-...-5-1",
          s2 == 2 and sim.var("_skill_mode") == 1,
          "%d -> %d" % (s2, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.5)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1,
          "vidas=%d" % sim.var("_lives"))

    # teclado: come pontos ate 18 comidos
    def goal18(s):
        return s.var("_shots_no") >= 18
    goal18.goals = dots_goals
    ok = drive(sim, DIRS_KB, goal18)
    # assenta ate um quadro com o comedor desenhado
    # (a parada do emulador pode cair entre apagar
    # e redesenhar os sprites)
    for _ in range(200):
        sim.run(0.02)
        px, py = sim.var("_player_x"), sim.var("_player_y")
        if SG6:
            seen = sim.pixel(px * 4 + 1, 8 + py * 2) == 1
        elif MONO:
            seen = sim.pixel(px * 8 + 2, 20 + py * 10 + 2) == 0
        else:
            seen = sim.pixel(px * 8 + 2, 20 + py * 10 + 2) == 1
        if seen and sim.var("_game_state") == 2:
            break
    save_images(sim, PPM, PREVIEW)
    check("teclado comeu pontos (>=18)",
          ok and sim.var("_game_state") == 2
          and sim.var("_score") >= 180,
          "comidos=%d pts=%d vidas=%d restam=%d pos=%d,%d"
          % (sim.var("_shots_no"), sim.var("_score"),
             sim.var("_lives"), sim.var("_target_x"),
             sim.var("_player_x"), sim.var("_player_y")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    goto_title(sim)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca (Q=baixo), come 12 pontos
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.5)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3)

    def goal12(s):
        return s.var("_shots_no") >= 12
    goal12.goals = dots_goals
    okj = drive(sim, DIRS_JOY, goal12)
    check("joystick comeu pontos (>=12)",
          okj and sim.var("_game_state") == 2
          and sim.var("_score") >= 120,
          "comidos=%d pts=%d vidas=%d"
          % (sim.var("_shots_no"), sim.var("_score"),
             sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    goto_title(sim)
    check("volta ao titulo (joystick)",
          sim.var("_game_state") == 0)

    # pilula: dirige ate uma pilula e confere o
    # temporizador de fantasmas assustados
    sim = Sim(); sim.run(3.0); tap(sim, "M"); sim.run(1.5)

    def goal_power(s):
        return s.var("_time_left") > 0 or s.var("_hits_no") > 0
    goal_power.goals = lambda s: {(1, 13), (14, 13),
                                  (1, 1), (14, 1)}
    okp = drive(sim, DIRS_KB, goal_power, max_iter=4000)
    check("pilula assusta fantasmas",
          okp and sim.var("_game_state") == 2,
          "tempo=%d comidos=%d pts=%d vidas=%d"
          % (sim.var("_time_left"), sim.var("_shots_no"),
             sim.var("_score"), sim.var("_lives")))

    # colisao: dirige direto a um fantasma (sem
    # pilula) ate perder uma vida
    sim = Sim(); sim.run(3.0); tap(sim, "M"); sim.run(1.5)

    def goal_death(s):
        return s.var("_deaths") >= 1
    goal_death.goals = lambda s: set(ghosts(s))
    # sem evitar perigo: perigo vazio forcado
    orig = danger_set
    globals()["danger_set"] = lambda s: set()
    okd = drive(sim, DIRS_KB, goal_death, max_iter=4000)
    globals()["danger_set"] = orig
    check("fantasma pega o comedor (perde vida)",
          okd and sim.var("_lives") <= 2,
          "mortes=%d vidas=%d estado=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_game_state")))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
