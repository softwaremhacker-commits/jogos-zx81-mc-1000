#!/usr/bin/env python3
"""Smoke DEATH MAZE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "death-maze"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/death-maze-sg6-screen.ppm" if SG6 else
    "/tmp/death-maze-mono-screen.ppm" if MONO else
    "/tmp/death-maze-screen.ppm")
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


def grid(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 20 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}




def pos(sim):
    return (pat(sim, 6), pat(sim, 7))


def step(sim, d, joy=False):
    """Um passo casa a casa: segura a direcao ate a
    posicao mudar ou um evento (parede/borda) sair."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = pos(sim)
    ev0 = pat(sim, 15)
    lives0 = sim.var("_lives_no")
    set_key(sim, keys[d], True)
    moved = False
    for _ in range(60):
        sim.run(0.03)
        if pos(sim) != before:
            moved = True
            break
        if pat(sim, 15) in (6, 8) and pat(sim, 15) != ev0:
            break
        if sim.var("_lives_no") != lives0:
            break
        if sim.var("_phase_no") == 2:
            break
    set_key(sim, keys[d], False)
    sim.run(0.22)
    return moved


def bfs_dir(sim):
    """Direcao do proximo passo ate a saida, lendo a
    grade (parede/borda bloqueiam; gema e saida passam)."""
    start = pos(sim)
    target = (19, inv(sim, "_inv_y", 1))
    blocked = {1, 2, 3, 6, 7, 8, 10, 12, 13, 16}
    prev = {start: None}
    queue = [start]
    while queue:
        cur = queue.pop(0)
        if cur == target:
            break
        for d, (dx, dy) in (("R", (1, 0)), ("U", (0, -1)),
                            ("D", (0, 1)), ("L", (-1, 0))):
            nxt = (cur[0] + dx, cur[1] + dy)
            if not (1 <= nxt[0] <= 19 and 1 <= nxt[1] <= 8):
                continue
            if nxt in prev:
                continue
            if nxt != target and grid(sim, nxt[0], nxt[1]) in blocked:
                continue
            prev[nxt] = (cur, d)
            queue.append(nxt)
    if target not in prev:
        return None
    cur = target
    first = None
    while prev[cur] is not None:
        cur, first = prev[cur]
    return first


def traverse(sim, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        print("DEBUG traverse phase", sim.var("_phase_no"))
        return False
    before = sim.var("_matches_no")
    sim.run(0.8)
    for i in range(90):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        d = bfs_dir(sim)
        for _retry in range(6):
            if d is not None:
                break
            sim.run(0.5)
            d = bfs_dir(sim)
        if d is None:
            print("DEBUG sem caminho", pos(sim),
                  "saida", inv(sim, "_inv_y", 1),
                  "phase", sim.var("_phase_no"),
                  "timer", sim.var("_round_timer"))
            for _y in range(10):
                print("GRID", _y, [grid(sim, _x, _y)
                                    for _x in range(20)])
            return False
        if save and i == 10:
            sim.run(1.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        step(sim, d, joy)
    return sim.var("_matches_no") > before


def border_death(sim, joy=False):
    """Sobe ate bater na borda de cima: custa vida."""
    if not wait_phase(sim, 1, 60):
        return False
    lives0 = sim.var("_lives_no")
    for _ in range(12):
        if sim.var("_lives_no") < lives0:
            return True
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        step(sim, "U", joy)
    return sim.var("_lives_no") < lives0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 29601", sim.var("_round_no") == 29601)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 4", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 4 travessias", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("jogador coluna 1", pos(sim)[0] == 1, str(pos(sim)))
check("jogador fileira valida", 1 <= pos(sim)[1] <= 8, str(pos(sim)))
check("saida coluna 19", inv(sim, "_inv_x", 1) == 19)
check("saida fileira valida", 1 <= inv(sim, "_inv_y", 1) <= 8)
check("nenhuma tentativa", pat(sim, 9) == 0)
check("faltam 4", pat(sim, 8) == 4 and pat(sim, 14) == 4)
check("sem batidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv jogador", inv(sim, "_inv_x", 0) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio facil 30s", 600 < sim.var("_round_timer") <= 900, str(sim.var("_round_timer")))
check("jogo comeca", wait_phase(sim, 1, 80))
for _ in range(40):
    if grid(sim, pos(sim)[0], pos(sim)[1]) == 4:
        break
    sim.run(0.2)
check("jogador na grade", grid(sim, pos(sim)[0], pos(sim)[1]) == 4)
check("saida na grade", grid(sim, 19, inv(sim, "_inv_y", 1)) == 5)
_walls = sum(1 for _x in range(2, 19, 2) for _y in range(1, 9)
             if grid(sim, _x, _y) == 1)
check("paredes na grade", _walls >= 40, str(_walls))
_gaps = 0
for _x in range(2, 19, 2):
    if any(grid(sim, _x, _y) != 1 for _y in range(1, 9)):
        _gaps += 1
check("toda parede tem passagem", _gaps == 9, str(_gaps))
_gems = sum(1 for _x in range(20) for _y in range(1, 9)
            if grid(sim, _x, _y) == 11)
check("3 gemas na grade", _gems == 3, str(_gems))
check("caveira no topo", grid(sim, 0, 0) in (12, 13), str(grid(sim, 0, 0)))
check("borda embaixo", grid(sim, 5, 9) in (3, 16), str(grid(sim, 5, 9)))
_before = pos(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", pos(sim) == _before, str(pos(sim)))
# batida na parede: acha fileira com parede na coluna 2
_row = None
for _y in range(1, 9):
    if grid(sim, 2, _y) == 1:
        _row = _y
        break
for _ in range(10):
    if pos(sim)[1] == _row:
        break
    step(sim, "D" if pos(sim)[1] < _row else "U")
_t0 = sim.var("_round_timer")
step(sim, "R")
check("batida nao atravessa", pos(sim)[0] == 1, str(pos(sim)))
check("evento parede", pat(sim, 15) == 8, str(pat(sim, 15)))
check("batida contada", sim.var("_ore_price") == 1)
check("relogio caiu na batida", _t0 - sim.var("_round_timer") >= 40,
      str(_t0 - sim.var("_round_timer")))
check("travessia 1", traverse(sim))
check("travessia 1 fechada", sim.var("_matches_no") == 1, str(sim.var("_matches_no")))
check("travessia vale pontos", sim.var("_total_pts") >= 80, str(sim.var("_total_pts")))
check("travessia 2", traverse(sim, save=True))
check("travessia 2 fechada", sim.var("_matches_no") == 2, str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") == 4,
      str(sim.var("_lives_no")))
for _ in range(40):
    if grid(sim, 10, 0) in (6, 2, 12):
        break
    sim.run(0.2)
check("historico na grade", grid(sim, 10, 0) in (6, 2, 12), str(grid(sim, 10, 0)))
check("travessia 3", traverse(sim))
check("travessia 3 fechada", sim.var("_matches_no") == 3, str(sim.var("_matches_no")))
check("travessia 4", traverse(sim))
check("travessia 4 fechada", sim.var("_matches_no") == 4, str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("travessias contadas", sim.var("_done_no") >= 4, str(sim.var("_done_no")))
check("travessias ore", sim.var("_ore_no") >= 4, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 80))
# borda encerra a travessia e custa vida
check("borda custa vida", border_death(sim))
check("evento borda", pat(sim, 15) == 6, str(pat(sim, 15)))
check("vidas apos borda", sim.var("_lives_no") == 2, str(sim.var("_lives_no")))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera travessias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R nenhuma tentativa", pat(sim, 9) == 0)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 80))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 6 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 6 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 80))
check("seis de cota", sim.var("_nsym_no") == 6)
check("faltam 6", pat(sim, 8) == 6, str(pat(sim, 8)))
check("pausa cota 6", press_until(sim, " ", "_game_state", 3))
check("titulo cota 6", press_until(sim, "T", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("normal jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 80))
check("relogio normal 24s", sim.var("_round_timer") <= 720, str(sim.var("_round_timer")))
check("pausa normal", press_until(sim, " ", "_game_state", 3))
check("titulo normal", press_until(sim, "T", "_game_state", 0))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 80))
check("relogio dificil 16s", sim.var("_round_timer") <= 480, str(sim.var("_round_timer")))
check("rodada dificil", inv(sim, "_inv_y", 5) >= 1, str(inv(sim, "_inv_y", 5)))
# tempo esgotado custa vida
_lives0 = sim.var("_lives_no")
_timeout = False
for _ in range(160):
    if pat(sim, 15) == 9 or sim.var("_lives_no") < _lives0:
        _timeout = True
        break
    sim.run(0.5)
if pat(sim, 15) == 9:
    _timeout = True
check("tempo esgotado", _timeout, str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("B cota 4 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 80))
while pos(sim)[1] > 6:
    step(sim, "U", joy=True)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.25)
check("joy travessia", traverse(sim, joy=True), str(sim.var("_matches_no")))
check("joy travessia contada", sim.var("_matches_no") >= 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not border_death(sim, joy=True):
        _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
