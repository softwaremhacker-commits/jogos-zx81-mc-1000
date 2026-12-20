"""Smoke SERRA PELADA (ZX81, Micro Sistemas n.28/1984; Gold Rush so Spectrum, troca declarada). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, movimento O/P/A/Z, Q inerte no teclado, bateia M, pausa, coleta de pepita guiada por BFS lendo a grade, fiscais perseguindo ate o fim do jogo, e joystick 1 (direcoes + fogo, Q = baixo)."""
"""Smoke SLOT MACHINE (ZX81, Artic Computing 1K Games: 10p, 1p/giro, trinca 10p, soma sete 5p). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, aposta O/P, pausa, giros validados por consistencia (rolos, premio pela tabela, saldo = antes - aposta + premio) ate sem saldo, e joystick 1 (fogo gira, esq/dir aposta, Q nao gira)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "serra-pelada"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/serra-pelada-sg6-screen.ppm" if SG6 else
    "/tmp/serra-pelada-mono-screen.ppm" if MONO else
    "/tmp/serra-pelada-screen.ppm")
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
             "_ball_dx", "_ticks", "_treasure_x", "_guard_x",
             "_treasure_y", "_treasure_state", "_guard_y",
             "_guard_state", "_cell_state", "_grid_cells", "_speed_opt", "_cross_no", "_reveal_no", "_landed_no", "__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def grid(sim):
    base = symbols["_grid_cells"]
    return [sim.m.memory[base + i] for i in range(176)]


def step_dir(sim, ch):
    """Segura a tecla ate o jogador mudar de celula."""
    x0, y0 = sim.var("_player_x"), sim.var("_player_y")
    set_key(sim, ch, True)
    for _ in range(40):
        sim.run(0.05)
        if sim.var("_player_x") != x0 or sim.var("_player_y") != y0:
            break
        if sim.var("_game_state") != 2:
            break
    set_key(sim, ch, False)
    sim.run(0.12)
    return (sim.var("_player_x"), sim.var("_player_y")) != (x0, y0)


def bfs_dir(sim):
    """Direcao do proximo passo ate a pepita mais perto."""
    g = grid(sim)
    start = (sim.var("_player_x"), sim.var("_player_y"))
    prev = {start: None}
    q = deque([start])
    goal = None
    while q:
        cx, cy = q.popleft()
        if g[cy * 16 + cx] == 1 and (cx, cy) != start:
            goal = (cx, cy)
            break
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = cx + dx, cy + dy
            if 0 <= nx < 16 and 0 <= ny < 11 \
                    and (nx, ny) not in prev \
                    and g[ny * 16 + nx] != 2:
                prev[(nx, ny)] = (cx, cy)
                q.append((nx, ny))
    if goal is None:
        return None
    node = goal
    while prev[node] != start:
        node = prev[node]
        if node is None:
            return None
    dx, dy = node[0] - start[0], node[1] - start[1]
    return {(1, 0): "P", (-1, 0): "O",
            (0, 1): "Z", (0, -1): "A"}[(dx, dy)]


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/serra-pelada-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A fiscais 2", sim.var("_skill_mode") == 1)
tap_fast(sim, "A")
check("A fiscais 3", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A fiscais 1", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z")
check("Z vidas 5", sim.var("_players_mode") == 1)
tap_fast(sim, "Z")
check("Z vidas 7", sim.var("_players_mode") == 2)
tap_fast(sim, "Z")
check("Z vidas 3", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 rapido ligado", sim.var("_speed_opt") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("vidas 3 nivel 1 cota 5 fiscal 1",
      sim.var("_lives") == 3
      and sim.var("_level_no") == 1
      and sim.var("_quota_no") == 5
      and sim.var("_enemy_no") == 1,
      "vid=%d niv=%d cota=%d fisc=%d" % (
          sim.var("_lives"), sim.var("_level_no"),
          sim.var("_quota_no"), sim.var("_enemy_no")))
check("jogador no centro",
      sim.var("_player_x") == 8
      and sim.var("_player_y") == 5)
g = grid(sim)
check("grade com pepitas e pedras",
      g.count(1) == 10 and g.count(2) >= 8,
      "pep=%d ped=%d" % (g.count(1), g.count(2)))
sim.run(0.37)
save_images(sim, PPM, PREVIEW)

x0 = sim.var("_player_x")
step_dir(sim, "P")
check("P move p/ direita", sim.var("_player_x") > x0,
      "x %d->%d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
step_dir(sim, "O")
check("O move p/ esquerda", sim.var("_player_x") < x0)
y0 = sim.var("_player_y")
step_dir(sim, "A")
check("A move p/ cima", sim.var("_player_y") < y0)
y0 = sim.var("_player_y")
step_dir(sim, "Z")
check("Z move p/ baixo", sim.var("_player_y") > y0)

pos0 = (sim.var("_player_x"), sim.var("_player_y"))
shots0 = sim.var("_shots_no")
tap_fast(sim, "Q"); sim.run(0.5)
check("Q inerte no teclado",
      (sim.var("_player_x"), sim.var("_player_y")) == pos0
      and sim.var("_shots_no") == shots0)

tap_fast(sim, "M")
check("M bateia", sim.var("_shots_no") == shots0 + 1,
      "bateias=%d ouro=%d" % (sim.var("_shots_no"), sim.var("_hits_no")))

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

# coleta guiada por BFS (so leitura da grade)
hits0 = sim.var("_hits_no")
for _ in range(80):
    if sim.var("_hits_no") > hits0:
        break
    if sim.var("_game_state") == 6:
        sim.run(4.0)
        break
    if sim.var("_game_state") != 2:
        break
    d = bfs_dir(sim)
    if d is None:
        break
    step_dir(sim, d)
check("pepita coletada andando",
      sim.var("_hits_no") > hits0
      and sim.var("_score") >= 10,
      "ouro=%d pts=%d" % (sim.var("_hits_no"),
                           sim.var("_score")))
check("pepitas restantes consistentes",
      sim.var("_treasure_left")
      + sim.var("_treasure_got")
      == sim.var("_quota_no") + 5
      or sim.var("_level_no") > 1,
      "restam=%d catadas=%d cota=%d niv=%d vid=%d lg=%d nl=%d grade=%d" % (
          sim.var("_treasure_left"),
          sim.var("_treasure_got"),
          sim.var("_quota_no"), sim.var("_level_no"),
          sim.var("_lives"), sim.var("_level_got"),
          sim.var("_nuggets_left"), grid(sim).count(1)))
check("relogio andando", sim.var("_time_left") < 60,
      "tempo=%d" % sim.var("_time_left"))

# fiscais perseguem o jogador parado ate o fim
for _ in range(160):
    if sim.var("_game_state") == 5:
        break
    if sim.var("_game_state") == 6:
        sim.run(4.0)
        continue
    sim.run(1.0)
check("fim do jogo sem vidas",
      sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") >= 3,
      "estado=%d vid=%d mortes=%d" % (
          sim.var("_game_state"), sim.var("_lives"),
          sim.var("_deaths")))
check("recorde guardado", sim.var("_hi_score") >= 10,
      str(sim.var("_hi_score")))
sim.run(1.0); tap(sim, "M"); sim.run(2.0)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
x0 = sim2.var("_player_x")
step_dir(sim2, "1")
check("joy dir move", sim2.var("_player_x") > x0)
x0 = sim2.var("_player_x")
step_dir(sim2, "Y")
check("joy esq move", sim2.var("_player_x") < x0)
y0 = sim2.var("_player_y")
step_dir(sim2, "I")
check("joy cima move", sim2.var("_player_y") < y0)
y0 = sim2.var("_player_y")
step_dir(sim2, "Q")
check("joy baixo (Q) move", sim2.var("_player_y") > y0)
tap_fast(sim2, "9")
check("fogo bateia (joy)", sim2.var("_shots_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
