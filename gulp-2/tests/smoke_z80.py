#!/usr/bin/env python3
"""Smoke GULP 2 (substituto de R.E.P.O., sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, move O/P/A/Z, freio M, limpa o labirinto por BFS evitando fantasmas ate nivel 2, fruta, fim sem pokes, limpeza pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "gulp-2"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gulp-2-sg6-screen.ppm" if SG6 else
    "/tmp/gulp-2-mono-screen.ppm" if MONO else
    "/tmp/gulp-2-screen.ppm")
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
             "_control_joystick_mode", "_players_mode",
             "_timer_no", "_cross_no", "_exit_open",
             "_phase_no", "_kills_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player", "_exit_x", "_exit_y",
             "_treasure_left", "_facing_no", "_guard_no",
             "_reveal_no", "_lamp_left",
             "_target_y", "_guard_x", "_guard_y",
             "_guard_state", "_treasure_x", "_treasure_y",
             "_treasure_state", "_visited_bits",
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


def wait_state(sim, want, max_sec=90):
    t = 0.0
    while sim.var("_game_state") != want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var("_game_state") == want


def tap_until(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        tap(sim, ch)
        sim.run(0.8)
    return sim.var("_game_state") == want


def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def base_wall(cx, cy):
    if cx <= 0 or cx >= 15 or cy <= 0 or cy >= 10:
        return True
    if cy == 2 and 3 <= cx <= 4:
        return True
    if cy == 2 and 7 <= cx <= 8:
        return True
    if cy == 2 and 11 <= cx <= 12:
        return True
    if cy == 4 and cx == 2:
        return True
    if cy == 4 and 5 <= cx <= 6:
        return True
    if cy == 4 and 9 <= cx <= 10:
        return True
    if cy == 4 and cx == 13:
        return True
    if cy == 5 and 7 <= cx <= 8:
        return True
    if cy == 6 and cx == 2:
        return True
    if cy == 6 and 5 <= cx <= 6:
        return True
    if cy == 6 and 9 <= cx <= 10:
        return True
    if cy == 6 and cx == 13:
        return True
    if cy == 8 and 3 <= cx <= 4:
        return True
    if cy == 8 and 7 <= cx <= 8:
        return True
    if cy == 8 and 11 <= cx <= 12:
        return True
    return False


def wall(sim, cx, cy):
    layout = (sim.var("_level_no") - 1) % 3
    if layout == 1:
        return base_wall(15 - cx, cy)
    if layout == 2:
        return base_wall(cx, 10 - cy)
    return base_wall(cx, cy)


def dot(sim, cx, cy):
    i = cy * 16 + cx
    return (sim.byte("_visited_bits", i >> 3)
            >> (i & 7)) & 1


def bfs_path(sim, avoid=True):
    """Dijkstra ate o ponto restante mais
    perto (ou a fruta ativa), com custo
    alto perto dos fantasmas."""
    import heapq
    start = (sim.var("_cell_x"), sim.var("_cell_y"))
    ghosts = []
    if avoid:
        for i in range(4):
            if arr(sim, "_guard_state", i):
                ghosts.append((arr(sim, "_guard_x", i),
                               arr(sim, "_guard_y", i)))

    def penalty(c):
        pen = 0
        for gx, gy in ghosts:
            d = abs(c[0] - gx) + abs(c[1] - gy)
            if d == 0:
                pen += 10000
            elif d == 1:
                pen += 400
            elif d == 2:
                pen += 60
            elif d == 3:
                pen += 8
        return pen

    fruit = None
    if sim.var("_exit_open"):
        fruit = (sim.var("_exit_x"),
                 sim.var("_exit_y"))
    dist = {start: 0}
    prev = {start: None}
    pq = [(0, start)]
    best = None
    while pq:
        du, c = heapq.heappop(pq)
        if du != dist.get(c):
            continue
        if c != start and (dot(sim, *c)
                           or c == fruit):
            best = c
            break
        for d in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (c[0] + d[0], c[1] + d[1])
            if wall(sim, *n):
                continue
            nd = du + 1 + penalty(n)
            if nd < dist.get(n, 10 ** 9):
                dist[n] = nd
                prev[n] = c
                heapq.heappush(pq, (nd, n))
    if best is None:
        return []
    path = []
    c = best
    while c:
        path.append(c)
        c = prev[c]
    return path[::-1]


def move_one(sim, ch):
    """Segura a direcao ate trocar de celula."""
    start = (sim.var("_cell_x"), sim.var("_cell_y"))
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(80):
        sim.run(0.05)
        if sim.var("_game_state") != 2:
            break
        if (sim.var("_cell_x"),
                sim.var("_cell_y")) != start:
            break
    sim.pressed[line] &= ~mask
    return (sim.var("_cell_x"), sim.var("_cell_y"))


def hunt(sim, keys, stats):
    """Limpa o labirinto guiado por BFS,
    sem pokes; morte mantem os pontos."""
    left, right, up, down, fire = keys
    waits = 0
    for _ in range(900):
        if sim.var("_level_no") >= 2:
            return True
        if sim.var("_game_state") != 2:
            if not wait_state(sim, 2, max_sec=20):
                return False
            continue
        stats["enemy"] = max(stats["enemy"],
                             sim.var("_enemy_no"))
        if sim.var("_exit_open") \
                or sim.var("_hits_no") >= 1:
            stats["fruit"] = 1
        path = bfs_path(sim, avoid=True)
        if len(path) < 2:
            waits += 1
            if waits > 12:
                path = bfs_path(sim, avoid=False)
                waits = 0
            if len(path) < 2:
                tap(sim, fire)      # freia e espera
                sim.run(0.8)
                continue
        else:
            waits = 0
        start = (sim.var("_cell_x"),
                 sim.var("_cell_y"))
        nx, ny = path[1]
        if nx < start[0]:
            move_one(sim, left)
        elif nx > start[0]:
            move_one(sim, right)
        elif ny < start[1]:
            move_one(sim, up)
        else:
            move_one(sim, down)
    return sim.var("_level_no") >= 2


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
    tap(sim, "A"); sim.run(0.6); s3 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6); s1 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6)
    check("A gira nivel 2-3-1-2",
          s3 == 3 and s1 == 1 and sim.var("_skill_mode") == 2,
          "%d %d %d" % (s3, s1, sim.var("_skill_mode")))
    tap(sim, "2"); sim.run(0.6); p2 = sim.var("_players_mode")
    tap(sim, "2"); sim.run(0.6)
    check("2 alterna jogadores 1-2-1",
          p2 == 2 and sim.var("_players_mode") == 1,
          "%d %d" % (p2, sim.var("_players_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_quota_no") == 100
          and sim.var("_treasure_left") == 100
          and sim.var("_time_left") > 0,
          "vidas=%d tempo=%d pontos=%d celula=%d,%d"
          % (sim.var("_lives"), sim.var("_time_left"),
             sim.var("_treasure_left"), sim.var("_cell_x"),
             sim.var("_cell_y")))
    c1 = move_one(sim, "O")
    c2 = move_one(sim, "O")
    c3 = move_one(sim, "A")
    c4 = move_one(sim, "Z")
    check("teclado O/O/A/Z anda no labirinto",
          c1 == (6, 9) and c2 == (5, 9)
          and c3 == (5, 8) and c4 == (5, 9),
          "%s %s %s %s" % (c1, c2, c3, c4))
    c5 = move_one(sim, "P")
    tap(sim, "M")                   # freio
    before = (sim.var("_cell_x"), sim.var("_cell_y"))
    sim.run(1.6)
    after = (sim.var("_cell_x"), sim.var("_cell_y"))
    check("teclado direita (P) e freio (M)",
          c5 == (6, 9) and before == after
          and sim.var("_shots_no") >= 1,
          "celula=%s freios=%d"
          % (after, sim.var("_shots_no")))
    stats = {"enemy": 0, "fruit": 0}
    ok_hunt = hunt(sim, ("O", "P", "A", "Z", "M"), stats)
    check("labirinto limpo (teclado)",
          ok_hunt and sim.var("_cross_no") >= 1
          and sim.var("_level_no") == 2
          and sim.var("_score") >= 1000,
          "limpos=%d pts=%d mortes=%d nivel=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no")))
    check("fruta bonus apareceu",
          stats["fruit"] == 1
          or sim.var("_hits_no") >= 1,
          "frutas=%d" % sim.var("_hits_no"))
    check("fantasmas apareceram", stats["enemy"] >= 2,
          "max=%d" % stats["enemy"])
    sim.run(2.0)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_end = wait_state(sim, 5, max_sec=400)
    check("fim de jogo sem pokes",
          ok_end and sim.var("_deaths") >= 3
          and sim.var("_lives") == 0
          and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 1000,
          "mortes=%d vidas=%d nivel=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_level_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca e freia,
    # Y/1 movem, I sobe, Q desce (Q=baixo)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_treasure_left") == 100)
    c1 = move_one(sim, "Y")
    c2 = move_one(sim, "Y")
    c3 = move_one(sim, "I")
    c4 = move_one(sim, "Q")
    check("joystick Y/Y/I/Q=baixo anda",
          c1 == (6, 9) and c2 == (5, 9)
          and c3 == (5, 8) and c4 == (5, 9),
          "%s %s %s %s" % (c1, c2, c3, c4))
    c5 = move_one(sim, "1")
    check("joystick direita (1)", c5 == (6, 9),
          "celula=%s" % (c5,))
    stats = {"enemy": 0, "fruit": 0}
    ok_hunt = hunt(sim, ("Y", "1", "I", "Q", "9"), stats)
    check("labirinto limpo pelo joystick (Q=baixo)",
          ok_hunt and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 1000
          and sim.var("_level_no") == 2,
          "limpos=%d pts=%d mortes=%d nivel=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "T"); sim.run(1.0)
    check("T volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
