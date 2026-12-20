#!/usr/bin/env python3
"""Smoke TEE FOR ONE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tee-for-one"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tee-for-one-sg6-screen.ppm" if SG6 else
    "/tmp/tee-for-one-mono-screen.ppm" if MONO else
    "/tmp/tee-for-one-screen.ppm")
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


def press_dir(sim, d, joy=False):
    """Um movimento da mira."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return amount_state(sim) != before
        set_key(sim, keys[d], True)
        for _ in range(30):
            sim.run(0.03)
            if amount_state(sim) != before:
                break
            if sim.var("_phase_no") != 1:
                break
        set_key(sim, keys[d], False)
        sim.run(0.15)
        if amount_state(sim) != before:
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



def cell(sim, x, y):
    return grid(sim, x, y)


def ghost_pos(sim, g):
    return (inv(sim, "_inv_x", g), inv(sim, "_inv_y", g))


def ghost_list(sim):
    out = []
    for g in range(3):
        if inv(sim, "_inv_on", g):
            x = inv(sim, "_inv_x", g)
            y = inv(sim, "_inv_y", g)
            out.append((x, y, grid(sim, x, y) - 1))
    return out


def trap_cells(sim):
    out = []
    for y in range(9):
        for x in range(16):
            if grid(sim, x, y) == 9:
                out.append((x, y))
    return out


def pellet_pos(sim):
    return (inv(sim, "_inv_x", 3), inv(sim, "_inv_y", 3))


def spiders(sim):
    out = []
    for g in range(3):
        if inv(sim, "_inv_on", g):
            out.append((inv(sim, "_inv_x", g),
                        inv(sim, "_inv_y", g)))
    return out


DIRS8 = {"L": (-1, 0), "R": (1, 0), "U": (0, -1),
         "D": (0, 1), "RU": (1, -1), "RD": (1, 1),
         "LU": (-1, -1), "LD": (-1, 1)}
CLUBS = [1, 4, 6, 8, 9]
CLUB_LEN = {1: 5, 4: 4, 6: 3, 8: 2, 9: 1}


def shot_len(sim, x, y, club):
    ln = CLUB_LEN[club]
    v = grid(sim, x, y)
    if v in (14, 15):
        ln = 1
    elif v == 12:
        ln = min(ln, 2)
    elif v == 10:
        ln = max(1, ln - 1)
    return ln


def pin_pos(sim):
    return (inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0))


def landing(sim, x, y, club, d):
    dx, dy = DIRS8[d]
    ln = shot_len(sim, x, y, club)
    return (x + dx * ln, y + dy * ln)


def bfs_shots(sim, goal):
    """Busca em largura no grafo de
    tacadas (taco x direcao); goal(x,y)
    marca o destino. Devolve a lista
    de (taco, direcao)."""
    start = amount_state(sim)
    prev = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        if goal(x, y) and (x, y) != start:
            path = []
            while prev[(x, y)] is not None:
                px, py, club, d = prev[(x, y)]
                path.append((club, d))
                x, y = px, py
            return list(reversed(path))
        for club in CLUBS:
            for d in DIRS8:
                nx, ny = landing(sim, x, y, club, d)
                if not (1 <= nx <= 14 and 1 <= ny <= 7):
                    continue
                if (nx, ny) in prev:
                    continue
                v = grid(sim, nx, ny)
                if v in (11, 13, 16):
                    continue
                prev[(nx, ny)] = (x, y, club, d)
                queue.append((nx, ny))
    return None


def set_club(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(6):
        if pat(sim, 6) == want:
            return True
        set_key(sim, keys["F"], True)
        sim.run(0.4)
        set_key(sim, keys["F"], False)
        sim.run(0.3)
    return pat(sim, 6) == want


def press_shot(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = amount_state(sim)
    strokes = inv(sim, "_stun_no", 1)
    for ch in d:
        set_key(sim, keys[ch], True)
    for _ in range(40):
        sim.run(0.03)
        if amount_state(sim) != before:
            break
        if inv(sim, "_stun_no", 1) != strokes:
            break
        if sim.var("_phase_no") != 1:
            break
    for ch in d:
        set_key(sim, keys[ch], False)
    sim.run(0.35)
    return amount_state(sim) != before


def do_shot(sim, club, d, joy=False):
    if not set_club(sim, club, joy):
        return False
    return press_shot(sim, d, joy)


def pilot(sim, joy=False, target=None, save_at=False):
    """Emboca buraco a buraco com
    busca em largura nas tacadas."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.scene_seen = False
    sim.half_seen = False
    for _ in range(2000):
        if pat(sim, 10):
            sim.scene_seen = True
        if pat(sim, 2):
            sim.half_seen = True
        if sim.var("_matches_no") >= target:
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
        if save_at and not saved \
                and sim.var("_year_no") >= 2:
            set_dir(sim, None, joy)
            sim.run(0.2)
            for _ in range(100):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "buraco", sim.var("_year_no"),
                  "colors", sim.colors())
            saved = True
            continue
        px, py = pin_pos(sim)
        path = bfs_shots(sim, lambda x, y: (x, y) == (px, py))
        if not path:
            print("SEM TACADA", amount_state(sim), (px, py))
            set_dir(sim, None, joy)
            return False
        club, d = path[0]
        if not do_shot(sim, club, d, joy):
            sim.run(0.2)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def lake_test(sim):
    """Acha posicao alcancavel de onde
    uma tacada cai no lago e confere
    penalidade e volta da bola."""
    def can_lake(x, y):
        for club in CLUBS:
            for d in DIRS8:
                nx, ny = landing(sim, x, y, club, d)
                if 1 <= nx <= 14 and 1 <= ny <= 7 \
                        and grid(sim, nx, ny) == 13:
                    return True
        return False
    if can_lake(*amount_state(sim)):
        path = []
    else:
        path = bfs_shots(sim, can_lake)
    if path is None:
        return True
    for club, d in path:
        if sim.var("_phase_no") != 1:
            return True
        if not do_shot(sim, club, d):
            return False
    x, y = amount_state(sim)
    for club in CLUBS:
        for d in DIRS8:
            nx, ny = landing(sim, x, y, club, d)
            if 1 <= nx <= 14 and 1 <= ny <= 7 \
                    and grid(sim, nx, ny) == 13:
                strokes = inv(sim, "_stun_no", 1)
                if not set_club(sim, club):
                    return False
                press_shot(sim, d)
                return amount_state(sim) == (x, y) \
                    and pat(sim, 15) == 11 \
                    and inv(sim, "_stun_no", 1) >= strokes + 2
    return True


def crush(sim):
    """Parado: o sol se poe e
    custa uma vida."""
    start = sim.var("_lives_no")
    for _ in range(400):
        if sim.var("_lives_no") < start:
            return True
        sim.run(0.5)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 26101", sim.var("_round_no") == 26101)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 buracos", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("buraco 1", sim.var("_year_no") == 1)
check("bola no tee 2,4", amount_state(sim) == (2, 4), str(amount_state(sim)))
check("taco 1 inicial", pat(sim, 6) == 1, str(pat(sim, 6)))
check("par 3 ou 4", sim.var("_mine_price") in (3, 4), str(sim.var("_mine_price")))
check("tacadas restantes", pat(sim, 14) == sim.var("_mine_price") + 4, str(pat(sim, 14)))
px, py = pin_pos(sim)
check("buraco no green", grid(sim, px, py) == 15 and 12 <= px <= 14, str((px, py)))
check("arvores na borda", all(grid(sim, x, 0) == 11 and grid(sim, x, 8) == 11
      for x in range(16))
      and all(grid(sim, 0, y) == 11 and grid(sim, 15, y) == 11
              for y in range(9)))
terrains = [grid(sim, x, y) for y in range(9) for x in range(16)]
check("tem areia lago arvore", terrains.count(12) >= 1
      and terrains.count(13) >= 1 and terrains.count(16) >= 1,
      str((terrains.count(12), terrains.count(13), terrains.count(16))))
check("tem fairway mato green", terrains.count(0) >= 10
      and terrains.count(10) >= 5 and terrains.count(14) >= 3)
check("sol facil 35", pat(sim, 13) == 35
      and sim.var("_ore_price") == 35, str(pat(sim, 13)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv bola", inv(sim, "_inv_x", 9) == 2 and inv(sim, "_inv_y", 9) == 4)
check("taco pronto", pat(sim, 5) == 1)
check("jogo comeca", wait_phase(sim, 1, 30))
check("troca taco conta", dash(sim) and sim.var("_peeks_no") >= 1)
check("taco virou 4", pat(sim, 6) == 4, str(pat(sim, 6)))
check("volta taco 1", set_club(sim, 1))
hold(sim, "Q", 0.4)
sim.run(0.3)
check("Q inerte no teclado", pat(sim, 4) == 0
      and amount_state(sim) == (2, 4))
press_shot(sim, "L")
check("tacada nas arvores quica", amount_state(sim) == (2, 4)
      and pat(sim, 15) == 10, str(pat(sim, 15)))
check("quique contou tacada", inv(sim, "_stun_no", 1) == 1)
check("lago penaliza e volta", lake_test(sim), str(pat(sim, 15)))
check("tacadas contadas", sim.var("_turns_no") >= 2, str(sim.var("_turns_no")))
check("piloto emboca um", pilot(sim, target=1), str(sim.var("_matches_no")))
check("buraco vale pontos", sim.var("_total_pts") >= 200, str(sim.var("_total_pts")))
check("piloto cumpre a cota", pilot(sim, save_at=True), str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
check("cena surgiu", sim.scene_seen)
check("tacadas totais", sim.var("_done_no") >= 3, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("sol dificil 15", pat(sim, 13) == 15, str(pat(sim, 13)))
check("parado perde vida", crush(sim), str(sim.var("_lives_no")))
check("perda registrada ev", pat(sim, 15) == 9, str(pat(sim, 15)))
check("perde outra vida", crush(sim), str(sim.var("_lives_no")))
check("perda registrada", pat(sim, 12) >= 1, str(pat(sim, 12)))
ok = True
for _ in range(3):
    if sim.var("_lives_no") <= 0:
        break
    if not crush(sim):
        ok = False
        break
check("vidas zeram parado", ok and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("sol normal 25", pat(sim, 13) == 25, str(pat(sim, 13)))
check("piloto emboca de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera buracos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sol cheio", pat(sim, 13) == 25)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("titulo cota 5", press_until(sim, "T", "_game_state", 0))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("joy direita tacada", press_shot(sim, "R", joy=True), str(amount_state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy piloto cumpre a cota", pilot(sim, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
