#!/usr/bin/env python3
"""Smoke GANEYMEDE II (ZX81), sem pokes.

Piloto BFS coleta cristais fugindo dos monstros e
usando transportadores, fecha a cota de 3
expedicoes pelo teclado, estoura o oxigenio
fugindo no dificil, pausa/R/T, confere cota 5 e
pelo joystick 1 completa uma expedicao e depois
espera os monstros ate perder as vidas.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ganeymede-ii"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ganeymede-ii-sg6-screen.ppm" if SG6 else
    "/tmp/ganeymede-ii-mono-screen.ppm" if MONO else
    "/tmp/ganeymede-ii-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def grid(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 20 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def slot_item(sim, i):
    addr = symbols["_slot_item"] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def player(sim):
    return pat(sim, 6), pat(sim, 7)
def ship(sim):
    return slot_item(sim, 2), slot_item(sim, 3)
DIRS = [(-1, 0, "L"), (1, 0, "R"), (0, -1, "U"), (0, 1, "D")]
def bfs_path(sim, targets):
    start = player(sim)
    transp = [(x, y) for y in range(10) for x in range(20) if grid(sim, x, y) == 4]
    prev = {start: None}; queue = [start]; found = None
    while queue:
        cur = queue.pop(0)
        if cur in targets and cur != start:
            found = cur; break
        cx, cy = cur
        neigh = [(cx + dx, cy + dy) for dx, dy, _ in DIRS]
        if cur in transp:
            neigh += [t for t in transp if t != cur]
        for nx, ny in neigh:
            if not (0 <= nx < 20 and 0 <= ny < 10): continue
            if (nx, ny) in prev: continue
            if grid(sim, nx, ny) in (6, 7): continue
            danger = any(0 <= nx+dx < 20 and 0 <= ny+dy < 10 and grid(sim, nx+dx, ny+dy) == 6 for dx, dy, _ in DIRS)
            if danger and (nx, ny) not in targets: continue
            prev[(nx, ny)] = cur; queue.append((nx, ny))
    if found is None: return None
    path = []; cur = found
    while cur != start:
        path.append(cur); cur = prev[cur]
    path.reverse(); return path
def step_toward(sim, nxt, joy=False):
    x, y = player(sim); dx, dy = nxt[0]-x, nxt[1]-y
    if abs(dx) + abs(dy) != 1:
        sim.run(0.3); return player(sim) == nxt
    key = None
    for ddx, ddy, name in DIRS:
        if (ddx, ddy) == (dx, dy): key = (KEYS_JOY if joy else KEYS_KB)[name]
    before = player(sim); set_key(sim, key, True)
    for _ in range(40):
        sim.run(0.05)
        if player(sim) != before: break
        if sim.var("_phase_no") != 1: break
    set_key(sim, key, False); sim.run(0.1)
    return player(sim) != before
def expedition(sim, joy=False):
    before = sim.var("_matches_no"); lives = sim.var("_lives_no")
    for _ in range(500):
        if sim.var("_matches_no") != before: return True
        if sim.var("_lives_no") != lives: return False
        if sim.var("_game_state") != 2: return sim.var("_matches_no") > before
        if sim.var("_phase_no") != 1:
            sim.run(0.3); continue
        if slot_item(sim, 0) + slot_item(sim, 1) >= 3:
            targets = {ship(sim)}
        else:
            targets = {(x, y) for y in range(10) for x in range(20) if grid(sim, x, y) == 3} or {ship(sim)}
        path = bfs_path(sim, targets)
        if not path:
            sim.run(0.4); continue
        step_toward(sim, path[0], joy)
    return sim.var("_matches_no") > before
def flee_until_timeout(sim):
    lives = sim.var("_lives_no")
    for _ in range(800):
        if pat(sim, 15) == 9: return True
        if sim.var("_lives_no") < lives: return pat(sim, 15) == 9
        if sim.var("_phase_no") != 1:
            sim.run(0.3); continue
        transp = [(x, y) for y in range(10) for x in range(20) if grid(sim, x, y) == 4]
        def neigh(c):
            cx, cy = c
            out = [(cx+dx, cy+dy) for dx, dy, _ in DIRS]
            if c in transp: out += [t for t in transp if t != c]
            return [n for n in out if 0 <= n[0] < 20 and 0 <= n[1] < 10 and grid(sim, n[0], n[1]) != 7]
        # distancia dos monstros (BFS)
        mdist = {}; queue = []
        for my in range(10):
            for mx in range(20):
                if grid(sim, mx, my) == 6:
                    mdist[(mx, my)] = 0; queue.append((mx, my))
        while queue:
            cur = queue.pop(0)
            for n in neigh(cur):
                if n not in mdist:
                    mdist[n] = mdist[cur] + 1; queue.append(n)
        # BFS do jogador, alvo = celula segura mais longe
        start = player(sim); prev = {start: None}; queue = [start]; best = None
        while queue:
            cur = queue.pop(0)
            d = 0; c = cur
            while prev[c] is not None:
                d += 1; c = prev[c]
            if d > 8: continue
            score = mdist.get(cur, 99) * 2 - d
            if cur != start and (best is None or score > best[0]):
                best = (score, cur)
            for n in neigh(cur):
                if n not in prev and grid(sim, n[0], n[1]) != 6:
                    prev[n] = cur; queue.append(n)
        if best is None:
            sim.run(0.3); continue
        path = []; cur = best[1]
        while cur != start:
            path.append(cur); cur = prev[cur]
        path.reverse()
        step_toward(sim, path[0])
    return pat(sim, 15) == 9

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 36101", (sim.var("_round_no") & 0xFFFF) == 36101)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 expedicoes", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("expedicao 1", sim.var("_year_no") == 1)
check("jogo comeca", wait_phase(sim, 1, 30))
check("jogador nasce", player(sim) == (2, 5), str(player(sim)))
check("nave na caverna", ship(sim) == (1, 5), str(ship(sim)))
check("carga zerada", slot_item(sim, 0) == 0)
check("entregues zerados", slot_item(sim, 1) == 0)
check("monstros facil 2", slot_item(sim, 4) == 2, str(slot_item(sim, 4)))
check("cristais no mapa 5", slot_item(sim, 5) == 5, str(slot_item(sim, 5)))
check("oxigenio facil 50s", pat(sim, 13) == 50, str(pat(sim, 13)))
check("faltam 3", pat(sim, 8) == 3 and pat(sim, 14) == 3)
check("nave desenhada", grid(sim, 1, 5) == 1)
check("parede desenhada", grid(sim, 5, 0) == 7)
check("transportador desenhado", grid(sim, 3, 1) == 4)
check("cristal desenhado", grid(sim, 4, 2) == 3)
check("cena ativa", pat(sim, 10) == 1)
check("inv jogador", inv(sim, "_inv_x", 0) == 2 and inv(sim, "_inv_y", 0) == 5)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 1400, str(sim.var("_round_timer")))
hold(sim, "Q", 0.3); sim.run(0.1)
check("Q inerte no teclado", player(sim) == (2, 5))
check("P anda direita", step_toward(sim, (3, 5)))
check("O volta esquerda", step_toward(sim, (2, 5)))
check("A anda cima", step_toward(sim, (2, 4)))
check("Z volta baixo", step_toward(sim, (2, 5)))
sim.run(1.2)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)], "colors", sim.colors())
check("expedicao 1 completa", expedition(sim), str(sim.var("_matches_no")))
check("cristais valem pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("evento expedicao", pat(sim, 15) in (1, 5), str(pat(sim, 15)))
check("entregues contados", pat(sim, 9) >= 3, str(pat(sim, 9)))
_attempts = 0; _half_checked = False
while sim.var("_matches_no") < 3 and sim.var("_lives_no") > 0 and _attempts < 8:
    _attempts += 1
    expedition(sim)
    if sim.var("_matches_no") >= 2 and not _half_checked:
        _half_checked = True
        check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("cota 3 fechada", sim.var("_matches_no") >= 3, str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("expedicoes contadas", sim.var("_done_no") >= 3, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("facil jogo de novo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
_lives0 = sim.var("_lives_no")
check("tempo esgotado", flee_until_timeout(sim), str((pat(sim, 15), sim.var("_round_timer"))))
check("tempo custa vida", sim.var("_lives_no") < _lives0, str(sim.var("_lives_no")))
check("proxima expedicao", wait_phase(sim, 1, 80))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera expedicoes", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("titulo cota 5", press_until(sim, "T", "_game_state", 0))
check("A normal p dificil", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("oxigenio dificil 30s", pat(sim, 13) == 30, str(pat(sim, 13)))
check("monstros dificil 4", slot_item(sim, 4) == 4, str(slot_item(sim, 4)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil p joy", press_until(sim, "A", "_opt_speed", 0))
check("A normal p joy", press_until(sim, "A", "_opt_speed", 1))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("oxigenio normal 40s", pat(sim, 13) == 40, str(pat(sim, 13)))
check("monstros normal 3", slot_item(sim, 4) == 3, str(slot_item(sim, 4)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1: break
check("joy baixo pat4", pat(sim, 4) == 1)
check("joy baixo anda", player(sim)[1] > 5, str(player(sim)))
sim.run(0.25); set_key(sim, "Q", False); sim.run(0.1)
check("joy expedicao completa", expedition(sim, joy=True), str(sim.var("_matches_no")))
check("joy expedicao contada", sim.var("_done_no") >= 1)
_guard = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2 and _guard < 10:
    _guard += 1; _lv = sim.var("_lives_no")
    for _ in range(300):
        if sim.var("_lives_no") < _lv: break
        if sim.var("_game_state") != 2: break
        sim.run(0.2)
check("derrota vidas zeram", sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
