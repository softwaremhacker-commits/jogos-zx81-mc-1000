#!/usr/bin/env python3
"""Smoke JUNIOR MATHS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "junior-maths"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/junior-maths-sg6-screen.ppm" if SG6 else
    "/tmp/junior-maths-mono-screen.ppm" if MONO else
    "/tmp/junior-maths-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 16 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def amount_state(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def do_move(sim, dx, dy, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    want = []
    if dx < 0:
        want.append("L")
    if dx > 0:
        want.append("R")
    if dy < 0:
        want.append("U")
    if dy > 0:
        want.append("D")
    for d, k in keys.items():
        set_key(sim, k, d in want)
    for _ in range(40):
        sim.run(0.03)
        if amount_state(sim) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_dir(sim, None, joy)
    sim.run(0.18)
    return amount_state(sim) != before


def press_dir(sim, d, joy=False):
    dx = {"L": -1, "R": 1}.get(d, 0)
    dy = {"U": -1, "D": 1}.get(d, 0)
    before = amount_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return amount_state(sim) != before
        if do_move(sim, dx, dy, joy):
            return True
    return False


def dash(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_peeks_no")
    set_key(sim, keys["F"], True)
    sim.run(0.5)
    set_key(sim, keys["F"], False)
    sim.run(0.25)
    return sim.var("_peeks_no") > before



def fire_tap(sim, joy=False):
    return dash(sim, joy)


def cell(sim, i, j):
    return sim.m.memory[symbols["_grid"] + j * 16 + i]


def bfs_step(sim, targets, allow_flame=False):
    """Primeiro passo BFS ate um alvo,
    evitando carteiras e borroes."""
    start = amount_state(sim)
    if start in targets:
        return None
    prev = {start: None}
    queue = [start]
    found = None
    while queue and found is None:
        cur = queue.pop(0)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = cur[0] + dx, cur[1] + dy
            if not (0 <= nx < 16 and 0 <= ny < 9):
                continue
            if (nx, ny) in prev:
                continue
            v = cell(sim, nx, ny)
            if v == 1:
                continue
            if v == 2 and not (allow_flame
                               and (nx, ny) in targets):
                continue
            if v == 4 and (nx, ny) not in targets:
                continue
            prev[(nx, ny)] = cur
            if (nx, ny) in targets:
                found = (nx, ny)
                break
            queue.append((nx, ny))
    if found is None:
        return False
    node = found
    while prev[node] != start:
        node = prev[node]
    return (node[0] - start[0], node[1] - start[1])


def gems(sim):
    return [(i, j) for j in range(9) for i in range(16)
            if cell(sim, i, j) == 4]


def borroes(sim):
    return [(i, j) for j in range(9) for i in range(16)
            if cell(sim, i, j) == 2]


def adjacent_rock(sim):
    x, y = amount_state(sim)
    return any(cell(sim, x + dx, y + dy) == 2
               for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
               if 0 <= x + dx < 16 and 0 <= y + dy < 9)


def pilot(sim, joy=False, target=None, save_at=None,
          win=False):
    """Encosta no cartao certo
    por BFS a cada pergunta."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.scene_seen = False
    sim.active_seen = False
    sim.feint_seen = False
    sim.extra_seen = False
    for _ in range(30000):
        if pat(sim, 10):
            sim.scene_seen = True
        if pat(sim, 8) or pat(sim, 5):
            sim.active_seen = True
        if pat(sim, 15) == 1:
            sim.feint_seen = True
        if pat(sim, 2):
            sim.extra_seen = True
        if win and sim.var("_phase_no") == 2 \
                and sim.var("_last_result") == 1 \
                and sim.var("_matches_no") >= sim.var("_nsym_no"):
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if not win and sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            print("PILOTO FALIU", sim.var("_matches_no"),
                  [pat(sim, j) for j in range(16)])
            set_dir(sim, None, joy)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            sim.run(0.2)
            continue
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 2:
            set_dir(sim, None, joy)
            sim.run(0.1)
            for _ in range(100):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "volta", sim.var("_year_no"),
                  "colors", sim.colors())
            saved = True
            continue
        targets = [(inv(sim, "_inv_x", 0),
                    inv(sim, "_inv_y", 0))]
        if not targets:
            sim.run(0.1)
            continue
        step = bfs_step(sim, targets)
        if step is False or step is None:
            # borroes selaram a passagem:
            # espera um secar; so no
            # limite pisa num borrao
            sim.no_path = getattr(sim, "no_path", 0) + 1
            if sim.no_path < 60:
                set_dir(sim, None, joy)
                sim.run(0.3)
                continue
            sim.no_path = 0
            step2 = bfs_step(sim, borroes(sim),
                             allow_flame=True)
            if step2:
                do_move(sim, step2[0], step2[1], joy)
            else:
                sim.run(0.1)
            continue
        sim.no_path = 0
        do_move(sim, step[0], step[1], joy)
    set_dir(sim, None, joy)
    return False


def crush(sim):
    """Anda ate pisar num borrao."""
    start = sim.var("_lives_no")
    for _ in range(2000):
        if sim.var("_lives_no") < start:
            set_dir(sim, None)
            return True
        if sim.var("_phase_no") != 1:
            set_dir(sim, None)
            sim.run(0.2)
            continue
        targets = borroes(sim)
        if not targets:
            sim.run(0.1)
            continue
        step = bfs_step(sim, targets, allow_flame=True)
        if step is False or step is None:
            sim.run(0.1)
            continue
        do_move(sim, step[0], step[1])
    set_dir(sim, None)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 26701", sim.var("_round_no") == 26701)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8 acertos", sim.var("_nsym_no") == 8)
check("3 vidas", sim.var("_lives_no") == 3)
check("volta 1", sim.var("_year_no") == 1)
check("aluno em 1,7", amount_state(sim) == (1, 7), str(amount_state(sim)))
check("fileira 7 no pat", pat(sim, 7) == 7, str(pat(sim, 7)))
check("faltam 8 acertos", pat(sim, 8) == 8, str(pat(sim, 8)))
check("3 borroes no facil", pat(sim, 9) == 3, str(pat(sim, 9)))
check("periodo facil 120", pat(sim, 13) == 120
      and sim.var("_ore_price") == 120, str(pat(sim, 13)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv cartao certo", (inv(sim, "_inv_x", 0),
      inv(sim, "_inv_y", 0)) in [(1, 1), (7, 7), (14, 1)],
      str((inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0))))
check("dicas iniciais 3", inv(sim, "_inv_x", 2) == 3)
check("cota nao cumprida", pat(sim, 5) == 0)
check("tempo da pergunta", sim.var("_time_left") > 0, str(sim.var("_time_left")))
check("tres cartoes", len(gems(sim)) == 3, str(gems(sim)))
check("jogo comeca", wait_phase(sim, 1, 30))
check("Z desce", press_dir(sim, "D") and sim.var("_cursor_y") == 8, str(amount_state(sim)))
check("A sobe", press_dir(sim, "U") and sim.var("_cursor_y") == 7, str(amount_state(sim)))
check("dica conta", dash(sim) and sim.var("_peeks_no") >= 1, str(sim.var("_peeks_no")))
check("dica gasta", inv(sim, "_inv_x", 2) == 2, str(inv(sim, "_inv_x", 2)))
check("dica riscou cartao", sum(1 for j in range(9) for i in range(16) if cell(sim, i, j) == 3) == 1)
pos0 = amount_state(sim)
hold(sim, "Q", 0.25)
sim.run(0.2)
check("Q inerte no teclado", amount_state(sim) == pos0, str(amount_state(sim)))
check("piloto acerta uma", pilot(sim, target=1), str(sim.var("_matches_no")))
check("acerto vale pontos", sim.var("_total_pts") >= 100, str(sim.var("_total_pts")))
l_antes = sim.var("_lives_no")
check("piloto metade acertos", pilot(sim, target=4), str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= l_antes, str(sim.var("_lives_no")))
check("piloto cumpre a cota", pilot(sim, save_at=True, win=True), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("cena surgiu", sim.scene_seen)
check("cartoes surgiram", sim.active_seen)
check("acertos contados", sim.var("_done_no") >= 8, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1100, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("periodo dificil 55", pat(sim, 13) == 55, str(pat(sim, 13)))
check("7 borroes dificil", pat(sim, 9) >= 7, str(pat(sim, 9)))
check("borrao perde vida", crush(sim), str(sim.var("_lives_no")))
check("explosao registrada ev", pat(sim, 15) == 9, str(pat(sim, 15)))
check("perde outra vida", crush(sim), str(sim.var("_lives_no")))
check("queda registrada", pat(sim, 12) >= 1, str(pat(sim, 12)))
ok = True
for _ in range(6):
    if sim.var("_lives_no") <= 0:
        break
    if not crush(sim):
        ok = False
        break
check("vidas zeram no borrao", ok and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("periodo normal 85", pat(sim, 13) == 85, str(pat(sim, 13)))
check("faltam normal", pat(sim, 8) == 8, str(pat(sim, 8)))
check("piloto acerta de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R periodo cheio", pat(sim, 13) == 85)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 12 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 12 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("doze de cota", sim.var("_nsym_no") == 12)
check("faltam 12", pat(sim, 8) == 12, str(pat(sim, 8)))
# cartao errado custa vida
_vidas = sim.var("_lives_no")
for _ in range(2000):
    if sim.var("_lives_no") < _vidas:
        break
    if sim.var("_phase_no") != 1:
        set_dir(sim, None); sim.run(0.2); continue
    _certo = (inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0))
    _errados = [g for g in gems(sim) if g != _certo]
    _step = bfs_step(sim, _errados)
    if _step:
        do_move(sim, _step[0], _step[1])
    else:
        sim.run(0.1)
set_dir(sim, None)
check("cartao errado perde vida", sim.var("_lives_no") < _vidas, str(sim.var("_lives_no")))
check("erro registrado ev6", pat(sim, 15) == 6, str(pat(sim, 15)))
check("pausa cota 12", press_until(sim, " ", "_game_state", 3))
check("titulo cota 12", press_until(sim, "T", "_game_state", 0))
check("B cota 8 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
x0 = sim.var("_cursor_x")
check("joy direita anda", press_dir(sim, "R", joy=True) or sim.var("_cursor_x") != x0, str(amount_state(sim)))
y0 = sim.var("_cursor_y")
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo desce", sim.var("_cursor_y") > y0, str(amount_state(sim)))
set_key(sim, "Q", False)
ok_up = False
for _ in range(4):
    wait_phase(sim, 1, 30)
    if sim.var("_cursor_y") == 0:
        press_dir(sim, "D", joy=True)
        wait_phase(sim, 1, 30)
    if press_dir(sim, "U", joy=True):
        ok_up = True
        break
check("joy cima sobe", ok_up)
check("joy piloto cumpre cota", pilot(sim, joy=True, win=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
