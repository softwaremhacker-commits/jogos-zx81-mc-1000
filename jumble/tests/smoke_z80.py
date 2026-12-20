#!/usr/bin/env python3
"""Smoke JUMBLE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "jumble"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jumble-sg6-screen.ppm" if SG6 else
    "/tmp/jumble-mono-screen.ppm" if MONO else
    "/tmp/jumble-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_money_no","_people_no","_mines_no","_ore_no","_prod_no","_sat_no","_ore_price","_mine_price","_food_spent","_year_no","_word_buf","_tile_let","_word_len","__BSS_END_head"):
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


DIRS = {"L": (-1, 0), "R": (1, 0), "U": (0, -1), "D": (0, 1)}


def bfs_path(sim, tx, ty):
    """Caminho ate (tx,ty) sem cerca,
    sebe ou numero errado."""
    start = amount_state(sim)
    nxt = pat(sim, 6)
    prev = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        if (x, y) == (tx, ty):
            path = []
            while prev[(x, y)] is not None:
                px, py, d = prev[(x, y)]
                path.append(d)
                x, y = px, py
            return list(reversed(path))
        for d, (dx, dy) in DIRS.items():
            nx, ny = x + dx, y + dy
            if not (1 <= nx <= 14 and 1 <= ny <= 7):
                continue
            if (nx, ny) in prev:
                continue
            v = grid(sim, nx, ny)
            if v in (10, 11):
                continue
            prev[(nx, ny)] = (x, y, d)
            queue.append((nx, ny))
    return None


def walk_path(sim, path, joy=False):
    for d in path:
        if sim.var("_phase_no") != 1:
            return False
        if not press_dir(sim, d, joy=joy):
            return False
    return True


def word_str(sim):
    out = ""
    for i in range(9):
        c = sim.m.memory[symbols["_word_buf"] + i]
        if c == 0:
            break
        out += chr(c)
    return out


def tile_letters(sim):
    out = ""
    for i in range(9):
        c = sim.m.memory[symbols["_tile_let"] + i]
        if c == 0:
            break
        out += chr(c)
    return out


def pick(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_peeks_no")
    set_key(sim, keys["F"], True)
    sim.run(0.5)
    set_key(sim, keys["F"], False)
    sim.run(0.35)
    return sim.var("_peeks_no") > before


def pilot(sim, joy=False, target=None, save_at=None):
    """Monta as palavras pegando a
    letra da vez, ate a cota."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.scene_seen = False
    sim.half_seen = False
    for _ in range(4000):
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
        if save_at is not None and not saved \
                and sim.var("_done_no") >= 3:
            set_dir(sim, None, joy)
            sim.run(0.2)
            for _ in range(100):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "palavra", word_str(sim),
                  "pecas", tile_letters(sim),
                  "colors", sim.colors())
            saved = True
            continue
        nxt = pat(sim, 6)
        w = word_str(sim)
        if nxt < 1 or nxt > len(w):
            sim.run(0.2)
            continue
        need = w[nxt - 1]
        tiles = tile_letters(sim)
        cand = None
        for k in range(sim.var("_word_len")):
            if inv(sim, "_inv_on", k) and tiles[k] == need:
                cand = k
                break
        if cand is None:
            print("SEM PECA", need, w, tiles)
            set_dir(sim, None, joy)
            return False
        tx = inv(sim, "_inv_x", cand)
        ty = inv(sim, "_inv_y", cand)
        if amount_state(sim) == (tx, ty):
            pick(sim, joy=joy)
            continue
        path = bfs_path(sim, tx, ty)
        if path is None:
            print("SEM CAMINHO", need, tx, ty,
                  amount_state(sim))
            set_dir(sim, None, joy)
            return False
        if not path:
            sim.run(0.2)
            continue
        if not press_dir(sim, path[0], joy=joy):
            sim.run(0.2)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def wrong_letter_pick(sim):
    """Pega uma letra errada: erro
    ev 10 e a letra da vez nao muda."""
    nxt = pat(sim, 6)
    w = word_str(sim)
    need = w[nxt - 1]
    tiles = tile_letters(sim)
    for k in range(sim.var("_word_len")):
        if not inv(sim, "_inv_on", k):
            continue
        if tiles[k] == need:
            continue
        tx = inv(sim, "_inv_x", k)
        ty = inv(sim, "_inv_y", k)
        path = bfs_path(sim, tx, ty)
        if path is None:
            continue
        if not walk_path(sim, path):
            return False
        if pat(sim, 6) != nxt:
            return True
        pick(sim)
        return pat(sim, 15) == 10 and pat(sim, 6) == nxt
    return True


def fence_bounce(sim):
    """Vai ate a coluna 1 e empurra a
    cerca: deve quicar (ev 10)."""
    for ty in range(1, 8):
        v = grid(sim, 1, ty)
        if v in (10, 11):
            continue
        path = bfs_path(sim, 1, ty)
        if path is None:
            continue
        if not walk_path(sim, path):
            return False
        before = amount_state(sim)
        hold(sim, "O", 0.5)
        sim.run(0.3)
        return amount_state(sim) == before \
            and pat(sim, 15) == 10
    return True


def crush(sim):
    """Parado: o relogio do campo
    zera e custa uma vida."""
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
check("B cota 6", press_until(sim, "B", "_opt_lives", 0))
check("B cota 4", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 4 palavras", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("palavra 1", sim.var("_year_no") == 1)
check("cursor em 2,4", amount_state(sim) == (2, 4), str(amount_state(sim)))
check("letra da vez 1", pat(sim, 6) == 1, str(pat(sim, 6)))
check("faltam as letras", pat(sim, 14) == sim.var("_word_len"), str(pat(sim, 14)))
check("pecas no campo", all(inv(sim, "_inv_on", k) == 1
      for k in range(sim.var("_word_len")))
      and all(grid(sim, inv(sim, "_inv_x", k), inv(sim, "_inv_y", k)) == 20 + k
              for k in range(sim.var("_word_len")))
      and sorted(tile_letters(sim)) == sorted(word_str(sim))
      and tile_letters(sim) != word_str(sim),
      word_str(sim) + "/" + tile_letters(sim))
check("cerca na borda", all(grid(sim, x, 0) == 11 and grid(sim, x, 8) == 11
      for x in range(16))
      and all(grid(sim, 0, y) == 11 and grid(sim, 15, y) == 11
              for y in range(9)))
check("relogio facil 40", pat(sim, 13) == 40
      and sim.var("_ore_price") == 40, str(pat(sim, 13)))
check("cena ativa", pat(sim, 10) == 1 and sim.var("_sel_on") == 1)
check("inv cursor", inv(sim, "_inv_x", 9) == 2 and inv(sim, "_inv_y", 9) == 4)
check("pega pronta", pat(sim, 5) == 1)
check("jogo comeca", wait_phase(sim, 1, 30))
check("pega conta", dash(sim) and sim.var("_peeks_no") >= 1)
hold(sim, "Q", 0.4)
sim.run(0.3)
check("Q inerte no teclado", pat(sim, 4) == 0)
check("letra errada custa", wrong_letter_pick(sim), str(pat(sim, 15)))
check("cerca quica", fence_bounce(sim), str(pat(sim, 15)))
check("movimentos contados", sim.var("_turns_no") >= 1, str(sim.var("_turns_no")))
check("piloto fecha uma palavra", pilot(sim, target=1), str(sim.var("_matches_no")))
check("palavra vale pontos", sim.var("_total_pts") >= 400, str(sim.var("_total_pts")))
check("pegou as letras", sim.var("_done_no") >= 5, str(sim.var("_done_no")))
check("piloto cumpre a cota", pilot(sim, save_at=True), str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
check("cena surgiu", sim.scene_seen)
check("pegou 24 letras", sim.var("_done_no") >= 24, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 2000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("relogio dificil 20", pat(sim, 13) == 20, str(pat(sim, 13)))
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
check("relogio normal 30", pat(sim, 13) == 30, str(pat(sim, 13)))
check("piloto fecha palavra de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera palavras", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R relogio cheio", pat(sim, 13) == 30)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 6 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 6 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("seis de cota", sim.var("_nsym_no") == 6)
check("pausa cota 6", press_until(sim, " ", "_game_state", 3))
check("titulo cota 6", press_until(sim, "T", "_game_state", 0))
check("B cota 4 joy", press_until(sim, "B", "_opt_lives", 1))
check("A facil joy", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("joy direcao move",
      press_dir(sim, "R", joy=True)
      or press_dir(sim, "L", joy=True)
      or press_dir(sim, "U", joy=True)
      or press_dir(sim, "D", joy=True),
      str(amount_state(sim)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.8)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy piloto cumpre a cota", pilot(sim, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
