#!/usr/bin/env python3
"""Smoke CHEOPS TOMB (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cheops-tomb"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cheops-tomb-sg6-screen.ppm" if SG6 else
    "/tmp/cheops-tomb-mono-screen.ppm" if MONO else
    "/tmp/cheops-tomb-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_x","_spar_timer","_fire_prev","_spells_no","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_faixa_no","_rect_x","_rect_y","_rect_w","_rect_h","_target","_painted","_quest_kind","_quest_arg","_quest_ans","_correct_no","_card_val","_var_a","_var_b","_var_k","_var_k2","__BSS_END_head"):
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



POCKET_COL = [2, 8, 14, 20, 26]


def card(sim, i):
    addr = symbols["_card_val"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v



def cell(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 16 + x]


def count_type(sim, v):
    return sum(1 for y in range(5) for x in range(16)
               if cell(sim, x, y) == v)


def player(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def gods(sim):
    out = []
    for i in range(3):
        if inv(sim, "_inv_on", 3 + i):
            out.append((inv(sim, "_inv_x", 3 + i),
                        inv(sim, "_inv_y", 3 + i)))
    return out


def find_path(sim, target, avoid_weapon=False,
              avoid_adjacent=False):
    from collections import deque
    start = player(sim)
    keys = card(sim, 0)
    great = card(sim, 1)
    weapon = card(sim, 2)
    god_cells = set(gods(sim))
    god_adjacent = set()
    for gx, gy in god_cells:
        for dx, dy in ((1, 0), (-1, 0), (0, -1), (0, 1)):
            god_adjacent.add((gx + dx, gy + dy))
    prev = {start: None}
    q = deque([start])
    goal = None
    while q:
        x, y = q.popleft()
        if (x, y) != start and cell(sim, x, y) == target:
            goal = (x, y)
            break
        for dx, dy in ((1, 0), (-1, 0), (0, -1), (0, 1)):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < 16 and 0 <= ny < 5):
                continue
            if (nx, ny) in prev:
                continue
            v = cell(sim, nx, ny)
            if v == 1:
                continue
            if v == 4 and keys <= 0:
                continue
            if v == 5 and weapon <= 0 and target != 5:
                continue
            if v == 8 and not great and target != 8:
                continue
            if avoid_weapon and v == 9:
                continue
            if (nx, ny) in god_cells and v != target:
                continue
            if avoid_adjacent and (nx, ny) in god_adjacent \
                    and v != target:
                continue
            prev[(nx, ny)] = (x, y)
            q.append((nx, ny))
    if goal is None:
        return None
    path = []
    cur = goal
    while prev[cur] is not None:
        px, py = prev[cur]
        path.append((cur[0] - px, cur[1] - py))
        cur = (px, py)
    path.reverse()
    return path


def step(sim, d, joy=False):
    if joy:
        key = {(1, 0): "1", (-1, 0): "Y",
               (0, -1): "I", (0, 1): "Q"}[d]
    else:
        key = {(1, 0): "P", (-1, 0): "O",
               (0, -1): "A", (0, 1): "Z"}[d]
    before = (player(sim), sim.var("_matches_no"),
              sim.var("_lives_no"))
    set_key(sim, key, True)
    for _ in range(70):
        sim.run(0.02)
        now = (player(sim), sim.var("_matches_no"),
               sim.var("_lives_no"))
        if now != before:
            break
    set_key(sim, key, False)
    sim.run(0.15)
    now = (player(sim), sim.var("_matches_no"),
           sim.var("_lives_no"))
    return now != before


def flash(sim, joy=False):
    if sim.var("_spells_no") > 0:
        tap_fast(sim, "9" if joy else "M")
    else:
        sim.run(4.0)


def go_type(sim, target, cond, joy=False,
            avoid_weapon=False):
    stalls = 0
    for _ in range(120):
        if cond(sim):
            return True
        if sim.var("_game_state") != 2:
            return cond(sim)
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        px, py = player(sim)
        near_god = any(abs(gx - px) + abs(gy - py) <= 1
                       for gx, gy in gods(sim))
        if near_god and sim.var("_spells_no") > 0 \
                and sim.var("_spar_timer") <= 0:
            flash(sim, joy)
        path = find_path(sim, target, avoid_weapon, True)
        if not path:
            path = find_path(sim, target, avoid_weapon)
        if not path:
            flash(sim, joy)
            stalls += 1
            if stalls > 8:
                return cond(sim)
            continue
        if step(sim, path[0], joy):
            stalls = 0
        else:
            stalls += 1
            sim.run(0.5)
            if stalls > 8:
                return cond(sim)
    return cond(sim)


def wait_next_tomb(sim):
    for _ in range(40):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_phase_no") == 0:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == 0


def escape(sim, target_matches, joy=False):
    for _ in range(24):
        if sim.var("_matches_no") >= target_matches:
            return wait_next_tomb(sim)
        if card(sim, 1):
            ok = go_type(
                sim, 8,
                lambda s: s.var("_matches_no")
                >= target_matches, joy)
        elif find_path(sim, 7):
            ok = go_type(sim, 7,
                         lambda s: card(s, 1) > 0, joy)
        elif card(sim, 0) <= 0:
            ok = go_type(
                sim, 3,
                lambda s: card(s, 0) > 0
                or find_path(s, 7) is not None, joy)
        else:
            ok = go_type(sim, 9,
                         lambda s: card(s, 2) > 0, joy)
        if not ok and sim.var("_matches_no") < target_matches:
            sim.run(1.0)
    return sim.var("_matches_no") >= target_matches


def state_ok(sim):
    if sim.m.memory[symbols["_grid"] + 100] != 16:
        return False
    if sim.m.memory[symbols["_grid"] + 101] != 5:
        return False
    if sim.var("_rect_w") != 16 or sim.var("_rect_h") != 5:
        return False
    if sim.var("_correct_no") != 15:
        return False
    if count_type(sim, 7) + card(sim, 1) != 1:
        return False
    if count_type(sim, 8) != 1:
        return False
    return True


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 5831", sim.var("_round_no") == 5831)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 2 fugas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("tumba 1", sim.var("_year_no") == 1)
check("jogador inicio", player(sim) == (0, 4),
      str(player(sim)))
check("grade 16x5", state_ok(sim))
check("saida canto", cell(sim, 15, 0) == 8)
check("portas trancadas",
      cell(sim, 4, 2) == 4 and cell(sim, 12, 3) == 4)
check("parede e passagem",
      cell(sim, 4, 0) == 1 and cell(sim, 8, 0) != 1)
check("duas chaves pequenas", count_type(sim, 3) == 2)
check("tesouros na tumba", count_type(sim, 2) >= 4)
check("monstros na tumba", count_type(sim, 5) == 3)
check("um deus facil", sim.var("_quest_kind") == 1
      and len(gods(sim)) == 1)
check("periodo deus facil", pat(sim, 9) == 180)
check("tempo facil", sim.var("_limit_no") == 180)
check("faltam 2 fugas", pat(sim, 8) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("inv fugas/faltam",
      inv(sim, "_inv_x", 0) == 0
      and inv(sim, "_inv_y", 0) == 2)
_before = player(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      player(sim) == _before and pat(sim, 4) == 0)
check("P move direita", step(sim, (1, 0))
      and player(sim) == (1, 4), str(player(sim)))
check("O volta esquerda", step(sim, (-1, 0))
      and player(sim) == (0, 4), str(player(sim)))
_spells = sim.var("_spells_no")
tap_fast(sim, "M")
check("tocha atordoa", sim.var("_spells_no") == _spells - 1
      and pat(sim, 15) == 6)
check("pega tesouro",
      go_type(sim, 2, lambda s: card(s, 3) >= 1)
      and card(sim, 3) >= 1)
check("tesouro vale pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "colors", sim.colors(), "player", player(sim))
check("preview jogo salvo", True)
check("foge tumba 1", escape(sim, 1)
      and sim.var("_matches_no") == 1)
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 4,
      str(sim.var("_lives_no")))
check("tumba 2 comecou", sim.var("_year_no") >= 2
      and sim.var("_phase_no") == 0)
check("estado coerente tumba 2", state_ok(sim))
check("foge tumba 2 cota", escape(sim, 2)
      and sim.var("_matches_no") == 2)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("fugas contadas", sim.var("_done_no") >= 2)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
sim.run(2.0)
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 100 if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1100,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("B cota 3 de novo",
      press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo",
      press_until(sim, "\n", "_game_state", 2))
check("tres de cota", sim.var("_nsym_no") == 3)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera fugas", sim.var("_matches_no") == 0
      and sim.var("_lives_no") == 3)
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy",
      press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("dois deuses normal", sim.var("_quest_kind") == 2)
check("periodo deus normal", pat(sim, 9) == 140)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy foge tumba 1", escape(sim, 1, joy=True)
      and sim.var("_matches_no") == 1)
check("joy vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 4,
      str(sim.var("_lives_no")))
# derrota: encarar monstro sem arma ate zerar vidas
_esc = True
_guard = 0
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    _guard += 1
    if _guard > 14:
        _esc = False
        break
    _lives_before = sim.var("_lives_no")
    _monsters_before = count_type(sim, 5)
    if find_path(sim, 5, avoid_weapon=True):
        go_type(sim, 5,
                lambda s: s.var("_lives_no")
                < _lives_before,
                joy=True, avoid_weapon=True)
    elif find_path(sim, 5):
        go_type(sim, 5,
                lambda s: s.var("_lives_no")
                < _lives_before
                or count_type(s, 5) < _monsters_before,
                joy=True)
    elif card(sim, 0) <= 0:
        go_type(sim, 3,
                lambda s: card(s, 0) > 0
                or find_path(s, 5) is not None,
                joy=True)
    else:
        sim.run(2.0)
    sim.run(0.5)
check("derrota vidas zeram",
      _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("mortes contadas", sim.var("_ore_price") >= 4,
      str(sim.var("_ore_price")))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
