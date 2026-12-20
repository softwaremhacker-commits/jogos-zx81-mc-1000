#!/usr/bin/env python3
"""Smoke ONE LITTLE GHOST (substituto de KNOT IN 3D, ZX Spectrum 48K, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado IQOP, bot come pontos, pilula assusta e come Pac, pausa, fase limpa no facil com espirito extra, bot encosta nos Pacs ate o espirito acabar, e o mesmo pelo joystick 1 (Q=baixo, fogo da impulso)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "one-little-ghost"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/one-little-ghost-sg6-screen.ppm" if SG6 else
    "/tmp/one-little-ghost-mono-screen.ppm" if MONO else
    "/tmp/one-little-ghost-screen.ppm")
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
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_timer_no", "_speed_no", "_dot_state", "_treasure_x",
             "_treasure_y", "_treasure_state", "__BSS_END_head"):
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


def tap_fast(sim, ch):
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def dir_keys(joy):
    return {"up": "I", "down": "Q",
            "left": "Y" if joy else "O",
            "right": "1" if joy else "P",
            "fire": "9" if joy else "M"}


def set_dirs(sim, joy, want):
    k = dir_keys(joy)
    for name, ch in k.items():
        set_key(sim, ch, name in want)



MAZE = [
    "################",
    "#o...#....#...o#",
    "#.##.#.##.#.##.#",
    "#..............#",
    "#.##.#.##.#.##.#",
    "#....#....#....#",
    "####.#....#.####",
    ".....#....#.....",
    "####.#....#.####",
    "#....#....#....#",
    "#.##.#.##.#.##.#",
    "#..............#",
    "#o##.#.##.#.##o#",
    "################",
]
DIRS = {"up": (0, -1), "down": (0, 1),
        "left": (-1, 0), "right": (1, 0)}


def cell_of(sim):
    return sim.var("_cell_x"), sim.var("_cell_y")


def bfs_path(start, goal):
    if start == goal:
        return []
    prev = {start: None}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for name, (dx, dy) in DIRS.items():
            nx, ny = x + dx, y + dy
            if ny == 7 and nx < 0:
                nx = 15
            if ny == 7 and nx > 15:
                nx = 0
            if not (0 <= nx < 16 and 0 <= ny < 14):
                continue
            if MAZE[ny][nx] == "#" or (nx, ny) in prev:
                continue
            prev[(nx, ny)] = ((x, y), name)
            if (nx, ny) == goal:
                path = []
                cur = (nx, ny)
                while prev[cur] is not None:
                    cur, step = prev[cur][0], prev[cur][1]
                    path.append(step)
                return list(reversed(path))
            q.append((nx, ny))
    return None


def goto_cell(sim, goal, joy=False, seconds=60):
    """Bot sem pokes: segue BFS do labirinto
    conhecido ate a celula alvo."""
    waited = 0.0
    while waited < seconds:
        if sim.var("_game_state") != 2:
            return cell_of(sim) == goal
        cur = cell_of(sim)
        if cur == goal:
            # so retorna alinhado na celula:
            # e no alinhamento que ponto, pilula
            # e fruta sao comidos
            if sim.var("_player_x") % 8 == 0 \
                    and (sim.var("_player_y") - 32) % 8 == 0:
                set_dirs(sim, joy, set())
                return True
            set_dirs(sim, joy, set())
            sim.run(0.05)
            waited += 0.05
            continue
        path = bfs_path(cur, goal)
        if not path:
            set_dirs(sim, joy, set())
            return False
        set_dirs(sim, joy, {path[0]})
        sim.run(0.05)
        waited += 0.05
    set_dirs(sim, joy, set())
    return cell_of(sim) == goal


def wait_until(sim, cond, seconds):
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            return True
        if sim.var("_game_state") != 2:
            return cond(sim)
        sim.run(0.25)
        waited += 0.25
    return cond(sim)


def hold_until(sim, ch, cond, seconds=20):
    set_key(sim, ch, True)
    ok = wait_until(sim, cond, seconds)
    set_key(sim, ch, False)
    sim.run(0.3)
    return ok


def chase_pac(sim, joy=False, seconds=90):
    """Segue o Pac mais perto ate comer um
    (com medo) ou o espirito acabar."""
    hits0 = sim.var("_hits_no")
    waited = 0.0
    while waited < seconds:
        if sim.var("_hits_no") > hits0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_hits_no") > hits0
        tx = sim.var("_target_x") // 8
        ty = (sim.var("_target_y") - 32) // 8
        if tx < 0:
            sim.run(0.25)
            waited += 0.25
            continue
        goto_cell(sim, (tx, ty), joy=joy, seconds=4)
        waited += 4
    return sim.var("_hits_no") > hits0


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/one-little-ghost-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe espirito extra", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ espirito normal", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (velocidade 3, 114 pontos, esp 100)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_quota_no") <= 114
      and sim.var("_quota_no") > 100
      and sim.var("_bullet_no") == 100
      and sim.var("_enemy_no") == 4,
      "vel=%d rest=%d esp=%d" % (sim.var("_lamp_left"),
                                 sim.var("_quota_no"),
                                 sim.var("_bullet_no")))
sim.run(0.37)
sim.run(0.23)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[1] > 20 and cols[2] > 50 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 200 and cols[1] > 50
          and cols[2] > 2000 and cols[3] > 50, str(cols))
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(4):
    if sim.var("_game_state") == 1:
        break
    tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: mover, pontos, pilula ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "2")
tap(sim, "2")
tap(sim, "M")
check("facil com esp extra comeca (114 pontos, esp 150)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill_mode") == 0
      and sim.var("_quota_no") > 100
      and sim.var("_bullet_no") == 150
      and sim.var("_lamp_left") == 4,
      "rest=%d esp=%d" % (sim.var("_quota_no"),
                          sim.var("_bullet_no")))
x0 = sim.var("_player_x")
hold_until(sim, "P",
           lambda s: s.var("_player_x") > x0 + 6
           and s.var("_facing_no") == 3)
check("P vai p/ direita e encara",
      sim.var("_player_x") > x0 + 6
      and sim.var("_facing_no") == 3,
      "x %d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold_until(sim, "O",
           lambda s: s.var("_player_x") < x1 - 6
           and s.var("_facing_no") == 2)
check("O vai p/ esquerda e encara",
      sim.var("_player_x") < x1 - 6
      and sim.var("_facing_no") == 2,
      "x %d->%d" % (x1, sim.var("_player_x")))
goto_cell(sim, (6, 11), seconds=30)
hold_until(sim, "I", lambda s: s.var("_cell_y") < 11)
check("I sobe no corredor",
      sim.var("_cell_y") < 11,
      "celula=%s" % (cell_of(sim),))
goto_cell(sim, (6, 11), seconds=30)
hold_until(sim, "Q", lambda s: s.var("_cell_y") > 11)
check("Q desce no corredor",
      sim.var("_cell_y") > 11,
      "celula=%s" % (cell_of(sim),))
check("comeu pontos e pontuou",
      sim.var("_digs_no") >= 3 and sim.var("_score") >= 30,
      "pontos=%d pts=%d" % (sim.var("_digs_no"),
                            sim.var("_score")))
goto_cell(sim, (1, 12), seconds=60)
ok = wait_until(sim, lambda s: s.var("_timer_no") > 0, 10)
check("pilula assusta os Pacs", ok
      and sim.var("_shots_no") >= 1
      and sim.var("_trapped_no") >= 1,
      "medo=%d" % sim.var("_timer_no"))
ok = chase_pac(sim, seconds=120)
if not ok and sim.var("_game_state") == 2:
    for goal in ((14, 12), (1, 1), (14, 1)):
        if sim.var("_hits_no") >= 1:
            break
        goto_cell(sim, goal, seconds=90)
        wait_until(sim, lambda s: s.var("_timer_no") > 0, 5)
        if chase_pac(sim, seconds=120):
            break
check("come Pac assustado e pontua em cadeia",
      sim.var("_hits_no") >= 1 and sim.var("_score") >= 200,
      "comidos=%d pts=%d" % (sim.var("_hits_no"),
                             sim.var("_score")))
tap(sim, "\n")
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- facil + esp extra: limpa a fase ----------
waited = 0.0
while sim.var("_level_no") < 2 and waited < 4000:
    if sim.var("_game_state") != 2:
        break
    cur = cell_of(sim)
    base = symbols["_dot_state"]
    dots = {(i % 16, i // 16) for i in range(224)
            if sim.m.memory[base + i] != 0}
    if (sim.m.memory[symbols["_treasure_state"]] & 0xFF) == 1 \
            and sim.var("_bottle_no") < 1:
        goto_cell(sim, (7, 7), seconds=30)
        sim.run(1.0)
        waited += 10
        continue
    if not dots:
        sim.run(0.5)
        waited += 0.5
        continue
    goal = min(dots,
               key=lambda d: len(bfs_path(cur, d) or [99] * 99))
    goto_ok = goto_cell(sim, goal, seconds=20)
    sim.run(0.2)
    if not goto_ok:
        # destrava: vai a uma celula vizinha
        # aberta e tenta de novo
        for nb in ((cur[0] + 1, cur[1]),
                   (cur[0] - 1, cur[1]),
                   (cur[0], cur[1] + 1),
                   (cur[0], cur[1] - 1)):
            if 0 <= nb[0] < 16 and 0 <= nb[1] < 14 \
                    and MAZE[nb[1]][nb[0]] != "#":
                goto_cell(sim, nb, seconds=10)
                break
    waited += 5
check("fruta bonus pegada", sim.var("_bottle_no") >= 1,
      "frutas=%d" % sim.var("_bottle_no"))
check("comer todos os pontos sobe de nivel",
      sim.var("_level_no") >= 2
      and sim.var("_kills_no") >= 1,
      "nivel=%d fases=%d esp=%d pts=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_bullet_no"), sim.var("_score")))

# ---------- fim de jogo: encosta nos Pacs ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
waited = 0.0
while sim.var("_game_state") != 5 and waited < 4000:
    tx = sim.var("_target_x") // 8
    ty = (sim.var("_target_y") - 32) // 8
    if tx < 0:
        sim.run(0.5)
        waited += 0.5
        continue
    goto_cell(sim, (tx, ty), seconds=6)
    sim.run(0.5)
    waited += 6
check("contato drena o espirito ate o fim",
      sim.var("_game_state") == 5
      and sim.var("_bullet_no") == 0
      and sim.var("_deaths") >= 1,
      "estado=%d esp=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_bullet_no"),
         sim.var("_deaths")))
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo impulso ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "9")
check("fogo comeca no joystick (facil)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_enemy_no") == 4)
x0 = sim.var("_player_x")
hold_until(sim, "1",
           lambda s: s.var("_player_x") > x0 + 6
           and s.var("_facing_no") == 3)
check("joystick direita move e encara",
      sim.var("_player_x") > x0 + 6
      and sim.var("_facing_no") == 3)
x1 = sim.var("_player_x")
hold_until(sim, "Y",
           lambda s: s.var("_player_x") < x1 - 6
           and s.var("_facing_no") == 2)
check("joystick esquerda move e encara",
      sim.var("_player_x") < x1 - 6
      and sim.var("_facing_no") == 2)
goto_cell(sim, (6, 11), joy=True, seconds=40)
hold_until(sim, "Q", lambda s: s.var("_cell_y") > 11)
check("Q=baixo do joystick desce",
      sim.var("_cell_y") > 11,
      "celula=%s" % (cell_of(sim),))
goto_cell(sim, (6, 10), joy=True, seconds=40)
check("joystick sobe de volta",
      sim.var("_cell_y") <= 10,
      "celula=%s" % (cell_of(sim),))
goto_cell(sim, (7, 11), joy=True, seconds=40)
set_dirs(sim, True, {"right"})
sim.run(0.3)
set_dirs(sim, True, set())
tap_fast(sim, "9")
check("fogo do joystick da impulso",
      sim.var("_bonks_no") >= 1,
      "impulsos=%d" % sim.var("_bonks_no"))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
