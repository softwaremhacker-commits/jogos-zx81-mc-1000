#!/usr/bin/env python3
"""Smoke SUPER WUMPUS (substituto de PERFECT DARK reboot, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: parametros A/Z/2, ajuda, teclado O/P/I/Q andando, mira M e tiro que erra, bot replica o rng/layout deterministico e caca o Wumpus sem tocar perigos, pausa, morcego teleporta, poco mata, fim de jogo em 3 quedas e o mesmo pelo joystick 1 (direcoes, fogo e Q=baixo)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "super-wumpus"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/super-wumpus-sg6-screen.ppm" if SG6 else
    "/tmp/super-wumpus-mono-screen.ppm" if MONO else
    "/tmp/super-wumpus-screen.ppm")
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
             "_enemy_no", "_bullet_no", "_lamp_left",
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


def pos(sim):
    return (sim.var("_cell_x"), sim.var("_cell_y"))


# --- replica do rng/layout do jogo (sem pokes, sem ler perigos) ---
class Layout:
    def __init__(self):
        self.rng = 0xACE1

    def rnd(self):
        self.rng = (self.rng * 25173 + 13849) & 0xFFFF
        return (self.rng >> 8) & 0xFF

    def hunt(self, n_pit=3, n_bat=2):
        cell = (0, 3)
        occ = {cell}

        def place():
            while True:
                x = self.rnd() % 10
                y = self.rnd() % 7
                if abs(x - cell[0]) + abs(y - cell[1]) <= 2:
                    continue
                if (x, y) in occ:
                    continue
                occ.add((x, y))
                return (x, y)

        wumpus = place()
        pits = [place() for _ in range(n_pit)]
        bats = [place() for _ in range(n_bat)]
        return wumpus, pits, bats


DIRS = [(1, 0), (0, 1), (-1, 0), (0, -1)]
KEYS_KB = ["P", "Q", "O", "I"]      # R D L U teclado
KEYS_JOY = ["1", "Q", "Y", "I"]     # R D L U joystick (Q=baixo)


def bfs_path(start, goals, blocked):
    goals = set(goals)
    prev = {start: None}
    dq = deque([start])
    while dq:
        cur = dq.popleft()
        if cur in goals:
            path = []
            while prev[cur] is not None:
                p, d = prev[cur]
                path.append(d)
                cur = p
            return list(reversed(path))
        for d, (dx, dy) in enumerate(DIRS):
            nxt = (cur[0] + dx, cur[1] + dy)
            if not (0 <= nxt[0] < 10 and 0 <= nxt[1] < 7):
                continue
            if nxt in prev:
                continue
            if nxt in blocked and nxt not in goals:
                continue
            prev[nxt] = (cur, d)
            dq.append(nxt)
    return None


def walk(sim, path, keys):
    for d in path:
        tap(sim, keys[d])


def hunt_win(sim, keys, fire):
    """Bot: vai a sala vizinha do Wumpus e atira."""
    lay = Layout()
    wumpus, pits, bats = lay.hunt()
    blocked = set(pits) | set(bats) | {wumpus}
    goals = []
    for d, (dx, dy) in enumerate(DIRS):
        g = (wumpus[0] - dx, wumpus[1] - dy)
        if 0 <= g[0] < 10 and 0 <= g[1] < 7 and g not in blocked:
            goals.append(g)
    path = bfs_path(pos(sim), goals, blocked)
    if path is None:
        return False, wumpus
    walk(sim, path, keys)
    here = pos(sim)
    shoot_dir = None
    for d, (dx, dy) in enumerate(DIRS):
        if (here[0] + dx, here[1] + dy) == wumpus:
            shoot_dir = d
    if shoot_dir is None:
        return False, wumpus
    return (here, shoot_dir), wumpus


# ---------- titulo, parametros, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/super-wumpus-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira flechas", sim.var("_skill_mode") == 2)
tap(sim, "Z")
tap(sim, "2")
check("2 gira desenho p/ PRO", sim.var("_players_mode") == 2)
tap(sim, "M")
check("parametros valem no jogo (8 flechas, 140 comida, PRO)",
      sim.var("_game_state") == 2 and sim.var("_bullet_no") == 8
      and sim.var("_time_left") == 140 and sim.var("_quota_no") == 4
      and sim.var("_enemy_no") == 3,
      "flechas=%d comida=%d pocos=%d" % (sim.var("_bullet_no"),
                                         sim.var("_time_left"),
                                         sim.var("_quota_no")))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
# volta parametros ao padrao: A:2->0->1, Z:2->0->1, 2:2->0->1
for ch in "AAZZ22":
    tap(sim, ch)
check("parametros de volta ao padrao",
      sim.var("_skill_mode") == 1 and sim.var("_players_mode") == 1)
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: andar, parede, mira, erro, pausa ----------
tap(sim, "M")
check("M comeca no teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and pos(sim) == (0, 3) and sim.var("_bullet_no") == 5
      and sim.var("_time_left") == 80)
tap(sim, "O")
check("parede a esquerda nao gasta comida",
      pos(sim) == (0, 3) and sim.var("_time_left") == 80)
tap(sim, "P")
check("P anda p/ direita", pos(sim) == (1, 3)
      and sim.var("_time_left") == 79)
tap(sim, "Q")
check("Q desce no teclado", pos(sim) == (1, 4))
tap(sim, "I")
check("I sobe no teclado", pos(sim) == (1, 3))
tap(sim, "O")
check("O volta p/ esquerda", pos(sim) == (0, 3))
tap(sim, "M")
check("M mira", sim.var("_phase_no") == 1)
tap(sim, "O")
check("tiro p/ parede erra e gasta flecha",
      sim.var("_bullet_no") == 4 and sim.var("_shots_no") == 1
      and sim.var("_phase_no") == 0 and sim.var("_lives") == 3)
tap(sim, "\n")
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- teclado: bot caca e vence (layout replicado) ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
plan, wumpus = hunt_win(sim, KEYS_KB, "M")
check("bot chega vizinho do Wumpus sem perigo",
      bool(plan) and sim.var("_lives") == 3,
      "pos=%s wumpus=%s" % (pos(sim), wumpus))
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 50 and cols[1] > 20 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 500 and cols[1] > 100
          and cols[2] > 500, str(cols))
here, shoot_dir = plan if plan else ((0, 3), 0)
tap(sim, "M")
tap(sim, KEYS_KB[shoot_dir])
check("flecha mata o Wumpus e sobe nivel",
      sim.var("_level_no") == 2 and sim.var("_kills_no") == 1
      and sim.var("_score") > 500 and sim.var("_lives") == 3,
      "pts=%d nivel=%d" % (sim.var("_score"), sim.var("_level_no")))

# ---------- morcego teleporta e poco mata ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
lay = Layout()
wumpus, pits, bats = lay.hunt()
blocked = set(pits) | {wumpus}
path = bfs_path(pos(sim), bats, blocked)
walk(sim, path, KEYS_KB)
check("morcego teleporta p/ sala segura",
      pos(sim) not in bats and pos(sim) not in pits
      and pos(sim) != wumpus and sim.var("_lives") == 3,
      "pos=%s" % (pos(sim),))

sim = Sim()
sim.run(2.0)
tap(sim, "M")
lay = Layout()
wumpus, pits, bats = lay.hunt()
blocked = set(bats) | {wumpus} | set(pits)
path = bfs_path(pos(sim), pits, blocked)
walk(sim, path, KEYS_KB)
check("poco mata e perde vida",
      sim.var("_lives") == 2 and sim.var("_deaths") == 1
      and sim.var("_game_state") == 2,
      "vidas=%d" % sim.var("_lives"))

# ---------- fim de jogo: 3 quedas em pocos ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
lay = Layout()
ok = True
for _ in range(3):
    wumpus, pits, bats = lay.hunt()
    blocked = set(bats) | {wumpus} | set(pits)
    path = bfs_path(pos(sim), pits, blocked)
    if path is None:
        ok = False
        break
    walk(sim, path, KEYS_KB)
    sim.run(5.0)
check("tres quedas encerram o jogo",
      ok and sim.var("_game_state") == 5 and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d" % (sim.var("_game_state"),
                              sim.var("_lives")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: direcoes, Q=baixo, fogo mira e vence ----------
sim = Sim()
sim.run(2.0)
tap(sim, "9")
check("fogo comeca no joystick sem mirar",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_phase_no") == 0 and pos(sim) == (0, 3))
tap(sim, "1")
check("joystick direita anda", pos(sim) == (1, 3))
tap(sim, "Q")
check("Q=baixo do joystick 1", pos(sim) == (1, 4))
tap(sim, "I")
check("joystick cima anda", pos(sim) == (1, 3))
tap(sim, "Y")
check("joystick esquerda anda", pos(sim) == (0, 3))
plan, wumpus = hunt_win(sim, KEYS_JOY, "9")
check("bot joystick chega vizinho do Wumpus",
      bool(plan) and sim.var("_lives") == 3,
      "pos=%s" % (pos(sim),))
here, shoot_dir = plan if plan else ((0, 3), 0)
tap(sim, "9")
check("fogo mira no joystick", sim.var("_phase_no") == 1)
tap(sim, KEYS_JOY[shoot_dir])
check("joystick mata o Wumpus e sobe nivel",
      sim.var("_level_no") == 2 and sim.var("_kills_no") == 1
      and sim.var("_score") > 500,
      "pts=%d" % sim.var("_score"))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
