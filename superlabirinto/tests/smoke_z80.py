#!/usr/bin/env python3
"""Smoke SUPERLABIRINTO (substituto de EMBASSY ASSAULT, ZX Spectrum, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado IQOP anda e M bussola, bot BFS (le o labirinto da memoria) pega ouro, usa alcapao, pausa, limpa a fase no facil, encosta nos guardas e perde as 3 vidas ate o fim, e o mesmo pelo joystick 1 (Q=baixo, fogo bussola)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "superlabirinto"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/superlabirinto-sg6-screen.ppm" if SG6 else
    "/tmp/superlabirinto-mono-screen.ppm" if MONO else
    "/tmp/superlabirinto-screen.ppm")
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
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_maze_cells",
             "_guard_x", "_guard_y", "_reveal_no",
             "_treasure_x",
             "_treasure_y", "_treasure_state", "__BSS_END_head"):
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
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def dir_keys(joy):
    return {"up": "I", "down": "Q",
            "left": "Y" if joy else "O",
            "right": "1" if joy else "P",
            "fire": "9" if joy else "M"}


def set_dirs(sim, joy, want):
    k = dir_keys(joy)
    for name, ch in k.items():
        set_key(sim, ch, name in want)


TW, TH = 15, 13
DIRS = {"up": (0, -1), "right": (1, 0),
        "down": (0, 1), "left": (-1, 0)}


def maze(sim):
    base = symbols["_maze_cells"]
    return [sim.m.memory[base + i] & 0xFF
            for i in range(TW * TH)]


def cell(sim):
    return (sim.var("_cell_x"), sim.var("_cell_y"))


def guard_tiles(sim):
    out = []
    for i in range(sim.var("_enemy_no")):
        gx = sim.var("_guard_x") if i == 0 else None
        # guard_x e array de int: le direto
        addr = symbols["_guard_x"] + i * 2
        x = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
        addr = symbols["_guard_y"] + i * 2
        y = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
        if x >= 0x8000:
            x -= 0x10000
        if y >= 0x8000:
            y -= 0x10000
        out.append(((x - 5) // 8, (y - 33) // 8))
    return out


def bfs_path(sim, goals, avoid_guards=False):
    """Caminho (lista de direcoes) da celula
    atual ate qualquer tile em goals, lendo
    o labirinto da memoria (sem pokes)."""
    mz = maze(sim)
    start = cell(sim)
    blocked = set()
    if avoid_guards:
        for gx, gy in guard_tiles(sim):
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    blocked.add((gx + dx, gy + dy))
        blocked.discard(start)
    prev = {start: None}
    q = deque([start])
    found = None
    while q:
        cur = q.popleft()
        if cur in goals and cur != start:
            found = cur
            break
        for name, (dx, dy) in DIRS.items():
            nx, ny = cur[0] + dx, cur[1] + dy
            if not (0 <= nx < TW and 0 <= ny < TH):
                continue
            if mz[ny * TW + nx] == 1:
                continue
            if (nx, ny) in prev or (nx, ny) in blocked:
                continue
            prev[(nx, ny)] = (cur, name)
            q.append((nx, ny))
    if found is None and avoid_guards:
        return bfs_path(sim, goals, False)
    if found is None:
        return None
    path = []
    cur = found
    while prev[cur] is not None:
        cur, name = prev[cur][0], prev[cur][1]
        path.append(name)
    path.reverse()
    return path


def tiles_with(sim, code):
    mz = maze(sim)
    return {(i % TW, i // TW) for i, c in enumerate(mz)
            if c == code}


def step_dir(sim, name, joy=False, seconds=1.5):
    """Segura a direcao ate mudar de celula."""
    before = cell(sim)
    set_dirs(sim, joy, {name})
    waited = 0.0
    while waited < seconds:
        sim.run(0.05)
        waited += 0.05
        if cell(sim) != before:
            break
        if sim.var("_game_state") != 2:
            break
    set_dirs(sim, joy, set())
    # espera chegar ao centro do tile novo
    waited = 0.0
    while waited < 2:
        cx, cy = cell(sim)
        if sim.var("_player_x") == 5 + cx * 8 \
                and sim.var("_player_y") == 33 + cy * 8:
            break
        if sim.var("_game_state") != 2:
            break
        sim.run(0.05)
        waited += 0.05
    return cell(sim) != before


def goto_goals(sim, goals_fn, joy=False, seconds=400,
               avoid_guards=True, done_fn=None):
    waited = 0.0
    steps = 0
    while waited < seconds:
        if done_fn and done_fn(sim):
            return True
        if sim.var("_game_state") != 2:
            return bool(done_fn and done_fn(sim))
        goals = goals_fn(sim)
        if avoid_guards:
            # guarda perto: foge p/ tile longe dele
            gt = guard_tiles(sim)
            cx, cy = cell(sim)
            near = [g for g in gt
                    if abs(g[0] - cx) + abs(g[1] - cy) <= 2]
            if near:
                mz = maze(sim)
                flee = set()
                for ty in range(TH):
                    for tx in range(TW):
                        if mz[ty * TW + tx] == 1:
                            continue
                        if all(abs(tx - g[0])
                               + abs(ty - g[1]) >= 3
                               for g in gt):
                            flee.add((tx, ty))
                if flee:
                    goals = flee
        if not goals:
            return bool(done_fn and done_fn(sim))
        if cell(sim) in goals:
            return True
        # a cada 40 passos, ignora os guardas
        # por 15 passos p/ nao travar em volta
        avoid = avoid_guards
        path = bfs_path(sim, goals, avoid)
        if not path:
            sim.run(0.3)
            waited += 0.3
            continue
        step_dir(sim, path[0], joy=joy)
        steps += 1
        waited += 0.3
    return bool(done_fn and done_fn(sim))


def wait_until(sim, cond, seconds):
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            return True
        sim.run(0.25)
        waited += 0.25
    return cond(sim)


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/superlabirinto-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z desliga a bussola", sim.var("_players_mode") == 0)
tap(sim, "Z")
check("Z religa a bussola", sim.var("_players_mode") == 1)
tap(sim, "2")
tap(sim, "M")
sim.run(2.0)
check("2 vale no jogo (velocidade 3, 5 ouros, 3 guardas)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_quota_no") == 5 and sim.var("_enemy_no") == 3
      and sim.var("_bullet_no") <= 600
      and sim.var("_bullet_no") > 500
      and sim.var("_lives") == 3
      and cell(sim) == (1, 1),
      "vel=%d ouro=%d guardas=%d tempo=%d"
      % (sim.var("_lamp_left"), sim.var("_quota_no"),
         sim.var("_enemy_no"), sim.var("_bullet_no")))
sim.run(0.37)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 50 and cols[1] > 20 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 200 and cols[1] > 50
          and cols[2] > 2000 and cols[3] > 50, str(cols))
# anda um passo na direcao aberta
path = bfs_path(sim, tiles_with(sim, 2))
first = path[0] if path else "right"
before = cell(sim)
step_dir(sim, first)
check("teclado anda no labirinto", cell(sim) != before,
      "%s %s->%s" % (first, before, cell(sim)))
tap_fast(sim, "M")
check("M pulsa a bussola", sim.var("_shots_no") >= 1)
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- facil: ouro, alcapao, pausa, fase ----------
tap(sim, "A")
tap(sim, "A")
tap(sim, "2")
tap(sim, "2")
tap(sim, "M")
sim.run(2.0)
check("facil comeca (2 guardas, 5 ouros)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill_mode") == 0
      and sim.var("_enemy_no") == 2
      and sim.var("_quota_no") == 5)
ok = goto_goals(sim, lambda s: tiles_with(s, 2),
                seconds=400,
                done_fn=lambda s: s.var("_bottle_no") >= 1)
check("bot pega uma barra de ouro", ok
      and sim.var("_score") >= 100
      and sim.var("_quota_no") == 4,
      "ouro=%d pts=%d" % (sim.var("_quota_no"),
                          sim.var("_score")))
ok = goto_goals(sim, lambda s: tiles_with(s, 3),
                seconds=400,
                done_fn=lambda s: s.var("_bonks_no") >= 1)
check("alcapao teleporta p/ o gemeo", ok
      and sim.var("_trapped_no") >= 1,
      "alcapoes=%d celula=%s" % (sim.var("_bonks_no"),
                                 cell(sim)))
sim.run(2.0)
tap(sim, "\n")
wait_until(sim, lambda s: s.var("_game_state") == 3, 5)
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
wait_until(sim, lambda s: s.var("_game_state") == 2, 5)
sim.run(1.0)
check("ENTER retoma", sim.var("_game_state") == 2)
ok = goto_goals(sim, lambda s: tiles_with(s, 2),
                seconds=3000,
                done_fn=lambda s: s.var("_quota_no") == 0)
check("bot pega todo o ouro e abre a saida", ok
      and sim.var("_exit_open") == 1,
      "ouro=%d vidas=%d" % (sim.var("_quota_no"),
                            sim.var("_lives")))
ok = goto_goals(sim, lambda s: tiles_with(s, 4),
                seconds=400,
                done_fn=lambda s: s.var("_level_no") >= 2)
sim.run(2.0)
check("sair limpa a fase e sobe de nivel", ok
      and sim.var("_level_no") >= 2
      and sim.var("_kills_no") >= 1,
      "nivel=%d fases=%d vidas=%d pts=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_lives"), sim.var("_score")))

# ---------- fim de jogo: encosta nos guardas ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
sim.run(2.0)
ok = True
for life in (2, 1, 0):
    got = goto_goals(
        sim, lambda s: set(guard_tiles(s)),
        seconds=500, avoid_guards=False,
        done_fn=lambda s, life=life:
            s.var("_lives") <= life
            or s.var("_game_state") == 5)
    if not got and sim.var("_lives") > life \
            and sim.var("_game_state") != 5:
        ok = False
        break
    sim.run(1.0)
check("tres encontros encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo bussola ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "9")
sim.run(2.0)
check("fogo comeca no joystick (facil)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_enemy_no") == 2)
# vai a um tile com descida aberta e usa Q
def down_open_tiles(s):
    mz = maze(s)
    out = set()
    for ty in range(TH - 1):
        for tx in range(TW):
            if mz[ty * TW + tx] != 1 \
                    and mz[(ty + 1) * TW + tx] != 1:
                out.add((tx, ty))
    return out
goto_goals(sim, down_open_tiles, joy=True, seconds=60)
before = cell(sim)
step_dir(sim, "down", joy=True)
check("Q=baixo do joystick desce no labirinto",
      cell(sim)[1] == before[1] + 1,
      "%s->%s" % (before, cell(sim)))
tap_fast(sim, "9")
check("fogo do joystick pulsa a bussola",
      sim.var("_shots_no") >= 1)
ok = goto_goals(sim, lambda s: tiles_with(s, 2),
                joy=True, seconds=500,
                done_fn=lambda s: s.var("_bottle_no") >= 1)
check("joystick navega e pega ouro", ok
      and sim.var("_score") >= 100,
      "pts=%d" % sim.var("_score"))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
