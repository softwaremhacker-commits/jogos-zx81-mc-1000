#!/usr/bin/env python3
"""Smoke HAUNTED HOUSE (substituto de THE BLOOD OF DAWNWALKER, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: habilidade/spray, ajuda, movimento O/P/Q/A, spray com Z/M, bot BFS pega os 6 objetos e sai da casa 1 desviando/banindo fantasmas, fim parado, joystick (Y/1/I/Q, Q=baixo, fogo spray)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "haunted-house"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/haunted-house-sg6-screen.ppm" if SG6 else
    "/tmp/haunted-house-mono-screen.ppm" if MONO else
    "/tmp/haunted-house-screen.ppm")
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
             "_guard_speed", "_maze_cells", "_wave_kills",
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



def bot_clear_level(sim, keys, want_level, rounds=4000):
    """BFS pela casa (leitura, sem poke):
    vai ao objeto mais perto / saida,
    desvia de fantasmas e usa spray
    quando um encosta."""
    from collections import deque
    left, right, up, down, fire = keys
    for _ in range(rounds):
        if sim.var("_level_no") >= want_level:
            set_keys(sim, [])
            return True
        if sim.var("_game_state") != 2:
            set_keys(sim, [])
            return False
        px, py = sim.var("_cell_x"), sim.var("_cell_y")
        ghosts = [(arr(sim, "_guard_x", i),
                   arr(sim, "_guard_y", i))
                  for i in range(12)
                  if sim.byte("_guard_state", i) == 1]
        # spray se fantasma no alcance
        near = [g for g in ghosts
                if abs(g[0]-px)+abs(g[1]-py) <= 2]
        if near and sim.var("_lamp_left") > 0 \
                and sim.var("_invuln_no") == 0:
            set_keys(sim, [fire]); sim.run(0.12)
            set_keys(sim, []); sim.run(0.12)
            continue
        walls = set()
        for y in range(16):
            for x in range(16):
                b = sim.byte("_maze_cells",
                             y*2+(x//8))
                if (b >> (x % 8)) & 1:
                    walls.add((x, y))
        targets = [(arr(sim, "_treasure_x", i),
                    arr(sim, "_treasure_y", i))
                   for i in range(8)
                   if sim.byte("_treasure_state", i) == 1]
        if not targets:
            targets = [(sim.var("_exit_x"),
                        sim.var("_exit_y"))]
        danger = set(ghosts)
        for gx, gy in ghosts:
            danger.add((gx+1, gy)); danger.add((gx-1, gy))
            danger.add((gx, gy+1)); danger.add((gx, gy-1))
        # BFS com custo: perigo custa caro
        import heapq
        start = (px, py)
        dist = {start: 0}; prev = {}
        pq = [(0, start)]
        goal = None
        while pq:
            d, cur = heapq.heappop(pq)
            if cur in targets and cur != start:
                goal = cur; break
            if d > dist.get(cur, 9999):
                continue
            for dx, dy in [(1,0),(-1,0),(0,1),(0,-1)]:
                nxt = (cur[0]+dx, cur[1]+dy)
                if nxt in walls:
                    continue
                nd = d + (40 if nxt in danger else 1)
                if nd < dist.get(nxt, 9999):
                    dist[nxt] = nd; prev[nxt] = cur
                    heapq.heappush(pq, (nd, nxt))
        if goal is None:
            # ja sobre o alvo ou sem caminho
            set_keys(sim, []); sim.run(0.1); continue
        cur = goal
        while prev.get(cur, start) != start:
            cur = prev[cur]
        dx, dy = cur[0]-px, cur[1]-py
        key = right if dx > 0 else left if dx < 0 \
            else down if dy > 0 else up
        set_keys(sim, [key]); sim.run(0.06)
    set_keys(sim, [])
    return sim.var("_level_no") >= want_level


def settle_frame(sim):
    f0 = sim.var("_frame_no")
    for _ in range(40000):
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
        if sim.var("_frame_no") != f0:
            return


def idle_to_game_over(sim, rounds=500):
    set_keys(sim, [])
    for _ in range(rounds):
        if sim.var("_game_state") == 5:
            break
        sim.run(1.0)
    return sim.var("_game_state") == 5


def fire_check(sim, fire):
    shots0 = sim.var("_shots_no")
    set_keys(sim, [fire]); sim.run(0.7)
    set_keys(sim, []); sim.run(0.8)
    return sim.var("_shots_no") - shots0


def main():
    sim = Sim(); sim.run(3.0)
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
    for _ in range(4):
        tap(sim, "A"); sim.run(0.4)
    s0 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.4)
    tap(sim, "A"); sim.run(0.4)
    check("A gira habilidade 0-6",
          s3 == 3 and s0 == 0 and sim.var("_skill_mode") == 2,
          "%d %d %d" % (s3, s0, sim.var("_skill_mode")))
    tap(sim, "2"); sim.run(0.6); f1 = sim.var("_players_mode")
    tap(sim, "2"); sim.run(0.6)
    check("2 alterna alcance do spray 1/2",
          f1 == 1 and sim.var("_players_mode") == 2,
          "%d %d" % (f1, sim.var("_players_mode")))
    for _ in range(6):
        tap(sim, "A"); sim.run(0.3)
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
          and sim.var("_quota_no") == 6
          and sim.var("_lamp_left") == 6
          and sim.var("_cell_x") == 1
          and sim.var("_cell_y") == 14,
          "vidas=%d casa=%d obj=%d spray=%d cel=%d,%d"
          % (sim.var("_lives"), sim.var("_level_no"),
             sim.var("_quota_no"), sim.var("_lamp_left"),
             sim.var("_cell_x"), sim.var("_cell_y")))
    hold(sim, "P", 0.7); x_right = sim.var("_cell_x")
    hold(sim, "O", 0.7); x_back = sim.var("_cell_x")
    check("teclado move na casa (O/P)",
          x_right > 1 and x_back < x_right,
          "x 1->%d->%d" % (x_right, x_back))
    # volta a coluna 1 e testa Q=cima/A=baixo
    for _ in range(20):
        if sim.var("_cell_x") <= 1: break
        hold(sim, "O", 0.2)
    hold(sim, "Q", 0.7); y_up = sim.var("_cell_y")
    hold(sim, "A", 0.7); y_back = sim.var("_cell_y")
    check("teclado Q=cima A=baixo",
          y_up < 14 and y_back > y_up,
          "y 14->%d->%d" % (y_up, y_back))
    sh0 = sim.var("_lamp_left")
    shots = fire_check(sim, "Z")
    check("Z usa spray e gasta carga",
          shots >= 1 and sim.var("_lamp_left") < sh0,
          "tiros=%d carga %d->%d"
          % (shots, sh0, sim.var("_lamp_left")))
    shots = fire_check(sim, "M")
    check("M usa spray", shots >= 1, "tiros=%d" % shots)
    sim.run(1.0); settle_frame(sim)
    save_images(sim, PPM, PREVIEW)
    ok_level = bot_clear_level(
        sim, ("O", "P", "Q", "A", "M"), 2)
    check("bot pega 6 objetos e sai da casa 1",
          ok_level and sim.var("_score") >= 700
          and sim.var("_lives") >= 1,
          "casa=%d pts=%d vidas=%d banidos=%d"
          % (sim.var("_level_no"), sim.var("_score"),
             sim.var("_lives"), sim.var("_kills_no")))
    settle_frame(sim)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    if MONO:
        check("fiel preto sobre branco",
              cols[1] > cols[0], str(cols))
    ok_end = idle_to_game_over(sim)
    sim.run(1.5)
    check("fim de jogo parado (teclado)",
          ok_end and sim.var("_lives") == 0
          and sim.var("_deaths") >= 3
          and sim.var("_score") > 0,
          "vidas=%d mortes=%d pts=%d casa=%d fim=%d"
          % (sim.var("_lives"), sim.var("_deaths"),
             sim.var("_score"), sim.var("_level_no"),
             sim.var("_end_reason")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca/spray, Y/1
    # move, I=cima, Q=baixo
    sim = Sim(); sim.run(3.0)
    for _ in range(6):
        tap(sim, "A"); sim.run(0.3)
    tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_quota_no") == 6)
    hold(sim, "1", 0.7); x_right = sim.var("_cell_x")
    hold(sim, "Y", 0.7); x_back = sim.var("_cell_x")
    check("joystick move na casa (Y/1)",
          x_right > 1 and x_back < x_right,
          "x 1->%d->%d" % (x_right, x_back))
    for _ in range(20):
        if sim.var("_cell_x") <= 1: break
        hold(sim, "Y", 0.2)
    hold(sim, "I", 0.7); y_up = sim.var("_cell_y")
    hold(sim, "Q", 0.7); y_back = sim.var("_cell_y")
    check("joystick I=cima Q=baixo",
          y_up < 14 and y_back > y_up,
          "y 14->%d->%d" % (y_up, y_back))
    shots = fire_check(sim, "9")
    check("fogo do joystick usa spray", shots >= 1,
          "tiros=%d" % shots)
    ok_level = bot_clear_level(
        sim, ("Y", "1", "I", "Q", "9"), 2)
    check("joystick pega 6 objetos e sai",
          ok_level and sim.var("_score") >= 700,
          "casa=%d pts=%d vidas=%d banidos=%d"
          % (sim.var("_level_no"), sim.var("_score"),
             sim.var("_lives"), sim.var("_kills_no")))
    ok_end = idle_to_game_over(sim)
    sim.run(1.5)
    check("fim de jogo parado (joystick)",
          ok_end and sim.var("_lives") == 0
          and sim.var("_score") > 0,
          "vidas=%d pts=%d casa=%d fim=%d"
          % (sim.var("_lives"), sim.var("_score"),
             sim.var("_level_no"), sim.var("_end_reason")))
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
