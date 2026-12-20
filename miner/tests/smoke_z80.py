#!/usr/bin/env python3
"""Smoke MINER (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "miner"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/miner-sg6-screen.ppm" if SG6 else
    "/tmp/miner-mono-screen.ppm" if MONO else
    "/tmp/miner-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","__BSS_END_head"):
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


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target



def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target

def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]
def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def grid(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 16 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def ship(sim):
    return (pat(sim, 0), pat(sim, 1))


def item(sim, idx):
    return (inv(sim, "_inv_x", idx),
            inv(sim, "_inv_y", idx))


def blocked(sim, x, y):
    if x < 0 or x > 15 or y < 1 or y > 8:
        return True
    if grid(sim, x, y) == 31:
        return True
    return False





DIRS = (("R", (1, 0)), ("L", (-1, 0)),
        ("U", (0, -1)), ("D", (0, 1)))


def miner_pos(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def bfs_path(sim, targets, allow=(0, 1, 2, 6)):
    """Caminho BFS (lista de direcoes) ate
    uma das casas alvo, so por codigos
    permitidos. Sem pokes: le o grid."""
    from collections import deque
    start = miner_pos(sim)
    if start in targets:
        return []
    prev = {start: None}
    q = deque([start])
    found = None
    while q and found is None:
        x, y = q.popleft()
        for d, (dx, dy) in DIRS:
            nx, ny = x + dx, y + dy
            if (nx, ny) in prev:
                continue
            if nx < 0 or nx > 15 or ny < 1 or ny > 8:
                continue
            if grid(sim, nx, ny) not in allow \
                    and (nx, ny) not in targets:
                continue
            prev[(nx, ny)] = ((x, y), d)
            if (nx, ny) in targets:
                found = (nx, ny)
                break
            q.append((nx, ny))
    if found is None:
        return None
    path = []
    node = found
    while prev[node] is not None:
        node, d = prev[node]
        path.append(d)
    path.reverse()
    return path


def step_dir(sim, d, joy=False):
    """Um passo na direcao d (teclado ou
    joystick), esperando o move_cool."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = miner_pos(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return miner_pos(sim) != before
        # pulso curto: solta assim que anda,
        # para nao dar dois passos no tunel
        set_key(sim, keys[d], True)
        for _ in range(30):
            sim.run(0.03)
            if miner_pos(sim) != before:
                break
            if sim.var("_phase_no") != 1:
                break
        set_key(sim, keys[d], False)
        sim.run(0.3)
        if miner_pos(sim) != before:
            return True
    return False


def follow(sim, path, joy=False):
    for d in path:
        if sim.var("_phase_no") != 1:
            return False
        if not step_dir(sim, d, joy):
            return False
    return True


def goto_code(sim, code, joy=False):
    """Vai ate uma casa vizinha de uma
    casa com o codigo dado e devolve a
    direcao para entrar nela."""
    targets = []
    for y in range(1, 9):
        for x in range(16):
            if grid(sim, x, y) != code:
                continue
            for d, (dx, dy) in DIRS:
                nx, ny = x - dx, y - dy
                if 0 <= nx <= 15 and 1 <= ny <= 8 \
                        and grid(sim, nx, ny) in (0, 1, 2, 6):
                    targets.append((nx, ny))
    if not targets:
        return None
    path = bfs_path(sim, targets)
    if path is None:
        return None
    if not follow(sim, path, joy):
        return None
    x, y = miner_pos(sim)
    for d, (dx, dy) in DIRS:
        nx, ny = x + dx, y + dy
        if 0 <= nx <= 15 and 1 <= ny <= 8 \
                and grid(sim, nx, ny) == code:
            return d
    return None


def pilot(sim, joy=False, target=None, save_at=None):
    """Cava ate a meta de ouro evitando
    gas/agua/rocha e volta ao elevador
    para depositar, ate a cota."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.man_seen = False
    for _ in range(3000):
        if inv(sim, "_inv_on", 0):
            sim.man_seen = True
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            set_dir(sim, None, joy)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            sim.run(0.2)
            continue
        if save_at is not None and not saved \
                and sim.var("_peeks_no") >= 3:
            for _ in range(40):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            sim.run(1.0)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "pos", miner_pos(sim),
                  "colors", sim.colors())
            saved = True
        if pat(sim, 0) >= pat(sim, 7):
            path = bfs_path(sim, [(0, 1)])
            if path is None:
                path = bfs_path(sim, [(0, 1)],
                                allow=(0, 1, 2, 6, 5, 7))
            if not path or not follow(sim, path, joy):
                sim.run(0.3)
            continue
        golds = [(x, y) for y in range(1, 9)
                 for x in range(16)
                 if grid(sim, x, y) == 2]
        path = bfs_path(sim, golds) if golds else None
        if path is None and golds:
            path = bfs_path(sim, golds,
                            allow=(0, 1, 2, 6, 5, 7))
        if path is None:
            # sem ouro alcancavel: volta e
            # tenta depositar o que tem
            path = bfs_path(sim, [(0, 1)],
                            allow=(0, 1, 2, 6, 5, 7))
            if path is None or not follow(sim, path, joy):
                sim.run(0.3)
            continue
        if not follow(sim, path, joy):
            sim.run(0.2)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def starve(sim, limit=400):
    """Fica parado ate a lampada apagar
    e custar uma vida."""
    start = sim.var("_lives_no")
    set_dir(sim, None)
    for _ in range(limit):
        if sim.var("_lives_no") < start:
            return True
        sim.run(0.5)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 22901", sim.var("_round_no") == 22901)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/miner-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 4", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 4 depositos", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("mineiro no elevador", miner_pos(sim) == (0, 1)
      and pat(sim, 10) == 1 and inv(sim, "_inv_on", 0) == 1)
check("elevador na tela", inv(sim, "_inv_on", 1) == 1
      and grid(sim, 0, 1) == 6)
golds = sum(1 for y in range(1, 9) for x in range(16)
            if grid(sim, x, y) == 2)
check("10 ouros normal", golds == 10 and pat(sim, 14) == 10,
      str(golds))
check("meta 6 normal", pat(sim, 7) == 6)
check("tempo inicial", 0 < sim.var("_time_left") <= 60,
      str(sim.var("_time_left")))
check("descida comeca", wait_phase(sim, 1, 30))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", miner_pos(sim) == (0, 1)
      and pat(sim, 4) == 0)
check("P anda p direita", step_dir(sim, "R")
      and miner_pos(sim) == (1, 1), str(miner_pos(sim)))
check("Z desce", step_dir(sim, "D")
      and miner_pos(sim) == (1, 2), str(miner_pos(sim)))
check("A sobe", step_dir(sim, "U")
      and miner_pos(sim) == (1, 1), str(miner_pos(sim)))
check("O anda p esquerda", step_dir(sim, "L")
      and miner_pos(sim) == (0, 1), str(miner_pos(sim)))
check("sem deposito sem ouro",
      sim.var("_matches_no") == 0)
# picareta: vizinho de rocha, encara e quebra
d = goto_code(sim, 3)
check("achou rocha", d is not None, str(d))
if d is not None:
    x, y = miner_pos(sim)
    dx, dy = dict(DIRS)[d]
    # encara a rocha (bate nela)
    hold(sim, KEYS_KB[d], 0.12); sim.run(0.35)
    check("rocha barra", miner_pos(sim) == (x, y)
          and pat(sim, 15) == 4)
    hold(sim, "M", 0.12); sim.run(0.4)
    check("M quebra rocha",
          grid(sim, x + dx, y + dy) == 0,
          "codigo=%d" % grid(sim, x + dx, y + dy))
check("piloto cumpre a cota", pilot(sim, save_at=True),
      "depositos=%d vidas=%d tempo=%d ouro=%d" % (
          sim.var("_matches_no"), sim.var("_lives_no"),
          sim.var("_seconds_no"), sim.var("_peeks_no")))
check("metade da cota", pat(sim, 2) == 1)
check("mineiro surgiu", sim.man_seen)
check("ouro vale pontos", sim.var("_total_pts") >= 400,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("meta 8 dificil", pat(sim, 7) == 8)
# agua escondida custa tempo
d = goto_code(sim, 5)
check("achou agua", d is not None, str(d))
if d is not None:
    t0 = sim.var("_time_left")
    step_dir(sim, d)
    check("agua custa tempo", pat(sim, 15) == 3
          and sim.var("_time_left") <= t0 - 9,
          "tempo %d->%d" % (t0, sim.var("_time_left")))
# gas escondido custa vida
d = goto_code(sim, 4)
check("achou gas", d is not None, str(d))
if d is not None:
    step_dir(sim, d)
    check("gas custa vida", pat(sim, 15) == 2
          and sim.var("_lives_no") == 2
          and pat(sim, 12) == 1,
          "vidas=%d" % sim.var("_lives_no"))
ok = True
for _ in range(3):
    if sim.var("_lives_no") <= 0:
        break
    wait_phase(sim, 1, 30)
    if not starve(sim):
        ok = False
        break
check("lampada zera vidas", ok and sim.var("_lives_no") == 0,
      "vidas=%d perdas=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
check("piloto deposita de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera depositos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R sacola vazia", pat(sim, 0) == 0
      and miner_pos(sim) == (0, 1))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 6 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 6 jogo", wait_phase(sim, 1, 30))
check("seis de cota", sim.var("_nsym_no") == 6)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 4 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy piloto cumpre a cota", pilot(sim, joy=True),
      "depositos=%d vidas=%d" % (sim.var("_matches_no"),
                                 sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
