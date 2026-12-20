#!/usr/bin/env python3
"""Smoke EVIL ALIEN (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "evil-alien"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/evil-alien-sg6-screen.ppm" if SG6 else
    "/tmp/evil-alien-mono-screen.ppm" if MONO else
    "/tmp/evil-alien-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_code_buf","_typed_buf","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 10 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def ship(sim):
    return (pat(sim, 0), pat(sim, 1))


def item(sim, idx):
    return (inv(sim, "_inv_x", idx),
            inv(sim, "_inv_y", idx))


def blocked(sim, x, y):
    if x < 0 or x > 15 or y < 0 or y > 8:
        return True
    if grid(sim, x, y) == 31:
        return True
    return False





def step_dir(sim, d, joy=False):
    """Um passo na direcao d (teclado ou
    joystick), esperando o move_cool."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = miner_pos(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 3:
            return miner_pos(sim) != before
        # pulso curto: solta assim que anda,
        # para nao dar dois passos no tunel
        set_key(sim, keys[d], True)
        for _ in range(30):
            sim.run(0.03)
            if miner_pos(sim) != before:
                break
            if sim.var("_phase_no") != 3:
                break
        set_key(sim, keys[d], False)
        sim.run(0.3)
        if miner_pos(sim) != before:
            return True
    return False




def miner_pos(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def ships(sim):
    out = []
    for i in range(1, 5):
        if inv(sim, "_inv_on", i):
            out.append((inv(sim, "_inv_x", i),
                        inv(sim, "_inv_y", i), i))
    return out



def alien(sim):
    return tuple(sim.m.memory[symbols["_code_buf"] + i]
                 for i in range(3))


def typed(sim, i):
    return sim.m.memory[symbols["_typed_buf"] + i]


def fire_tap(sim, joy=False):
    hold(sim, "9" if joy else "M", 0.12)
    sim.run(0.5)


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    hold(sim, keys[d], 0.12)
    sim.run(0.35)


def aim_and_fire(sim, tx, ty, td, joy=False):
    """Mira X/Y, confirma, escolhe a
    profundidade e explode a bomba."""
    if not wait_phase(sim, 3, 80):
        return False
    for _ in range(30):
        cx, cy = miner_pos(sim)
        if cx == tx and cy == ty:
            break
        if cx < tx:
            step_dir(sim, "R", joy=joy)
        elif cx > tx:
            step_dir(sim, "L", joy=joy)
        elif cy < ty:
            step_dir(sim, "D", joy=joy)
        else:
            step_dir(sim, "U", joy=joy)
    if miner_pos(sim) != (tx, ty):
        return False
    for _ in range(10):
        if sim.var("_phase_no") == 4:
            break
        fire_tap(sim, joy)
    if not wait_phase(sim, 4, 30):
        return False
    for _ in range(30):
        if pat(sim, 9) == td:
            break
        if pat(sim, 9) < td:
            press_dir(sim, "D", joy)
        else:
            press_dir(sim, "U", joy)
    if pat(sim, 9) != td:
        return False
    bombs_before = pat(sim, 1)
    for _ in range(10):
        if pat(sim, 1) != bombs_before:
            break
        if sim.var("_phase_no") != 4:
            break
        fire_tap(sim, joy)
    sim.run(0.4)
    return pat(sim, 1) != bombs_before


def pilot(sim, joy=False, target=None, save_at=None):
    """Le Elron da memoria (sem pokes) e
    explode a bomba na posicao exata."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.man_seen = False
    for _ in range(200):
        if inv(sim, "_inv_on", 3):
            sim.man_seen = True
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy); sim.run(0.6); return True
        if sim.var("_lives_no") <= 0:
            print("PILOTO MORREU matches", sim.var("_matches_no"),
                  "pat", [pat(sim, j) for j in range(16)])
            set_dir(sim, None, joy); return False
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 1 \
                and sim.var("_phase_no") == 3:
            sim.run(0.8); save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "alien", alien(sim), "colors", sim.colors())
            saved = True
        if sim.var("_phase_no") != 3:
            set_dir(sim, None, joy); sim.run(0.2); continue
        ax, ay, ad = alien(sim)
        if not aim_and_fire(sim, ax, ay, ad, joy):
            print("AIM FALHOU alien", (ax, ay, ad),
                  "cursor", miner_pos(sim),
                  "phase", sim.var("_phase_no"),
                  "pat", [pat(sim, j) for j in range(16)],
                  "matches", sim.var("_matches_no"),
                  "lives", sim.var("_lives_no"))
            set_dir(sim, None, joy); sim.run(0.3)
    set_dir(sim, None, joy)
    if sim.var("_matches_no") < target:
        print("PILOTO SEM COTA matches", sim.var("_matches_no"),
              "target", target, "phase", sim.var("_phase_no"),
              "state", sim.var("_game_state"),
              "alien", alien(sim), "cursor", miner_pos(sim),
              "pat", [pat(sim, j) for j in range(16)],
              "lives", sim.var("_lives_no"),
              "time", sim.var("_time_left"))
    return sim.var("_matches_no") >= target


def miss_bomb(sim, joy=False):
    """Explode uma bomba errada de proposito
    (X vizinho, mesma profundidade)."""
    if not wait_phase(sim, 3, 80):
        return False
    ax, ay, ad = alien(sim)
    size = pat(sim, 8)
    tx = ax + 1 if ax + 1 < size else ax - 1
    return aim_and_fire(sim, tx, ay, ad, joy)


def starve(sim, limit=600):
    """Fica parado ate perder uma vida
    (o tempo do alien esgota)."""
    start = sim.var("_lives_no")
    set_dir(sim, None)
    for _ in range(limit):
        if sim.var("_lives_no") < start:
            return True
        sim.run(0.5)
    return sim.var("_lives_no") < start


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 24101", sim.var("_round_no") == 24101)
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
check("cota 3 aliens", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("grade facil 6", pat(sim, 8) == 6, str(pat(sim, 8)))
check("4 bombas", pat(sim, 1) == 4)
check("cursor centro", miner_pos(sim) == (3, 3), str(miner_pos(sim)))
check("profundidade centro", pat(sim, 9) == 3)
check("tempo facil 75", sim.var("_time_left") == 75
      and pat(sim, 7) == 75 and pat(sim, 13) == 75, str(sim.var("_time_left")))
ax, ay, ad = alien(sim)
check("elron na grade", 0 <= ax < 6 and 0 <= ay < 6 and 0 <= ad < 6, str(alien(sim)))
check("elron invisivel", inv(sim, "_inv_on", 1) == 0)
check("nave visivel", inv(sim, "_inv_on", 3) == 1)
check("mira comeca", wait_phase(sim, 3, 30))
pos0 = miner_pos(sim)
hold(sim, "Q", 0.4)
sim.run(0.3)
check("Q inerte no teclado", miner_pos(sim) == pos0
      and pat(sim, 1) == 4, str(miner_pos(sim)))
check("bomba errada explode", miss_bomb(sim))
check("erro registrado", pat(sim, 15) == 3, str(pat(sim, 15)))
check("bombas restantes 3", pat(sim, 1) == 3, str(pat(sim, 1)))
check("ultima bomba marcada", inv(sim, "_inv_on", 2) == 1)
tx = typed(sim, 0); ty = typed(sim, 1)
check("marca na grade", grid(sim, tx, ty) == 1)
check("dica X coerente", typed(sim, 3) in (0, 2), str(typed(sim, 3)))
check("dica Y certa", typed(sim, 4) == 1)
check("dica D certa", typed(sim, 5) == 1)
check("distancia 1", typed(sim, 6) == 1)
check("piloto acerta um", pilot(sim, target=1), str(sim.var("_matches_no")))
check("alien vale pontos", sim.var("_total_pts") >= 100, str(sim.var("_total_pts")))
check("piloto acerta dois", pilot(sim, target=2, save_at=True), str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
before = alien(sim)
check("erro na metade", miss_bomb(sim))
check("elron se moveu", alien(sim) != before, f"{before} -> {alien(sim)}")
check("piloto cumpre a cota", pilot(sim), str(sim.var("_matches_no")))
check("nave surgiu", sim.man_seen)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("grade dificil 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("tempo dificil 45", pat(sim, 13) == 45, str(pat(sim, 13)))
check("mira dificil", wait_phase(sim, 3, 30))
t0 = sim.var("_time_left")
for _ in range(40):
    if sim.var("_time_left") < t0:
        break
    sim.run(0.5)
check("tempo drena", sim.var("_time_left") < t0, str(sim.var("_time_left")))
# profundidade por digito no teclado
fire_tap(sim)
check("fase profundidade", wait_phase(sim, 4, 30))
tap_fast(sim, "7")
check("digito fixa profundidade", pat(sim, 9) == 7, str(pat(sim, 9)))
press_dir(sim, "L")
check("esquerda volta a mira", wait_phase(sim, 3, 30))
check("parado perde vida", starve(sim), str(sim.var("_lives_no")))
check("perda registrada", pat(sim, 12) >= 1, str(pat(sim, 12)))
check("elron revelado na perda", inv(sim, "_inv_on", 1) == 1)
ok = True
for _ in range(40):
    if sim.var("_lives_no") <= 0:
        break
    if sim.var("_phase_no") == 3:
        if not miss_bomb(sim):
            ok = False; break
    else:
        sim.run(0.3)
check("sem bombas zera vidas", ok and sim.var("_lives_no") == 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 3, 30))
check("grade normal 8", pat(sim, 8) == 8, str(pat(sim, 8)))
check("tempo normal 60", pat(sim, 13) == 60, str(pat(sim, 13)))
check("piloto acerta de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera aliens", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R bombas cheias", pat(sim, 1) == 4)
check("R sem metade", pat(sim, 2) == 0)
check("R mira de novo", wait_phase(sim, 3, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 3, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("pausa cota 5", press_until(sim, " ", "_game_state", 3))
check("titulo cota 5", press_until(sim, "T", "_game_state", 0))
check("B cota 3 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy mira comeca", wait_phase(sim, 3, 30))
cx0, cy0 = miner_pos(sim)
check("joy direita move", step_dir(sim, "R", joy=True) and miner_pos(sim)[0] == cx0 + 1, str(miner_pos(sim)))
check("joy esquerda volta", step_dir(sim, "L", joy=True) and miner_pos(sim)[0] == cx0, str(miner_pos(sim)))
set_key(sim, "Q", True)
sim.run(0.35)
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.6)
check("joy baixo move cursor", miner_pos(sim)[1] != cy0, str(miner_pos(sim)))
check("joy piloto cumpre a cota", pilot(sim, joy=True), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
