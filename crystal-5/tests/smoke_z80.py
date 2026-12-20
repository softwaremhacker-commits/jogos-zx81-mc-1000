#!/usr/bin/env python3
"""Smoke CRYSTAL 5 (substituto de Beast of Reincarnation, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: reino inicial/treino no titulo, ajuda, espera Z, recomeco com R, bot Dijkstra le a grade da memoria e resolve os 5 reinos pelo teclado (cristal, botas, espada, sombras), golpe de espada, ponte fragil que quebra, joystick (Y/1/I/Q=baixo, fogo golpeia) resolve o reino 1 e recomecos levam ao fim de jogo."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "crystal-5"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/crystal-5-sg6-screen.ppm" if SG6 else
    "/tmp/crystal-5-mono-screen.ppm" if MONO else
    "/tmp/crystal-5-screen.ppm")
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
             "_treasure_state", "_clues_no", "_speed_no", "_dist_no", "_scroll_no",
             "_guard_speed", "_maze_cells", "_grid_cells",
             "_moves_no", "_pushes_no", "_drops_no",
             "_retries_no", "_start_level_no", "_par_no",
             "_wave_kills",
             "_alien_no", "_bomb_no", "_bullet_no",
             "_invuln_no", "_spawn_no", "_landed_no",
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




def set_keys(sim, chars):
    sim.pressed = {line: 0 for line in range(8)}
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def hold_until(sim, ch, fn, attempts=8):
    for _ in range(attempts):
        if fn():
            return True
        hold(sim, ch, 0.6)
        sim.run(0.4)
    return fn()



def settle_frame(sim):
    f0 = sim.var("_frame_no")
    for _ in range(40000):
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
        if sim.var("_frame_no") != f0:
            return


GW, GH = 16, 11
# codigos da grade: 0 piso 1 pedra 2 cristal
# 3 portal 4 lava 5 ponte 6 poco 7 espada
# 8 botas 9 pocao 10 espinhos


def read_grid(sim):
    base = symbols["_grid_cells"]
    return [sim.m.memory[base + y * GW + x]
            for y in range(GH) for x in range(GW)]


def shadows(sim):
    out = []
    for i in range(4):
        if sim.byte("_guard_state", i):
            out.append((arr(sim, "_guard_x", i),
                        arr(sim, "_guard_y", i),
                        sim.byte("_guard_speed", i)))
    return out


def shadow_next(sim, grid, sp):
    """Celula para onde a sombra anda no
    proximo turno de sombra (regra do
    jogo: anda a cada 4 turnos, rebate
    em rocha/agua/poco/item)."""
    x, y, d = sp
    dx, dy = {1: (-1, 0), 2: (1, 0),
              3: (0, -1), 4: (0, 1)}[d]
    others = {(a, b) for a, b, _ in shadows(sim)
              if (a, b) != (x, y)}
    for sgn in (1, -1):
        nx, ny = x + dx * sgn, y + dy * sgn
        if (0 <= nx < GW and 0 <= ny < GH
                and grid[ny * GW + nx] in (0, 5, 10)
                and (nx, ny) not in others):
            return (nx, ny)
    return (x, y)


def plan(sim):
    """Dijkstra sobre a grade lida da
    memoria (leitura, sem poke) ate o
    alvo mais perto: cristal, item util
    ou a nave quando os cristais
    acabaram. Evita sombras e a celula
    para onde elas andam."""
    import heapq
    grid = read_grid(sim)
    start = (sim.var("_cell_x"), sim.var("_cell_y"))
    oars = sim.var("_clues_no")
    charges = sim.var("_bullet_no")
    oxygen = sim.var("_time_left")
    targets = set()
    if sim.var("_treasure_left") > 0:
        for y in range(GH):
            for x in range(GW):
                t = grid[y * GW + x]
                if t == 2:
                    targets.add((x, y))
                elif t == 7 and charges == 0:
                    targets.add((x, y))
                elif t == 8 and not oars:
                    targets.add((x, y))
                elif t == 9 and oxygen < 70:
                    targets.add((x, y))
    else:
        targets.add((sim.var("_exit_x"),
                     sim.var("_exit_y")))
    sp = shadows(sim)
    blocked = {(x, y) for x, y, _ in sp}
    danger = {shadow_next(sim, grid, s) for s in sp}
    shadow_turn = (sim.var("_timer_no") + 1) % 4 == 0
    dist = {start: 0}
    prev = {}
    pq = [(0, start)]
    goal = None
    while pq:
        d, (x, y) = heapq.heappop(pq)
        if d != dist.get((x, y)):
            continue
        if (x, y) in targets and (x, y) != start:
            goal = (x, y)
            break
        for name, dx, dy in (("L", -1, 0), ("R", 1, 0),
                             ("U", 0, -1), ("D", 0, 1)):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < GW and 0 <= ny < GH):
                continue
            t = grid[ny * GW + nx]
            if t in (1, 6):
                continue
            if t == 4 and not oars:
                continue
            if (nx, ny) in blocked:
                continue
            if shadow_turn and (nx, ny) in danger:
                continue
            cost = 1
            if t == 10:
                cost += 8
            if t == 5:
                cost += 30
            if any(abs(nx - sx) + abs(ny - sy) == 1
                   for sx, sy, _ in sp):
                cost += 20
            nd = d + cost
            if nd < dist.get((nx, ny), 9999):
                dist[(nx, ny)] = nd
                prev[(nx, ny)] = ((x, y), name)
                heapq.heappush(pq, (nd, (nx, ny)))
    if goal is None:
        return None
    path = []
    node = goal
    while node != start:
        node, name = prev[node][0], prev[node][1]
        path.append(name)
    return list(reversed(path))


KEYS_KB = {"L": "O", "R": "P", "U": "I", "D": "Q"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q"}
DIR_OF = {( -1, 0): "L", (1, 0): "R",
          (0, -1): "U", (0, 1): "D"}
FACING = {1: "L", 2: "R", 3: "U", 4: "D"}


def step_key(sim, ch):
    """Segura ate o passo sair, depois
    solta para nao repetir o passo."""
    m0 = sim.var("_moves_no")
    set_keys(sim, [ch])
    for _ in range(90):
        sim.run(0.05)
        if sim.var("_moves_no") != m0:
            break
        if sim.var("_game_state") != 2:
            break
    set_keys(sim, [])
    sim.run(0.4)


def aim_key(sim, ch):
    """Segura a direcao para mirar
    (passo pode nao sair se bloqueado)."""
    set_keys(sim, [ch])
    sim.run(0.3)
    set_keys(sim, [])
    sim.run(0.3)


def aligned_shadow(sim):
    """Sombra na linha da espada (alcance
    6, pedra bloqueia): (dist, direcao)."""
    grid = read_grid(sim)
    px, py = sim.var("_cell_x"), sim.var("_cell_y")
    for sx, sy, _ in shadows(sim):
        if sx != px and sy != py:
            continue
        dx = (sx > px) - (sx < px)
        dy = (sy > py) - (sy < py)
        dist = abs(sx - px) + abs(sy - py)
        if dist == 0 or dist > 6:
            continue
        clear = True
        for i in range(1, dist):
            if grid[(py + dy * i) * GW
                    + px + dx * i] == 1:
                clear = False
        if clear:
            return dist, DIR_OF[(dx, dy)]
    return None


def bot_solve(sim, keys, fire_key, want_level=None,
              want_state=None, max_steps=900,
              on_level=None):
    """Resolve a reino atual (ou ate
    want_level/want_state) replanejando
    a cada passo, atirando em sombra
    alinhada perto e esperando (Z no
    teclado) quando o passo e perigoso."""
    for _ in range(max_steps):
        if want_state is not None and \
                sim.var("_game_state") == want_state:
            return True
        if want_level is not None and \
                sim.var("_level_no") >= want_level and \
                sim.var("_game_state") == 2:
            return True
        if sim.var("_game_state") != 2:
            return want_state is not None and \
                sim.var("_game_state") == want_state
        if on_level is not None:
            on_level(sim)
        path = plan(sim)
        shot = aligned_shadow(sim)
        if (sim.var("_bullet_no") > 0 and shot
                and (path is None or shot[0] <= 4)
                and not (shot[0] == 1 and path
                         and FACING[sim.var("_facing_no")]
                         != shot[1])):
            dist, direction = shot
            if FACING[sim.var("_facing_no")] != direction:
                aim_key(sim, keys[direction])
            tap(sim, fire_key)
            sim.run(0.5)
            continue
        if path:
            step_key(sim, keys[path[0]])
        elif fire_key == "M":
            tap(sim, "Z")
            sim.run(0.4)
        else:
            # joystick sem espera: vai e volta
            step_key(sim, keys["L"])
            step_key(sim, keys["R"])
    if want_state is not None:
        return sim.var("_game_state") == want_state
    return want_level is not None and \
        sim.var("_level_no") >= want_level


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
    tap(sim, "A"); sim.run(0.6); s2 = sim.var("_skill_mode")
    for _ in range(3):
        tap(sim, "A"); sim.run(0.4)
    s5 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.4)
    check("A gira reino inicial 1-5",
          s2 == 2 and s5 == 5 and sim.var("_skill_mode") == 1,
          "%d %d %d" % (s2, s5, sim.var("_skill_mode")))
    tap(sim, "2"); sim.run(0.6); f2 = sim.var("_players_mode")
    tap(sim, "2"); sim.run(0.6)
    check("2 alterna normal/treino",
          f2 == 2 and sim.var("_players_mode") == 1,
          "%d %d" % (f2, sim.var("_players_mode")))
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
          and sim.var("_time_left") == 70
          and sim.var("_treasure_left") == 1
          and sim.var("_cell_x") == 1
          and sim.var("_cell_y") == 1,
          "vidas=%d reino=%d mana=%d cris=%d pos=%d,%d"
          % (sim.var("_lives"), sim.var("_level_no"),
             sim.var("_time_left"),
             sim.var("_treasure_left"),
             sim.var("_cell_x"), sim.var("_cell_y")))
    step_key(sim, "P"); step_key(sim, "P")
    x_moved = sim.var("_cell_x")
    # espera com Z consome mana
    oxi0 = sim.var("_time_left")
    tap(sim, "Z"); sim.run(0.6)
    check("Z espera e consome mana",
          x_moved == 3
          and sim.var("_time_left") == oxi0 - 1,
          "x=%d mana %d->%d"
          % (x_moved, oxi0, sim.var("_time_left")))
    tap(sim, "R"); sim.run(1.0)
    check("R recomeca e custa vida",
          sim.var("_lives") == 2
          and sim.var("_cell_x") == 1
          and sim.var("_time_left") == 70
          and sim.var("_retries_no") == 1,
          "vidas=%d pos=%d mana=%d"
          % (sim.var("_lives"), sim.var("_cell_x"),
             sim.var("_time_left")))
    saved = []

    def on_level(s):
        if s.var("_level_no") == 3 and not saved:
            saved.append(1)
            settle_frame(s)
            save_images(s, PPM, PREVIEW)

    ok_win = bot_solve(sim, KEYS_KB, "M",
                       want_state=5, on_level=on_level)
    sim.run(1.5)
    check("bot resolve os 5 reinos (teclado)",
          ok_win and sim.var("_end_reason") == 1
          and sim.var("_wave_kills") == 5
          and sim.var("_drops_no") >= 5
          and sim.var("_score") >= 3000
          and sim.var("_lives") >= 1,
          "fim=%d reinos=%d cristais=%d sombras=%d "
          "tiros=%d mov=%d pts=%d vidas=%d"
          % (sim.var("_end_reason"),
             sim.var("_wave_kills"),
             sim.var("_drops_no"), sim.var("_hits_no"),
             sim.var("_shots_no"), sim.var("_moves_no"),
             sim.var("_score"), sim.var("_lives")))
    if not saved:
        save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do fim",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # golpe de espada: reino 1, pegar a
    # espada, avancar e atingir a sombra
    # alinhada a direita na fileira 4
    sim = Sim(); sim.run(3.0)
    tap(sim, "M"); sim.run(1.0)
    for ch in "PPPPQQPQ":
        step_key(sim, ch)
    charges = sim.var("_bullet_no")
    step_key(sim, "P")
    tap(sim, "M"); sim.run(0.8)
    check("espada atinge sombra",
          charges == 4
          and sim.var("_bullet_no") == 3
          and sim.var("_hits_no") == 1
          and sim.var("_enemy_no") == 0
          and sim.var("_score") == 50,
          "cargas %d->%d sombras=%d pts=%d"
          % (charges, sim.var("_bullet_no"),
             sim.var("_enemy_no"), sim.var("_score")))
    tap(sim, "T"); sim.run(1.0)
    check("T volta ao titulo", sim.var("_game_state") == 0)

    # ponte fragil quebra: reino 4, pegar
    # as botas, cruzar a lava e a ponte
    sim = Sim(); sim.run(3.0)
    for _ in range(3):
        tap(sim, "A"); sim.run(0.3)
    tap(sim, "M"); sim.run(1.0)
    for ch in "QQPQQIIOIIPPPPQQPP":
        step_key(sim, ch)
    grid = read_grid(sim)
    check("ponte fragil quebra ao sair",
          sim.var("_level_no") == 4
          and sim.var("_cell_x") == 7
          and sim.var("_cell_y") == 3
          and grid[3 * GW + 6] == 6
          and sim.var("_clues_no") == 1,
          "pos=%d,%d ponte=%d botas=%d"
          % (sim.var("_cell_x"), sim.var("_cell_y"),
             grid[3 * GW + 6], sim.var("_clues_no")))

    # joystick: reino 2 move nos 4 sentidos
    # (Q=baixo), depois resolve o reino 1
    sim = Sim(); sim.run(3.0)
    tap(sim, "A"); sim.run(0.4)
    tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_level_no") == 2
          and sim.var("_lives") == 3)
    step_key(sim, "Q"); step_key(sim, "Q")
    y_down = sim.var("_cell_y")
    step_key(sim, "I")
    y_up = sim.var("_cell_y")
    step_key(sim, "1"); step_key(sim, "Y")
    check("joystick move (1/Y/I) e Q=baixo desce",
          y_down == 3 and y_up == 2
          and sim.var("_cell_x") == 1,
          "y %d->%d x=%d" % (y_down, y_up,
                             sim.var("_cell_x")))
    tap(sim, "T"); sim.run(1.0)
    for _ in range(4):
        tap(sim, "A"); sim.run(0.3)
    tap(sim, "9"); sim.run(1.0)
    ok_l2 = bot_solve(sim, KEYS_JOY, "9", want_level=2)
    check("joystick resolve o reino 1",
          ok_l2 and sim.var("_level_no") == 2
          and sim.var("_drops_no") == 1,
          "reino=%d cristais=%d pts=%d vidas=%d"
          % (sim.var("_level_no"), sim.var("_drops_no"),
             sim.var("_score"), sim.var("_lives")))
    for _ in range(3):
        sim.run(1.5)
        hold(sim, "R", 1.2); sim.run(1.0)
    check("recomecos levam ao fim de jogo",
          sim.var("_game_state") == 5
          and sim.var("_lives") == 0
          and sim.var("_end_reason") == 2,
          "estado=%d vidas=%d fim=%d"
          % (sim.var("_game_state"), sim.var("_lives"),
             sim.var("_end_reason")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M"); sim.run(1.0)
    check("M volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
