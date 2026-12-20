"""Smoke CHEVALIER ARTHUR (substituto de Dune: Awakening, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores no titulo, ajuda, move O/P/A/Z, arremessa a lanca M, vence o dragao alinhando a lanca (safe_up) ate o nivel 2, nevoa de Morgana, fim sem pokes, e missao pelo joystick (Q=baixo)."""
"""Smoke CHEVALIER ARTHUR (substituto de Dune: Awakening, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores no titulo, ajuda, move O/P/A/Z, arremessa a lanca M, vence o dragao alinhando a lanca (safe_up) ate o nivel 2, nevoa de Morgana, fim sem pokes, e missao pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "chevalier-arthur"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/chevalier-arthur-sg6-screen.ppm" if SG6 else
    "/tmp/chevalier-arthur-mono-screen.ppm" if MONO else
    "/tmp/chevalier-arthur-screen.ppm")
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
             "_timer_no", "_cross_no", "_safe_up",
             "_phase_no", "_kills_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player", "_boss_x", "_boss_y",
             "_boss_hp", "_facing_no", "_mini_no",
             "_target_y", "_mini_x", "_mini_y",
             "_mini_state",
             "_gust_no", "_ticks", "__BSS_END_head"):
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


def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] &= ~m1
    sim.pressed[l2] &= ~m2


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


def wait_var(sim, name, want, max_sec=30):
    t = 0.0
    while sim.var(name) < want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var(name) >= want



def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def rock(cx, cy):
    if cx <= 0 or cx >= 15 or cy <= 0 or cy >= 10:
        return True
    if cx == 4 and 2 <= cy <= 6 and cy != 4:
        return True
    if cx == 11 and 3 <= cy <= 7 and cy != 5:
        return True
    if cy == 4 and 7 <= cx <= 8:
        return True
    if cy == 7 and 7 <= cx <= 8:
        return True
    if (cx, cy) in ((7, 2), (8, 8)):
        return True
    return False


def bfs(sim, start, goal):
    from collections import deque
    blocked = {(sim.var("_boss_x"), sim.var("_boss_y"))}
    for i in range(3):
        if arr(sim, "_mini_state", i):
            blocked.add((arr(sim, "_mini_x", i),
                         arr(sim, "_mini_y", i)))
    blocked.discard(start)
    q = deque([start])
    prev = {start: None}
    while q:
        c = q.popleft()
        if c == goal:
            break
        for d in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (c[0] + d[0], c[1] + d[1])
            if n not in prev and not rock(*n) \
                    and n not in blocked:
                prev[n] = c
                q.append(n)
    if goal not in prev:
        return []
    path = []
    c = goal
    while c:
        path.append(c)
        c = prev[c]
    return path[::-1]


def line_clear(a, b):
    if a[1] == b[1]:
        step = 1 if b[0] > a[0] else -1
        x = a[0] + step
        while x != b[0]:
            if rock(x, a[1]):
                return False
            x += step
        return True
    if a[0] == b[0]:
        step = 1 if b[1] > a[1] else -1
        y = a[1] + step
        while y != b[1]:
            if rock(a[0], y):
                return False
            y += step
        return True
    return False


def hunt(sim, keys):
    """Missao guiada pela tela (celulas de
    Arthur/dragao e safe_up), como um
    jogador: BFS ate uma posicao alinhada
    com linha limpa, encara e arremessa.
    Sem pokes; morte mantem o HP do boss."""
    left, right, up, down, fire = keys
    for _ in range(600):
        if sim.var("_level_no") >= 2:
            return True
        if sim.var("_game_state") != 2:
            if not wait_state(sim, 2, max_sec=20):
                return False
            continue
        if sim.var("_safe_up"):
            hop_tap(sim, fire)
            sim.run(1.6)
            continue
        start = (sim.var("_cell_x"), sim.var("_cell_y"))
        boss = (sim.var("_boss_x"), sim.var("_boss_y"))
        if abs(boss[0] - start[0]) + abs(boss[1] - start[1]) <= 2:
            # perto demais sem tiro limpo: foge
            # para a celula alcancavel mais longe
            far = None
            for gy in range(1, 10):
                for gx in range(1, 15):
                    if rock(gx, gy):
                        continue
                    path = bfs(sim, start, (gx, gy))
                    if len(path) < 2 or len(path) > 5:
                        continue
                    dist = abs(gx - boss[0]) + abs(gy - boss[1])
                    if far is None or dist > far[0]:
                        far = (dist, path)
            if far is not None:
                nx, ny = far[1][1]
                if nx < start[0]:
                    hop_tap(sim, left)
                elif nx > start[0]:
                    hop_tap(sim, right)
                elif ny < start[1]:
                    hop_tap(sim, up)
                else:
                    hop_tap(sim, down)
                continue
        best = None
        for d in range(2, 7):
            for goal in ((boss[0] - d, boss[1]),
                         (boss[0] + d, boss[1]),
                         (boss[0], boss[1] - d),
                         (boss[0], boss[1] + d)):
                if rock(*goal) or goal == boss:
                    continue
                if not line_clear(goal, boss):
                    continue
                path = bfs(sim, start, goal)
                if not path:
                    continue
                cost = len(path) + d * 0.1
                if best is None or cost < best[0]:
                    best = (cost, path, goal)
        if best is None:
            sim.run(0.6)
            continue
        path = best[1]
        if len(path) < 2:
            # alinhado mas sem encarar: passo
            # em direcao ao dragao encara
            if boss[0] > start[0]:
                hop_tap(sim, right)
            elif boss[0] < start[0]:
                hop_tap(sim, left)
            elif boss[1] > start[1]:
                hop_tap(sim, down)
            else:
                hop_tap(sim, up)
            continue
        nx, ny = path[1]
        if nx < start[0]:
            hop_tap(sim, left)
        elif nx > start[0]:
            hop_tap(sim, right)
        elif ny < start[1]:
            hop_tap(sim, up)
        else:
            hop_tap(sim, down)
    return sim.var("_level_no") >= 2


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
          and sim.var("_quota_no") == 7
          and sim.var("_boss_hp") == 7
          and sim.var("_time_left") > 0,
          "vidas=%d tempo=%d dragao=%d celula=%d,%d"
          % (sim.var("_lives"), sim.var("_time_left"),
             sim.var("_boss_hp"), sim.var("_cell_x"),
             sim.var("_cell_y")))
    hop_tap(sim, "O"); cx_left = sim.var("_cell_x")
    hop_tap(sim, "P"); cx_right = sim.var("_cell_x")
    check("teclado esquerda (O) e direita (P)",
          cx_left == 1 and cx_right == 2,
          "celula x %d -> %d" % (cx_left, cx_right))
    hop_tap(sim, "A"); cy_up = sim.var("_cell_y")
    hop_tap(sim, "Z"); cy_down = sim.var("_cell_y")
    check("teclado sobe (A) e desce (Z)",
          cy_up == 7 and cy_down == 8,
          "celula y %d -> %d" % (cy_up, cy_down))
    shots0 = sim.var("_shots_no")
    hop_tap(sim, "M"); sim.run(0.8)
    check("teclado arremessa a lanca (M)",
          sim.var("_shots_no") > shots0,
          "acoes=%d" % sim.var("_shots_no"))
    ok_hunt = hunt(sim, ("O", "P", "A", "Z", "M"))
    check("missao completa (teclado)",
          ok_hunt and sim.var("_cross_no") >= 1
          and sim.var("_level_no") == 2
          and sim.var("_score") >= 500,
          "dragoes=%d pts=%d mortes=%d nivel=%d dragao=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no"),
             sim.var("_boss_hp")))
    sim.run(2.37)
    # preview so com o dragao visivel na
    # caixa dela (nao capturar o meio do
    # redesenho incremental); sem pokes
    for _ in range(80):
        bx = sim.var("_boss_x"); by = sim.var("_boss_y")
        if SG6:
            n = sum(1 for ey in range((24 + by * 12) // 4,
                                      (24 + by * 12) // 4 + 3)
                    for ex in range((bx * 8 - 8) // 2,
                                    (bx * 8 - 8) // 2 + 12)
                    if sim.pixel(ex, ey) == 3)
            visible = n > 4
        elif MONO:
            n = sum(1 for y in range(24 + by * 12, 36 + by * 12)
                    for x in range(bx * 8 - 8, bx * 8 + 16)
                    if sim.pixel(x, y) == 1)
            visible = n > 40
        else:
            n = sum(1 for y in range(24 + by * 12, 36 + by * 12)
                    for x in range(bx * 8 - 8, bx * 8 + 16)
                    if sim.pixel(x, y) == 3)
            visible = n > 40
        if visible:
            break
        sim.run(0.05)
    sim.run(0.31)  # fora do redesenho do placar
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_end = wait_state(sim, 5, max_sec=400)
    check("fim de jogo sem pokes",
          ok_end and sim.var("_deaths") >= 3
          and sim.var("_lives") == 0
          and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 500,
          "mortes=%d vidas=%d nivel=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_level_no"), sim.var("_score")))
    check("nevoa de Morgana ocorreu",
          sim.var("_gust_no") >= 1,
          "nevoas=%d" % sim.var("_gust_no"))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca e arremessa,
    # Y/1 movem, I sobe, Q desce (Q=baixo)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_boss_hp") == 7)
    hop_tap(sim, "Y"); cx_left = sim.var("_cell_x")
    hop_tap(sim, "1"); cx_right = sim.var("_cell_x")
    check("joystick esquerda (Y) e direita (1)",
          cx_left == 1 and cx_right == 2,
          "celula x %d -> %d" % (cx_left, cx_right))
    hop_tap(sim, "I"); cy_up = sim.var("_cell_y")
    hop_tap(sim, "Q"); cy_down = sim.var("_cell_y")
    check("joystick sobe (I) e desce (Q=baixo)",
          cy_up == 7 and cy_down == 8,
          "celula y %d -> %d" % (cy_up, cy_down))
    ok_hunt = hunt(sim, ("Y", "1", "I", "Q", "9"))
    check("missao completa pelo joystick (Q=baixo)",
          ok_hunt and sim.var("_cross_no") >= 1
          and sim.var("_score") >= 500
          and sim.var("_level_no") == 2,
          "dragoes=%d pts=%d mortes=%d nivel=%d"
          % (sim.var("_cross_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_level_no")))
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
