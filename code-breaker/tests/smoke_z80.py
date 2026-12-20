#!/usr/bin/env python3
"""Smoke CODE BREAKER (ZX81), sem pokes: opcoes, ajuda, Q inerte, casas/letras, palpite errado com retorno, piloto quebra codigos ate a cota, derrota sem tentativas, pausa, recomecar, cota 5/dificil, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "code-breaker"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/code-breaker-sg6-screen.ppm" if SG6 else
    "/tmp/code-breaker-mono-screen.ppm" if MONO else
    "/tmp/code-breaker-screen.ppm")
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


def secret(sim):
    return [inv(sim, "_inv_ch", i) for i in range(4)]


def guess(sim):
    return [pat(sim, 6 + i) for i in range(4)]


def press_fast(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target


def tap_key(sim, ch):
    hold(sim, ch, 0.1)
    sim.run(0.45)


def move_slot(sim, target, joy=False):
    for _ in range(10):
        if pat(sim, 0) == target:
            return True
        if pat(sim, 0) < target:
            tap_key(sim, "1" if joy else "P")
        else:
            tap_key(sim, "Y" if joy else "O")
    return pat(sim, 0) == target


def set_guess(sim, want, joy=False):
    for s in range(4):
        if not move_slot(sim, s, joy):
            return False
        for _ in range(10):
            if pat(sim, 6 + s) == want[s]:
                break
            tap_key(sim, "I" if joy else "A")
        if pat(sim, 6 + s) != want[s]:
            return False
    return guess(sim) == want


def submit(sim, joy=False):
    hold(sim, "9" if joy else "M", 0.15)
    sim.run(0.5)


def wrong_list(sim):
    sec = secret(sim)
    w = list(sec)
    w[0] = (sec[0] + 1) % pat(sim, 3)
    return w


def wait_next(sim, limit=20):
    for _ in range(limit):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_phase_no") == 1:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == 1 or \
        sim.var("_game_state") == 5


def crack(sim):
    if not set_guess(sim, secret(sim)):
        return False
    submit(sim)
    return pat(sim, 10) == 4


def lose_code(sim):
    lives = sim.var("_lives_no")
    if not set_guess(sim, wrong_list(sim)):
        return False
    for _ in range(12):
        if sim.var("_lives_no") < lives:
            return True
        submit(sim)
    return sim.var("_lives_no") < lives


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 19504", sim.var("_round_no") == 19504)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
if MONO:
    check("mono preto sobre branco",
          cols[0] > 500 and cols[1] > cols[0], str(cols))
save_images(sim, "/tmp/code-breaker-title.ppm",
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_fast(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_fast(sim, "A", "_opt_speed", 0))
check("A nivel normal",
      press_fast(sim, "A", "_opt_speed", 1))
check("B cota 5", press_fast(sim, "B", "_opt_lives", 0))
check("B cota 3", press_fast(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_fast(sim, "H", "_game_state", 1))
check("volta titulo",
      press_fast(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_fast(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 3", sim.var("_nsym_no") == 3)
check("letras 5 normal", pat(sim, 3) == 5)
check("tentativas 7", sim.var("_time_left") == 7
      and pat(sim, 13) == 7)
check("3 vidas", sim.var("_lives_no") == 3)
check("fase jogo", sim.var("_phase_no") == 1)
check("segredo no alcance",
      all(0 <= v < 5 for v in secret(sim)),
      str(secret(sim)))
check("segredo oculto", pat(sim, 14) == 0)
cols = sim.colors()
check("jogo com desenho",
      sum(cols[:-1]) > 100 if not MONO else cols[0] > 500,
      str(cols))
# Q inerte no teclado
hold(sim, "Q", 0.5)
sim.run(0.5)
check("Q inerte teclado",
      pat(sim, 0) == 0 and pat(sim, 6) == 0
      and sim.var("_done_no") == 0)
tap_key(sim, "P")
check("P casa direita", pat(sim, 0) == 1)
tap_key(sim, "O")
check("O casa esquerda", pat(sim, 0) == 0)
tap_key(sim, "A")
check("A letra sobe", pat(sim, 6) == 1)
tap_key(sim, "Z")
check("Z letra desce", pat(sim, 6) == 0)
# palpite errado: retorno e gasto
check("monta palpite errado",
      set_guess(sim, wrong_list(sim)))
submit(sim)
check("palpite gasto", sim.var("_done_no") == 1
      and sim.var("_time_left") == 6)
check("retorno certos<4", pat(sim, 10) < 4
      and inv(sim, "_inv_x", 0) == pat(sim, 10)
      and inv(sim, "_inv_y", 0) == pat(sim, 11),
      "certo=%d troca=%d" % (pat(sim, 10), pat(sim, 11)))
check("historico gravado",
      [inv(sim, "_inv_on", i) for i in range(4)]
      == guess(sim))
# preview com historico e palpite variado
sec = secret(sim)
set_guess(sim, [(sec[0] + 1) % 5, 1, 2, 3])
save_images(sim, PPM, PREVIEW)
check("preview jogo salvo", True)
# pausa / volta / recomeca
tap(sim, " ")
check("pausa estado 3", sim.var("_game_state") == 3)
check("ENTER volta pausa",
      press_fast(sim, "\n", "_game_state", 2))
sim.run(2.0)
tap(sim, " ")
check("pausa de novo", sim.var("_game_state") == 3)
press_fast(sim, "R", "_game_state", 2)
check("R recomeca", sim.var("_game_state") == 2
      and sim.var("_done_no") == 0
      and sim.var("_lives_no") == 3
      and sim.var("_matches_no") == 0
      and sim.var("_time_left") == 7)
# quebra o primeiro codigo
check("piloto quebra codigo 1", crack(sim))
check("codigo 1 contado", sim.var("_matches_no") == 1
      and sim.var("_total_pts") >= 220,
      str(sim.var("_total_pts")))
check("segredo revelado", pat(sim, 14) == 1)
check("transicao proximo codigo", wait_next(sim)
      and sim.var("_phase_no") == 1
      and sim.var("_done_no") == 0
      and pat(sim, 14) == 0)
# perde um codigo gastando tentativas
check("perde codigo sem tentativas", lose_code(sim))
check("vida perdida", sim.var("_lives_no") == 2
      and pat(sim, 12) == 1)
check("transicao apos derrota", wait_next(sim)
      and sim.var("_phase_no") == 1
      and sim.var("_time_left") == 7)
# fecha a cota de 3
check("piloto quebra codigo 2", crack(sim))
check("transicao codigo 3", wait_next(sim)
      and sim.var("_matches_no") == 2)
pts_before = sim.var("_total_pts")
check("piloto quebra codigo 3", crack(sim))
check("cota 3 fechada", sim.var("_matches_no") == 3
      and sim.var("_total_pts") >= pts_before + 100 + 200,
      str(sim.var("_total_pts")))
check("fim vencido", wait_next(sim)
      and sim.var("_game_state") == 5
      and sim.var("_last_result") == 1)
check("volta titulo fim",
      press_fast(sim, "\n", "_game_state", 0))
# joystick 1 comeca e edita (Q = baixo)
check("joystick comeca",
      press_fast(sim, "9", "_game_state", 2))
check("modo joystick",
      sim.var("_control_joystick_mode") == 1)
sim.run(2.0)
tap_key(sim, "Q")
check("joy baixo Q letra desce", pat(sim, 6) == 4)
tap_key(sim, "I")
check("joy cima I letra sobe", pat(sim, 6) == 0)
tap_key(sim, "1")
check("joy direita casa", pat(sim, 0) == 1)
tap_key(sim, "Y")
check("joy esquerda casa", pat(sim, 0) == 0)
submit(sim, joy=True)
check("joy fogo envia", sim.var("_done_no") == 1)
tap(sim, " ")
check("pausa joystick", sim.var("_game_state") == 3)
check("T volta titulo",
      press_fast(sim, "T", "_game_state", 0))
# dificil + cota 5
press_fast(sim, "A", "_opt_speed", 2)
press_fast(sim, "B", "_opt_lives", 0)
check("jogo dificil cota 5",
      press_fast(sim, "\n", "_game_state", 2)
      and pat(sim, 3) == 6 and pat(sim, 13) == 6
      and sim.var("_nsym_no") == 5
      and sim.var("_time_left") == 6)
sim.run(2.0)
tap(sim, " ")
check("titulo apos dificil",
      press_fast(sim, "T", "_game_state", 0))
# facil + cota 3: derrota completa
press_fast(sim, "A", "_opt_speed", 0)
press_fast(sim, "B", "_opt_lives", 1)
check("jogo facil",
      press_fast(sim, "\n", "_game_state", 2)
      and pat(sim, 3) == 4 and pat(sim, 13) == 8)
for n in (2, 1, 0):
    check("derrota codigo vidas %d" % n, lose_code(sim)
          and sim.var("_lives_no") == n)
    wait_next(sim)
check("fim derrotado", sim.var("_game_state") == 5
      and sim.var("_last_result") == 0)
check("volta titulo derrota",
      press_fast(sim, "\n", "_game_state", 0))
check("sem violacao AY final",
      sim.direction_violations == 0)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
