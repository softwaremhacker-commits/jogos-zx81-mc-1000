#!/usr/bin/env python3
"""Smoke 4472 FLYING SCOTSMAN (substituto de Chrono Odyssey, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/paradas, ajuda, acelerador e freio pelo teclado (A/Z, O/P), viagem completa Londres-York-Newcastle-Edimburgo apitando p/ o sinal e parando na plataforma lendo a memoria, nova viagem, e o mesmo pelo joystick (I/Q com Q=baixo, Y/1 freio, fogo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "4472-flying-scotsman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/4472-flying-scotsman-sg6-screen.ppm" if SG6 else
    "/tmp/4472-flying-scotsman-mono-screen.ppm" if MONO else
    "/tmp/4472-flying-scotsman-screen.ppm")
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
             "_guard_speed", "_maze_cells", "_board_no",
             "_turn_no", "_starter_no", "_matches_no",
             "_wins_x", "_wins_o", "_draws_no",
             "_moves_no", "_win_line", "_last_move",
             "_cpu_no", "_escapes_no", "_misses_no",
             "_spawns_no", "_stay_no",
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




def board(sim):
    return [arr(sim, "_board_no", i) for i in range(12)]


def hop(sim, ch):
    hold(sim, ch, 0.18)
    sim.run(0.30)


def maze(sim):
    rows = []
    for y in range(7):
        row = ""
        for x in range(10):
            row += chr(sim.byte("_maze_cells", y * 10 + x))
        rows.append(row)
    return rows


def bfs_step(sim, tx, ty):
    """Proximo passo (dx,dy) ate o alvo, lendo
    mapa e guardas da memoria (sem pokes).
    Evita as casas dos guardas; se um guarda
    entrar no caminho, repleneja."""
    from collections import deque
    rows = maze(sim)
    start = (sim.var("_cell_x"), sim.var("_cell_y"))
    if start == (tx, ty):
        return (0, 0)
    danger = set()
    for i in range(sim.var("_players_mode")):
        gx, gy = arr(sim, "_guard_x", i), arr(sim, "_guard_y", i)
        danger.add((gx, gy))
    danger.discard(start)
    door = (7, 5) if arr(sim, "_guard_state", 2) else None
    q = deque([start])
    prev = {start: None}
    while q:
        x, y = q.popleft()
        if (x, y) == (tx, ty):
            break
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n in prev or not (0 <= n[0] < 10 and 0 <= n[1] < 7):
                continue
            if rows[n[1]][n[0]] == "#" or n in danger:
                continue
            if door and n == door and n != (tx, ty):
                continue
            prev[n] = (x, y)
            q.append(n)
    if (tx, ty) not in prev:
        return None
    cur = (tx, ty)
    while prev[cur] != start:
        cur = prev[cur]
    return (cur[0] - start[0], cur[1] - start[1])


def goto(sim, tx, ty, keys, preview=False):
    """keys: (esq, dir, cima, baixo)"""
    for _ in range(200):
        if sim.var("_game_state") == 3:
            return (sim.var("_cell_x"), sim.var("_cell_y")) == (tx, ty)
        if (sim.var("_cell_x"), sim.var("_cell_y")) == (tx, ty):
            return True
        step = bfs_step(sim, tx, ty)
        if step is None:
            sim.run(0.6)        # espera o guarda sair
            continue
        if preview:
            sim.run(0.8)
            save_images(sim, PPM, PREVIEW)
            preview = False
        dx, dy = step
        if dx < 0:
            hop(sim, keys[0])
        elif dx > 0:
            hop(sim, keys[1])
        elif dy < 0:
            hop(sim, keys[2])
        elif dy > 0:
            hop(sim, keys[3])
        else:
            return True
    return (sim.var("_cell_x"), sim.var("_cell_y")) == (tx, ty)


def item_xy(sim, idx):
    return (arr(sim, "_treasure_x", idx),
            arr(sim, "_treasure_y", idx))


def barrel_near(sim):
    cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
    for i in range(15):
        if arr(sim, "_guard_state", i):
            if arr(sim, "_guard_y", i) == cy and abs(arr(sim, "_guard_x", i) - cx) <= 1:
                return True
    return False


def climb(sim, keys, fire, preview=False):
    """Subida completa sem pokes: segue as vigas
    (direita/esquerda alternando), sobe nas
    escadas das pontas e pula barril adjacente
    lido da memoria. keys=(esq,dir,cima,baixo)."""
    for it in range(600):
        if it % 100 == 99:
            print("  trecho", board(sim), "pts", sim.var("_score"))
        if sim.var("_game_state") == 3:
            return sim.var("_end_reason") == 1
        if preview:
            sim.run(0.8)
            save_images(sim, PPM, PREVIEW)
            preview = False
        if barrel_near(sim):
            hop(sim, fire)
            sim.run(0.2)
            continue
        cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
        if cy in (5, 3, 1):
            if cx < 8:
                hop(sim, keys[1])
            elif cy > 1:
                hop(sim, keys[2])
            else:
                sim.run(0.5)
        else:
            if cx > 1:
                hop(sim, keys[0])
            else:
                hop(sim, keys[2])
    return sim.var("_game_state") == 3


def goto_x(sim, tx, keys):
    for _ in range(30):
        cx = sim.var("_cell_x")
        if cx == tx:
            return True
        hop(sim, keys[1] if cx < tx else keys[0])
    return sim.var("_cell_x") == tx

def ctl(sim, ch):
    hold(sim, ch, 0.25)
    sim.run(0.25)


def drive_leg(sim, keys, preview=False):
    """Conduz um trecho sem pokes lendo
    velocidade/distancia/sinal da memoria:
    apita p/ liberar o sinal, acelera,
    freia p/ parar na plataforma (0-60m).
    keys=(acel+, acel-, freio, solta, fogo)"""
    up, down, brake, release, fire = keys
    whistled = False
    for it in range(600):
        if it % 100 == 99:
            print("  trecho", board(sim), "pts", sim.var("_score"))
        if sim.var("_game_state") == 3:
            return False
        if sim.var("_exit_open"):
            return True
        b = board(sim)
        speed, thr, dist, brk, green = b[0], b[1], b[2], b[3], b[4]
        if preview:
            sim.run(0.8)
            save_images(sim, PPM, PREVIEW)
            preview = False
        if dist < 0 and speed == 0:
            ctl(sim, fire)      # manobra de re
            continue
        to_sig = dist - sim.var("_target_x")
        if not green and 0 < to_sig <= 345:
            ctl(sim, fire)
            whistled = True
            continue
        want = dist // 5
        if want > 62:
            want = 62
        if dist <= 55:
            want = 0
        elif want < 14:
            want = 14
        if want > 44:
            want_thr = 3
        elif want > 28:
            want_thr = 2
        elif want > 0:
            want_thr = 1
        else:
            want_thr = 0
        if speed > want + 3:
            if not brk:
                ctl(sim, brake)
            elif thr > 0:
                ctl(sim, down)
            else:
                sim.run(0.4)
        elif speed < want - 6:
            if brk:
                ctl(sim, release)
            elif thr < want_thr:
                ctl(sim, up)
            else:
                sim.run(0.4)
        else:
            if thr > want_thr:
                ctl(sim, down)
            elif thr < want_thr and not brk:
                ctl(sim, up)
            elif dist <= 55 and speed > 0 and not brk:
                ctl(sim, brake)
            else:
                sim.run(0.4)
    return bool(sim.var("_exit_open"))


def depart(sim, fire):
    for _ in range(8):
        if sim.var("_game_state") == 3:
            return True
        if not sim.var("_exit_open"):
            return True
        tap(sim, fire)
        sim.run(0.8)
    return sim.var("_game_state") == 3 or not sim.var("_exit_open")


def set_throttle(sim, up, down, want):
    for _ in range(6):
        thr = board(sim)[1]
        if thr == want:
            return thr
        ctl(sim, up if thr < want else down)
    return board(sim)[1]


def set_brake(sim, apply_key, release_key, want):
    for _ in range(6):
        if board(sim)[3] == want:
            return want
        ctl(sim, apply_key if want else release_key)
    return board(sim)[3]


def journey(sim, keys, preview=False):
    """Todos os trechos ate Edimburgo."""
    stops = sim.var("_players_mode")
    for leg in range(stops):
        if not drive_leg(sim, keys, preview=preview):
            return False
        preview = False
        depart(sim, keys[4])    # parte / encerra
        sim.run(0.6)
    return sim.var("_game_state") == 3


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
    check("2 alterna paradas 3-2-3",
          p2 == 2 and sim.var("_players_mode") == 3,
          "%d %d" % (p2, sim.var("_players_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_matches_no") == 1
          and sim.var("_quota_no") == 3
          and sim.var("_lives") == 3
          and sim.var("_dist_no") == 700
          and sim.var("_speed_no") == 0,
          "viagem=%d dist=%d vel=%d"
          % (sim.var("_matches_no"), sim.var("_dist_no"),
             sim.var("_speed_no")))
    thr_up = set_throttle(sim, "A", "Z", 2)
    sim.run(1.5); spd_up = sim.var("_speed_no")
    thr_dn = set_throttle(sim, "A", "Z", 1)
    sim.run(0.6)
    check("teclado A acelera e Z reduz",
          thr_up == 2 and spd_up > 0 and thr_dn == 1,
          "acel %d->%d vel=%d" % (thr_up, thr_dn, spd_up))
    brk_on = set_brake(sim, "O", "P", 1)
    sim.run(1.5); spd_brk = sim.var("_speed_no")
    brk_off = set_brake(sim, "O", "P", 0)
    sim.run(0.6)
    check("teclado O freia e P solta",
          brk_on == 1 and brk_off == 0,
          "freio %d->%d vel=%d" % (brk_on, brk_off, spd_brk))
    # volta a condicao inicial do trecho p/ o
    # controlador: acelerador 0, freio aplicado
    set_throttle(sim, "A", "Z", 0); set_brake(sim, "O", "P", 1); sim.run(2.0)
    ok1 = drive_leg(sim, ("A", "Z", "O", "P", "M"))
    sim.run(1.5)
    save_images(sim, PPM, PREVIEW)
    check("chegada a York (teclado)",
          ok1 and sim.var("_exit_open") == 1
          and sim.var("_kills_no") == 1
          and 0 <= sim.var("_dist_no") <= 60
          and sim.var("_score") >= 500
          and sim.var("_lives") == 3
          and board(sim)[4] == 1,
          "dist=%d pts=%d vidas=%d tab=%s"
          % (sim.var("_dist_no"), sim.var("_score"),
             sim.var("_lives"), board(sim)))
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    depart(sim, "M"); sim.run(0.6)
    check("parte de York",
          sim.var("_game_state") == 2
          and board(sim)[5] == 1
          and sim.var("_dist_no") == 850
          and sim.var("_exit_open") == 0,
          "trecho=%d dist=%d" % (board(sim)[5],
                                 sim.var("_dist_no")))
    ok_rest = True
    for leg in (1, 2):
        if not drive_leg(sim, ("A", "Z", "O", "P", "M")):
            ok_rest = False
            break
        depart(sim, "M"); sim.run(0.6)
    check("viagem completa ate Edimburgo (teclado)",
          ok_rest and sim.var("_game_state") == 3
          and sim.var("_end_reason") == 1
          and sim.var("_kills_no") == 3
          and sim.var("_lives") == 3
          and sim.var("_score") >= 1800,
          "chegadas=%d vidas=%d pts=%d"
          % (sim.var("_kills_no"), sim.var("_lives"),
             sim.var("_score")))
    tap(sim, "M"); sim.run(1.5)
    check("nova viagem",
          sim.var("_game_state") == 2
          and sim.var("_matches_no") == 2
          and sim.var("_dist_no") == 700
          and sim.var("_lives") == 3)
    tap_until(sim, "T", 0)
    check("T volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca/apita/parte, I acelera,
    # Q reduz (Q=baixo), Y freia, 1 solta o freio
    sim = Sim(); sim.run(3.0)
    tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_matches_no") == 1
          and sim.var("_quota_no") == 3)
    thr_up = set_throttle(sim, "I", "Q", 2)
    sim.run(1.5); spd_up = sim.var("_speed_no")
    thr_dn = set_throttle(sim, "I", "Q", 1)
    sim.run(0.6)
    check("joystick I acelera e Q reduz (Q=baixo)",
          thr_up == 2 and spd_up > 0 and thr_dn == 1,
          "acel %d->%d vel=%d" % (thr_up, thr_dn, spd_up))
    brk_on = set_brake(sim, "Y", "1", 1)
    sim.run(1.5)
    brk_off = set_brake(sim, "Y", "1", 0)
    sim.run(0.6)
    check("joystick Y freia e 1 solta",
          brk_on == 1 and brk_off == 0,
          "freio %d->%d" % (brk_on, brk_off))
    set_throttle(sim, "I", "Q", 0); set_brake(sim, "Y", "1", 1); sim.run(2.0)
    ok_j = journey(sim, ("I", "Q", "Y", "1", "9"))
    sim.run(1.0)
    check("viagem completa (joystick)",
          ok_j and sim.var("_end_reason") == 1
          and sim.var("_kills_no") == 3
          and sim.var("_lives") == 3
          and sim.var("_score") >= 1800,
          "chegadas=%d vidas=%d pts=%d"
          % (sim.var("_kills_no"), sim.var("_lives"),
             sim.var("_score")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap(sim, "9"); sim.run(1.5)
    check("fogo abre nova viagem",
          sim.var("_game_state") == 2
          and sim.var("_matches_no") == 2)
    tap_until(sim, "T", 0)
    check("T volta ao titulo (joystick)",
          sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1

if __name__ == "__main__":
    sys.exit(main())
