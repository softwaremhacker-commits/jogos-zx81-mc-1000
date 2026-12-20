#!/usr/bin/env python3
"""Smoke COBRA (substituto de Wuchang: Fallen Feathers, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, dirige Q/O/A/P, veneno M, autopiloto BFS come 10 sapos ate a fase 2, fim sem pokes, fase pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cobra-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cobra-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/cobra-zx81-mono-screen.ppm" if MONO else
    "/tmp/cobra-zx81-screen.ppm")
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
             "_guard_speed", "_snake_x", "_snake_y", "_snake_len", "_dir_no",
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


DIRS = [(1, 0), (-1, 0), (0, -1), (0, 1)]  # 0R 1L 2U 3D
OPP = [1, 0, 3, 2]


def blocked_cells(sim):
    blocked = set()
    for x in range(16):
        blocked.add((x, 0)); blocked.add((x, 18))
    for y in range(19):
        blocked.add((0, y)); blocked.add((15, y))
    for i in range(12):
        if arr(sim, "_guard_state", i):
            blocked.add((arr(sim, "_guard_x", i),
                         arr(sim, "_guard_y", i)))
    n = sim.var("_snake_len")
    for i in range(1, n - 1):       # cauda sai
        blocked.add((arr(sim, "_snake_x", i),
                     arr(sim, "_snake_y", i)))
    return blocked


def bfs_dir(sim):
    start = (arr(sim, "_snake_x", 0), arr(sim, "_snake_y", 0))
    goal = (arr(sim, "_treasure_x", 0),
            arr(sim, "_treasure_y", 0))
    blocked = blocked_cells(sim)
    blocked.discard(goal)
    cur = sim.var("_dir_no")
    from collections import deque
    q = deque([start])
    prev = {start: None}
    first = {}
    while q:
        cell = q.popleft()
        if cell == goal:
            break
        for d, (dx, dy) in enumerate(DIRS):
            nxt = (cell[0] + dx, cell[1] + dy)
            if nxt in prev or nxt in blocked:
                continue
            if cell == start and d == OPP[cur]:
                continue
            prev[nxt] = cell
            first[nxt] = d if cell == start else first[cell]
            q.append(nxt)
    if goal in first:
        return first[goal]
    # sem caminho: vizinho livre qualquer
    for d, (dx, dy) in enumerate(DIRS):
        nxt = (start[0] + dx, start[1] + dy)
        if d != OPP[cur] and nxt not in blocked:
            return d
    return cur


def drive(sim, keys, want_level=2):
    """Pilota sem pokes: BFS ate o sapo,
    lendo cobra/flores da memoria."""
    key_for = [keys[1], keys[0], keys[2], keys[3]]
    saved = [False]
    for _ in range(1400):
        if sim.var("_level_no") >= want_level:
            set_keys(sim, "")
            return True, saved[0]
        if sim.var("_game_state") != 2:
            set_keys(sim, "")
            if not wait_state(sim, 2, max_sec=20):
                return False, saved[0]
            continue
        if sim.var("_treasure_got") >= 5 and not saved[0]:
            save_images(sim, PPM, PREVIEW)
            saved[0] = True
        set_keys(sim, key_for[bfs_dir(sim)])
        sim.run(0.15)
    set_keys(sim, "")
    return sim.var("_level_no") >= want_level, saved[0]


def hold_until_dir(sim, ch, want, max_sec=4.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while sim.var("_dir_no") != want and t < max_sec:
        sim.run(0.1); t += 0.1
    sim.run(0.3)
    sim.pressed[line] &= ~mask
    return sim.var("_dir_no")


def hold_until_lamp(sim, ch, want, max_sec=4.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while sim.var("_lamp_left") != want and t < max_sec:
        sim.run(0.1); t += 0.1
    sim.run(0.3)
    sim.pressed[line] &= ~mask
    return sim.var("_lamp_left")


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
    tap(sim, "M"); sim.run(0.5)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_quota_no") == 10
          and sim.var("_lamp_left") == 3
          and sim.var("_time_left") > 0,
          "vidas=%d tempo=%d sapos=%d comp=%d"
          % (sim.var("_lives"), sim.var("_time_left"),
             sim.var("_treasure_got"), sim.var("_snake_len")))
    # direcoes O/P/Q/A: sobe, esquerda, desce, direita
    y0 = sim.var("_cell_y")
    hold_until_dir(sim, "Q", 2); y_up = sim.var("_cell_y")
    d_up = sim.var("_dir_no")
    x0 = sim.var("_cell_x")
    hold_until_dir(sim, "O", 1); x_left = sim.var("_cell_x")
    d_left = sim.var("_dir_no")
    hold_until_dir(sim, "A", 3); y_down = sim.var("_cell_y")
    d_down = sim.var("_dir_no")
    hold_until_dir(sim, "P", 0); x_right = sim.var("_cell_x")
    d_right = sim.var("_dir_no")
    check("teclado dirige Q/O/A/P",
          [d_up, d_left, d_down, d_right] == [2, 1, 3, 0]
          and y_up < y0 and x_right > x_left,
          "y %d->%d->%d x %d->%d->%d dirs %s estado %d"
          % (y0, y_up, y_down, x0, x_left, x_right,
             [d_up, d_left, d_down, d_right],
             sim.var("_game_state")))
    hold_until_lamp(sim, "M", 2); sim.run(0.8)
    check("teclado veneno (M)",
          sim.var("_lamp_left") == 2
          and sim.var("_reveal_no") >= 1,
          "venenos=%d usos=%d estado=%d"
          % (sim.var("_lamp_left"), sim.var("_reveal_no"),
             sim.var("_game_state")))
    ok_drive, saved = drive(sim, ("O", "P", "Q", "A"))
    sim.run(1.5)
    if not saved:
        save_images(sim, PPM, PREVIEW)
    check("fase completa (teclado)",
          ok_drive and sim.var("_cross_no") >= 1
          and sim.var("_level_no") == 2
          and sim.var("_score") >= 200,
          "fases=%d pts=%d mortes=%d nivel=%d "
          "sapos=%d ratos=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no"),
             sim.var("_hits_no"), sim.var("_clues_no")))
    check("comeu os 10 sapos", sim.var("_hits_no") >= 10,
          "sapos=%d" % sim.var("_hits_no"))
    cols = sim.colors()
    for _ in range(20):
        if sum(1 for c in cols if c > 50) >= (2 if MONO else 3):
            break
        sim.run(0.5)
        cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_end = wait_state(sim, 5, max_sec=760)
    check("fim de jogo sem pokes",
          ok_end and sim.var("_deaths") >= 3
          and sim.var("_lives") == 0
          and sim.var("_cross_no") >= 1,
          "mortes=%d vidas=%d nivel=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_level_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca e cospe veneno,
    # Y/1/I/Q dirigem (Q=baixo)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_quota_no") == 10)
    y0 = sim.var("_cell_y")
    hold_until_dir(sim, "I", 2); y_up = sim.var("_cell_y")
    d_up = sim.var("_dir_no")
    x0 = sim.var("_cell_x")
    hold_until_dir(sim, "Y", 1); x_left = sim.var("_cell_x")
    d_left = sim.var("_dir_no")
    hold_until_dir(sim, "Q", 3); y_down = sim.var("_cell_y")
    d_down = sim.var("_dir_no")
    hold_until_dir(sim, "1", 0); x_right = sim.var("_cell_x")
    d_right = sim.var("_dir_no")
    check("joystick dirige I/Y/Q/1 (Q=baixo)",
          [d_up, d_left, d_down, d_right] == [2, 1, 3, 0]
          and y_up < y0 and x_right > x_left,
          "y %d->%d->%d x %d->%d->%d"
          % (y0, y_up, y_down, x0, x_left, x_right))
    hold_until_lamp(sim, "9", 2); sim.run(0.8)
    check("joystick veneno (fogo)",
          sim.var("_lamp_left") == 2
          and sim.var("_reveal_no") >= 1,
          "venenos=%d usos=%d estado=%d vidas=%d"
          % (sim.var("_lamp_left"), sim.var("_reveal_no"),
             sim.var("_game_state"), sim.var("_lives")))
    ok_drive, _saved = drive(sim, ("Y", "1", "I", "Q"))
    check("fase pelo joystick (Q=baixo)",
          ok_drive and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 200
          and sim.var("_level_no") == 2,
          "fases=%d pts=%d mortes=%d nivel=%d sapos=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no"),
             sim.var("_hits_no")))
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
