#!/usr/bin/env python3
"""Smoke test do SNAKEBITE num emulador Z80.

Troca declarada da sequencia 46: Chuckie Egg nao
tem edicao ZX81 confirmada; entra Snakebite
(Orwin, Cassette Four, 1982). Mesmo harness das
sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta $80 simulados,
IRQ 368 Hz, matriz digitada de verdade, mesmo
roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, A muda a velocidade, ajuda, inicio pelo
teclado (3 vidas, rodada 1, cobra de 16), cabeca
perseguindo, andar O/P/I/A, correr com M, piloto
BFS (so observa variaveis e aperta teclas, sem
pokes) mordendo o corpo ate limpar a rodada 1 e
chegar a rodada 2 (pedras), em maquina fresca
piloto suicida perseguindo a cabeca ate acabarem
as 3 vidas (fim de jogo), volta ao titulo e
joystick em maquina fresca (Q = baixo do
joystick 1, usado para descer)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "snakebite"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/snakebite-sg6-screen.ppm" if SG6 else
    "/tmp/snakebite-mono-screen.ppm" if MONO else
    "/tmp/snakebite-screen.ppm")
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
             "_round_no", "_games", "_player_x",
             "_player_y", "_lives", "_deaths",
             "_bites", "_eggs_got", "_rounds_done",
             "_snake_len", "_snake_x", "_snake_y",
             "_egg_x", "_egg_y", "_egg_alive",
             "_rock_count", "_rock_x", "_rock_y",
             "_speed_mode", "_end_reason", "_dashes",
             "_freeze_timer", "_freeze_kind",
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


def player(sim):
    return (sim.var("_player_x"), sim.var("_player_y"))


def wait_until(sim, cond, timeout=10.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def tap(sim, ch, sec=0.18):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec)


def tap_until(sim, ch, cond, timeout=3.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while t < timeout and not cond():
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] &= ~mask
    sim.run(0.2)
    return cond()


def var_at(sim, name, idx):
    addr = symbols[name] + 2 * idx
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def snake_cells(sim):
    n = sim.var("_snake_len")
    return [(var_at(sim, "_snake_x", i),
             var_at(sim, "_snake_y", i))
            for i in range(n)]


def rock_cells(sim):
    n = sim.var("_rock_count")
    return {(var_at(sim, "_rock_x", i),
             var_at(sim, "_rock_y", i))
            for i in range(n)}


DIRS = [("O", -1, 0), ("P", 1, 0), ("I", 0, -1),
        ("A", 0, 1)]


def bfs_step(sim, goals, blocked):
    """primeiro passo (tecla) do caminho mais curto
    ate qualquer goal, evitando blocked"""
    start = player(sim)
    if start in goals:
        return None
    prev = {start: None}
    queue = [start]
    found = None
    while queue and found is None:
        cur = queue.pop(0)
        for key, dx, dy in DIRS:
            nxt = (cur[0] + dx, cur[1] + dy)
            if nxt in prev:
                continue
            if not (0 <= nxt[0] < 20
                    and 0 <= nxt[1] < 16):
                continue
            if nxt in blocked and nxt not in goals:
                continue
            prev[nxt] = (cur, key)
            if nxt in goals:
                found = nxt
                break
            queue.append(nxt)
    if found is None:
        return None
    node = found
    key = None
    while prev[node] is not None:
        node, key = prev[node][0], prev[node][1]
        if node == start:
            return key
    return key


RETREAT = {"n": 0, "bites": 0}


def flee_key(sim, cells, rocks):
    head = cells[0]
    body = set(cells[1:])
    start = player(sim)
    prev = {start: None}
    queue = [(start, 0)]
    best, best_score = None, -999
    while queue:
        cur, depth = queue.pop(0)
        if depth > 0:
            d = abs(head[0] - cur[0]) \
                + abs(head[1] - cur[1])
            score = d * 2 - depth
            if cur[0] in (0, 19) or cur[1] in (0, 15):
                score -= 3
            if score > best_score:
                best, best_score = cur, score
        if depth >= 7:
            continue
        for key, dx, dy in DIRS:
            nxt = (cur[0] + dx, cur[1] + dy)
            if nxt in prev:
                continue
            if not (0 <= nxt[0] < 20
                    and 0 <= nxt[1] < 16):
                continue
            if nxt in rocks or nxt in body \
                    or nxt == head:
                continue
            prev[nxt] = (cur, key)
            queue.append((nxt, depth + 1))
    if best is None:
        return None
    node, key = best, None
    while prev[node] is not None:
        node, key = prev[node][0], prev[node][1]
        if node == start:
            return key
    return key


def pilot_step(sim, suicide=False):
    cells = snake_cells(sim)
    head = cells[0]
    body = set(cells[1:])
    rocks = rock_cells(sim)
    px, py = player(sim)
    dist_head = abs(head[0] - px) + abs(head[1] - py)
    if sim.var("_bites") != RETREAT["bites"]:
        RETREAT["bites"] = sim.var("_bites")
        RETREAT["n"] = 4
    if suicide:
        key = bfs_step(sim, {head}, rocks | body)
    elif dist_head <= 4 or RETREAT["n"] > 0:
        RETREAT["n"] = max(0, RETREAT["n"] - 1)
        key = flee_key(sim, cells, rocks)
    else:
        danger = {head}
        for _, dx, dy in DIRS:
            danger.add((head[0] + dx, head[1] + dy))
        goals = {c for c in cells[-5:]
                 if abs(c[0] - head[0])
                 + abs(c[1] - head[1]) >= 5}
        if not goals:
            goals = {c for c in cells[2:]
                     if abs(c[0] - head[0])
                     + abs(c[1] - head[1]) >= 5}
        goals -= danger
        key = bfs_step(sim, goals,
                       rocks | danger | {head})
        if key is None:
            key = flee_key(sim, cells, rocks)
    if key is None:
        sim.run(0.2)
        return
    dash = (not suicide) and dist_head <= 3
    if dash:
        set_key(sim, "M", True)
    set_key(sim, key, True)
    sim.run(0.14)
    set_key(sim, key, False)
    if dash:
        set_key(sim, "M", False)
    sim.run(0.02)


def pilot_until(sim, cond, steps=900, suicide=False):
    for _ in range(steps):
        if cond():
            return True
        if sim.var("_game_state") != 2:
            return cond()
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        pilot_step(sim, suicide)
    return cond()


check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sim.var("_speed_mode") == 2
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("A", 0.7); sim.run(0.5)
check("A muda a velocidade 2-3",
      sim.var("_speed_mode") == 3
      and sim.var("_game_state") == 0,
      "vel=%d" % sim.var("_speed_mode"))
sim.press("A", 0.7); sim.run(0.5)
sim.press("A", 0.7); sim.run(0.5)
check("A gira a velocidade de volta a 2",
      sim.var("_speed_mode") == 2,
      "vel=%d" % sim.var("_speed_mode"))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 vidas, rodada 1, cobra 16",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_round_no") == 1
      and sim.var("_snake_len") == 16
      and player(sim) == (2, 13)
      and sim.var("_control_joystick_mode") == 0,
      "cobra=%d jogador=%s"
      % (sim.var("_snake_len"), player(sim)))
wait_until(sim, lambda: sim.var("_freeze_timer") <= 35,
           10.0)
save_images(sim, PPM, PREVIEW)
wait_until(sim, lambda: sim.var("_freeze_timer") == 0,
           6.0)
sim.run(0.5)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
head0 = snake_cells(sim)[0]
ok = wait_until(
    sim, lambda: snake_cells(sim)[0] != head0, 10.0)
check("cabeca persegue (anda)", ok,
      "cabeca %s->%s" % (head0, snake_cells(sim)[0]))
tap_until(sim, "P", lambda: player(sim)[0] > 2)
check("P anda para a direita", player(sim)[0] > 2,
      "jogador=%s" % (player(sim),))
tap_until(sim, "O", lambda: player(sim)[0] <= 2)
check("O anda para a esquerda", player(sim)[0] <= 2,
      "jogador=%s" % (player(sim),))
tap_until(sim, "I", lambda: player(sim)[1] < 13)
check("I anda para cima", player(sim)[1] < 13,
      "jogador=%s" % (player(sim),))
tap_until(sim, "A", lambda: player(sim)[1] >= 13)
check("A anda para baixo", player(sim)[1] >= 13,
      "jogador=%s" % (player(sim),))
x0 = player(sim)[0]
set_key(sim, "M", True)
set_key(sim, "P", True)
sim.run(0.8)
set_key(sim, "M", False)
set_key(sim, "P", False)
sim.run(0.2)
check("M corre (dash) para a direita",
      player(sim)[0] > x0 and sim.var("_dashes") >= 1,
      "x %d->%d dashes=%d"
      % (x0, player(sim)[0], sim.var("_dashes")))
ok = pilot_until(sim, lambda: sim.var("_bites") >= 3,
                 steps=400)
check("piloto morde o corpo 3 vezes",
      ok and sim.var("_score") >= 150,
      "mordidas=%d pts=%d cobra=%d vidas=%d"
      % (sim.var("_bites"), sim.var("_score"),
         sim.var("_snake_len"), sim.var("_lives")))
ok = pilot_until(
    sim, lambda: sim.var("_round_no") == 2, steps=1600)
check("piloto come a cobra e limpa a rodada 1",
      ok and sim.var("_rounds_done") == 1
      and sim.var("_bites") >= 8,
      "rod=%d mordidas=%d pts=%d vidas=%d"
      % (sim.var("_round_no"), sim.var("_bites"),
         sim.var("_score"), sim.var("_lives")))
wait_until(sim, lambda: sim.var("_freeze_timer") == 0,
           6.0)
check("rodada 2: cobra maior e pedras",
      sim.var("_snake_len") == 18
      and sim.var("_rock_count") > 0
      and player(sim) == (2, 13),
      "cobra=%d pedras=%d jogador=%s"
      % (sim.var("_snake_len"), sim.var("_rock_count"),
         player(sim)))
check("sobreviveu ao roteiro",
      sim.var("_lives") >= 1
      and sim.var("_game_state") == 2,
      "vidas=%d pts=%d"
      % (sim.var("_lives"), sim.var("_score")))

hard = Sim()
hard.run(3.0)
hard.press("M", 0.7); hard.run(0.5)
check("maquina fresca comeca com 3 vidas",
      hard.var("_game_state") == 2
      and hard.var("_lives") == 3)
ok = pilot_until(
    hard, lambda: hard.var("_game_state") == 5,
    steps=900, suicide=True)
check("cabeca mata: fim de jogo sem vidas",
      ok and hard.var("_lives") <= 0
      and hard.var("_deaths") >= 3
      and hard.var("_end_reason") == 1,
      "estado=%d vidas=%d mortes=%d"
      % (hard.var("_game_state"), hard.var("_lives"),
         hard.var("_deaths")))
hard.run(2.0)
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and joy.var("_snake_len") == 16
      and player(joy) == (2, 13))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0,
           6.0)
tap_until(joy, "1", lambda: player(joy)[0] > 2)
check("joystick 1 anda para a direita",
      player(joy)[0] > 2,
      "jogador=%s" % (player(joy),))
tap_until(joy, "Y", lambda: player(joy)[0] <= 2)
check("joystick Y anda para a esquerda",
      player(joy)[0] <= 2,
      "jogador=%s" % (player(joy),))
tap_until(joy, "I", lambda: player(joy)[1] < 13)
check("joystick I anda para cima",
      player(joy)[1] < 13,
      "jogador=%s" % (player(joy),))
tap_until(joy, "Q", lambda: player(joy)[1] >= 13)
check("Q e o baixo do joystick 1 (desce)",
      player(joy)[1] >= 13,
      "jogador=%s" % (player(joy),))
x0 = player(joy)[0]
set_key(joy, "9", True)
set_key(joy, "1", True)
joy.run(0.8)
set_key(joy, "9", False)
set_key(joy, "1", False)
joy.run(0.2)
check("fogo do joystick corre (dash)",
      player(joy)[0] > x0 and joy.var("_dashes") >= 1,
      "x %d->%d dashes=%d"
      % (x0, player(joy)[0], joy.var("_dashes")))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
