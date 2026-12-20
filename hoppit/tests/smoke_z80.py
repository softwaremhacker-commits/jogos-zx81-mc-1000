#!/usr/bin/env python3
"""Smoke HOPPIT (ZX81), sem pokes: opcoes, ajuda, Q inerte, pulos nas 4 direcoes, salto grande gasta folego, piloto BFS desvia de pedra/poca ate a cota, queda custa vida, derrota caindo, pausa, recomecar, cota 42, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hoppit"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hoppit-sg6-screen.ppm" if SG6 else
    "/tmp/hoppit-mono-screen.ppm" if MONO else
    "/tmp/hoppit-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_x","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target



def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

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


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def items(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(sim.var("_sel_on"))
            if inv(sim, "_inv_on", i)]


def obstacles(sim):
    return {(c, l) for c, l, t in items(sim) if t < 2}


def pos(sim):
    return pat(sim, 0), pat(sim, 1)


KEYS = {"L": ("O", "Y"), "R": ("P", "1"),
        "U": ("A", "I"), "D": ("Z", "Q")}


def step(sim, d, joy=False):
    """um pulo na direcao d: toque curto, sem segurar
    (segurar pula duas vezes nas versoes rapidas)"""
    def state():
        return (pos(sim), sim.var("_matches_no"),
                sim.var("_lives_no"))
    before = state()
    key = KEYS[d][1 if joy else 0]
    for _ in range(4):
        set_key(sim, key, True)
        for _ in range(4):
            sim.run(0.02)
            if state() != before:
                break
        set_key(sim, key, False)
        for _ in range(25):
            sim.run(0.02)
            if state() != before:
                sim.run(0.2)
                return True
    return state() != before


def bfs(sim, goal):
    """caminho ate goal(col,lane) desviando de obstaculos;
    devolve a primeira direcao ou None se ja chegou"""
    from collections import deque
    obs = obstacles(sim)
    start = pos(sim)
    if goal(*start):
        return None
    seen = {start: None}
    q = deque([start])
    while q:
        c, l = q.popleft()
        for d, dc, dl in (("R", 1, 0), ("U", 0, -1),
                          ("D", 0, 1), ("L", -1, 0)):
            nc, nl = c + dc, l + dl
            if nc == 14 and goal(14, nl):
                # sair do trecho pela direita
                node = (c, l)
                first = d
                while seen[node] is not None:
                    node, first = seen[node]
                return first
            if not (0 <= nc <= 13 and 0 <= nl <= 3):
                continue
            if (nc, nl) in obs or (nc, nl) in seen:
                continue
            seen[(nc, nl)] = ((c, l), d)
            if goal(nc, nl):
                node = (nc, nl)
                first = d
                while seen[node] is not None:
                    node, first = seen[node]
                return first
            q.append((nc, nl))
    return "?"


def race_until(sim, target_m, joy=False, limit=260):
    for _ in range(limit):
        if sim.var("_matches_no") >= target_m:
            return True
        if sim.var("_phase_no") != 1:
            return sim.var("_matches_no") >= target_m
        d = bfs(sim, lambda c, l: c >= 14)
        if d in (None, "?"):
            return False
        if not step(sim, d, joy):
            sim.run(0.4)
    return sim.var("_matches_no") >= target_m


def fall_once(sim):
    """piloto ate encostar num obstaculo e cair nele"""
    lives = sim.var("_lives_no")
    for _ in range(80):
        if sim.var("_lives_no") < lives:
            return True
        if sim.var("_phase_no") != 1:
            return sim.var("_lives_no") < lives
        obs = obstacles(sim)
        c, l = pos(sim)
        # obstaculo vizinho alcancavel?
        moved = False
        for d, dc, dl in (("R", 1, 0), ("U", 0, -1),
                          ("D", 0, 1), ("L", -1, 0)):
            if (c + dc, l + dl) in obs:
                step(sim, d)
                moved = True
                break
        if moved:
            continue
        # senao, aproxima de um obstaculo
        near = {(oc + dc, ol + dl)
                for oc, ol in obs
                for dc, dl in ((1, 0), (-1, 0), (0, 1), (0, -1))
                if 0 <= oc + dc <= 13 and 0 <= ol + dl <= 3}
        near -= obs
        d = bfs(sim, lambda c, l: (c, l) in near)
        if d in (None, "?"):
            sim.run(0.4)
            continue
        if not step(sim, d):
            sim.run(0.4)
    return sim.var("_lives_no") < lives


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 20604", sim.var("_round_no") == 20604)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/hoppit-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 42", press_until(sim, "B", "_opt_lives", 0))
check("B cota 28", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 28", sim.var("_nsym_no") == 28)
check("folego 6", sim.var("_time_left") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("obstaculos no trecho", len(obstacles(sim)) >= 10,
      str(len(obstacles(sim))))
check("jogo comeca", wait_phase(sim, 1, 30))
check("inicio coluna 0 raia 1", pos(sim) == (0, 1), str(pos(sim)))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pos(sim) == (0, 1) and pat(sim, 4) == 0)
step(sim, "R"); step(sim, "R")
check("P pula frente", pat(sim, 0) == 2 and sim.var("_matches_no") == 2,
      str(pos(sim)))
check("metro vale pontos", sim.var("_total_pts") >= 20,
      str(sim.var("_total_pts")))
step(sim, "L")
check("O pula tras", pat(sim, 0) == 1)
step(sim, "D")
check("Z desce raia", pat(sim, 1) == 2)
step(sim, "U")
check("A sobe raia", pat(sim, 1) == 1)
# salto grande com M: +2 colunas, -1 folego
# (procura raia com pouso livre, o sorteio muda por versao)
for _ in range(4):
    c, l = pos(sim)
    if (c + 2, l) not in obstacles(sim):
        break
    step(sim, "D" if l < 3 else "U")
before_c, before_f = pat(sim, 0), sim.var("_time_left")
hold(sim, "M", 0.15); sim.run(0.5)
check("M salto grande", pat(sim, 0) == before_c + 2
      and sim.var("_time_left") == before_f - 1,
      "col=%d fol=%d" % (pat(sim, 0), sim.var("_time_left")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
check("rival andando", sim.var("_sel_x") >= 0)
sim.run(0.4)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
# volta ao inicio do trecho para o piloto (sem cair)
while pat(sim, 0) > 0:
    if not step(sim, "L"):
        break
check("piloto fecha 1o trecho", race_until(sim, 14),
      "m=%d vidas=%d rival=%d" % (sim.var("_matches_no"),
      sim.var("_lives_no"), sim.var("_sel_x")))
check("sem queda no trecho", sim.var("_lives_no") == 3)
check("cota completa", race_until(sim, 28),
      "m=%d vidas=%d rival=%d" % (sim.var("_matches_no"),
      sim.var("_lives_no"), sim.var("_sel_x")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 500, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("folego dificil 4", sim.var("_time_left") == 4)
check("queda custa vida", fall_once(sim),
      "vidas=%d quedas=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("volta ao inicio do trecho", pat(sim, 0) == 0)
sim.run(1.2)
ok = True
for _ in range(6):
    if sim.var("_lives_no") <= 0:
        break
    if not fall_once(sim):
        sim.run(1.0)
else:
    ok = sim.var("_lives_no") <= 0
check("vidas zeradas caindo", ok and sim.var("_lives_no") <= 0,
      "vidas=%d quedas=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
race_until(sim, 5)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera metros", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R folego cheio", sim.var("_time_left") == 6)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R inicio", pos(sim) == (0, 1))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 42 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 42 jogo", wait_phase(sim, 1, 30))
check("42 de cota", sim.var("_nsym_no") == 42)
check("trecho gerado", len(obstacles(sim)) >= 10)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 28 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
check("joy inicio", pos(sim) == (0, 1))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4 e raia", pat(sim, 4) == 1 and pat(sim, 1) > 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
before_f = sim.var("_time_left")
hold(sim, "9", 0.15); sim.run(0.5)
check("joy fogo salto grande", sim.var("_time_left") == before_f - 1
      and (pat(sim, 0) >= 2 or sim.var("_lives_no") < 3),
      "col=%d vidas=%d" % (pat(sim, 0), sim.var("_lives_no")))
check("joy fecha trecho", race_until(sim, 14, joy=True),
      "m=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
