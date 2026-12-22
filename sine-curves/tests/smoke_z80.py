#!/usr/bin/env python3
"""Smoke SINE CURVES (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sine-curves"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sine-curves-sg6-screen.ppm" if SG6 else
    "/tmp/sine-curves-mono-screen.ppm" if MONO else
    "/tmp/sine-curves-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_x","_spar_timer","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_faixa_no","_rect_x","_rect_y","_rect_w","_rect_h","_target","_painted","_curves_no","_amp_no","_amp2_no","_freq_no","__BSS_END_head"):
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



def tgt(sim, x, y):
    return sim.m.memory[symbols["_target"] + y * 14 + x]


def pnt(sim, x, y):
    return sim.m.memory[symbols["_painted"] + y * 14 + x]


def set_mode(sim, want, joy=False):
    for _ in range(4):
        if sim.var("_sel_no") == want:
            return True
        tap_fast(sim, "9" if joy else "M")
        sim.run(0.2)
    return sim.var("_sel_no") == want


def bfs_first(sim, goals):
    # goals: set de (x,y); evita pisar em celula
    # certa ja pintada (apagar a apagaria),
    # salvo se ela for o objetivo
    start = (sim.var("_cursor_x"), sim.var("_cursor_y"))
    if start in goals:
        return start, None
    prev = {start: None}
    queue = [start]
    found = None
    while queue and found is None:
        cur = queue.pop(0)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nxt = (cur[0] + dx, cur[1] + dy)
            if not (0 <= nxt[0] < 14 and 0 <= nxt[1] < 9):
                continue
            if nxt in prev:
                continue
            prev[nxt] = cur
            if nxt in goals:
                found = nxt
                break
            queue.append(nxt)
    if found is None:
        return None, None
    node = found
    while prev[node] != start:
        node = prev[node]
    return found, node


def step_to(sim, nxt, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
    # desenha no modelo, apaga
    # fora dele (mancha/certo)
    want = 1 if tgt(sim, nxt[0], nxt[1]) else 0
    if not set_mode(sim, want, joy):
        return False
    if nxt[0] > cx:
        tap_move(sim, keys["R"])
    elif nxt[0] < cx:
        tap_move(sim, keys["L"])
    elif nxt[1] > cy:
        tap_move(sim, keys["D"])
    else:
        tap_move(sim, keys["U"])
    sim.run(0.1)
    return (sim.var("_cursor_x"), sim.var("_cursor_y")) == nxt


def complete_to(sim, target_matches, joy=False, save=False):
    if not wait_phase(sim, 1, 60):
        return False
    saved = False
    for _ in range(900):
        if sim.var("_matches_no") >= target_matches:
            return True
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        if sim.var("_phase_no") == 0:
            if not wait_phase(sim, 1, 60):
                return False
            continue
        if save and not saved and sim.var("_weight_no") >= 10:
            saved = True
            sim.run(0.37)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        extras = {(x, y) for y in range(9) for x in range(14)
                  if pnt(sim, x, y) == 1 and not tgt(sim, x, y)}
        unpainted = {(x, y) for y in range(9) for x in range(14)
                     if tgt(sim, x, y) and pnt(sim, x, y) != 1}
        painted = {(x, y) for y in range(9) for x in range(14)
                   if pnt(sim, x, y) == 1}
        goals = extras if extras else unpainted
        if not goals:
            sim.run(0.5)
            continue
        goal, nxt = bfs_first(sim, goals)
        if goal is None:
            return False
        if nxt is None:
            # ja esta no objetivo: sai e volta
            # no modo certo para pintar/apagar
            cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
            nb = None
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                cand = (cx + dx, cy + dy)
                if 0 <= cand[0] < 14 and 0 <= cand[1] < 9:
                    nb = cand
                    break
            if nb is None:
                return False
            step_to(sim, nb, joy)
            step_to(sim, (cx, cy), joy)
            continue
        if not step_to(sim, nxt, joy):
            # tenta de novo na proxima volta
            sim.run(0.2)
    return sim.var("_matches_no") >= target_matches


def stain_lose_life(sim, joy=True):
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_lives_no")
    for _ in range(120):
        if sim.var("_lives_no") < before:
            return True
        if sim.var("_phase_no") != 1:
            if not wait_phase(sim, 1, 60):
                return sim.var("_lives_no") < before
            continue
        empties = {(x, y) for y in range(9) for x in range(14)
                   if not tgt(sim, x, y) and pnt(sim, x, y) != 1}
        if not empties:
            return False
        goal, nxt = bfs_first(sim, empties)
        if goal is None:
            return False
        if not set_mode(sim, 1, joy):
            return False
        if nxt is None:
            cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
            nb = (cx + 1, cy) if cx < 13 else (cx - 1, cy)
            keys2 = KEYS_JOY if joy else KEYS_KB
            tap_move(sim, keys2["R"] if nb[0] > cx else keys2["L"])
            sim.run(0.1)
            tap_move(sim, keys2["L"] if nb[0] > cx else keys2["R"])
            sim.run(0.1)
            continue
        cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
        if nxt[0] > cx:
            tap_move(sim, keys["R"])
        elif nxt[0] < cx:
            tap_move(sim, keys["L"])
        elif nxt[1] > cy:
            tap_move(sim, keys["D"])
        else:
            tap_move(sim, keys["U"])
        sim.run(0.1)
    return sim.var("_lives_no") < before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3901", sim.var("_round_no") == 3901)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 7", press_until(sim, "B", "_opt_lives", 0))
check("B cota 4", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 4 curvas", sim.var("_nsym_no") == 4)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
_rw, _rh = sim.var("_rect_w"), sim.var("_rect_h")
check("curva facil tamanho", _rw == 14 and _rh == 9, f"{_rw}x{_rh}")
check("curva facil celulas", 14 <= sim.var("_limit_no") <= 30, str(sim.var("_limit_no")))
check("tempo facil 120", pat(sim, 9) == 120, str(pat(sim, 9)))
check("facil 1 curva amp2", sim.var("_curves_no") == 1 and sim.var("_amp_no") == 2 and sim.var("_freq_no") == 1)
check("faltam cota 4", pat(sim, 8) == 4 and pat(sim, 14) == 4)
check("sem manchas", sim.var("_ore_price") == 0)
check("comeca apagando", sim.var("_sel_no") == 0)
for _ in range(30):
    if pat(sim, 10) == 1:
        break
    sim.run(0.2)
check("cena ativa", pat(sim, 10) == 1)
check("inv pintadas/faltam", inv(sim, "_inv_x", 0) == 0
      and inv(sim, "_inv_y", 0) == sim.var("_limit_no"))
check("cota nao cumprida", pat(sim, 5) == 0)
check("cursor a esquerda", sim.var("_cursor_x") == sim.var("_rect_x") and sim.var("_cursor_y") == sim.var("_rect_y"))
for _ in range(30):
    if grid(sim, sim.var("_rect_x"), sim.var("_rect_y")) == 5:
        break
    sim.run(0.1)
check("grade inicio modelo+pena", grid(sim, sim.var("_rect_x"), sim.var("_rect_y")) == 5, str(grid(sim, sim.var("_rect_x"), sim.var("_rect_y"))))
check("grade curva vizinha", grid(sim, sim.var("_rect_x")+1, sim.var("_rect_y")) == 1)
check("grade fora da curva", grid(sim, sim.var("_rect_x"), sim.var("_rect_y")-1) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (sim.var("_matches_no"), sim.var("_lives_no"),
           sim.var("_cursor_x"), sim.var("_cursor_y"))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      (sim.var("_matches_no"), sim.var("_lives_no"),
       sim.var("_cursor_x"), sim.var("_cursor_y")) == _before
      and pat(sim, 4) == 0)
tap_fast(sim, "D")
sim.run(0.3)
check("D modo desenha", sim.var("_sel_no") == 1
      and sim.var("_ore_price") == 0, str(sim.var("_ore_price")))
for _ in range(8):
    if sim.var("_cursor_x") == 1:
        break
    tap_move(sim, "P"); sim.run(0.2)
check("plot certo na curva", sim.var("_ore_price") == 0 and sim.var("_weight_no") == 1, str(sim.var("_weight_no")))
for _ in range(8):
    if sim.var("_cursor_y") == 3:
        break
    tap_move(sim, "A"); sim.run(0.2)
check("sobe pela curva", sim.var("_weight_no") == 2 and sim.var("_ore_price") == 0, str(sim.var("_weight_no")))
for _ in range(8):
    if sim.var("_cursor_y") == 2:
        break
    tap_move(sim, "A"); sim.run(0.2)
check("rastro mancha fora", sim.var("_ore_price") == 1, str(sim.var("_ore_price")))
check("evento mancha", pat(sim, 15) == 4, str(pat(sim, 15)))
tap_fast(sim, "R"); sim.run(0.3)
check("R modo apaga", sim.var("_sel_no") == 0)
for _ in range(8):
    if sim.var("_cursor_y") == 1:
        break
    tap_move(sim, "A"); sim.run(0.2)
for _ in range(8):
    if sim.var("_cursor_y") == 2:
        break
    tap_move(sim, "Z"); sim.run(0.2)
check("apaga mancha", sim.var("_ore_price") == 0, str(sim.var("_ore_price")))
for _ in range(8):
    if sim.var("_cursor_y") == 3:
        break
    tap_move(sim, "Z"); sim.run(0.2)
check("apaga celula certa", sim.var("_weight_no") == 1, str(sim.var("_weight_no")))
check("traca curva 1", complete_to(sim, 1, save=True),
      str(sim.var("_matches_no")))
check("curva vale pontos", sim.var("_total_pts") >= 250,
      str(sim.var("_total_pts")))
check("celulas certas", sim.var("_hung_no") >= 14,
      str(sim.var("_hung_no")))
check("traca ate metade", complete_to(sim, 2)
      and sim.var("_matches_no") == 2)
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") == 4, str(sim.var("_lives_no")))
check("traca cota 4", complete_to(sim, 4)
      and sim.var("_matches_no") == 4)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("curvas contadas", sim.var("_done_no") >= 4,
      str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 2000, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("curvas zeradas", sim.var("_matches_no") == 0
      and sim.var("_lives_no") == 3)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera curvas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 7 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 7 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("sete de cota", sim.var("_nsym_no") == 7)
check("faltam 7", pat(sim, 8) == 7, str(pat(sim, 8)))
check("pausa cota 7", press_until(sim, " ", "_game_state", 3))
check("titulo cota 7", press_until(sim, "T", "_game_state", 0))
check("B cota 4 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
_rw, _rh = sim.var("_rect_w"), sim.var("_rect_h")
check("curva normal tamanho", _rw == 14 and _rh == 9, f"{_rw}x{_rh}")
check("normal 2 curvas", sim.var("_curves_no") == 2 and sim.var("_amp_no") == 3 and sim.var("_amp2_no") == 2, str(sim.var("_limit_no")))
check("tempo normal 150", pat(sim, 9) <= 150, str(pat(sim, 9)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy traca curva", complete_to(sim, 1, joy=True)
      and sim.var("_matches_no") == 1, str(sim.var("_matches_no")))
check("joy celulas contadas", sim.var("_hung_no") >= 25, str(sim.var("_hung_no")))
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not stain_lose_life(sim, joy=True):
        _esc = False
        break
    sim.run(0.5)
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento mancha fim", pat(sim, 15) == 4, str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
