#!/usr/bin/env python3
"""Smoke DEPTH CHARGE (ZX81, Solent Software Engineering, indice MIA zx81stuff 344; troca do Battleship ja convertido). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, navio, carga afundando submarino, mina acertando, pausa, desistencia, partida de 30 s ate o tempo e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "depth-charge"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/depth-charge-sg6-screen.ppm" if SG6 else
    "/tmp/depth-charge-mono-screen.ppm" if MONO else
    "/tmp/depth-charge-screen.ppm")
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
for name in ("_game_state","_score","_games","_level_opt","_time_opt","_sound_opt","_ship_x","_lives","_time_left","_subs_sunk","_charges_dropped","_mines_no","_escaped_no","_hits_no","_wins_no","_deaths","_result_no","_end_reason","_phase_no","_last_points","_sub_x","_sub_dir","_sub_on","_mine_x","_mine_on","_active_subs","_active_charges","_active_mines","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask






def press_poll(sim, ch, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for i in range(1600):
        sim.run(0.01)
        if until is not None and until():
            break
        if until is None and i >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2)
        t += 0.2
    return fn()


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out





sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
if MONO:
    desenho = counts[0] > 200
elif SG6:
    desenho = counts[1] > 20
else:
    desenho = counts[1] > 200 and counts[2] > 1000
check("titulo com desenho", desenho, str(counts))
save_images(sim, "/tmp/depth-charge-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A nivel 3", sim.var("_level_opt") == 3)
tap_med(sim, "A"); check("A nivel 1", sim.var("_level_opt") == 1)
tap_med(sim, "A"); check("A nivel 2", sim.var("_level_opt") == 2)
tap_med(sim, "Z"); check("Z tempo 90", sim.var("_time_opt") == 90)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(1.0)
check("teclado comeca limpo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_ship_x") == 27
      and sim.var("_active_subs") == 4,
      "subs=%d tempo=%d" % (sim.var("_active_subs"),
                            sim.var("_time_left")))
press_poll(sim, "P", lambda: sim.var("_ship_x") >= 34)
check("P move navio a direita", sim.var("_ship_x") >= 34,
      "x=%d" % sim.var("_ship_x"))
press_poll(sim, "O", lambda: sim.var("_ship_x") <= 27)
check("O move navio a esquerda", sim.var("_ship_x") <= 27,
      "x=%d" % sim.var("_ship_x"))
# preview com carga caindo e os 4 submarinos
before = sim.var("_charges_dropped")
press_poll(sim, "M",
           lambda: sim.var("_charges_dropped") > before)
prev_counts = None
for _ in range(300):
    sim.run(0.01)
    cc = sim.colors()
    full = (cc[0] > 4500 if MONO else
            sum(cc[:4]) > 360 if SG6 else cc[3] > 200)
    if (cc == prev_counts and full
            and sim.var("_active_charges") >= 1
            and sim.var("_active_subs") == 4):
        break
    prev_counts = cc
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
if MONO:
    desenho = counts[0] > 300
elif SG6:
    desenho = counts[1] > 20 and counts[3] > 5
else:
    desenho = counts[1] > 200 and counts[2] > 1000 \
        and counts[3] > 50
check("tela de jogo com desenho", desenho, str(counts))


def move_ship_to(sim, tx):
    tx = max(0, min(54, tx))
    for _ in range(60):
        x = sim.var("_ship_x")
        if x == tx:
            return True
        if x < tx:
            press_poll(sim, "P",
                       lambda: sim.var("_ship_x") >= tx)
        else:
            press_poll(sim, "O",
                       lambda: sim.var("_ship_x") <= tx)
        sim.run(0.15)
    return abs(sim.var("_ship_x") - tx) <= 1


# afunda um submarino mirando com antecedencia
sunk = False
for attempt in range(14):
    if sim.var("_game_state") != 2:
        break
    if sim.var("_subs_sunk") >= 1:
        sunk = True
        break
    wait_until(sim, lambda: sim.var("_active_charges") == 0, 5.0)
    sx = arr(sim, "_sub_x", 4)
    sd = arr(sim, "_sub_dir", 4)
    so = arr(sim, "_sub_on", 4)
    lane = -1
    for i in range(4):
        if so[i] and 2 <= sx[i] <= 52:
            lane = i
            break
    if lane < 0:
        sim.run(1.0)
        continue
    fall = (16 + lane * 7 - 13) * 2
    period = 12 - sim.var("_level_opt") * 2 - lane
    lead = sd[lane] * (fall // period)
    move_ship_to(sim, sx[lane] + 4 + lead - 5)
    before = sim.var("_charges_dropped")
    press_poll(sim, "M",
               lambda: sim.var("_charges_dropped") > before)
    wait_until(sim, lambda: sim.var("_subs_sunk") >= 1, 4.0)
    if sim.var("_subs_sunk") >= 1:
        sunk = True
        break
check("carga afunda submarino", sunk,
      "sunk=%d cargas=%d" % (sim.var("_subs_sunk"),
                             sim.var("_charges_dropped")))
check("pontos da faixa creditados",
      sim.var("_score") == sim.var("_last_points")
      and sim.var("_last_points") in (10, 20, 30, 50),
      "pts=%d ultimo=%d" % (sim.var("_score"),
                            sim.var("_last_points")))
# mina sobe e acerta o navio parado embaixo dela
check("mina lancada", wait_until(
    sim, lambda: sim.var("_mines_no") >= 1, 25.0),
    "minas=%d" % sim.var("_mines_no"))
hit = False
for attempt in range(4):
    if sim.var("_game_state") != 2:
        break
    if not wait_until(sim, lambda: sim.var("_active_mines") >= 1,
                      25.0):
        break
    lives_before = sim.var("_lives")
    t = 0.0
    while t < 8.0 and sim.var("_game_state") == 2:
        mo = arr(sim, "_mine_on", 4)
        mx = arr(sim, "_mine_x", 4)
        lane = -1
        for i in range(4):
            if mo[i]:
                lane = i
                break
        if lane < 0:
            break
        tx = max(0, min(54, mx[lane] - 5))
        x = sim.var("_ship_x")
        set_key(sim, "P", x < tx)
        set_key(sim, "O", x > tx)
        sim.run(0.05)
        t += 0.05
        if sim.var("_lives") < lives_before:
            hit = True
            break
    set_key(sim, "P", False)
    set_key(sim, "O", False)
    sim.run(0.3)
    if hit:
        break
check("mina acerta e tira vida", hit and sim.var("_hits_no") >= 1,
      "vidas=%d hits=%d" % (sim.var("_lives"),
                            sim.var("_hits_no")))
# pausa e desistencia
for _ in range(8):
    if sim.var("_game_state") == 6: break
    press_poll(sim, ":", lambda: sim.var("_game_state") == 6)
    sim.run(0.5)
check("pausa estado 6", sim.var("_game_state") == 6)
for _ in range(8):
    if sim.var("_game_state") == 2: break
    press_poll(sim, ":", lambda: sim.var("_game_state") == 2)
    sim.run(0.5)
check("volta da pausa", sim.var("_game_state") == 2)
for _ in range(8):
    if sim.var("_game_state") == 4: break
    press_poll(sim, "D", lambda: sim.var("_game_state") == 4)
    sim.run(0.5)
check("D desiste fim", sim.var("_game_state") == 4
      and sim.var("_end_reason") == 3
      and sim.var("_result_no") == 2)
# partida curta de 30 s ate o tempo acabar
for _ in range(8):
    if sim.var("_game_state") == 0: break
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0)
    sim.run(0.5)
check("T volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "Z")
check("Z tempo 30", sim.var("_time_opt") == 30)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("nova partida limpa", sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_time_left") >= 28,
      "tempo=%d" % sim.var("_time_left"))
wait_until(sim, lambda: sim.var("_game_state") == 4, 150.0)
check("tempo esgotado encerra",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1
      and sim.var("_time_left") == 0,
      "motivo=%d pts=%d vidas=%d" % (sim.var("_end_reason"),
                                     sim.var("_score"),
                                     sim.var("_lives")))
exp = 1 if sim.var("_score") >= 300 else 2
check("resultado coerente", sim.var("_result_no") == exp)
check("AY reg7 teclado sem violacao",
      sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
sim2.run(2.0)
x0 = sim2.var("_ship_x")
press_poll(sim2, "1", lambda: sim2.var("_ship_x") >= x0 + 4)
check("joy direita move navio", sim2.var("_ship_x") >= x0 + 4,
      "x=%d" % sim2.var("_ship_x"))
x1 = sim2.var("_ship_x")
press_poll(sim2, "Y", lambda: sim2.var("_ship_x") <= x1 - 4)
check("joy esquerda move navio", sim2.var("_ship_x") <= x1 - 4,
      "x=%d" % sim2.var("_ship_x"))
press_poll(sim2, "9",
           lambda: sim2.var("_charges_dropped") >= 1)
sim2.run(0.5)
check("joy fogo solta carga",
      sim2.var("_charges_dropped") >= 1
      and sim2.var("_active_charges") >= 1)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta", sim2.var("_game_state") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
