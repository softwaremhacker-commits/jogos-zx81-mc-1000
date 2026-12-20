#!/usr/bin/env python3
"""Smoke DAYLIGHT ROBBERY (substituto de Mafia: The Old Country, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, anda O/P/A/Z, abre cofres com M (bot BFS pelo labirinto lido da memoria), foge pela saida (banco 2), fim sem pokes, assalto pelo joystick (Q=baixo desce)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "daylight-robbery"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/daylight-robbery-sg6-screen.ppm" if SG6 else
    "/tmp/daylight-robbery-mono-screen.ppm" if MONO else
    "/tmp/daylight-robbery-screen.ppm")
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


def maze(sim):
    base = symbols["_maze_cells"]
    return [bytes(sim.m.memory[base + y * 16: base + y * 16 + 16])
            for y in range(13)]


def bfs_path(grid, start, goals, blocked):
    from collections import deque
    prev = {start: None}
    q = deque([start])
    while q:
        cur = q.popleft()
        if cur in goals:
            path = []
            while cur is not None:
                path.append(cur)
                cur = prev[cur]
            return list(reversed(path))
        x, y = cur
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n in prev or n in blocked:
                continue
            if not (0 <= n[0] < 16 and 0 <= n[1] < 13):
                continue
            if grid[n[1]][n[0]] == ord('#'):
                continue
            prev[n] = cur
            q.append(n)
    return None


def hold_until(sim, ch, fn, attempts=8):
    for _ in range(attempts):
        if fn():
            return True
        hold(sim, ch, 0.6)
        sim.run(0.4)
    return fn()


def rob(sim, keys, want_level=2):
    """Assalta sem pokes: BFS pelo labirinto
    lido da memoria, desvia dos guardas,
    abre cada cofre e foge pela saida."""
    left, right, up, down, fire = keys
    dirkey = {(1, 0): right, (-1, 0): left,
              (0, 1): down, (0, -1): up}
    cracked = [False]
    preview_delay = [0]
    for _ in range(1400):
        if sim.var("_hits_no") >= 2 and sim.var("_game_state") == 2:
            preview_delay[0] += 1
            if preview_delay[0] == 25:
                save_images(sim, PPM, PREVIEW)
        if sim.var("_level_no") >= want_level:
            set_keys(sim, "")
            return True, cracked[0]
        if sim.var("_game_state") != 2:
            set_keys(sim, "")
            if not wait_state(sim, 2, max_sec=25):
                return False, cracked[0]
            continue
        grid = maze(sim)
        px, py = sim.var("_cell_x"), sim.var("_cell_y")
        safes = []
        for i in range(6):
            if arr(sim, "_treasure_state", i):
                safes.append((arr(sim, "_treasure_x", i) // 8,
                              (arr(sim, "_treasure_y", i) - 24) // 12))
        guards = []
        for i in range(4):
            if arr(sim, "_guard_state", i):
                guards.append((arr(sim, "_guard_x", i) // 8,
                               (arr(sim, "_guard_y", i) - 24) // 12))
        # cofre ao alcance: abre
        near = [s for s in safes
                if abs(s[0] - px) + abs(s[1] - py) <= 1]
        if near:
            set_keys(sim, fire)
            sim.run(0.35)
            set_keys(sim, "")
            sim.run(0.35)
            cracked[0] = True
            continue
        if safes:
            goals = set(safes)
        else:
            goals = {(sim.var("_exit_x") // 8,
                      (sim.var("_exit_y") - 24) // 12)}
        blocked = set()
        for gx, gy in guards:
            blocked.add((gx, gy))
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                blocked.add((gx + dx, gy + dy))
        blocked.discard((px, py))
        path = bfs_path(grid, (px, py), goals, blocked)
        if path is None:
            path = bfs_path(grid, (px, py), goals, set())
        if path is None or len(path) < 2:
            sim.run(0.3)
            continue
        step = (path[1][0] - px, path[1][1] - py)
        set_keys(sim, dirkey[step])
        sim.run(0.22)
    set_keys(sim, "")
    return sim.var("_level_no") >= want_level, cracked[0]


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
          and sim.var("_quota_no") == 4
          and sim.var("_lamp_left") == 4
          and sim.var("_time_left") > 0,
          "vidas=%d tempo=%d cofres=%d"
          % (sim.var("_lives"), sim.var("_time_left"),
             sim.var("_treasure_left")))
    x0 = sim.var("_cell_x")
    hold(sim, "P", 0.65); x_right = sim.var("_cell_x")
    hold(sim, "O", 1.1); x_left = sim.var("_cell_x")
    check("teclado anda direita (P) e esquerda (O)",
          x_right > x0 and x_left < x_right,
          "x %d -> %d -> %d" % (x0, x_right, x_left))
    hold_until(sim, "O", lambda: sim.var("_cell_x") <= 1)
    y0 = sim.var("_cell_y")
    hold_until(sim, "Z", lambda: sim.var("_cell_y") > y0)
    y_down = sim.var("_cell_y")
    hold_until(sim, "A", lambda: sim.var("_cell_y") < y_down)
    y_up = sim.var("_cell_y")
    check("teclado desce (Z) e sobe (A)",
          y_down > y0 and y_up < y_down,
          "y %d -> %d -> %d" % (y0, y_down, y_up))
    hold_until(sim, "M", lambda: sim.var("_shots_no") >= 1)
    check("teclado tenta abrir cofre (M)",
          sim.var("_shots_no") >= 1,
          "tentativas=%d cofres=%d"
          % (sim.var("_shots_no"), sim.var("_clues_no")))
    ok_drive, saved = rob(sim, ("O", "P", "A", "Z", "M"))
    sim.run(2.0)
    check("assalto completo (teclado)",
          ok_drive and sim.var("_cross_no") >= 1
          and sim.var("_level_no") == 2
          and sim.var("_score") >= 600,
          "fugas=%d pts=%d mortes=%d banco=%d "
          "cofres=%d tentativas=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no"),
             sim.var("_hits_no"), sim.var("_shots_no")))
    check("abriu os cofres", sim.var("_hits_no") >= 4,
          "cofres=%d" % sim.var("_hits_no"))
    sim.run(2.0)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_end = wait_state(sim, 5, max_sec=760)
    check("fim de jogo sem pokes",
          ok_end and sim.var("_deaths") >= 3
          and sim.var("_lives") == 0
          and sim.var("_cross_no") >= 1,
          "mortes=%d vidas=%d banco=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_level_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca e abre cofre,
    # Y/1 esquerda/direita, I sobe, Q desce
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_quota_no") == 4)
    x0 = sim.var("_cell_x")
    hold(sim, "1", 0.65); x_right = sim.var("_cell_x")
    hold(sim, "Y", 1.1); x_left = sim.var("_cell_x")
    check("joystick direita (1) e esquerda (Y)",
          x_right > x0 and x_left < x_right,
          "x %d -> %d -> %d" % (x0, x_right, x_left))
    hold_until(sim, "Y", lambda: sim.var("_cell_x") <= 1)
    y0 = sim.var("_cell_y")
    hold_until(sim, "Q", lambda: sim.var("_cell_y") > y0)
    y_down = sim.var("_cell_y")
    hold_until(sim, "I", lambda: sim.var("_cell_y") < y_down)
    y_up = sim.var("_cell_y")
    check("joystick desce (Q=baixo) e sobe (I)",
          y_down > y0 and y_up < y_down,
          "y %d -> %d -> %d" % (y0, y_down, y_up))
    hold_until(sim, "9", lambda: sim.var("_shots_no") >= 1)
    check("joystick tenta abrir cofre (fogo)",
          sim.var("_shots_no") >= 1,
          "tentativas=%d estado=%d vidas=%d"
          % (sim.var("_shots_no"),
             sim.var("_game_state"), sim.var("_lives")))
    ok_drive, _saved = rob(sim, ("Y", "1", "I", "Q", "9"))
    check("assalto pelo joystick (Q=baixo)",
          ok_drive and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 600
          and sim.var("_level_no") == 2,
          "fugas=%d pts=%d mortes=%d banco=%d "
          "cofres=%d"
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
