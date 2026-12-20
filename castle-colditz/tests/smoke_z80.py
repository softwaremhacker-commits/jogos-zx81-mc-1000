#!/usr/bin/env python3
"""Smoke test do CASTLE COLDITZ num emulador Z80.

Troca declarada: World Games nao teve edicao ZX81
confirmada; substituto Castle Colditz (ZX81, Felix
Software, 1983). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta $80 simulados, IRQ
368 Hz, matriz digitada de verdade, mesmo roteiro
nas tres versoes (CG6, RG6, SG6 pelo datasheet;
EMU1000 nao renderiza SG6). Roteiro: titulo, A gira
o nivel, ajuda, inicio pelo teclado, parede barra,
porta sem chave nao abre, fogo mostra o kit, piloto
BFS (so observa variaveis e aperta teclas, sem
pokes) coleta os 5 itens, abre porta/arame/muro/
posto com o equipamento certo e escapa 3 vezes
(vitoria), em maquina fresca os guardas capturam
ate acabar as 3 vidas (fim de jogo), volta ao
titulo e joystick em maquina fresca (Q = baixo do
joystick 1; 4 direcoes, fogo e fuga completa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "castle-colditz"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/castle-colditz-sg6-screen.ppm" if SG6 else
    "/tmp/castle-colditz-mono-screen.ppm" if MONO else
    "/tmp/castle-colditz-screen.ppm")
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
             "_lives", "_level_no", "_escapes",
             "_caught", "_kit_count", "_kit_mask",
             "_opened_mask", "_items_taken",
             "_player_x", "_player_y",
             "_guard1_x", "_guard1_y",
             "_guard2_x", "_guard2_y",
             "_guard3_x", "_guard3_y",
             "_timer_frames", "_msg_id",
             "_skill_mode", "_end_reason",
             "_rounds_done", "_freeze_timer",
             "_freeze_kind",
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


def hold(sim, ch, sec=0.3):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(0.15)


MAP = [
    "##############",
    "#S..K.#......#",
    "#.....D...C..#",
    "#..##.#..##..#",
    "#.....#......#",
    "#######W######",
    "#.......#..R.#",
    "#..##...#....#",
    "#..#...###.#.#",
    "#..#.......#.#",
    "#####H########",
    "#....P.#.....#",
    "#.##...#..##.#",
    "#......G..M.E#",
    "#......#.....#",
    "##############",
]
ITEMS = [(4, 1), (11, 2), (11, 6), (5, 11), (10, 13)]
OBS = [(6, 2, 0), (7, 5, 1), (5, 10, 2), (7, 13, 3)]
KEYS_KB = {(1, 0): "L", (-1, 0): "A",
           (0, 1): "S", (0, -1): "K"}
KEYS_JOY = {(1, 0): "1", (-1, 0): "Y",
            (0, 1): "Q", (0, -1): "I"}


def guards(sim):
    return [(sim.var("_guard1_x"), sim.var("_guard1_y")),
            (sim.var("_guard2_x"), sim.var("_guard2_y")),
            (sim.var("_guard3_x"), sim.var("_guard3_y"))]


def passable(sim, x, y, block_items=False):
    if x < 0 or y < 0 or x >= 14 or y >= 16:
        return False
    t = MAP[y][x]
    if t == "#":
        return False
    kit = sim.var("_kit_mask")
    opened = sim.var("_opened_mask")
    for i, (ox, oy, item) in enumerate(OBS):
        if (ox, oy) == (x, y):
            return bool(opened & (1 << i)) or bool(kit & (1 << item))
    if t == "E":
        return sim.var("_kit_count") >= 5
    if block_items and (x, y) in ITEMS:
        i = ITEMS.index((x, y))
        if not kit & (1 << i):
            return False
    return True


def bfs_step(sim, targets, block_items=False):
    from collections import deque
    start = (sim.var("_player_x"), sim.var("_player_y"))
    if start in targets:
        return None
    prev = {start: None}
    q = deque([start])
    goal = None
    while q:
        x, y = q.popleft()
        if (x, y) in targets:
            goal = (x, y)
            break
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n not in prev and passable(sim, n[0], n[1],
                                          block_items):
                prev[n] = (x, y)
                q.append(n)
    if goal is None:
        return False
    cur = goal
    while prev[cur] != start:
        cur = prev[cur]
    return (cur[0] - start[0], cur[1] - start[1]), cur


def step_toward(sim, targets, keys, block_items=False,
                avoid_guards=True):
    r = bfs_step(sim, targets, block_items)
    if r is None:
        return True
    if r is False:
        return False
    (dx, dy), nxt = r
    if avoid_guards:
        px, py = sim.var("_player_x"), sim.var("_player_y")
        for gx, gy in guards(sim):
            # nao entra na linha da patrulha com o guarda
            # perto; ja dentro dela, nao espera parado
            if nxt == (gx, gy):
                sim.run(0.35)
                return None
            if (nxt[1] == gy and py != gy
                    and abs(gx - nxt[0]) <= 2):
                sim.run(0.35)
                return None
    hold(sim, keys[(dx, dy)], 0.10)
    sim.run(0.10)
    return None


def pilot_escape(sim, keys, preview=False):
    """Joga ate escapar uma vez (so teclas, sem pokes)."""
    target_esc = sim.var("_escapes") + 1
    guard = 0
    shot = False
    while sim.var("_escapes") < target_esc and guard < 600:
        guard += 1
        if sim.var("_game_state") != 2:
            break
        if sim.var("_freeze_kind") in (2, 3):
            sim.run(1.0)
            continue
        if preview and not shot and sim.var("_kit_count") >= 2:
            save_images(sim, PPM, PREVIEW)
            shot = True
        if sim.var("_kit_count") >= 5:
            targets = [(12, 13)]
        else:
            kit = sim.var("_kit_mask")
            targets = [ITEMS[i] for i in range(5)
                       if not kit & (1 << i)]
        if step_toward(sim, targets, keys) is False:
            sim.run(0.5)
    sim.run(3.0)
    return sim.var("_escapes") >= target_esc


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
          and sim.var("_control_joystick_mode") == 0)
    check("vidas kit e tempo iniciais",
          sim.var("_lives") == 3
          and sim.var("_kit_count") == 0
          and sim.var("_timer_frames") > 3000,
          "vidas=%d kit=%d tempo=%d"
          % (sim.var("_lives"), sim.var("_kit_count"),
             sim.var("_timer_frames")))
    # parede ao norte da partida
    hold(sim, "K", 0.15)
    sim.run(0.3)
    wall_ok = (sim.var("_player_x"), sim.var("_player_y")) == (1, 1)
    # vai ate a porta D sem a chave (evitando o item K)
    for _ in range(80):
        if (sim.var("_player_x"), sim.var("_player_y")) == (5, 2):
            break
        if sim.var("_freeze_kind") in (2, 3):
            sim.run(1.0)
            continue
        step_toward(sim, [(5, 2)], KEYS_KB, block_items=True)
    hold(sim, "L", 0.15)
    sim.run(0.3)
    check("parede barra e porta sem chave nao abre",
          wall_ok
          and (sim.var("_player_x"), sim.var("_player_y")) == (5, 2)
          and sim.var("_opened_mask") == 0
          and sim.var("_kit_count") == 0,
          "pos=%d,%d abertos=%d"
          % (sim.var("_player_x"), sim.var("_player_y"),
             sim.var("_opened_mask")))
    tap(sim, "M")
    sim.run(0.5)
    check("fogo mostra o kit", sim.var("_msg_id") == 8,
          "msg=%d" % sim.var("_msg_id"))
    ok = pilot_escape(sim, KEYS_KB, preview=True)
    check("piloto coleta kit 5 abre obstaculos e escapa",
          ok and sim.var("_level_no") == 2
          and sim.var("_items_taken") >= 5
          and sim.var("_score") >= 900,
          "fugas=%d itens=%d pontos=%d vidas=%d"
          % (sim.var("_escapes"), sim.var("_items_taken"),
             sim.var("_score"), sim.var("_lives")))
    for _ in range(2):
        if sim.var("_game_state") == 2:
            pilot_escape(sim, KEYS_KB)
    sim.run(3.0)
    check("3 fugas vencem (liberdade)",
          sim.var("_escapes") == 3
          and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 1
          and sim.var("_rounds_done") == 1,
          "fugas=%d estado=%d pontos=%d vidas=%d"
          % (sim.var("_escapes"), sim.var("_game_state"),
             sim.var("_score"), sim.var("_lives")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("vitoria volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: guardas capturam ate acabar as vidas
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    guard = 0
    while sim.var("_game_state") == 2 and guard < 800:
        guard += 1
        if sim.var("_freeze_kind") in (2, 3):
            sim.run(1.0)
            continue
        if not sim.var("_kit_mask") & 1:
            step_toward(sim, [(4, 1)], KEYS_KB)
            continue
        if (sim.var("_player_x"), sim.var("_player_y")) == (10, 4):
            sim.run(0.5)
            continue
        step_toward(sim, [(10, 4)], KEYS_KB,
                    avoid_guards=False)
    sim.run(4.0)
    check("guardas capturam e acabam as vidas",
          sim.var("_lives") <= 0
          and sim.var("_caught") >= 3
          and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 2,
          "vidas=%d preso=%d estado=%d"
          % (sim.var("_lives"), sim.var("_caught"),
             sim.var("_game_state")))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("derrota volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: joystick (Q = baixo do joystick 1)
    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(3.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    x0 = sim.var("_player_x")
    hold(sim, "1", 0.2)
    sim.run(0.3)
    right_ok = sim.var("_player_x") > x0
    x0 = sim.var("_player_x")
    hold(sim, "Y", 0.2)
    sim.run(0.3)
    left_ok = sim.var("_player_x") < x0
    y0 = sim.var("_player_y")
    hold(sim, "Q", 0.2)
    sim.run(0.3)
    down_ok = sim.var("_player_y") > y0
    y0 = sim.var("_player_y")
    hold(sim, "I", 0.2)
    sim.run(0.3)
    up_ok = sim.var("_player_y") < y0
    check("joystick 4 direcoes (Q=baixo)",
          right_ok and left_ok and down_ok and up_ok,
          "pos=%d,%d" % (sim.var("_player_x"),
                         sim.var("_player_y")))
    tap(sim, "9")
    sim.run(0.5)
    check("fogo do joystick mostra kit",
          sim.var("_msg_id") == 8,
          "msg=%d" % sim.var("_msg_id"))
    ok = pilot_escape(sim, KEYS_JOY)
    check("joystick coleta o kit e escapa",
          ok and sim.var("_escapes") == 1,
          "fugas=%d pontos=%d vidas=%d"
          % (sim.var("_escapes"), sim.var("_score"),
             sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
