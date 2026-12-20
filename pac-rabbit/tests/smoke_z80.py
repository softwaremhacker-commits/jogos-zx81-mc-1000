#!/usr/bin/env python3
"""Smoke PAC RABBIT (substituto de Golden Axe, sem edicao ZX81 confirmada). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes (navegacao BFS na matriz)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pac-rabbit"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pac-rabbit-sg6-screen.ppm" if SG6 else
    "/tmp/pac-rabbit-mono-screen.ppm" if MONO else
    "/tmp/pac-rabbit-screen.ppm")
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
             "_rabbit_x", "_rabbit_y",
             "_carrots_left", "_carrots_eaten",
             "_magic_eaten", "_hunters_eaten",
             "_tunnels_used", "_captures",
             "_mazes_done", "_pauses", "_paused",
             "_frightened", "_maze_no",
             "_hunter_x", "_hunter_y",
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


def tap(sim, ch, sec=0.25):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.4)


def quick(sim, ch):
    """Toque curto na matriz (sem pokes)."""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.5)
    sim.pressed[line] &= ~mask
    sim.run(0.8)


# teclado: O/K/A/L + M ; joystick: I/Q/Y/1 + fogo 9
# (Q e o baixo do joystick 1)
KB = {"up": "O", "down": "K", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


MAP = ["################", "#..............#",
       "#.##..##..##...#", "................",
       "#..##..##..##..#", ".......##.......",
       "#..##..##..##..#", "................",
       "#.##..##..##...#", "#..............#",
       "################"]
MAGIC = [(1, 1), (14, 1), (1, 9), (14, 9)]
CARROTS = [(x, y) for y, r in enumerate(MAP)
           for x, c in enumerate(r) if c == "."]
DIRKEY = {(0, -1): "up", (0, 1): "down",
          (-1, 0): "left", (1, 0): "right"}


def rabbit(sim):
    return (sim.var("_rabbit_x"), sim.var("_rabbit_y"))


def hunters(sim):
    return [(arr(sim, "_hunter_x", i),
             arr(sim, "_hunter_y", i))
            for i in range(4)]


def bfs(sim, targets, avoid=True):
    start = rabbit(sim)
    blocked = set(hunters(sim)) if avoid else set()
    if sim.var("_frightened") > 0:
        blocked = set()
    prev = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        if (x, y) in targets and (x, y) != start:
            path = []
            while prev[(x, y)] is not None:
                px, py = prev[(x, y)]
                dx, dy = x - px, y - py
                if dx > 1:
                    dx = -1
                elif dx < -1:
                    dx = 1
                path.append((dx, dy))
                x, y = px, py
            return list(reversed(path))
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if ny in (3, 5, 7):
                nx %= 16
            if not (0 <= nx < 16 and 0 <= ny < 11):
                continue
            if (nx, ny) in prev or (nx, ny) in blocked:
                continue
            if MAP[ny][nx] == "#":
                continue
            prev[(nx, ny)] = (x, y)
            queue.append((nx, ny))
    return None


def step_dir(sim, keys, d):
    """Segura a direcao ate o coelho mudar de celula."""
    start = rabbit(sim)
    line, mask = KEY_POS[keys[DIRKEY[d]]]
    sim.pressed[line] |= mask
    for _ in range(60):
        sim.run(0.05)
        if rabbit(sim) != start:
            break
        if sim.var("_game_state") != 2:
            break
    sim.pressed[line] &= ~mask
    sim.run(0.03)
    return rabbit(sim) != start


def navigate(sim, keys, targets, max_steps=600,
             stop=None, avoid=True):
    for _ in range(max_steps):
        if sim.var("_game_state") != 2:
            return False
        if stop is not None and stop():
            return True
        path = bfs(sim, targets, avoid=avoid)
        if not path:
            sim.run(0.6)
            continue
        step_dir(sim, keys, path[0])
    return stop() if stop is not None else False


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
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    check("A gira velocidade 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.6)
    sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M")
    sim.run(3.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("estado inicial do labirinto",
          rabbit(sim) == (8, 9)
          and sim.var("_lives") == 10
          and sim.var("_carrots_left") > 80
          and sim.var("_maze_no") == 0,
          "coelho=%s vidas=%d cenouras=%d"
          % (rabbit(sim), sim.var("_lives"),
             sim.var("_carrots_left")))
    save_images(sim, PPM, PREVIEW)

    # cenoura magica inverte os cacadores
    ok = navigate(sim, KB, MAGIC, max_steps=300,
                  stop=lambda: sim.var("_magic_eaten") >= 1)
    check("cenoura magica inverte cacadores",
          ok and sim.var("_frightened") > 0,
          "magias=%d medo=%d coelho=%s"
          % (sim.var("_magic_eaten"),
             sim.var("_frightened"), rabbit(sim)))

    # comer um cacador assustado (+10); se o medo
    # acabar, buscar outra magica e tentar de novo
    for _try in range(4):
        if sim.var("_hunters_eaten") >= 1:
            break
        if sim.var("_frightened") <= 60:
            navigate(sim, KB, MAGIC, max_steps=300,
                     stop=lambda:
                     sim.var("_frightened") > 60)
        for _step in range(120):
            if sim.var("_hunters_eaten") >= 1:
                break
            if sim.var("_frightened") <= 20:
                break
            path = bfs(sim, hunters(sim), avoid=False)
            if not path:
                sim.run(0.4)
                continue
            step_dir(sim, KB, path[0])
    check("come cacador assustado (+10)",
          sim.var("_hunters_eaten") >= 1,
          "comidos=%d pontos=%d"
          % (sim.var("_hunters_eaten"), sim.var("_score")))

    # tunel lateral: ir a (1,5) e sair pelo outro lado
    navigate(sim, KB, [(1, 5)], max_steps=300,
             stop=lambda: rabbit(sim) == (1, 5))
    step_dir(sim, KB, (-1, 0))
    step_dir(sim, KB, (-1, 0))
    check("tunel leva ao outro lado",
          sim.var("_tunnels_used") >= 1
          and rabbit(sim)[0] >= 14,
          "tuneis=%d coelho=%s"
          % (sim.var("_tunnels_used"), rabbit(sim)))

    # fogo pausa e retoma
    tap(sim, KB["fire"], sec=0.4)
    sim.run(1.0)
    paused_ok = sim.var("_paused") == 1
    tap(sim, KB["fire"], sec=0.4)
    sim.run(1.0)
    check("fogo pausa e retoma",
          paused_ok and sim.var("_paused") == 0
          and sim.var("_pauses") >= 1,
          "pausas=%d" % sim.var("_pauses"))

    # limpar o labirinto comendo todas as cenouras
    visited = set()

    def remaining():
        return [c for c in CARROTS + MAGIC
                if c not in visited]

    ok = False
    for _ in range(900):
        if sim.var("_mazes_done") >= 1:
            ok = True
            break
        if sim.var("_game_state") != 2:
            break
        visited.add(rabbit(sim))
        path = bfs(sim, remaining())
        if not path:
            # cenouras restantes podem ja ter sido
            # comidas no caminho; tenta sem evitar
            path = bfs(sim, remaining(), avoid=False)
            if not path:
                sim.run(0.6)
                continue
        step_dir(sim, KB, path[0])
        visited.add(rabbit(sim))
    check("limpa o labirinto e avanca",
          ok and sim.var("_mazes_done") >= 1
          and sim.var("_round_no") == 2
          and sim.var("_maze_no") == 1,
          "limpos=%d rodada=%d cenouras=%d vidas=%d "
          "pontos=%d comidas=%d"
          % (sim.var("_mazes_done"), sim.var("_round_no"),
             sim.var("_carrots_left"), sim.var("_lives"),
             sim.var("_score"), sim.var("_carrots_eaten")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))

    # maquina fresca: parado, cacadores pegam ate acabar
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    min_lives = 10
    for _ in range(120):
        sim.run(3.0)
        min_lives = min(min_lives, sim.var("_lives"))
        if sim.var("_game_state") == 5:
            break
    check("parado perde as 10 vidas e acaba",
          min_lives < 10 and sim.var("_game_state") == 5
          and sim.var("_captures") >= 10,
          "min_vidas=%d estado=%d capturas=%d"
          % (min_lives, sim.var("_game_state"),
             sim.var("_captures")))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.6)
        sim.run(1.0)
    check("fim de jogo volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: joystick (1/I/Q/Y + fogo pausa)
    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(3.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    p0 = rabbit(sim)
    step_dir(sim, JOY, (1, 0))
    p1 = rabbit(sim)
    step_dir(sim, JOY, (0, -1))
    p2 = rabbit(sim)
    step_dir(sim, JOY, (0, 1))
    p3 = rabbit(sim)
    step_dir(sim, JOY, (-1, 0))
    p4 = rabbit(sim)
    check("joystick move o coelho (1/I/Q/Y)",
          p1[0] > p0[0] and p2[1] < p1[1]
          and p3[1] > p2[1] and p4[0] < p3[0],
          "%s -> %s -> %s -> %s -> %s"
          % (p0, p1, p2, p3, p4))
    tap(sim, JOY["fire"], sec=0.4)
    sim.run(1.0)
    check("fogo do joystick pausa",
          sim.var("_pauses") >= 1
          and sim.var("_paused") == 1,
          "pausas=%d" % sim.var("_pauses"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
