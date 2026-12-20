#!/usr/bin/env python3
"""Smoke DEFLEXX II (substituto de TUROK: ORIGINS, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: habilidade/alvos, ajuda, bola andando sozinha, O poe / e P poe barra invertida desviando 90 graus, pausa, bot BFS planeja desvios e toca os 4 alvos em ordem fechando o nivel 1, fim parado, joystick (esquerda/cima/fogo /, direita/baixo barra, Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "deflexx-ii"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/deflexx-ii-sg6-screen.ppm" if SG6 else
    "/tmp/deflexx-ii-mono-screen.ppm" if MONO else
    "/tmp/deflexx-ii-screen.ppm")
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
             "_defl_cells", "_ball_dx", "_ball_dy",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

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



DIRS = [(1, 0), (0, 1), (-1, 0), (0, -1)]  # R D L U


def deflect(d, kind):
    # 1=/ : R->U U->R L->D D->L ; 2=barra: R->D D->R L->U U->L
    if kind == 1:
        return {0: 3, 3: 0, 2: 1, 1: 2}[d]
    return {0: 1, 1: 0, 2: 3, 3: 2}[d]


def read_field(sim):
    walls = set()
    for y in range(16):
        for x in range(16):
            b = sim.byte("_maze_cells", y * 2 + (x // 8))
            if (b >> (x % 8)) & 1:
                walls.add((x, y))
    defl = {}
    for y in range(16):
        for x in range(16):
            idx = y * 16 + x
            v = (sim.byte("_defl_cells", idx // 4)
                 >> ((idx % 4) * 2)) & 3
            if v:
                defl[(x, y)] = v
    return walls, defl


def plan_first_action(sim):
    """BFS (x,y,dir,recem-colocado) ate o alvo atual;
    devolve 0=nada, 1=por /, 2=por barra agora."""
    import heapq
    walls, defl = read_field(sim)
    sx, sy = sim.var("_cell_x"), sim.var("_cell_y")
    sd = sim.var("_facing_no")
    tx, ty = sim.var("_target_x"), sim.var("_target_y")
    start = (sx, sy, sd, 0)
    dist = {start: 0}
    prev = {}
    act = {}
    pq = [(0, start)]
    goal = None
    while pq:
        d, cur = heapq.heappop(pq)
        if d > dist.get(cur, 9999):
            continue
        x, y, dr, placed = cur
        if (x, y) == (tx, ty) and cur != start:
            goal = cur
            break
        # acao: colocar defletor nesta celula
        if not placed and (x, y) not in defl \
                and (x, y) != (tx, ty):
            for kind in (1, 2):
                nxt = (x, y, deflect(dr, kind), 1)
                nd = d + 4
                if nd < dist.get(nxt, 9999):
                    dist[nxt] = nd
                    prev[nxt] = cur
                    act[nxt] = kind
                    heapq.heappush(pq, (nd, nxt))
        # acao: andar um passo
        dx, dy = DIRS[dr]
        nx, ny = x + dx, y + dy
        if (nx, ny) in walls or not (0 <= nx < 16
                                     and 0 <= ny < 16):
            nxt = (x, y, (dr + 2) % 4, 0)
        elif (nx, ny) in defl:
            nxt = (nx, ny, deflect(dr, defl[(nx, ny)]), 0)
        else:
            nxt = (nx, ny, dr, 0)
        nd = d + 1
        if nd < dist.get(nxt, 9999):
            dist[nxt] = nd
            prev[nxt] = cur
            act[nxt] = 0
            heapq.heappush(pq, (nd, nxt))
    if goal is None:
        return 0
    cur = goal
    while prev.get(cur, start) != start:
        cur = prev[cur]
    return act.get(cur, 0)


def bot_clear_level(sim, slash_key, back_key, want_level,
                    rounds=6000):
    """Sem pokes: a cada mudanca da bola, replana por
    BFS e aperta a tecla do defletor quando o plano
    pede colocacao imediata."""
    last = None
    for _ in range(rounds):
        if sim.var("_level_no") >= want_level:
            set_keys(sim, [])
            return True
        if sim.var("_game_state") != 2:
            set_keys(sim, [])
            return False
        state = (sim.var("_cell_x"), sim.var("_cell_y"),
                 sim.var("_facing_no"),
                 sim.var("_phase_no"),
                 sim.var("_shots_no"))
        if state != last:
            last = state
            action = plan_first_action(sim)
            if action:
                key = slash_key if action == 1 else back_key
                shots0 = sim.var("_shots_no")
                set_keys(sim, [key])
                for _ in range(12):
                    sim.run(0.03)
                    if sim.var("_shots_no") > shots0:
                        break
                set_keys(sim, [])
                last = None
                continue
        sim.run(0.03)
    set_keys(sim, [])
    return sim.var("_level_no") >= want_level


def place_check(sim, key):
    """Aperta a tecla e devolve (colocou, dir antes,
    dir depois)."""
    shots0 = sim.var("_shots_no")
    dir0 = sim.var("_facing_no")
    for _attempt in range(4):
        set_keys(sim, [key])
        for _ in range(16):
            sim.run(0.03)
            if sim.var("_shots_no") > shots0:
                break
        set_keys(sim, [])
        if sim.var("_shots_no") > shots0:
            break
        # celula ocupada: espera a bola sair e tenta
        cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
        for _ in range(40):
            sim.run(0.05)
            if (sim.var("_cell_x"), sim.var("_cell_y")) \
                    != (cx, cy):
                break
    sim.run(0.1)
    return (sim.var("_shots_no") > shots0, dir0,
            sim.var("_facing_no"))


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
    check("2 alterna alvos 3/4",
          f1 == 3 and sim.var("_players_mode") == 4,
          "%d %d" % (f1, sim.var("_players_mode")))
    for _ in range(5):
        tap(sim, "A"); sim.run(0.3)
    check("habilidade 0 para o bot",
          sim.var("_skill_mode") == 0,
          "hab=%d" % sim.var("_skill_mode"))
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
          and sim.var("_quota_no") == 4
          and sim.var("_lamp_left") == 40
          and sim.var("_cell_y") == 8
          and sim.var("_facing_no") == 0,
          "vidas=%d nivel=%d alvos=%d def=%d cel=%d,%d dir=%d"
          % (sim.var("_lives"), sim.var("_level_no"),
             sim.var("_quota_no"), sim.var("_lamp_left"),
             sim.var("_cell_x"), sim.var("_cell_y"),
             sim.var("_facing_no")))
    x0 = sim.var("_cell_x")
    sim.run(1.4)
    check("bola anda sozinha para a direita",
          sim.var("_cell_x") > x0
          and sim.var("_cell_y") == 8,
          "x %d->%d y=%d" % (x0, sim.var("_cell_x"),
                             sim.var("_cell_y")))
    ok, d0, d1 = place_check(sim, "O")
    check("O poe / e desvia 90 graus (dir->cima)",
          ok and d0 == 0 and d1 == 3,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    sim.run(1.2)
    y0 = sim.var("_cell_y")
    ok, d0, d1 = place_check(sim, "P")
    check("P poe barra e desvia (cima->esq)",
          ok and d0 == 3 and d1 == 2
          and sim.var("_cell_y") <= y0,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    tap(sim, "\n"); sim.run(0.8)
    paused = sim.var("_game_state") == 3
    tap(sim, "\n"); sim.run(0.8)
    check("ENTER pausa e retoma",
          paused and sim.var("_game_state") == 2,
          "pausou=%s estado=%d"
          % (paused, sim.var("_game_state")))
    sim.run(1.0); settle_frame(sim)
    save_images(sim, PPM, PREVIEW)
    ok_level = bot_clear_level(sim, "O", "P", 2)
    check("bot toca 4 alvos em ordem e fecha nivel 1",
          ok_level and sim.var("_score") >= 600
          and sim.var("_hits_no") >= 4
          and sim.var("_lives") >= 1,
          "nivel=%d pts=%d alvos=%d vidas=%d def=%d"
          % (sim.var("_level_no"), sim.var("_score"),
             sim.var("_hits_no"), sim.var("_lives"),
             sim.var("_shots_no")))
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
          "vidas=%d mortes=%d pts=%d nivel=%d fim=%d"
          % (sim.var("_lives"), sim.var("_deaths"),
             sim.var("_score"), sim.var("_level_no"),
             sim.var("_end_reason")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    sim = Sim(); sim.run(3.0)
    for _ in range(5):
        tap(sim, "A"); sim.run(0.3)
    tap(sim, "9"); sim.run(0.5)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_quota_no") == 4)
    sim.run(2.2)
    ok, d0, d1 = place_check(sim, "Y")
    check("joystick esquerda poe / (dir->cima)",
          ok and d0 == 0 and d1 == 3,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    sim.run(0.7)
    ok, d0, d1 = place_check(sim, "1")
    check("joystick direita poe barra (cima->esq)",
          ok and d0 == 3 and d1 == 2,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    sim.run(0.7)
    ok, d0, d1 = place_check(sim, "Q")
    check("joystick Q=baixo poe barra (esq->cima)",
          ok and d0 == 2 and d1 == 3,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    sim.run(0.7)
    ok, d0, d1 = place_check(sim, "I")
    check("joystick cima poe / (cima->dir)",
          ok and d0 == 3 and d1 == 0,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    sim.run(0.7)
    ok, d0, d1 = place_check(sim, "9")
    check("fogo do joystick poe / (dir->cima)",
          ok and d0 == 0 and d1 == 3,
          "colocou=%s dir %d->%d" % (ok, d0, d1))
    ok_level = bot_clear_level(sim, "Y", "1", 2)
    check("joystick fecha o nivel 1",
          ok_level and sim.var("_score") >= 600
          and sim.var("_hits_no") >= 4,
          "nivel=%d pts=%d alvos=%d vidas=%d def=%d"
          % (sim.var("_level_no"), sim.var("_score"),
             sim.var("_hits_no"), sim.var("_lives"),
             sim.var("_shots_no")))
    ok_end = idle_to_game_over(sim)
    sim.run(1.5)
    check("fim de jogo parado (joystick)",
          ok_end and sim.var("_lives") == 0
          and sim.var("_score") > 0,
          "vidas=%d pts=%d nivel=%d fim=%d"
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
