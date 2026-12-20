#!/usr/bin/env python3
"""Smoke VOLCANO DANCING (substituto de TYRANNOSAURUS REX, sem titulo ZX81 proprio; Sinclair Library 1983). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado OP e M pula, erupcao, bot coleta gema, pausa, cota fecha o nivel no facil com 5 vidas, parado sob bombas de lava perde as 3 vidas ate o fim, e o mesmo pelo joystick 1 (Q=baixo, fogo pula)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "volcano-dancing"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/volcano-dancing-sg6-screen.ppm" if SG6 else
    "/tmp/volcano-dancing-mono-screen.ppm" if MONO else
    "/tmp/volcano-dancing-screen.ppm")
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
             "_players_mode", "_phase_no",
             "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no", "_spawn_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x",
             "_treasure_y", "_treasure_state",
             "_bomb_no", "__BSS_END_head"):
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


def goto_x(sim, tx, joy=False, tol=4, seconds=25):
    waited = 0.0
    while waited < seconds:
        if sim.var("_game_state") != 2:
            return False
        px = sim.var("_player_x")
        if abs(px - tx) <= tol:
            set_dirs(sim, joy, set())
            return True
        set_dirs(sim, joy,
                 {"right"} if tx > px else {"left"})
        sim.run(0.08)
        waited += 0.08
    set_dirs(sim, joy, set())
    return abs(sim.var("_player_x") - tx) <= tol + 4


def wait_until(sim, cond, seconds):
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            return True
        if sim.var("_game_state") != 2:
            return cond(sim)
        sim.run(0.25)
        waited += 0.25
    return cond(sim)


PLATS = [(4,164,36),(88,164,36),(14,128,30),(84,128,30),
         (46,104,36),(8,80,28),(92,80,28)]
ROUTE = {0:[2],1:[3],2:[0,4,5],3:[1,4,6],
         4:[2,3,5,6],5:[2,4],6:[3,4]}


def next_hop(cur, dst):
    if cur == dst:
        return dst
    seen = {cur: cur}
    queue = [cur]
    while queue:
        n = queue.pop(0)
        for m in ROUTE[n]:
            if m not in seen:
                seen[m] = n
                if m == dst:
                    queue = []
                    break
                queue.append(m)
    node = dst
    while seen.get(node, node) != cur:
        node = seen[node]
    return node


def collect_gem(sim, joy=False, seconds=180):
    """Bot sem pokes: rota entre plataformas
    ate a gema, pula p/ plataforma acima e
    ao cruzar a cratera, desvia de bomba."""
    hits0 = sim.var("_hits_no")
    waited = 0.0
    last_x = -1
    stuck = 0.0
    dest_plat = -1
    exit_dir = 0
    while waited < seconds:
        if sim.var("_hits_no") > hits0:
            set_dirs(sim, joy, set())
            sim.run(0.5)
            return True
        if sim.var("_game_state") != 2:
            set_dirs(sim, joy, set())
            return sim.var("_hits_no") > hits0
        px = sim.var("_player_x")
        py = sim.var("_player_y")
        gx = sim.var("_target_x")
        grounded = sim.var("_cell_y")
        cur = sim.var("_guard_no")
        dst = sim.var("_cell_x")
        if grounded and cur == dst:
            tx = gx
            hop = dst
        elif grounded:
            hop = next_hop(cur, dst)
            hx, hy, hw = PLATS[hop]
            tx = hx + hw // 2 - 4
            if hy >= PLATS[cur][1]:
                # plataforma abaixo: anda ate
                # sair da borda na direcao dela
                cx, cy, cw = PLATS[cur]
                if hx + hw // 2 >= cx + cw // 2:
                    tx = cx + cw + 8
                else:
                    tx = cx - 16
            if hop == dst and hy < PLATS[cur][1]:
                tx = gx
        else:
            hop = dest_plat if dest_plat >= 0 else dst
            if hop == dst:
                tx = gx
            else:
                hx, hy, hw = PLATS[hop]
                tx = hx + hw // 2 - 4
        if grounded:
            dest_plat = hop
            if hop != cur and PLATS[hop][1] >= PLATS[cur][1]:
                exit_dir = -1 if tx < px else 1
            else:
                exit_dir = 0
        want = set()
        if tx > px + 3:
            want.add("right")
        elif tx < px - 3:
            want.add("left")
        jump = False
        if grounded and hop != cur:
            hx, hy, hw = PLATS[hop]
            if hy < PLATS[cur][1] and hx - 14 <= px <= hx + hw + 6:
                jump = True
            if py > 140 and "right" in want and 32 < px < 42:
                jump = True
            if py > 140 and "left" in want and 86 < px < 96:
                jump = True
        if grounded and cur == dst and abs(gx - px) <= 10:
            jump = False
        if px == last_x and grounded:
            stuck += 0.08
        else:
            stuck = 0.0
            last_x = px
        if stuck > 1.2:
            jump = True
            stuck = 0.0
        # desvia de bomba de lava perto, acima
        bx = sim.m.memory[symbols["_guard_x"] + 14] | \
            (sim.m.memory[symbols["_guard_x"] + 15] << 8)
        if bx >= 0x8000:
            bx -= 0x10000
        by = sim.m.memory[symbols["_guard_y"] + 14] | \
            (sim.m.memory[symbols["_guard_y"] + 15] << 8)
        if by >= 0x8000:
            by -= 0x10000
        if -20 < bx and abs(bx - px) < 16 and py - 44 < by < py:
            want.discard("left" if bx > px else "right")
            want.add("left" if bx > px else "right")
        if not grounded and exit_dir and py <= PLATS[cur][1] - 10:
            want = {"left"} if exit_dir < 0 else {"right"}
        if jump and grounded:
            want.add("fire")
        set_dirs(sim, joy, want)
        sim.run(0.08)
        waited += 0.08
    set_dirs(sim, joy, set())
    return sim.var("_hits_no") > hits0


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/volcano-dancing-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe 5 vidas", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ 3 vidas", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (velocidade 3, cota 6, 7 plataformas, 3 vidas)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_quota_no") == 6
      and sim.var("_pfloor_no") == 7
      and sim.var("_lives") == 3,
      "vel=%d cota=%d" % (sim.var("_lamp_left"),
                          sim.var("_quota_no")))
best = None
best_n = -1
for _ in range(24):
    sim.run(0.11)
    cc = sim.colors()
    n = cc[0] if MONO else (sum(cc) - cc[4] if SG6
                             else sum(cc) - cc[2])
    if n > best_n:
        best_n = n
        best = bytes(sim.m.memory[0x8000:0x8000 + 6144])
sim.m.set_memory_block(0x8000, best)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 20 and cols[1] > 5 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 100 and cols[1] > 20
          and cols[2] > 2000 and cols[3] > 50, str(cols))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: mover, pular, gema ----------
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "M")
check("facil com 5 vidas comeca (cota 3)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill_mode") == 0
      and sim.var("_quota_no") == 3
      and sim.var("_lives") == 5,
      "cota=%d vidas=%d" % (sim.var("_quota_no"),
                            sim.var("_lives")))
x0 = sim.var("_player_x")
hold(sim, "P", 0.9); sim.run(0.3)
check("P vai p/ direita",
      sim.var("_player_x") > x0 + 6,
      "x %d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold(sim, "O", 0.9); sim.run(0.3)
check("O vai p/ esquerda",
      sim.var("_player_x") < x1 - 6,
      "x %d->%d" % (x1, sim.var("_player_x")))
shots0 = sim.var("_shots_no")
y0 = sim.var("_player_y")
hold(sim, "M", 0.5)
check("M pula", sim.var("_shots_no") > shots0
      and sim.var("_player_y") < y0,
      "y %d->%d pulos=%d" % (y0, sim.var("_player_y"),
                             sim.var("_shots_no")))
sim.run(2.0)
ok = wait_until(sim,
                lambda s: s.var("_bonks_no") >= 1, 30)
check("vulcao cospe bomba de lava", ok,
      "bombas=%d ativas=%d" % (sim.var("_bonks_no"),
                               sim.var("_bomb_no")))
ok = collect_gem(sim)
check("bot coleta uma gema e pontua", ok
      and sim.var("_score") >= 50,
      "pts=%d gemas=%d" % (sim.var("_score"),
                           sim.var("_hits_no")))
tap(sim, "\n")
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- facil + 5 vidas: fecha o nivel ----------
waited = 0
while sim.var("_level_no") < 2 and waited < 8:
    if not collect_gem(sim):
        break
    waited += 1
check("coletar a cota sobe de nivel",
      sim.var("_level_no") >= 2
      and sim.var("_kills_no") >= 1,
      "nivel=%d limpos=%d vidas=%d pts=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_lives"), sim.var("_score")))

# ---------- fim de jogo: parado sob as bombas ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = wait_until(sim,
                lambda s: s.var("_game_state") == 5, 300)
check("bombas de lava encerram as 3 vidas parado",
      ok and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
sim.run(2.0)
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0, "estado=%d" % sim.var("_game_state"))

# ---------- joystick 1: Q=baixo, fogo pula ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "9")
check("fogo comeca no joystick (facil)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_quota_no") == 3)
x0 = sim.var("_player_x")
hold(sim, "1", 0.9); sim.run(0.3)
check("joystick direita move",
      sim.var("_player_x") > x0 + 6)
x1 = sim.var("_player_x")
hold(sim, "Y", 0.9); sim.run(0.3)
check("joystick esquerda move",
      sim.var("_player_x") < x1 - 6)
y0 = sim.var("_player_y")
hold(sim, "Q", 0.9); sim.run(0.3)
check("Q=baixo do joystick nao move no chao",
      sim.var("_game_state") == 2
      and sim.var("_player_y") == y0)
ok = collect_gem(sim, joy=True)
check("fogo do joystick pula e coleta gema",
      ok and sim.var("_score") >= 50
      and sim.var("_shots_no") >= 1,
      "pts=%d pulos=%d" % (sim.var("_score"),
                           sim.var("_shots_no")))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
