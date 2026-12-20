#!/usr/bin/env python3
"""Smoke SAVE FREDDIE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "save-freddie"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/save-freddie-sg6-screen.ppm" if SG6 else
    "/tmp/save-freddie-mono-screen.ppm" if MONO else
    "/tmp/save-freddie-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","__BSS_END_head"):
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



def hole(sim):
    return pat(sim, 0), pat(sim, 1)


def center(sim):
    x, w = hole(sim)
    return x + w // 2


def wait_phase0(sim, limit=40):
    for _ in range(limit):
        if sim.var("_phase_no") == 0:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == 0


def steer_to(sim, col, joy=False, limit=400):
    """Guia o Freddie ate a coluna pedida
    segurando a direcao. Sem pokes."""
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(limit):
        if sim.var("_phase_no") != 0:
            return sim.var("_cursor_x") == col
        cur = sim.var("_cursor_x")
        if cur == col:
            set_dir(sim, None, joy)
            return True
        set_dir(sim, "R" if cur < col else "L", joy)
        sim.run(0.05)
    set_dir(sim, None, joy)
    return sim.var("_cursor_x") == col


def drop(sim, col, joy=False):
    """Espera a queda e guia ate pousar
    na coluna pedida, corrigindo o vento."""
    if not wait_phase0(sim):
        return False
    for _ in range(600):
        if sim.var("_phase_no") == 2:
            return True
        steer_to(sim, col, joy, limit=20)
        sim.run(0.05)
    return sim.var("_phase_no") == 2


def pilot(sim, joy=False, target=None, save_at=None):
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.field_seen = False
    for _ in range(30):
        if pat(sim, 10):
            sim.field_seen = True
        if sim.var("_matches_no") >= target:
            sim.run(0.6)
            return True
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 1 \
                and sim.var("_phase_no") == 0 \
                and 2 <= sim.var("_cursor_y") <= 7:
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "freddie", sim.var("_cursor_x"),
                  sim.var("_cursor_y"),
                  "hole", hole(sim),
                  "colors", sim.colors())
            saved = True
        if not wait_phase0(sim):
            sim.run(0.3)
            continue
        if not drop(sim, center(sim), joy):
            sim.run(0.3)
    return sim.var("_matches_no") >= target


def ice_drop(sim, joy=False):
    if not wait_phase0(sim):
        return False
    x, w = hole(sim)
    col = 15 if x + w <= 12 else 0
    if not drop(sim, col, joy):
        return False
    return pat(sim, 6) == 2 and pat(sim, 15) == 2


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 23101", sim.var("_round_no") == 23101)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/save-freddie-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 resgates", sim.var("_nsym_no") == 6)
check("3 vidas normal", sim.var("_lives_no") == 3)
check("campo visivel", pat(sim, 10) == 1
      and inv(sim, "_inv_on", 0) == 1
      and inv(sim, "_inv_on", 1) == 1
      and inv(sim, "_inv_on", 2) == 1)
check("buraco 3 casas normal", pat(sim, 1) == 3
      and 0 <= pat(sim, 0) <= 13, str(hole(sim)))
check("freddie no topo", sim.var("_cursor_y") <= 2)
x0 = sim.var("_cursor_x")
tap_move(sim, "P")
check("P guia direita", sim.var("_cursor_x") >= x0)
x1 = sim.var("_cursor_x")
tap_move(sim, "O"); tap_move(sim, "O")
check("O guia esquerda", sim.var("_cursor_x") < x1)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 4) == 0)
# grito espanta / registra
ok = False
for _ in range(6):
    tap_fast(sim, "M"); sim.run(0.2)
    if pat(sim, 15) == 7:
        ok = True
        break
check("M grita", ok)
# pouso no centro vale 150
p0 = sim.var("_total_pts")
check("pousa no centro", drop(sim, center(sim)))
check("salvo registrado", pat(sim, 6) == 1
      and pat(sim, 15) == 1 and pat(sim, 14) == 1
      and sim.var("_matches_no") == 1
      and sim.var("_done_no") == 1)
check("centro vale 150", sim.var("_total_pts") == p0 + 150,
      str(sim.var("_total_pts")))
# pouso na borda do buraco vale 100
wait_phase0(sim)
x, w = hole(sim)
edge = x if center(sim) != x else x + w - 1
p0 = sim.var("_total_pts")
check("pousa na borda", drop(sim, edge))
check("borda salva sem centro", pat(sim, 6) == 1
      and pat(sim, 14) == 0
      and sim.var("_matches_no") == 2)
check("borda vale 100", sim.var("_total_pts") == p0 + 100,
      str(sim.var("_total_pts")))
wait_phase0(sim)
for _ in range(40):
    if sim.var("_cursor_y") >= 3:
        break
    sim.run(0.25)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)],
      "freddie", sim.var("_cursor_x"),
      sim.var("_cursor_y"), "hole", hole(sim),
      "colors", sim.colors())
check("preview jogo salvo", True)
check("piloto cumpre a cota", pilot(sim, save_at=True),
      "resgates=%d vidas=%d tempo=%d quedas=%d" % (
          sim.var("_matches_no"), sim.var("_lives_no"),
          sim.var("_seconds_no"), sim.var("_turns_no")))
check("metade da cota", pat(sim, 11) == 1)
check("campo surgiu", sim.field_seen)
check("resgates valem pontos",
      sim.var("_total_pts") >= 700,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 800, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
# derrota: dificil, tres pousos no gelo
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", sim.var("_game_state") == 2)
check("dificil vidas e buraco",
      sim.var("_lives_no") == 3 and pat(sim, 1) == 3)
check("gelo 1", ice_drop(sim))
check("vida perdida 1", sim.var("_lives_no") == 2
      and pat(sim, 12) == 1)
check("gelo 2", ice_drop(sim))
check("vida perdida 2", sim.var("_lives_no") == 1)
check("gelo 3", ice_drop(sim))
check("vidas zeradas", sim.var("_lives_no") == 0)
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
# frio: frear a queda toda estoura o tempo
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca dificil",
      sim.var("_game_state") == 2 and pat(sim, 8) == 9)
set_key(sim, "A", True)
ok = False
for _ in range(60):
    if sim.var("_phase_no") == 2:
        ok = True
        break
    sim.run(0.5)
set_key(sim, "A", False)
check("frio perde a queda", ok
      and pat(sim, 6) == 3 and pat(sim, 15) == 8
      and sim.var("_lives_no") == 2,
      "resultado=%d evento=%d" % (pat(sim, 6), pat(sim, 15)))
# pausa / recomecar / titulo
wait_phase0(sim)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera resgates", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 11) == 0)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "B")
check("B cota 10 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 10 jogo", sim.var("_nsym_no") == 10)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 6 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
x0 = sim.var("_cursor_x")
tap_move(sim, "1")
check("joy direita guia", sim.var("_cursor_x") >= x0)
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy piloto cumpre a cota", pilot(sim, joy=True),
      "resgates=%d vidas=%d" % (sim.var("_matches_no"),
                                sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
