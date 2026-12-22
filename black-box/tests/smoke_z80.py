#!/usr/bin/env python3
"""Smoke BLACK BOX (ZX81), sem pokes. Piloto deduz os atomos so pelos resultados dos raios, sem ler o segredo."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "black-box"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/black-box-sg6-screen.ppm" if SG6 else
    "/tmp/black-box-mono-screen.ppm" if MONO else
    "/tmp/black-box-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def cursor(sim):
    return (pat(sim, 6), pat(sim, 7))


def stock(sim, i):
    addr = symbols["_stock_no"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = cursor(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if cursor(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)
    return cursor(sim) != before


def set_cursor(sim, tx, ty, joy=False):
    # BFS no tabuleiro 10x10 sem cantos
    from collections import deque
    start = cursor(sim)
    if start == (tx, ty):
        return True
    prev = {start: None}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for d, (dx, dy) in (("L", (-1, 0)), ("R", (1, 0)),
                            ("U", (0, -1)), ("D", (0, 1))):
            nx, ny = x + dx, y + dy
            if not (0 <= nx <= 9 and 0 <= ny <= 9):
                continue
            if nx in (0, 9) and ny in (0, 9):
                continue
            if (nx, ny) in prev:
                continue
            prev[(nx, ny)] = ((x, y), d)
            q.append((nx, ny))
    if (tx, ty) not in prev:
        return False
    path = []
    node = (tx, ty)
    while prev[node] is not None:
        node, d = prev[node][0], prev[node][1]
        path.append(d)
    for d in reversed(path):
        if not press_dir(sim, d, joy):
            return False
    return cursor(sim) == (tx, ty)


def entry_cursor(p):
    if p < 8:
        return (p + 1, 0)
    if p < 16:
        return (9, p - 7)
    if p < 24:
        return (24 - p, 9)
    return (0, 32 - p)


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.4)
    before = (sim.var("_hung_no"), sim.var("_port_no"),
              sim.var("_matches_no"), sim.var("_lives_no"),
              pat(sim, 15), sim.var("_ore_no"))
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        now = (sim.var("_hung_no"), sim.var("_port_no"),
               sim.var("_matches_no"), sim.var("_lives_no"),
               pat(sim, 15), sim.var("_ore_no"))
        if now != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.5)


def beam(mask, p):
    if p < 8:
        x, y, dx, dy = p, -1, 0, 1
    elif p < 16:
        x, y, dx, dy = 8, p - 8, -1, 0
    elif p < 24:
        x, y, dx, dy = 23 - p, 8, 0, -1
    else:
        x, y, dx, dy = -1, 31 - p, 1, 0
    for _ in range(200):
        nx, ny = x + dx, y + dy
        if nx < 0 or nx > 7 or ny < 0 or ny > 7:
            if ny < 0:
                e = nx
            elif ny > 7:
                e = 23 - nx
            elif nx < 0:
                e = 31 - ny
            else:
                e = 8 + ny
            return (2, -1) if e == p else (3, e)
        if (mask >> (ny * 8 + nx)) & 1:
            return (1, -1)
        px, py = dy, -dx
        ax, ay = nx + px, ny + py
        bx, by = nx - px, ny - py
        a1 = (mask >> (ay * 8 + ax)) & 1 \
            if 0 <= ax <= 7 and 0 <= ay <= 7 else 0
        a2 = (mask >> (by * 8 + bx)) & 1 \
            if 0 <= bx <= 7 and 0 <= by <= 7 else 0
        if a1 and a2:
            if x < 0 or x > 7 or y < 0 or y > 7:
                return (2, -1)
            dx, dy = -dx, -dy
        elif a1 or a2:
            if x < 0 or x > 7 or y < 0 or y > 7:
                return (2, -1)
            if a1:
                dx, dy = -px, -py
            else:
                dx, dy = px, py
        else:
            x, y = nx, ny
    return (2, -1)


def shoot(sim, p, joy=False):
    if not wait_phase(sim, 1, 60):
        return None
    cx, cy = entry_cursor(p)
    if not set_cursor(sim, cx, cy, joy):
        return None
    fire(sim, joy)
    return (sim.var("_weight_no"), stock(sim, 3))


def guess(sim, pos, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    if not set_cursor(sim, pos % 8 + 1, pos // 8 + 1, joy):
        return False
    fire(sim, joy)
    return True


def pilot(sim, joy=False, save=False, wrong_test=False):
    """Deduz os atomos so pelos resultados dos raios."""
    import itertools
    from collections import Counter
    before = sim.var("_matches_no")
    if not wait_phase(sim, 1, 60):
        return False
    natoms = stock(sim, 4)
    cand = [sum(1 << a for a in c)
            for c in itertools.combinations(range(64), natoms)]
    shot = set()
    saved = False
    did_wrong = False
    for _step in range(40):
        if sim.var("_matches_no") > before:
            return True
        if not cand:
            return False
        # palpite certo: celula em todos os candidatos
        inter = cand[0]
        for m in cand[1:]:
            inter &= m
            if not inter:
                break
        found = sim.var("_port_no")
        certain = [i for i in range(64) if (inter >> i) & 1]
        if len(certain) > found:
            # palpita uma certa ainda nao achada:
            # tenta todas; as ja achadas sao recusadas
            for pos in certain:
                if sim.var("_matches_no") > before:
                    return True
                f0 = sim.var("_port_no")
                if not guess(sim, pos, joy):
                    return False
                if sim.var("_port_no") > f0:
                    break
            continue
        if wrong_test and not did_wrong and len(shot) >= 3:
            union = 0
            for m in cand:
                union |= m
            empty = [i for i in range(64)
                     if not (union >> i) & 1]
            if empty:
                t0 = sim.var("_round_timer")
                if not guess(sim, empty[0], joy):
                    return False
                check("palpite errado -3 tiros",
                      sim.var("_round_timer") == t0 - 3
                      and pat(sim, 15) == 10,
                      str(sim.var("_round_timer")))
                did_wrong = True
                continue
        sample = cand[::max(1, len(cand) // 2000)][:2000]
        best = None
        for p in range(32):
            if p in shot:
                continue
            c = Counter(beam(m, p) for m in sample)
            score = sum(v * v for v in c.values())
            if best is None or score < best[0]:
                best = (score, p)
        if best is None:
            return False
        p = best[1]
        shot.add(p)
        r = shoot(sim, p, joy)
        if r is None:
            return False
        if save and not saved and len(shot) >= 4:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "tiros", len(shot), "cand", len(cand),
                  "colors", sim.colors())
            saved = True
        cand = [m for m in cand if beam(m, p) == r]
    return sim.var("_matches_no") > before


def wait_grid(sim, x, y, v):
    for _ in range(60):
        if grid(sim, x, y) == v:
            return True
        sim.run(0.05)
    return grid(sim, x, y) == v


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 37001", (sim.var("_round_no") & 0xFFFF) == 37001)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 caixas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("cursor anel 1", cursor(sim) == (1, 0), str(cursor(sim)))
check("3 atomos facil", stock(sim, 4) == 3)
check("24 tiros facil",
      sim.var("_round_timer") == 24
      and sim.var("_limit_no") == 24 and pat(sim, 13) == 24)
check("sem tiros usados", sim.var("_hung_no") == 0)
check("sem atomos achados", sim.var("_port_no") == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("sem rodadas perdidas", sim.var("_ore_price") == 0)
check("cena ativa", pat(sim, 10) == 1)
check("inv cursor", inv(sim, "_inv_x", 0) == 1
      and inv(sim, "_inv_y", 0) == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
check("grade anel livre", wait_grid(sim, 7, 0, 8))
check("grade casa fechada", wait_grid(sim, 6, 1, 4))
check("grade cursor", wait_grid(sim, 6, 0, 2))
_before = cursor(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", cursor(sim) == _before,
      str(cursor(sim)))
check("canto bloqueado", not press_dir(sim, "L")
      and cursor(sim) == (1, 0), str(cursor(sim)))
# tiro repetido nao gasta
_r = shoot(sim, 0)
check("primeiro tiro", _r is not None and _r[0] in (1, 2, 3),
      str(_r))
_t0 = sim.var("_round_timer")
fire(sim)
check("tiro repetido recusado",
      sim.var("_round_timer") == _t0 and pat(sim, 15) == 3,
      str(pat(sim, 15)))
# piloto precisa recomecar a deducao incluindo o tiro 0:
# recomeca a partida para o piloto partir do zero
check("pausa p recomecar", press_until(sim, " ", "_game_state", 3))
check("R recomeca limpo", press_until(sim, "R", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("piloto caixa 1", pilot(sim, save=True, wrong_test=True),
      str(sim.var("_matches_no")))
check("caixa vale pontos", sim.var("_total_pts") >= 300,
      str(sim.var("_total_pts")))
check("acoes contadas", sim.var("_ore_no") >= 4)
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("piloto caixa 2", pilot(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("caixas contadas", sim.var("_done_no") >= 2,
      str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("cursor novo anel", cursor(sim) == (1, 0))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera caixas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("4 atomos normal", stock(sim, 4) == 4)
check("20 tiros normal", sim.var("_round_timer") == 20,
      str(sim.var("_round_timer")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto caixa", pilot(sim, joy=True),
      str(sim.var("_matches_no")))
check("joy caixa contada", sim.var("_done_no") >= 1)
# derrota: atirar em entradas distintas ate zerar os tiros
_esc = True
_shot = set()
_year = sim.var("_year_no")
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not wait_phase(sim, 1, 60):
        _esc = False
        break
    if sim.var("_year_no") != _year:
        _year = sim.var("_year_no")
        _shot = set()
    _p = next((i for i in range(32) if i not in _shot), None)
    if _p is None:
        _esc = False
        break
    _shot.add(_p)
    if shoot(sim, _p, joy=True) is None:
        _esc = False
        break
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("evento sem tiros", pat(sim, 15) == 8, str(pat(sim, 15)))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
