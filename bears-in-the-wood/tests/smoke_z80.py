#!/usr/bin/env python3
"""Smoke BEARS IN THE WOOD (substituto de Final Fight, sem edicao ZX81 confirmada). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes (navegacao BFS na matriz)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bears-in-the-wood"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bears-in-the-wood-sg6-screen.ppm" if SG6 else
    "/tmp/bears-in-the-wood-mono-screen.ppm" if MONO else
    "/tmp/bears-in-the-wood-screen.ppm")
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
             "_phase", "_bear_x", "_bear_y",
             "_cubs_alive", "_cubs_saved", "_honey",
             "_honey_need", "_pots_filled", "_mauled",
             "_time_left", "_hunters_active",
             "_charge_timer", "_end_reason",
             "_rounds_done", "_doors_opened",
             "_charges", "_hunter_x", "_hunter_y",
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


MAP = ["################", "#....#.....H...#",
       "#.##.#.###.###.#", "#.#..H.#...#...#",
       "#.#.####.#.#H#.#", "#...H....#.....C",
       "#.####.#.#####.#", "#....#.#..H..#.#",
       "#.##.#.#####.#H#", "#H...#.......#.#",
       "################"]
HIVES = [(x, y) for y, r in enumerate(MAP)
         for x, c in enumerate(r) if c == "H"]


def bear(sim):
    return (sim.var("_bear_x"), sim.var("_bear_y"))


def hunters(sim):
    return [(arr(sim, "_hunter_x", i),
             arr(sim, "_hunter_y", i))
            for i in range(sim.var("_hunters_active"))]


def bfs(sim, targets, allow_cave=False):
    start = bear(sim)
    blocked = set(hunters(sim))
    prev = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        if (x, y) in targets and (x, y) != start:
            path = []
            while prev[(x, y)] is not None:
                px, py = prev[(x, y)]
                path.append((x - px, y - py))
                x, y = px, py
            return list(reversed(path))
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < 16 and 0 <= ny < 11):
                continue
            if (nx, ny) in prev or (nx, ny) in blocked:
                continue
            c = MAP[ny][nx]
            if c == "#":
                continue
            if c == "C" and not allow_cave:
                continue
            prev[(nx, ny)] = (x, y)
            queue.append((nx, ny))
    return None


def hold(sim, ch, sec=0.28):
    if SG6:
        sec *= 2.5     # desenho SG6 e mais lento por frame
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(0.12)


DIRKEY = {(0, -1): "up", (0, 1): "down",
          (-1, 0): "left", (1, 0): "right"}


def maybe_charge(sim, keys):
    bx, by = bear(sim)
    for hx, hy in hunters(sim):
        if abs(hx - bx) + abs(hy - by) <= 2:
            tap(sim, keys["fire"], sec=0.3)
            return True
    return False


def navigate(sim, keys, targets, allow_cave=False,
             max_steps=220, stop=None):
    taken = set()
    for _ in range(max_steps):
        if sim.var("_game_state") != 2:
            return False
        if stop is not None and stop():
            return True
        if sim.var("_phase") != 0:
            return True
        maybe_charge(sim, keys)
        live = [t for t in targets if t not in taken]
        path = bfs(sim, live, allow_cave)
        if not path:
            # alvo pode ter sido recolhido no caminho
            taken.update(t for t in targets
                          if bear(sim) == t)
            path = bfs(sim, targets, allow_cave)
            if not path:
                sim.run(1.0)   # cacador sai do caminho
                continue
        hold(sim, keys[DIRKEY[path[0]]])
        if bear(sim) in targets:
            taken.add(bear(sim))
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
    check("A gira nivel 1-2-3-1",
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
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_phase") == 0)
    check("estado inicial da floresta",
          bear(sim) == (2, 5)
          and sim.var("_cubs_alive") == 3
          and sim.var("_honey") == 0
          and sim.var("_honey_need") == 6
          and sim.var("_hunters_active") == 2
          and sim.var("_lives") == 3
          and sim.var("_time_left") > 60,
          "ursa=%s filhotes=%d cacadores=%d tempo=%d"
          % (bear(sim), sim.var("_cubs_alive"),
             sim.var("_hunters_active"),
             sim.var("_time_left")))

    save_images(sim, PPM, PREVIEW)
    # caverna bloqueada sem mel: ir ate a boca nao entra
    ok = navigate(sim, KB, [(14, 5)], max_steps=420,
                  stop=lambda: bear(sim) == (14, 5))
    hold(sim, KB["right"], sec=0.6)
    check("caverna exige mel",
          ok and sim.var("_phase") == 0
          and sim.var("_honey") < 6,
          "ursa=%s mel=%d fase=%d"
          % (bear(sim), sim.var("_honey"),
             sim.var("_phase")))

    # recolher 6 de mel fugindo/carregando nos cacadores
    preview_done = [False]

    def honey_done():
        if sim.var("_honey") >= 1:
            preview_done[0] = True
        return sim.var("_honey") >= 6

    ok = navigate(sim, KB, HIVES, max_steps=300,
                  stop=honey_done)
    check("recolhe 6 de mel nas colmeias",
          ok and sim.var("_honey") >= 6
          and sim.var("_cubs_alive") >= 1,
          "mel=%d filhotes=%d vidas=%d ursa=%s "
          "cacadores=%s cargas=%d atacados=%d"
          % (sim.var("_honey"), sim.var("_cubs_alive"),
             sim.var("_lives"), bear(sim), hunters(sim),
             sim.var("_charges"), sim.var("_mauled")))
    if not preview_done[0]:
        save_images(sim, PPM, PREVIEW)

    ok = navigate(sim, KB, [(15, 5)], allow_cave=True,
                  max_steps=420,
                  stop=lambda: sim.var("_phase") == 1)
    check("entra na caverna com filhotes",
          ok and sim.var("_phase") == 1
          and sim.var("_cubs_saved") >= 1
          and sim.var("_cubs_saved")
          == sim.var("_cubs_alive"),
          "fase=%d salvos=%d pontos=%d"
          % (sim.var("_phase"), sim.var("_cubs_saved"),
             sim.var("_score")))
    saved = sim.var("_cubs_saved")
    for _ in range(12):
        if sim.var("_phase") == 2:
            break
        tap(sim, KB["fire"], sec=0.4)
        sim.run(0.8)
    check("enche os 6 potes de mel",
          sim.var("_pots_filled") == 6
          and sim.var("_honey") == 0
          and sim.var("_phase") == 2,
          "potes=%d mel=%d fase=%d"
          % (sim.var("_pots_filled"), sim.var("_honey"),
             sim.var("_phase")))
    for _ in range(6):
        if sim.var("_round_no") == 2:
            break
        tap(sim, KB["fire"], sec=0.4)
        sim.run(1.0)
    check("porta dos fundos: filhote extra e rodada 2",
          sim.var("_doors_opened") == 1
          and sim.var("_rounds_done") == 1
          and sim.var("_round_no") == 2
          and sim.var("_phase") == 0
          and sim.var("_honey") == 0
          and sim.var("_cubs_alive")
          == min(5, saved + 1),
          "rodada=%d filhotes=%d salvos=%d pontos=%d"
          % (sim.var("_round_no"), sim.var("_cubs_alive"),
             saved, sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))

    # maquina fresca: parada, cacadores pegam filhotes
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    min_cubs = 3
    for _ in range(60):
        sim.run(3.0)
        min_cubs = min(min_cubs, sim.var("_cubs_alive"))
        if sim.var("_game_state") == 5:
            break
    check("parada perde filhotes e o jogo acaba",
          min_cubs < 3 and sim.var("_game_state") == 5,
          "min_filhotes=%d estado=%d motivo=%d vidas=%d"
          % (min_cubs, sim.var("_game_state"),
             sim.var("_end_reason"), sim.var("_lives")))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.6)
        sim.run(1.0)
    check("fim de jogo volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: joystick (1 direita, I sobe,
    # Q desce, Y esquerda, fogo carrega)
    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(3.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    def move_until(key, axis, delta):
        start = bear(sim)[axis]
        for _ in range(8):
            hold(sim, key, sec=0.12)
            if (bear(sim)[axis] - start) * delta > 0:
                break
        return bear(sim)

    p1 = move_until(JOY["right"], 0, 1)
    p2 = move_until(JOY["up"], 1, -1)
    p3 = move_until(JOY["down"], 1, 1)
    p4 = move_until(JOY["left"], 0, -1)
    check("joystick move a ursa (1/I/Q/Y)",
          p1[0] > 2 and p2[1] < p1[1]
          and p3[1] > p2[1] and p4[0] < p3[0],
          "%s -> %s -> %s -> %s" % (p1, p2, p3, p4))
    tap(sim, JOY["fire"], sec=0.4)
    sim.run(1.0)
    check("fogo do joystick carrega",
          sim.var("_charges") >= 1,
          "cargas=%d" % sim.var("_charges"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
