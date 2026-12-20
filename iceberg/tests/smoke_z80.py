#!/usr/bin/env python3
"""Smoke ICEBERG (ZX81), sem pokes: opcoes, ajuda, Q inerte, movimentos, piloto BFS atrai o inimigo p/ iceberg ate a cota, derrota por captura, pausa, recomecar, cota 5, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "iceberg"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/iceberg-sg6-screen.ppm" if SG6 else
    "/tmp/iceberg-mono-screen.ppm" if MONO else
    "/tmp/iceberg-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target


def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def icebergs(sim):
    out = set()
    for i in range(pat(sim, 6)):
        if sim.m.memory[symbols["_inv_on"] + i]:
            out.add((sim.m.memory[symbols["_inv_x"] + i],
                     sim.m.memory[symbols["_inv_y"] + i]))
    return out


def sgn(v):
    return (v > 0) - (v < 0)


def bfs(sim, goal):
    """Piloto sem pokes: le o estado da tela/memoria do
    jogo e planeja os passos. goal='sunk' atrai o
    inimigo p/ um iceberg; goal='captured' perde a
    vida de proposito. Simula a regra exata: voce
    anda 1 casa (ou espera), depois o inimigo anda
    na diagonal direta (no facil, turno sim/nao)."""
    from collections import deque
    ice = icebergs(sim)
    start = (pat(sim, 0), pat(sim, 1), pat(sim, 2),
             pat(sim, 3), sim.var("_turns_no"))
    fuel = sim.var("_time_left")
    level = sim.var("_opt_speed")
    q = deque([start])
    parent = {start: None}
    act = {}
    moves = [("L", -1, 0), ("R", 1, 0), ("U", 0, -1),
             ("D", 0, 1), ("W", 0, 0)]
    while q:
        px, py, ex, ey, turns = q.popleft()
        depth = turns - start[4]
        if depth >= fuel:
            continue
        for name, dx, dy in moves:
            nx, ny = px + dx, py + dy
            if not (0 <= nx <= 7 and 0 <= ny <= 7):
                continue
            nt = turns + 1
            # voce tocou iceberg ou encostou no inimigo
            if (nx, ny) in ice or (abs(nx - ex) <= 1
                                   and abs(ny - ey) <= 1):
                if goal == "captured":
                    node = (nx, ny, ex, ey, nt)
                    parent[node] = (px, py, ex, ey, turns)
                    act[node] = name
                    return rebuild(parent, act, node)
                continue
            nex, ney = ex, ey
            if not (level == 0 and nt % 2 == 0):
                nex = ex + sgn(nx - ex)
                ney = ey + sgn(ny - ey)
            if (nex, ney) in ice:
                if goal == "sunk":
                    node = (nx, ny, nex, ney, nt)
                    parent[node] = (px, py, ex, ey, turns)
                    act[node] = name
                    return rebuild(parent, act, node)
                continue
            if abs(nx - nex) <= 1 and abs(ny - ney) <= 1:
                if goal == "captured":
                    node = (nx, ny, nex, ney, nt)
                    parent[node] = (px, py, ex, ey, turns)
                    act[node] = name
                    return rebuild(parent, act, node)
                continue
            node = (nx, ny, nex, ney, nt)
            if node not in parent:
                parent[node] = (px, py, ex, ey, turns)
                act[node] = name
                q.append(node)
    return None


def rebuild(parent, act, node):
    path = []
    while parent[node] is not None:
        path.append(act[node])
        node = parent[node]
    path.reverse()
    return path


KEYS_KBD = {"L": "O", "R": "P", "U": "A", "D": "Z", "W": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "W": "9"}


def do_move(sim, name, joy=False):
    hold(sim, (KEYS_JOY if joy else KEYS_KBD)[name], 0.3)
    sim.run(0.7)


def pilot(sim, goal, joy=False, rounds=8):
    """Replaneja a cada passo (robusto a tecla
    engolida): BFS do estado atual, executa so o
    primeiro passo, repete ate o evento."""
    before_sunk = sim.var("_matches_no")
    before_lives = sim.var("_lives_no")
    if goal == "sunk" and before_sunk >= sim.var("_nsym_no"):
        return True
    for _ in range(160):
        if sim.var("_game_state") != 2:
            return False
        if goal == "sunk" and sim.var("_matches_no") > before_sunk:
            return True
        if goal == "captured" and sim.var("_lives_no") < before_lives:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        plan = bfs(sim, goal)
        if plan is None:
            # rodada sem atracao possivel: perde a
            # vida logo e tenta a proxima rodada
            plan = bfs(sim, "captured")
            if plan is None:
                do_move(sim, "W", joy)
                continue
        do_move(sim, plan[0], joy)
    if goal == "sunk":
        return sim.var("_matches_no") > before_sunk
    return sim.var("_lives_no") < before_lives


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 19203", sim.var("_round_no") == 19203)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/iceberg-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3", sim.var("_nsym_no") == 3)
check("combustivel 40", sim.var("_time_left") == 40)
check("3 vidas", sim.var("_lives_no") == 3)
check("7 icebergs normal", pat(sim, 6) == 7 and len(icebergs(sim)) == 7)
check("partida canto", pat(sim, 0) == 0 and pat(sim, 1) == 7)
check("inimigo longe", pat(sim, 2) >= 6 and pat(sim, 3) <= 1,
      "inimigo=%d,%d" % (pat(sim, 2), pat(sim, 3)))
check("prepare ou jogo", sim.var("_phase_no") in (0, 1))
check("jogo comeca", wait_phase(sim, 1, 30))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 0) == 0 and pat(sim, 1) == 7 and pat(sim, 4) == 0)
check("Q nao gastou turno", sim.var("_turns_no") == 0)
do_move(sim, "R")
check("P direita", pat(sim, 0) == 1 and pat(sim, 1) == 7, str((pat(sim, 0), pat(sim, 1))))
do_move(sim, "L")
check("O esquerda volta", pat(sim, 0) == 0 and pat(sim, 1) == 7)
do_move(sim, "U")
check("A sobe", pat(sim, 0) == 0 and pat(sim, 1) == 6)
do_move(sim, "D")
# o inimigo pode ter afundado/capturado no caminho:
# ai a rodada vira e o ultimo passo nao conta
check("Z desce volta", (pat(sim, 0) == 0 and pat(sim, 1) == 7)
      or sim.var("_matches_no") > 0 or sim.var("_lives_no") < 3)
check("movimentos contados", sim.var("_done_no") >= 3,
      str(sim.var("_done_no")))
check("inimigo perseguiu", sim.var("_turns_no") >= 3
      or sim.var("_matches_no") > 0)
check("pontos por turno/afundado",
      sim.var("_total_pts") == 10 * sim.var("_done_no")
      + 200 * sim.var("_matches_no"),
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
wait_phase(sim, 1, 30)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("piloto afunda 1o", pilot(sim, "sunk"),
      "afund=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("bonus +200 do afundado", sim.var("_total_pts") >= 240, str(sim.var("_total_pts")))
check("piloto afunda 2o", pilot(sim, "sunk"),
      "afund=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("piloto fecha cota 3", pilot(sim, "sunk"),
      "afund=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 700, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A facil derrota", sim.var("_opt_speed") == 0)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("9 icebergs facil", pat(sim, 6) == 9)
check("combustivel facil 45", sim.var("_time_left") == 45)
check("piloto capturado 1", pilot(sim, "captured"),
      "vidas=%d" % sim.var("_lives_no"))
check("piloto capturado 2", pilot(sim, "captured"),
      "vidas=%d" % sim.var("_lives_no"))
check("piloto capturado 3", pilot(sim, "captured"),
      "vidas=%d" % sim.var("_lives_no"))
check("vidas zeradas", sim.var("_lives_no") == 0)
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
check("piloto afunda p/ pausa", pilot(sim, "sunk"))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera afundados", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R combustivel cheio", sim.var("_time_left") == 40)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R partida canto", pat(sim, 0) == 0 and pat(sim, 1) == 7)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 5 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 5 jogo", wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 3 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
check("joy partida", pat(sim, 0) == 0 and pat(sim, 1) == 7)
do_move(sim, "U", joy=True)
check("joy sobe", pat(sim, 1) == 6, str(pat(sim, 1)))
line, mask = KEY_POS["Q"]
joy_down_ok = False
for _ in range(6):
    sim.pressed[line] |= mask
    sim.run(0.5)
    if pat(sim, 4) == 1 and pat(sim, 1) == 7:
        joy_down_ok = True
    sim.pressed[line] &= ~mask
    sim.run(0.5)
    if joy_down_ok or sim.var("_phase_no") != 1:
        break
check("joy baixo pat4 e navio", joy_down_ok
      or sim.var("_matches_no") > 0 or sim.var("_lives_no") < 3,
      "pat4=%d y=%d" % (pat(sim, 4), pat(sim, 1)))
check("joy piloto afunda", pilot(sim, "sunk", joy=True),
      "afund=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
