#!/usr/bin/env python3
"""Smoke MIND VS MACHINE (substituto de Arc Raiders, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, move O/P/A/Z, atira com M, coleta nucleos e extrai 2 vezes (bot BFS desvia/atira nos robos), fim sem pokes, extracao pelo joystick (Q=baixo desce)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mind-vs-machine"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mind-vs-machine-sg6-screen.ppm" if SG6 else
    "/tmp/mind-vs-machine-mono-screen.ppm" if MONO else
    "/tmp/mind-vs-machine-screen.ppm")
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
             "_guard_speed", "_maze_cells",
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


WALLS = {(4,3),(4,4),(8,8),(8,9),(11,5),(11,6),
         (6,10),(13,3),(3,9),(12,10)}
CORES = [(6,6),(10,3),(13,9)]


def is_wall(x, y):
    return x <= 0 or y <= 0 or x >= 15 or y >= 12 \
        or (x, y) in WALLS


def bfs_step(start, targets, danger):
    from collections import deque
    q = deque([start])
    prev = {start: None}
    while q:
        cur = q.popleft()
        if cur in targets and cur != start:
            node = cur
            while prev[node] != start:
                node = prev[node]
            return node
        for dx, dy in ((1,0),(-1,0),(0,1),(0,-1)):
            nxt = (cur[0]+dx, cur[1]+dy)
            if nxt in prev:
                continue
            if nxt == (15, 6):
                if nxt not in targets:
                    continue
            elif is_wall(*nxt):
                continue
            if nxt in danger and nxt not in targets:
                continue
            prev[nxt] = cur
            q.append(nxt)
    return None


def play(sim, keys, want_cross=2):
    """Joga sem pokes: BFS ate os 3 nucleos
    desviando dos robos, depois a saida;
    repete ate want_cross extracoes."""
    left, right, up, down, fire = keys
    dirkey = {(1,0): right, (-1,0): left,
              (0,1): down, (0,-1): up}
    cores = list(CORES)
    preview_done = [0]
    bot_shots = [0]
    for _ in range(1600):
        if sim.var("_cross_no") >= want_cross:
            set_keys(sim, "")
            return True
        if sim.var("_game_state") != 2:
            set_keys(sim, "")
            if sim.var("_game_state") == 5:
                return sim.var("_cross_no") >= want_cross
            if not wait_state(sim, 2, max_sec=25):
                return False
            cores = list(CORES)
            continue
        if sim.var("_cross_no") >= 1 and preview_done[0] < 30:
            preview_done[0] += 1
            if preview_done[0] == 30:
                set_keys(sim, "")
                sim.run(1.0)
                save_images(sim, PPM, PREVIEW)
        px, py = sim.var("_cell_x"), sim.var("_cell_y")
        if (px, py) in cores:
            cores.remove((px, py))
        if sim.var("_clues_no") == 0 and len(cores) < 3 \
                and sim.var("_cross_no") < want_cross:
            # novo nivel apos extracao/captura total
            if sim.var("_phase_no") == 0 and px == 1:
                cores = list(CORES)
        robots = [((arr(sim, "_guard_x", i)) // 8,
                   (arr(sim, "_guard_y", i) - 24) // 12)
                  for i in range(4)
                  if arr(sim, "_guard_state", i)]
        danger = set()
        for rx, ry in robots:
            for dx in (-2,-1,0,1,2):
                for dy in (-2,-1,0,1,2):
                    if abs(dx) + abs(dy) <= 2:
                        danger.add((rx+dx, ry+dy))
        if bot_shots[0] < 3 and not sim.var("_phase_no"):
            for rx, ry in robots:
                d = abs(rx-px) + abs(ry-py)
                if d < 2 or d > 4:
                    continue
                if ry == py:
                    stepx = 1 if rx > px else -1
                    if any(is_wall(px+stepx*k, py)
                           for k in range(1, abs(rx-px))):
                        continue
                    key = dirkey[(stepx, 0)]
                elif rx == px:
                    stepy = 1 if ry > py else -1
                    if any(is_wall(px, py+stepy*k)
                           for k in range(1, abs(ry-py))):
                        continue
                    key = dirkey[(0, stepy)]
                else:
                    continue
                bot_shots[0] += 1
                set_keys(sim, key)
                sim.run(0.22)
                set_keys(sim, fire)
                sim.run(0.3)
                set_keys(sim, "")
                sim.run(0.5)
                break
            else:
                key = None
            if key is not None:
                continue
        if sim.var("_phase_no"):
            targets = {(15, 6)}
        else:
            targets = set(cores) if cores else {(15, 6)}
        nxt = bfs_step((px, py), targets, danger)
        if nxt is None:
            nxt = bfs_step((px, py), targets, set())
        if nxt is None:
            set_keys(sim, "")
            sim.run(0.3)
            continue
        step = dirkey[(nxt[0]-px, nxt[1]-py)]
        set_keys(sim, step)
        sim.run(0.22)
    set_keys(sim, "")
    return sim.var("_cross_no") >= want_cross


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
          and sim.var("_quota_no") == 3
          and sim.var("_lamp_left") == 3
          and sim.var("_guard_no") == 4
          and sim.var("_time_left") > 0,
          "tempo=%d robos=%d" % (sim.var("_time_left"),
                                  sim.var("_guard_no")))
    x0 = sim.var("_cell_x")
    hold(sim, "P", 0.65); x_right = sim.var("_cell_x")
    hold(sim, "O", 1.1); x_left = sim.var("_cell_x")
    check("teclado move direita (P) e esquerda (O)",
          x_right > x0 and x_left < x_right,
          "x %d -> %d -> %d" % (x0, x_right, x_left))
    y0 = sim.var("_cell_y")
    hold_until(sim, "Z", lambda: sim.var("_cell_y") > y0)
    y_down = sim.var("_cell_y")
    hold_until(sim, "A", lambda: sim.var("_cell_y") < y_down)
    y_up = sim.var("_cell_y")
    check("teclado desce (Z) e sobe (A)",
          y_down > y0 and y_up < y_down,
          "y %d -> %d -> %d" % (y0, y_down, y_up))
    hold_until(sim, "M", lambda: sim.var("_shots_no") >= 1)
    check("teclado atira (M)",
          sim.var("_shots_no") >= 1,
          "tiros=%d nucleos=%d" % (sim.var("_shots_no"),
                                 sim.var("_clues_no")))
    sim.run(1.5)
    ok_play = play(sim, ("O", "P", "A", "Z", "M"))
    sim.run(2.0)
    check("2 extracoes e vitoria (teclado)",
          ok_play and sim.var("_cross_no") >= 2
          and sim.var("_score") >= 500,
          "extracoes=%d mortes=%d pts=%d tiros=%d estado=%d"
          % (sim.var("_cross_no"), sim.var("_deaths"),
             sim.var("_score"), sim.var("_shots_no"),
             sim.var("_game_state")))
    check("coletou nucleos e extraiu", sim.var("_cross_no") >= 2,
          "extracoes=%d robos=%d" % (sim.var("_cross_no"), sim.var("_hits_no")))
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_end = wait_state(sim, 5, max_sec=120)
    check("fim de jogo sem pokes",
          ok_end and sim.var("_cross_no") >= 2,
          "extracoes=%d mortes=%d pts=%d"
          % (sim.var("_cross_no"), sim.var("_deaths"),
             sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca e atira,
    # Y/1 esquerda/direita, I sobe, Q desce
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_quota_no") == 3)
    x0 = sim.var("_cell_x")
    hold(sim, "1", 0.65); x_right = sim.var("_cell_x")
    hold(sim, "Y", 1.1); x_left = sim.var("_cell_x")
    check("joystick direita (1) e esquerda (Y)",
          x_right > x0 and x_left < x_right,
          "x %d -> %d -> %d" % (x0, x_right, x_left))
    y0 = sim.var("_cell_y")
    hold_until(sim, "Q", lambda: sim.var("_cell_y") > y0)
    y_down = sim.var("_cell_y")
    hold_until(sim, "I", lambda: sim.var("_cell_y") < y_down)
    y_up = sim.var("_cell_y")
    check("joystick desce (Q=baixo) e sobe (I)",
          y_down > y0 and y_up < y_down,
          "y %d -> %d -> %d" % (y0, y_down, y_up))
    hold_until(sim, "9", lambda: sim.var("_shots_no") >= 1)
    check("joystick atira (fogo)",
          sim.var("_shots_no") >= 1,
          "tiros=%d estado=%d" % (sim.var("_shots_no"),
                                   sim.var("_game_state")))
    sim.run(1.5)
    ok_play = play(sim, ("Y", "1", "I", "Q", "9"),
                   want_cross=1)
    check("extracao pelo joystick (Q=baixo)",
          ok_play and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 100,
          "extracoes=%d mortes=%d pts=%d tiros=%d"
          % (sim.var("_cross_no"), sim.var("_deaths"),
             sim.var("_score"), sim.var("_shots_no")))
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
