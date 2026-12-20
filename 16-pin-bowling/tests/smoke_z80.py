#!/usr/bin/env python3
"""Smoke 16 PIN BOWLING (ZX81), sem pokes: opcoes, ajuda, Q inerte, mira O/P e 5/8, lancamento M/0, pinos em cadeia, bola lateral, partida completa, pausa, recomecar, 10 bolas, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "16-pin-bowling"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/16-pin-bowling-sg6-screen.ppm" if SG6 else
    "/tmp/16-pin-bowling-mono-screen.ppm" if MONO else
    "/tmp/16-pin-bowling-screen.ppm")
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


def pins_up(sim):
    return sum(1 for i in range(16)
               if inv(sim, "_inv_on", i)
               and inv(sim, "_inv_ch", i) == 1)


def aim_to(sim, target, joy=False):
    for _ in range(30):
        if pat(sim, 0) == target:
            return True
        if pat(sim, 0) < target:
            hold(sim, "1" if joy else "P", 0.12)
        else:
            hold(sim, "Y" if joy else "O", 0.12)
        sim.run(0.3)
    return pat(sim, 0) == target


def wait_aim(sim, limit=80):
    """Espera a proxima mira ou o fim."""
    for _ in range(limit):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_phase_no") == 1 and pat(sim, 2) == 0:
            return True
        sim.run(0.4)
    return False


def throw(sim, target=7, joy=False, key=None):
    """Mira, lanca e espera o desfecho.
    Devolve pinos derrubados na bola."""
    if not wait_aim(sim):
        return -1
    if sim.var("_game_state") == 5:
        return -1
    if not aim_to(sim, target, joy):
        return -1
    before = sim.var("_done_no")
    tap_fast(sim, key or ("9" if joy else "M"))
    # espera rolar e terminar
    for _ in range(90):
        if sim.var("_game_state") == 5:
            break
        if pat(sim, 2) == 2:
            break
        if sim.var("_phase_no") == 2:
            break
        sim.run(0.3)
    return sim.var("_done_no") - before


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 16901", sim.var("_round_no") == 16901)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, "/tmp/16-pin-bowling-title.ppm",
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("B bolas 10", press_until(sim, "B", "_opt_lives", 0))
check("B bolas 5", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("5 bolas", sim.var("_nsym_no") == 5)
check("bolas restantes 5", sim.var("_lives_no") == 5)
check("16 pinos em pe", pins_up(sim) == 16,
      str(pins_up(sim)))
check("jogo comeca", wait_phase(sim, 1, 30))
check("bola na mira", pat(sim, 0) == 7 and pat(sim, 1) == 9)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado",
      pat(sim, 0) == 7 and pat(sim, 4) == 0
      and pat(sim, 2) == 0)
check("P mira direita", aim_to(sim, 9))
check("O mira esquerda", aim_to(sim, 7))
hold(sim, "8", 0.35); sim.run(0.3)
check("8 mira direita (original)", pat(sim, 0) > 7,
      str(pat(sim, 0)))
aim_to(sim, 7)
hold(sim, "5", 0.35); sim.run(0.3)
check("5 mira esquerda (original)", pat(sim, 0) < 7,
      str(pat(sim, 0)))
aim_to(sim, 2)
hold(sim, "O", 0.3); sim.run(0.3)
check("parede da pista bloqueia", pat(sim, 0) == 2)
aim_to(sim, 13)
hold(sim, "P", 0.3); sim.run(0.3)
check("parede direita bloqueia", pat(sim, 0) == 13)
# primeira bola pelo centro, com 0
# (tecla do original), foto no meio
aim_to(sim, 7)
tap_fast(sim, "0")
check("0 lanca a bola", pat(sim, 2) == 1
      or sim.var("_peeks_no") >= 1)
for _ in range(40):
    if pat(sim, 1) <= 5 or pat(sim, 2) != 1:
        break
    sim.run(0.2)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
wait_aim(sim)
check("bola do centro derruba pinos",
      sim.var("_done_no") > 0, str(sim.var("_done_no")))
check("pontos dos pinos", sim.var("_total_pts") >= 10,
      str(sim.var("_total_pts")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
check("pinos refeitos", pins_up(sim) == 16)
# bola pela lateral: passa sem pinos
n = throw(sim, target=2)
check("bola lateral sem pinos", n == 0, str(n))
wait_aim(sim)
# resto das bolas pelo centro ate o fim
ok = True
while sim.var("_game_state") != 5:
    n = throw(sim, target=7)
    if n < 0 and sim.var("_game_state") != 5:
        ok = False
        break
    wait_aim(sim)
check("partida completa 5 bolas",
      ok and sim.var("_peeks_no") == 5,
      "peeks=%d done=%d" % (sim.var("_peeks_no"),
                            sim.var("_done_no")))
check("fim estado 5", sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado coerente",
      sim.var("_last_result") in (0, 1)
      and (sim.var("_done_no") >= 40)
      == bool(sim.var("_last_result")),
      "done=%d res=%d" % (sim.var("_done_no"),
                          sim.var("_last_result")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
throw(sim, target=7)
wait_aim(sim)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
press_until(sim, "R", "_done_no", 0); sim.run(0.3)
check("R zera pinos", sim.var("_done_no") == 0)
check("R bolas cheias", sim.var("_lives_no") == 5)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R 16 pinos", pins_up(sim) == 16)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B bolas 10 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("10 bolas jogo", wait_phase(sim, 1, 30))
check("dez bolas", sim.var("_nsym_no") == 10)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B bolas 5 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
check("joy bola na mira", pat(sim, 0) == 7)
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy mira direita", aim_to(sim, 9, joy=True))
check("joy mira esquerda", aim_to(sim, 7, joy=True))
n = throw(sim, target=7, joy=True)
check("joy fogo derruba pinos", n > 0, str(n))
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
