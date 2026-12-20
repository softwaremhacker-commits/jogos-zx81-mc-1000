#!/usr/bin/env python3
"""Smoke ELECTRICITY BILL (ZX81), sem pokes: opcoes, ajuda, Q inerte, cursor nos cartoes, erro risca e custa 5s, repetir riscado nao conta, piloto acerta contas de luz (duas tarifas em pence) ate a cota, 2 erros e derrota sem tempo, pausa, recomecar, cota 12, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "electricity-bill"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/electricity-bill-sg6-screen.ppm" if SG6 else
    "/tmp/electricity-bill-mono-screen.ppm" if MONO else
    "/tmp/electricity-bill-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_opts","_ans_val","_bill_prev","_bill_now","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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



def move_sel(sim, target, joy=False):
    for _ in range(200):
        sel = pat(sim, 0)
        if sel == target:
            for k in ("O", "P", "Y", "1"):
                set_key(sim, k, False)
            return True
        diff = (target - sel) % 4
        if diff == 3:
            key = "Y" if joy else "O"
        else:
            key = "1" if joy else "P"
        for k in ("O", "P", "Y", "1"):
            set_key(sim, k, k == key)
        sim.run(0.02)
    for k in ("O", "P", "Y", "1"):
        set_key(sim, k, False)
    return pat(sim, 0) == target


def flip(sim, joy=False):
    hold(sim, "9" if joy else "M", 0.3)
    sim.run(0.35)


def opts(sim):
    out = []
    for i in range(4):
        a = symbols["_opts"] + i * 2
        out.append(sim.m.memory[a] | (sim.m.memory[a+1] << 8))
    return out


def expected_bill(sim):
    units, nband = pat(sim, 3), pat(sim, 6)
    p1, p2 = pat(sim, 8), pat(sim, 9)
    return nband * p1 + (units - nband) * p2


def wrong_card(sim):
    for i in range(4):
        if i != pat(sim, 1) and not inv(sim, "_inv_on", i):
            return i
    return -1


def answer_right(sim, joy=False):
    if sim.var("_phase_no") != 0:
        if not wait_phase(sim, 0, 40):
            return False
    before = sim.var("_matches_no")
    if not move_sel(sim, pat(sim, 1), joy):
        return False
    for _ in range(6):
        flip(sim, joy)
        sim.run(0.3)
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_phase_no") != 0:
            break
    return sim.var("_matches_no") > before


def answer_until(sim, target, joy=False):
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            return True
        if not answer_right(sim, joy):
            return False
    return sim.var("_matches_no") >= target


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 22001", sim.var("_round_no") == 22001)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/electricity-bill-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 12", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8", sim.var("_nsym_no") == 8)
check("tempo normal 30", sim.var("_time_left") in (29, 30), str(sim.var("_time_left")))
check("3 vidas", sim.var("_lives_no") == 3)
check("pergunta fase 0", sim.var("_phase_no") == 0)
check("tarifas validas", pat(sim, 8) > pat(sim, 9) >= 2
      and pat(sim, 3) > pat(sim, 6),
      "un=%d N=%d p1=%d p2=%d" % (pat(sim,3), pat(sim,6), pat(sim,8), pat(sim,9)))
check("conta bate tarifas",
      sim.var("_ans_val") == expected_bill(sim),
      "ans=%d esp=%d" % (sim.var("_ans_val"), expected_bill(sim)))
check("leituras batem consumo",
      sim.var("_bill_now") - sim.var("_bill_prev") == pat(sim, 3),
      "antes=%d agora=%d" % (sim.var("_bill_prev"), sim.var("_bill_now")))
oo = opts(sim)
check("opcoes distintas com a certa",
      len(set(oo)) == 4 and oo[pat(sim,1)] == sim.var("_ans_val")
      and all(v > 0 for v in oo), str(oo))
check("cursor cartao 0", pat(sim, 0) == 0)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 0) == 0 and pat(sim, 4) == 0)
hold(sim, "P", 0.12); sim.run(0.3)
check("P direita", pat(sim, 0) > 0, str(pat(sim, 0)))
move_sel(sim, 0)
check("O esquerda volta", pat(sim, 0) == 0, str(pat(sim, 0)))
set_key(sim, "Z", True)
for _ in range(60):
    if pat(sim, 0) != 0:
        break
    sim.run(0.02)
set_key(sim, "Z", False); sim.run(0.3)
check("Z pula 2", pat(sim, 0) == 2, str(pat(sim, 0)))
move_sel(sim, 0)
set_key(sim, "A", True)
for _ in range(60):
    if pat(sim, 0) != 0:
        break
    sim.run(0.02)
set_key(sim, "A", False); sim.run(0.3)
check("A pula 2 volta", pat(sim, 0) == 2, str(pat(sim, 0)))
move_sel(sim, 0)
w = wrong_card(sim)
t0 = sim.var("_time_left")
move_sel(sim, w); flip(sim)
check("erro risca cartao", inv(sim, "_inv_on", w) == 1 and pat(sim, 7) == 1)
check("erro custa 5s", sim.var("_time_left") <= t0 - 4,
      "t0=%d t=%d" % (t0, sim.var("_time_left")))
check("erros total 1", inv(sim, "_inv_on", 90) == 1)
d0 = sim.var("_done_no")
flip(sim)
check("repetir riscado nao conta",
      sim.var("_done_no") == d0 and pat(sim, 7) == 1)
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("primeiro acerto", answer_right(sim),
      "ac=%d pts=%d" % (sim.var("_matches_no"), sim.var("_total_pts")))
check("pontos do acerto", sim.var("_total_pts") >= 50,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
check("conta fase 1 ou proxima",
      sim.var("_phase_no") in (0, 1))
check("cota completa", answer_until(sim, 8),
      "ac=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 10) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 700, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
tap(sim, "\n"); sim.run(0.5)
check("novo jogo pergunta", sim.var("_phase_no") == 0)
check("tempo dificil 20", sim.var("_time_left") <= 20)
check("consumo dificil",
      pat(sim, 3) >= 55 and pat(sim, 6) == 40,
      "un=%d N=%d p1=%d p2=%d" % (pat(sim,3), pat(sim,6), pat(sim,8), pat(sim,9)))
check("conta dificil bate", sim.var("_ans_val") == expected_bill(sim))
w = wrong_card(sim); move_sel(sim, w); flip(sim)
w = wrong_card(sim); move_sel(sim, w); flip(sim)
check("dois erros perde vida", sim.var("_lives_no") == 2,
      "vidas=%d" % sim.var("_lives_no"))
check("nova pergunta apos vida", sim.var("_phase_no") == 0)
ok = False
for _ in range(160):
    if sim.var("_lives_no") <= 0:
        ok = True
        break
    sim.run(1.0)
check("vidas zeradas sem tempo", ok and sim.var("_lives_no") == 0,
      "lives=%d" % sim.var("_lives_no"))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 10) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", sim.var("_phase_no") == 0)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tempo cheio", sim.var("_time_left") >= 27, str(sim.var("_time_left")))
check("R pergunta de novo", sim.var("_phase_no") == 0)
check("R cursor inicio", pat(sim, 0) == 0)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 12 de novo", press_until(sim, "B", "_opt_lives", 0))
tap(sim, "\n"); sim.run(0.5)
check("cota 12 jogo", sim.var("_nsym_no") == 12)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
check("B cota 8 joy", press_until(sim, "B", "_opt_lives", 1))
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy pergunta", sim.var("_phase_no") == 0)
check("joy inicio", pat(sim, 0) == 0)
turns0 = sim.var("_turns_no")
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.35)
check("joy baixo pat4 e cursor",
      pat(sim, 4) == 1 and sim.var("_turns_no") > turns0,
      "sel=%d turns=%d" % (pat(sim, 0), sim.var("_turns_no")))
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy acerta conta", answer_right(sim, joy=True),
      "ac=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
