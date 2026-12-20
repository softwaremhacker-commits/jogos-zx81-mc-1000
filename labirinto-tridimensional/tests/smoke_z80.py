#!/usr/bin/env python3
"""Smoke LABIRINTO TRIDIMENSIONAL (substituto de LEGO Batman: Legacy of the Dark Knight, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, andar/voltar/virar e mapa pelo teclado, piloto BFS juntando os 5 cristais e saindo do labirinto, suicidio no guardiao ate o fim de jogo; o mesmo pelo joystick (Q=volta)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "labirinto-tridimensional"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/labirinto-tridimensional-sg6-screen.ppm" if SG6 else
    "/tmp/labirinto-tridimensional-mono-screen.ppm" if MONO else
    "/tmp/labirinto-tridimensional-screen.ppm")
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
             "_guard_speed", "_maze_cells", "_curve_no",
             "_curve_target", "_seg_no", "_spawn_no",
             "_invuln_no", "_boost_no", "_ball_vx", "_ball_vy",
             "_swing_no", "_pause_no", "_runs_last",
             "_stance_no", "_advance_no",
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


def tap_until(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        tap(sim, ch)
        sim.run(0.8)
    return sim.var("_game_state") == want


def act(sim, ch, fn=None):
    """Uma acao (virar/andar): segura ate o efeito
    aparecer (o desenho 3D alonga o quadro) e
    solta antes do proximo cooldown."""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(40):
        sim.run(0.05)
        if fn is not None and fn(sim):
            break
        if fn is None:
            break
    sim.pressed[line] &= ~mask
    sim.run(0.30)


LEFT = {0: 2, 1: 3, 2: 1, 3: 0}
DIRS = [(1, 0), (-1, 0), (0, -1), (0, 1)]  # L O N S
MW, MH = 17, 13


def maze(sim):
    return [sim.byte("_maze_cells", i) for i in range(MW * MH)]


def guard_cell(sim):
    return ((sim.var("_guard_x") - 4) // 8,
            (sim.var("_guard_y") - 40) // 8)


def bfs_step(sim, targets, danger):
    from collections import deque
    cells = maze(sim)
    start = (sim.var("_cell_x"), sim.var("_cell_y"))
    if start in targets:
        return None
    seen = {start: None}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for d, (dx, dy) in enumerate(DIRS):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < MW and 0 <= ny < MH):
                continue
            if cells[ny * MW + nx] == 1:
                continue
            if (nx, ny) in seen:
                continue
            if (nx, ny) in danger and (nx, ny) not in targets:
                continue
            seen[(nx, ny)] = ((x, y), d)
            if (nx, ny) in targets:
                node = (nx, ny)
                while seen[node][0] != start:
                    node = seen[node][0]
                return seen[node][1]
            q.append((nx, ny))
    return None


def turn_to(sim, keys, want):
    for _ in range(4):
        facing = sim.var("_facing_no")
        if facing == want:
            return
        act(sim, keys["left"] if LEFT[facing] == want
            else keys["right"],
            lambda s, f=facing: s.var("_facing_no") != f
            or s.var("_game_state") != 2)


def pilot(sim, keys, done, suicide=False, max_sec=500):
    t = 0.0
    flee_cd = 0
    while t < max_sec and sim.var("_game_state") == 2:
        if done(sim):
            break
        if sim.var("_phase_no") != 0:
            sim.run(0.5)
            t += 0.5
            continue
        cells = maze(sim)
        gx, gy = guard_cell(sim)
        if suicide:
            targets = {(gx, gy)}
            danger = set()
        else:
            targets = {(x, y) for y in range(MH)
                       for x in range(MW)
                       if cells[y * MW + x] == 2}
            if not targets:
                targets = {(x, y) for y in range(MH)
                           for x in range(MW)
                           if cells[y * MW + x] == 3}
            danger = set()
            if (sim.var("_invuln_no") < 20
                    and sim.var("_dist_no")
                    < sim.var("_quota_no")):
                danger.add((gx, gy))
                for dx, dy in DIRS:
                    danger.add((gx + dx, gy + dy))
        step = None
        if flee_cd > 0:
            flee_cd -= 1
        if (not suicide and flee_cd == 0
                and sim.var("_invuln_no") < 20
                and sim.var("_dist_no") < sim.var("_quota_no")):
            # foge se o guardiao esta a 3 celulas ou menos
            from collections import deque
            cells2 = maze(sim)
            gdist = {(gx, gy): 0}
            q = deque([(gx, gy)])
            while q:
                x, y = q.popleft()
                for dx, dy in DIRS:
                    n = (x + dx, y + dy)
                    if (0 <= n[0] < MW and 0 <= n[1] < MH
                            and cells2[n[1] * MW + n[0]] != 1
                            and n not in gdist):
                        gdist[n] = gdist[(x, y)] + 1
                        q.append(n)
            me = (sim.var("_cell_x"), sim.var("_cell_y"))
            if gdist.get(me, 99) <= 2 and me not in targets:
                best = None
                for d, (dx, dy) in enumerate(DIRS):
                    n = (me[0] + dx, me[1] + dy)
                    if gdist.get(n, -1) > gdist.get(me, 99):
                        if best is None or gdist[n] > best[1]:
                            best = (d, gdist[n])
                if best is not None:
                    step = best[0]
                    flee_cd = 6
        if step is None:
            step = bfs_step(sim, targets, danger)
        if step is None and danger:
            step = bfs_step(sim, targets, {(gx, gy)})
        if step is None:
            if suicide:
                # ja na celula do guardiao: espera ele agir
                sim.run(0.5)
                t += 0.5
                continue
            step = bfs_step(sim, targets, set())
        if step is None:
            sim.run(0.5)
            t += 0.5
            continue
        turn_to(sim, keys, step)
        before = (sim.var("_cell_x"), sim.var("_cell_y"),
                  sim.var("_deaths"), sim.var("_level_no"))
        act(sim, keys["fwd"],
            lambda s, b=before: (s.var("_cell_x"),
                s.var("_cell_y"), s.var("_deaths"),
                s.var("_level_no")) != b
            or s.var("_game_state") != 2
            or s.var("_phase_no") != 0)
        t += 0.7
    return done(sim)


KB = {"left": "O", "right": "P", "fwd": "A", "back": "Z"}
JOY = {"left": "Y", "right": "1", "fwd": "I", "back": "Q"}


def main():
    # preview do jogo numa instancia separada, para
    # nao perturbar o roteiro do piloto
    psim = Sim(); psim.run(3.0)
    tap(psim, "M"); psim.run(1.0)
    act(psim, "A", lambda s: s.var("_cell_x") != 1)
    psim.run(2.7)
    save_images(psim, PPM, PREVIEW)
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
          and sim.var("_quota_no") == 5
          and sim.var("_stance_no") == 0,
          "vidas=%d nivel=%d cristais=%d mapa=%d"
          % (sim.var("_lives"), sim.var("_level_no"),
             sim.var("_quota_no"), sim.var("_stance_no")))
    # teclado: anda (A), volta (Z), vira (O/P)
    act(sim, "A", lambda s: s.var("_cell_x") != 1)
    cx_fwd = sim.var("_cell_x")
    act(sim, "A", lambda s: s.var("_cell_x") != 2)
    cx_cry = sim.var("_cell_x")
    cry1 = sim.var("_dist_no")
    act(sim, "Z", lambda s: s.var("_cell_x") != 3)
    cx_back = sim.var("_cell_x")
    act(sim, "O", lambda s: s.var("_facing_no") != 0); f_left = sim.var("_facing_no")
    act(sim, "P", lambda s: s.var("_facing_no") != 2); f_mid = sim.var("_facing_no")
    act(sim, "P", lambda s: s.var("_facing_no") != 0); f_right = sim.var("_facing_no")
    act(sim, "O", lambda s: s.var("_facing_no") != 3)
    check("teclado andar/voltar/virar (A/Z/O/P)",
          cx_fwd == 2 and cx_cry == 3 and cry1 >= 1
          and cx_back == 2 and f_left == 2 and f_mid == 0
          and f_right == 3 and sim.var("_facing_no") == 0,
          "celula x %d->%d->%d rumos %d %d %d"
          % (cx_fwd, cx_cry, cx_back, f_left, f_mid, f_right))
    # mapa com M
    tap(sim, "M"); sim.run(0.8)
    map_on = sim.var("_stance_no")
    tap(sim, "M"); sim.run(0.8)
    check("M alterna o mapa",
          map_on == 1 and sim.var("_stance_no") == 0,
          "mapa %d->%d" % (map_on, sim.var("_stance_no")))
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    pilot(sim, KB, lambda s: s.var("_level_no") >= 2)
    sim.run(2.0)
    check("nivel completo (teclado)",
          sim.var("_level_no") >= 2
          and sim.var("_treasure_got") >= 5
          and sim.var("_score") > 1000,
          "nivel=%d cristais=%d pontos=%d vidas=%d mortes=%d"
          % (sim.var("_level_no"), sim.var("_treasure_got"),
             sim.var("_score"), sim.var("_lives"),
             sim.var("_deaths")))
    pilot(sim, KB, lambda s: s.var("_game_state") == 5,
          suicide=True, max_sec=600)
    sim.run(1.5)
    check("fim de jogo no guardiao (teclado)",
          sim.var("_game_state") == 5
          and sim.var("_lives") == 0
          and sim.var("_deaths") >= 3,
          "estado=%d vidas=%d mortes=%d pontos=%d"
          % (sim.var("_game_state"), sim.var("_lives"),
             sim.var("_deaths"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, Y/1 vira, I anda, Q volta
    sim = Sim(); sim.run(3.0)
    tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_quota_no") == 5
          and sim.var("_stance_no") == 0)
    act(sim, "I", lambda s: s.var("_cell_x") != 1)
    cx_fwd = sim.var("_cell_x")
    act(sim, "Q", lambda s: s.var("_cell_x") != 2)
    cx_back = sim.var("_cell_x")
    act(sim, "Y", lambda s: s.var("_facing_no") != 0); f_left = sim.var("_facing_no")
    act(sim, "1", lambda s: s.var("_facing_no") != 2); f_mid = sim.var("_facing_no")
    act(sim, "1", lambda s: s.var("_facing_no") != 0); f_right = sim.var("_facing_no")
    act(sim, "Y", lambda s: s.var("_facing_no") != 3)
    check("joystick andar/voltar/virar (I/Q=volta/Y/1)",
          cx_fwd == 2 and cx_back == 1 and f_left == 2
          and f_mid == 0 and f_right == 3
          and sim.var("_facing_no") == 0,
          "celula x %d->%d rumos %d %d %d"
          % (cx_fwd, cx_back, f_left, f_mid, f_right))
    pilot(sim, JOY, lambda s: s.var("_dist_no") >= 2
          or s.var("_level_no") >= 2)
    check("cristais pelo joystick",
          (sim.var("_dist_no") >= 2
           or sim.var("_level_no") >= 2)
          and sim.var("_score") >= 400
          and sim.var("_game_state") == 2,
          "cristais=%d pontos=%d vidas=%d"
          % (sim.var("_dist_no"), sim.var("_score"),
             sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap_until(sim, "T", 0)
    check("T volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
