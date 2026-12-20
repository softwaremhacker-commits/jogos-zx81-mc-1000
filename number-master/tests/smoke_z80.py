#!/usr/bin/env python3
"""Smoke NUMBER MASTER (ZX81/TS1000, Synchro-Sette 1983; troca de Clue/Cluedo sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, cursor/digito com voltas, pausa, partidas resolvidas lendo o segredo e digitando o palpite (C/P conferidos em Python com repetidos), vitoria, derrota por tentativas, opcao sem repetidos e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "number-master"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/number-master-sg6-screen.ppm" if SG6 else
    "/tmp/number-master-mono-screen.ppm" if MONO else
    "/tmp/number-master-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_secret_d0","_secret_d1","_secret_d2","_secret_d3","_guess_d0","_guess_d1","_guess_d2","_guess_d3","_cursor_no","_attempts_no","_max_attempts","_max_digit","_repeat_no","_exact_no","_near_no","_wins_no","_losses_no","_streak_no","_best_streak","_last_result","_points_no","_total_pts","_hist_n","_hist_code","_hist_exact","_hist_near","_diff_opt","_vidas_opt","_speed_opt","_ev_char","_ticks","__BSS_END_head"):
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




def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)


def secret(sim):
    return [sim.var("_secret_d%d" % i) for i in range(4)]


def guess(sim):
    return [sim.var("_guess_d%d" % i) for i in range(4)]


def feedback(sec, gue):
    exact = 0
    near = 0
    us = [False] * 4
    ug = [False] * 4
    for i in range(4):
        if gue[i] == sec[i]:
            exact += 1
            us[i] = ug[i] = True
    for i in range(4):
        if not ug[i]:
            for j in range(4):
                if not us[j] and gue[i] == sec[j]:
                    near += 1
                    us[j] = ug[i] = True
                    break
    return exact, near


KB = {"right": "P", "left": "O", "up": "A",
      "down": "Z", "fire": "M"}
JOY = {"right": "1", "left": "Y", "up": "I",
       "down": "Q", "fire": "9"}


def set_guess(sim, digits, keys):
    for i in range(4):
        while sim.var("_cursor_no") != i:
            tap_fast(sim, keys["right"])
        guard = 0
        while guess(sim)[i] != digits[i] and guard < 12:
            tap_fast(sim, keys["up"])
            guard += 1


def confirm(sim, keys):
    sec = secret(sim)
    gue = guess(sim)
    att0 = sim.var("_attempts_no")
    tap_slow(sim, keys["fire"])
    sim.run(0.5)
    exp = feedback(sec, gue)
    ok = (sim.var("_attempts_no") == att0 + 1
          and sim.var("_exact_no") == exp[0]
          and sim.var("_near_no") == exp[1])
    hn = sim.var("_hist_n")
    code = gue[0] * 1000 + gue[1] * 100 + gue[2] * 10 + gue[3]
    if hn >= 1:
        ok = ok and sim.var("_hist_code") is not None
        # hist arrays: le via endereco do simbolo
        base = symbols["_hist_code"] + (hn - 1) * 2
        hc = sim.m.memory[base] | (sim.m.memory[base + 1] << 8)
        base = symbols["_hist_exact"] + (hn - 1) * 2
        he = sim.m.memory[base] | (sim.m.memory[base + 1] << 8)
        base = symbols["_hist_near"] + (hn - 1) * 2
        hp = sim.m.memory[base] | (sim.m.memory[base + 1] << 8)
        ok = ok and hc == code and he == exp[0] and hp == exp[1]
    return ok, exp


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/number-title.ppm", PREVIEW_TITLE)

tap_slow(sim, "A"); check("A tentativas 12", sim.var("_diff_opt") == 1)
tap_slow(sim, "A"); check("A tentativas 6", sim.var("_diff_opt") == 2)
tap_slow(sim, "A"); check("A tentativas 9", sim.var("_diff_opt") == 0)
tap_fast(sim, "B"); check("B digitos 1-9", sim.var("_vidas_opt") == 1)
tap_fast(sim, "B"); check("B digitos 1-4", sim.var("_vidas_opt") == 2)
tap_fast(sim, "B"); check("B digitos 1-6", sim.var("_vidas_opt") == 0)
tap_fast(sim, "2"); check("2 repetidos nao", sim.var("_speed_opt") == 1)
tap_fast(sim, "2"); check("2 repetidos sim", sim.var("_speed_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("padrao fiel 9 tent 1-6 repetidos",
      sim.var("_max_attempts") == 9
      and sim.var("_max_digit") == 6
      and sim.var("_repeat_no") == 1
      and sim.var("_attempts_no") == 0
      and guess(sim) == [1, 2, 3, 4]
      and sim.var("_cursor_no") == 0)
check("segredo digitos 1-6",
      all(1 <= d <= 6 for d in secret(sim)),
      str(secret(sim)))

tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_attempts_no") == 0
      and guess(sim) == [1, 2, 3, 4]
      and sim.var("_cursor_no") == 0)
tap_slow(sim, "P"); check("P cursor 1", sim.var("_cursor_no") == 1)
tap_slow(sim, "O"); check("O cursor 0", sim.var("_cursor_no") == 0)
tap_slow(sim, "O"); check("O volta p/ 3", sim.var("_cursor_no") == 3)
tap_slow(sim, "P"); check("P volta p/ 0", sim.var("_cursor_no") == 0)
tap_slow(sim, "A"); check("A digito 2", guess(sim)[0] == 2)
tap_slow(sim, "Z"); check("Z digito 1", guess(sim)[0] == 1)
tap_slow(sim, "Z"); check("Z volta p/ 6", guess(sim)[0] == 6)
tap_slow(sim, "A"); check("A volta p/ 1", guess(sim)[0] == 1)

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

# partida 1: dois palpites errados validados
# (um com repetidos) e o exato vence
sec = secret(sim)
bad = 0
g1 = [sec[0]] * 4
if g1 == sec:
    g1 = [sec[0] % 6 + 1] * 4
set_guess(sim, g1, KB)
ok, exp = confirm(sim, KB)
if not ok:
    bad += 1; print("  palpite1", g1, sec, exp)
g2 = [sec[1], sec[2], sec[3], sec[0]]
if g2 == sec:
    g2 = [sec[0] % 6 + 1, sec[1], sec[2], sec[3]]
set_guess(sim, g2, KB)
ok, exp = confirm(sim, KB)
if not ok:
    bad += 1; print("  palpite2", g2, sec, exp)
check("C/P e historico conferem (repetidos)",
      bad == 0 and sim.var("_hist_n") == 2,
      "sec=%s" % (sec,))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
pts0 = sim.var("_total_pts")
set_guess(sim, sec, KB)
ok, exp = confirm(sim, KB)
check("palpite exato vence",
      ok and exp == (4, 0)
      and sim.var("_game_state") == 5
      and sim.var("_last_result") == 1
      and sim.var("_wins_no") == 1)
check("pontos da vitoria",
      sim.var("_points_no")
      == (9 - sim.var("_attempts_no") + 1) * 10
      and sim.var("_total_pts")
      == pts0 + sim.var("_points_no"),
      "pts=%d tent=%d" % (sim.var("_points_no"),
                          sim.var("_attempts_no")))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# partida 2: erra as 9 tentativas e perde
tap(sim, "M"); sim.run(0.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M"); sim.run(1.0)
sec = secret(sim)
wrong = [sec[0] % 6 + 1] * 4
if wrong == sec:
    wrong = [sec[0]] * 4
bad = 0
for _ in range(9):
    set_guess(sim, wrong, KB)
    ok, exp = confirm(sim, KB)
    if not ok:
        bad += 1; print("  derrota palpite", wrong, sec, exp)
        break
check("9 erros perdem e revelam",
      bad == 0 and sim.var("_attempts_no") == 9
      and sim.var("_game_state") == 5
      and sim.var("_last_result") == 2
      and sim.var("_losses_no") == 1
      and sim.var("_points_no") == 0,
      "sec=%s" % (sec,))

# opcao sem repetidos: segredo distinto
tap(sim, "M"); sim.run(0.5)
tap_fast(sim, "2")
tap(sim, "M"); sim.run(1.0)
sec = secret(sim)
check("sem repetidos segredo distinto",
      sim.var("_repeat_no") == 0
      and len(set(sec)) == 4
      and all(1 <= d <= 6 for d in sec), str(sec))
tap_fast(sim, "T"); sim.run(1.0)
tap_slow(sim, "T"); sim.run(0.5)
check("pausa T sai p/ titulo", sim.var("_game_state") == 0)

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_slow(sim2, "1")
check("joy dir cursor 1", sim2.var("_cursor_no") == 1)
tap_slow(sim2, "Y")
check("joy esq cursor 0", sim2.var("_cursor_no") == 0)
tap_slow(sim2, "I")
check("joy cima digito 2", guess(sim2)[0] == 2)
tap_slow(sim2, "Q")
check("joy baixo (Q) digito 1", guess(sim2)[0] == 1)
sec = secret(sim2)
set_guess(sim2, sec, JOY)
ok, exp = confirm(sim2, JOY)
check("fogo confirma e vence",
      ok and exp == (4, 0)
      and sim2.var("_game_state") == 5
      and sim2.var("_wins_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
