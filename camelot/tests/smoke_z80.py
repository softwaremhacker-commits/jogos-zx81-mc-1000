#!/usr/bin/env python3
"""Smoke test do CAMELOT num emulador Z80.

Troca declarada da sequencia 47: Knight Lore nao
tem edicao ZX81 confirmada; entra Camelot (CCS,
1983). Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD),
AY e porta $80 simulados, IRQ 368 Hz, matriz
digitada de verdade, mesmo roteiro nas tres
versoes (CG6, RG6, SG6 pelo datasheet; EMU1000
nao renderiza SG6). Roteiro: titulo, A gira a
habilidade 1-2-3-1, ajuda, inicio pelo teclado
(10 guerreiros, 50 de ouro, 10 de comida, 0 de 7
itens), andar O/P/I/A, espada com M, inimigos
andando, piloto BFS (so observa variaveis e aperta
teclas, sem pokes) coletando os 7 itens pelo mapa
e voltando ao castelo (coroacao, rodada 2), em
maquina fresca piloto suicida perseguindo inimigos
ate acabarem as 3 vidas (fim de jogo), volta ao
titulo e joystick em maquina fresca (Q = baixo do
joystick 1, usado para descer; fogo = espada)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "camelot"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/camelot-sg6-screen.ppm" if SG6 else
    "/tmp/camelot-mono-screen.ppm" if MONO else
    "/tmp/camelot-screen.ppm")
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
             "_warriors", "_gold", "_food",
             "_items", "_items_total", "_relics_got",
             "_battles", "_buys", "_steps",
             "_sword_swings", "_skill_mode",
             "_end_reason", "_rounds_done",
             "_enemy_count", "_enemy_x", "_enemy_y",
             "_enemy_type", "_enemy_alive",
             "_relic_x", "_relic_y", "_relic_alive",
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


MAP = [
    "..FF....MM....FF.C..",
    ".FFFF..MMMM..FF.R...",
    "R.FF....MM...V..FF..",
    "....LL......FF......",
    ".V..LLLL..MM....R...",
    ".....LL...MM..FF....",
    "..FF..R...MM........",
    "....FF..V.....LL....",
    ".R....FF......LLL...",
    "....MM....FF...L....",
    "..MMMM..FF......V...",
    "....MM......FF..R...",
    ".FF.....LL......FF..",
    "...V....LLLL........",
    ".....FF....MM...V...",
    ".S......FF..MM...R..",
]
BLOCKED = {(x, y) for y, row in enumerate(MAP)
           for x, c in enumerate(row) if c in "ML"}
CASTLE = (17, 0)
DIRS = [("O", -1, 0), ("P", 1, 0), ("I", 0, -1),
        ("A", 0, 1)]


def enemies(sim):
    out = []
    for i in range(sim.var("_enemy_count")):
        if var_at(sim, "_enemy_alive", i):
            out.append((var_at(sim, "_enemy_x", i),
                        var_at(sim, "_enemy_y", i)))
    return out


def relics(sim):
    out = []
    for i in range(7):
        if var_at(sim, "_relic_alive", i):
            out.append((var_at(sim, "_relic_x", i),
                        var_at(sim, "_relic_y", i)))
    return out


def bfs_step(sim, goals, blocked):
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
    node, key = found, None
    while prev[node] is not None:
        node, key = prev[node][0], prev[node][1]
        if node == start:
            return key
    return key


def pilot_step(sim, suicide=False):
    ens = enemies(sim)
    if suicide:
        goals = set(ens)
        blocked = set(BLOCKED)
    elif sim.var("_items") >= sim.var("_items_total"):
        goals = {CASTLE}
        danger = set(ens)
        for ex, ey in ens:
            for _, dx, dy in DIRS:
                danger.add((ex + dx, ey + dy))
        blocked = BLOCKED | danger
    else:
        goals = set(relics(sim))
        danger = set(ens)
        for ex, ey in ens:
            for _, dx, dy in DIRS:
                danger.add((ex + dx, ey + dy))
        blocked = BLOCKED | danger
    key = bfs_step(sim, goals, blocked)
    if key is None and not suicide:
        key = bfs_step(sim, goals,
                       BLOCKED | set(ens))
    if key is None:
        key = bfs_step(sim, goals, set(BLOCKED))
    if key is None:
        sim.run(0.2)
        return
    set_key(sim, key, True)
    sim.run(0.14)
    set_key(sim, key, False)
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
      and sim.var("_skill_mode") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("A", 0.7); sim.run(0.5)
check("A muda a habilidade 1-2",
      sim.var("_skill_mode") == 2
      and sim.var("_game_state") == 0,
      "hab=%d" % sim.var("_skill_mode"))
sim.press("A", 0.7); sim.run(0.5)
sim.press("A", 0.7); sim.run(0.5)
check("A gira a habilidade de volta a 1",
      sim.var("_skill_mode") == 1,
      "hab=%d" % sim.var("_skill_mode"))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 10 guerreiros, 50 ouro, "
      "10 comida, 0 de 7 itens",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_round_no") == 1
      and sim.var("_warriors") == 10
      and sim.var("_gold") == 50
      and sim.var("_food") == 10
      and sim.var("_items") == 0
      and sim.var("_items_total") == 7
      and player(sim) == (1, 15)
      and sim.var("_control_joystick_mode") == 0,
      "guer=%d ouro=%d comida=%d jogador=%s"
      % (sim.var("_warriors"), sim.var("_gold"),
         sim.var("_food"), player(sim)))
wait_until(sim, lambda: sim.var("_freeze_timer") <= 35,
           10.0)
save_images(sim, PPM, PREVIEW)
wait_until(sim, lambda: sim.var("_freeze_timer") == 0,
           6.0)
sim.run(0.5)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
ens0 = enemies(sim)
ok = wait_until(sim, lambda: enemies(sim) != ens0, 10.0)
check("inimigos andam pelo mapa", ok,
      "%s -> %s" % (ens0, enemies(sim)))
tap_until(sim, "P", lambda: player(sim)[0] > 1)
check("P anda para a direita", player(sim)[0] > 1,
      "jogador=%s" % (player(sim),))
tap_until(sim, "O", lambda: player(sim)[0] <= 1)
check("O anda para a esquerda", player(sim)[0] <= 1,
      "jogador=%s" % (player(sim),))
tap_until(sim, "I", lambda: player(sim)[1] < 15)
check("I anda para cima", player(sim)[1] < 15,
      "jogador=%s" % (player(sim),))
tap_until(sim, "A", lambda: player(sim)[1] >= 15)
check("A anda para baixo", player(sim)[1] >= 15,
      "jogador=%s" % (player(sim),))
set_key(sim, "M", True)
sim.run(0.4)
set_key(sim, "M", False)
sim.run(0.2)
check("M golpeia com a espada",
      sim.var("_sword_swings") >= 1,
      "golpes=%d" % sim.var("_sword_swings"))
ok = pilot_until(sim, lambda: sim.var("_items") >= 3,
                 steps=900)
check("piloto acha 3 itens pelo mapa",
      ok and sim.var("_score") >= 750,
      "itens=%d pts=%d comida=%d guer=%d vidas=%d"
      % (sim.var("_items"), sim.var("_score"),
         sim.var("_food"), sim.var("_warriors"),
         sim.var("_lives")))
ok = pilot_until(
    sim, lambda: sim.var("_round_no") == 2, steps=2400)
check("piloto acha os 7 itens e e coroado",
      ok and sim.var("_rounds_done") == 1
      and sim.var("_relics_got") >= 7,
      "rod=%d itens=%d pts=%d batalhas=%d compras=%d "
      "passos=%d vidas=%d"
      % (sim.var("_round_no"), sim.var("_relics_got"),
         sim.var("_score"), sim.var("_battles"),
         sim.var("_buys"), sim.var("_steps"),
         sim.var("_lives")))
wait_until(sim, lambda: player(sim) == (1, 15)
           and sim.var("_items") == 0, 6.0)
wait_until(sim, lambda: sim.var("_freeze_timer") == 0,
           6.0)
check("rodada 2: comitiva e itens refeitos",
      sim.var("_warriors") == 10
      and sim.var("_gold") == 50
      and sim.var("_food") == 10
      and sim.var("_items") == 0
      and len(relics(sim)) == 7
      and player(sim) == (1, 15),
      "rod=%d freeze=%d/%d hab=%d guer=%d comida=%d "
      "jogador=%s"
      % (sim.var("_round_no"), sim.var("_freeze_timer"),
         sim.var("_freeze_kind"), sim.var("_skill_mode"),
         sim.var("_warriors"), sim.var("_food"),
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
    steps=3000, suicide=True)
check("batalhas e fome matam: fim de jogo",
      ok and hard.var("_lives") <= 0
      and hard.var("_deaths") >= 3
      and hard.var("_battles") >= 3,
      "estado=%d vidas=%d mortes=%d batalhas=%d "
      "motivo=%d"
      % (hard.var("_game_state"), hard.var("_lives"),
         hard.var("_deaths"), hard.var("_battles"),
         hard.var("_end_reason")))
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
      and joy.var("_warriors") == 10
      and player(joy) == (1, 15))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0,
           6.0)
tap_until(joy, "1", lambda: player(joy)[0] > 1)
check("joystick 1 anda para a direita",
      player(joy)[0] > 1,
      "jogador=%s" % (player(joy),))
tap_until(joy, "Y", lambda: player(joy)[0] <= 1)
check("joystick Y anda para a esquerda",
      player(joy)[0] <= 1,
      "jogador=%s" % (player(joy),))
tap_until(joy, "I", lambda: player(joy)[1] < 15)
check("joystick I anda para cima",
      player(joy)[1] < 15,
      "jogador=%s" % (player(joy),))
tap_until(joy, "Q", lambda: player(joy)[1] >= 15)
check("Q e o baixo do joystick 1 (desce)",
      player(joy)[1] >= 15,
      "jogador=%s" % (player(joy),))
set_key(joy, "9", True)
joy.run(0.4)
set_key(joy, "9", False)
joy.run(0.2)
check("fogo do joystick golpeia com a espada",
      joy.var("_sword_swings") >= 1,
      "golpes=%d" % joy.var("_sword_swings"))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
