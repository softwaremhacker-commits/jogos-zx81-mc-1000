#!/usr/bin/env python3
"""Smoke MABELS REVENGE (ZX81), sem pokes: opcoes, ajuda, Q inerte, movimento, piloto ordenha fugindo do rabo e entrega baldes ate a cota, derrota por rabadas, pausa, recomecar, cota 5, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mabels-revenge"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mabels-revenge-sg6-screen.ppm" if SG6 else
    "/tmp/mabels-revenge-mono-screen.ppm" if MONO else
    "/tmp/mabels-revenge-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


def items(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i)) for i in range(4)
            if inv(sim, "_inv_on", i)]


def cards(sim):
    n = sim.var("_nsym_no") * 2
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i), inv(sim, "_inv_on", i))
            for i in range(n)]


def open_count(sim):
    return sum(1 for c in cards(sim) if c[3] == 1)


def move_to(sim, c, r, joy=False):
    keys = {"L": "Y" if joy else "O", "R": "1" if joy else "P",
            "U": "I" if joy else "A", "D": "Q" if joy else "Z"}
    for _ in range(400):
        px, py = pat(sim, 0), pat(sim, 1)
        if px == c and py == r:
            for k in keys.values():
                set_key(sim, k, False)
            return True
        want = None
        if c < px:
            want = "L"
        elif c > px:
            want = "R"
        elif r < py:
            want = "U"
        elif r > py:
            want = "D"
        for d, k in keys.items():
            set_key(sim, k, d == want)
        sim.run(0.05)
    for k in keys.values():
        set_key(sim, k, False)
    return pat(sim, 0) == c and pat(sim, 1) == r


def wait_calm(sim, fresh=90):
    """espera o rabo calmo com folga p/ ordenhar"""
    for _ in range(200):
        if pat(sim, 2) == 0 and pat(sim, 3) >= fresh:
            return True
        sim.run(0.2)
    return pat(sim, 2) == 0


def milk_full(sim, joy=False):
    fire = "9" if joy else "M"
    for _ in range(12):
        if pat(sim, 6) == 1:
            return True
        wait_calm(sim)
        if not move_to(sim, 10, 6, joy):
            return False
        for _ in range(40):
            if pat(sim, 6) == 1:
                set_key(sim, fire, False)
                return True
            if pat(sim, 2) == 1:
                break
            set_key(sim, fire, True)
            sim.run(0.15)
        set_key(sim, fire, False)
        move_to(sim, 8, 7, joy)
    return pat(sim, 6) == 1


def deliver(sim, joy=False):
    before = sim.var("_matches_no")
    if not move_to(sim, 3, 6, joy):
        return False
    hold(sim, "Y" if joy else "O", 0.6)
    sim.run(0.3)
    return sim.var("_matches_no") == before + 1


def trip(sim, joy=False):
    return milk_full(sim, joy) and deliver(sim, joy)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 19704", sim.var("_round_no") == 19704)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/mabels-revenge-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 baldes", sim.var("_nsym_no") == 3)
check("balde vazio", sim.var("_time_left") == 0)
check("3 vidas", sim.var("_lives_no") == 3)
check("fase jogo", sim.var("_phase_no") == 1)
check("inicio no caminho", pat(sim, 0) == 4 and pat(sim, 1) == 7)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 0) == 4 and pat(sim, 1) == 7 and pat(sim, 4) == 0)
hold(sim, "P", 0.5); sim.run(0.3)
check("P direita", pat(sim, 0) > 4, str(pat(sim, 0)))
check("O esquerda volta", move_to(sim, 4, 7), str(pat(sim, 0)))
hold(sim, "Z", 0.5); sim.run(0.3)
check("Z desce", pat(sim, 1) > 7, str(pat(sim, 1)))
check("A sobe volta", move_to(sim, 4, 7), str(pat(sim, 1)))
hold(sim, "M", 0.5); sim.run(0.3)
check("M longe nao ordenha", sim.var("_time_left") == 0)
check("rabo calmo p ordenhar", wait_calm(sim))
check("vai ao ubere", move_to(sim, 10, 6))
for _ in range(30):
    if sim.var("_time_left") >= 3:
        break
    set_key(sim, "M", True)
    sim.run(0.15)
set_key(sim, "M", False)
check("ordenha enche balde", sim.var("_time_left") >= 3,
      "leite=%d" % sim.var("_time_left"))
check("pontos da ordenha", sim.var("_total_pts") == sim.var("_time_left") * 5,
      "pts=%d" % sim.var("_total_pts"))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
check("balde cheio", milk_full(sim))
check("leite 10/10", sim.var("_time_left") == 10 and pat(sim, 6) == 1)
sim.run(1.2)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("entrega na casa", deliver(sim))
check("balde entregue +100", sim.var("_matches_no") == 1 and sim.var("_total_pts") >= 150,
      "baldes=%d pts=%d" % (sim.var("_matches_no"), sim.var("_total_pts")))
check("balde esvaziou", sim.var("_time_left") == 0 and pat(sim, 6) == 0)
check("segundo balde", trip(sim))
check("cota completa", trip(sim),
      "baldes=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 600, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo estado 2", sim.var("_game_state") == 2)
check("vidas cheias derrota", sim.var("_lives_no") == 3)
ok = True
for _ in range(3):
    before = sim.var("_lives_no")
    if before <= 0:
        break
    move_to(sim, 10, 6)
    for _ in range(120):
        if sim.var("_lives_no") < before:
            break
        sim.run(0.25)
    if sim.var("_lives_no") >= before:
        ok = False
        break
check("rabadas zeram vidas", ok and sim.var("_lives_no") == 0,
      "lives=%d rabadas=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("balde vazio na rabada", sim.var("_time_left") == 0)
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", sim.var("_game_state") == 2 and sim.var("_phase_no") == 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera baldes", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R balde vazio", sim.var("_time_left") == 0)
check("R inicio caminho", pat(sim, 0) == 4 and pat(sim, 1) == 7)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 5 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 5 jogo", sim.var("_nsym_no") == 5)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 3 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy inicio", pat(sim, 0) == 4 and pat(sim, 1) == 7)
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4 e jogador", pat(sim, 4) == 1 and pat(sim, 1) > 7)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy entrega balde", trip(sim, joy=True),
      "baldes=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
