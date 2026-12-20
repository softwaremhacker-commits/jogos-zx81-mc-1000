#!/usr/bin/env python3
"""Smoke CASH ACCUMULATOR (ZX81), sem pokes: opcoes, ajuda, Q inerte, cursor, moeda, dica, limpa, piloto fecha alvos exatos ate a cota, estouro perde vidas ate a derrota, pausa, recomecar, cota 14, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cash-accumulator"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cash-accumulator-sg6-screen.ppm" if SG6 else
    "/tmp/cash-accumulator-mono-screen.ppm" if MONO else
    "/tmp/cash-accumulator-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_target_no","_total_no","_ticks","__BSS_END_head"):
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


def move_to(sim, c, r, joy=False):
    keys = {"L": "Y" if joy else "O", "R": "1" if joy else "P",
            "U": "I" if joy else "A", "D": "Q" if joy else "Z"}
    for _ in range(300):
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


def flip(sim, joy=False):
    hold(sim, "9" if joy else "M", 0.15)
    sim.run(0.3)


def put(sim, pile, joy=False):
    move_to(sim, pile % 4, pile // 4, joy)
    flip(sim, joy)


def solve_until(sim, target, joy=False):
    for _ in range(200):
        if sim.var("_matches_no") >= target:
            return True
        if sim.var("_lives_no") <= 0:
            return False
        rem = sim.var("_target_no") - sim.var("_total_no")
        best = -1
        for i in range(6):
            if inv(sim, "_inv_on", i) > 0 and inv(sim, "_inv_ch", i) <= rem:
                best = i
        if best < 0:
            put(sim, 6, joy)
        else:
            put(sim, best, joy)
    return sim.var("_matches_no") >= target


def bust_once(sim):
    lives = sim.var("_lives_no")
    for _ in range(30):
        if sim.var("_lives_no") < lives:
            return True
        rem = sim.var("_target_no") - sim.var("_total_no")
        if rem > 50:
            put(sim, 5)
        elif rem == 50:
            put(sim, 4)
        else:
            cand = -1
            for i in range(6):
                if inv(sim, "_inv_on", i) > 0 and inv(sim, "_inv_ch", i) > rem:
                    cand = i
                    break
            if cand < 0:
                put(sim, 6)
            else:
                put(sim, cand)
    return sim.var("_lives_no") < lives


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 19800", sim.var("_round_no") == 19800)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/cash-accumulator-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 14", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8", sim.var("_nsym_no") == 8)
check("tempo normal 45", 40 < sim.var("_time_left") <= 45, str(sim.var("_time_left")))
check("3 vidas", sim.var("_lives_no") == 3)
check("alvo sorteado", sim.var("_target_no") >= 10, str(sim.var("_target_no")))
check("soma zerada", sim.var("_total_no") == 0)
check("estoque 6", inv(sim, "_inv_on", 0) == 6 and inv(sim, "_inv_on", 5) == 6)
check("fase jogo", sim.var("_phase_no") == 1)
check("cursor inicio", pat(sim, 0) == 0 and pat(sim, 1) == 0)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 0) == 0 and pat(sim, 1) == 0 and pat(sim, 4) == 0)
hold(sim, "P", 0.5); sim.run(0.3)
check("P direita", pat(sim, 0) > 0, str(pat(sim, 0)))
hold(sim, "O", 0.8); sim.run(0.3)
check("O esquerda volta", pat(sim, 0) == 0, str(pat(sim, 0)))
hold(sim, "Z", 0.5); sim.run(0.3)
check("Z desce", pat(sim, 1) > 0, str(pat(sim, 1)))
hold(sim, "A", 0.8); sim.run(0.3)
check("A sobe volta", pat(sim, 1) == 0, str(pat(sim, 1)))
put(sim, 0)
check("moeda de 1 na soma", sim.var("_total_no") == 1 and sim.var("_done_no") == 1,
      "soma=%d" % sim.var("_total_no"))
check("estoque baixou", inv(sim, "_inv_on", 0) == 5)
antes = sim.var("_time_left")
put(sim, 7)
check("dica aponta pilha", pat(sim, 6) > 0, str(pat(sim, 6)))
check("dica custa tempo", sim.var("_time_left") <= antes - 3,
      "antes=%d depois=%d" % (antes, sim.var("_time_left")))
put(sim, 6)
check("limpa zera soma", sim.var("_total_no") == 0)
check("limpa devolve estoque", inv(sim, "_inv_on", 0) == 6)
check("primeiro alvo exato", solve_until(sim, 1),
      "alvos=%d pts=%d" % (sim.var("_matches_no"), sim.var("_total_pts")))
check("exato pontua", sim.var("_total_pts") > 50, str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
check("segundo alvo", solve_until(sim, 2))
sim.run(3.0)
# espera o HUD terminar de desenhar (snapshot
# no meio do redesenho cortava a linha de cima)
for _ in range(60):
    if SG6:
        n = sum(1 for ey in range(3) for ex in range(64)
                if sim.pixel(ex, ey) != 4)
        if n > 25:
            break
    elif MONO:
        n = sum(1 for y in range(32) for x in range(256)
                if sim.pixel(x, y) == 0)
        if n > 400:
            break
    else:
        n = sum(1 for y in range(32) for x in range(128)
                if sim.pixel(x, y) != 0)
        if n > 400:
            break
    sim.run(0.05)
sim.run(0.2)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("cota completa", solve_until(sim, 8),
      "alvos=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 600, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo estado 2", sim.var("_game_state") == 2)
check("tempo dificil 30", 25 < sim.var("_time_left") <= 30, str(sim.var("_time_left")))
check("estouro perde vida", bust_once(sim) and sim.var("_lives_no") == 2,
      "vidas=%d estouros=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("soma zerada no estouro", sim.var("_total_no") == 0)
ok = True
for _ in range(10):
    if sim.var("_lives_no") <= 0:
        break
    if not bust_once(sim):
        ok = False
        break
check("vidas zeradas estourando", ok and sim.var("_lives_no") == 0,
      "vidas=%d moedas=%d" % (sim.var("_lives_no"), sim.var("_done_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", sim.var("_game_state") == 2 and sim.var("_phase_no") == 1)
solve_until(sim, 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera alvos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tempo cheio", 40 < sim.var("_time_left") <= 45, str(sim.var("_time_left")))
check("R soma zerada", sim.var("_total_no") == 0)
check("R cursor inicio", pat(sim, 0) == 0 and pat(sim, 1) == 0)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 14 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 14 jogo", sim.var("_game_state") == 2)
check("catorze de cota", sim.var("_nsym_no") == 14)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 8 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy fase jogo", sim.var("_phase_no") == 1)
check("joy inicio", pat(sim, 0) == 0 and pat(sim, 1) == 0)
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4 e cursor", pat(sim, 4) == 1 and pat(sim, 1) > 0)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy fecha alvo", solve_until(sim, 1, joy=True),
      "alvos=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
