#!/usr/bin/env python3
"""Smoke LEAP FROG (ZX81 16K, Sinclair Library; troca do Hungry Hungry Hippos sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, saltos, travessia ate a toca, carro, agua, pausa, desistencia, tempo esgotado e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "leap-frog"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/leap-frog-sg6-screen.ppm" if SG6 else
    "/tmp/leap-frog-mono-screen.ppm" if MONO else
    "/tmp/leap-frog-screen.ppm")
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
for name in ("_game_state","_score","_games","_level_opt","_time_opt","_sound_opt","_frog_x","_frog_row","_lives","_time_left","_level_no","_homes_filled","_crossings_no","_deaths_no","_hit_no","_drown_no","_timeout_no","_wins_no","_result_no","_end_reason","_phase_no","_car_x","_log_x","_active_cars","_active_logs","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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
    desenho = counts[1] > 200 and counts[0] > 1000
check("titulo com desenho", desenho, str(counts))
save_images(sim, "/tmp/leap-frog-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A nivel 3", sim.var("_level_opt") == 3)
tap_med(sim, "A"); check("A nivel 1", sim.var("_level_opt") == 1)
tap_med(sim, "A"); check("A nivel 2", sim.var("_level_opt") == 2)
tap_med(sim, "A"); tap_med(sim, "A")
check("A volta ao nivel 1 p/ travessia",
      sim.var("_level_opt") == 1)
tap_med(sim, "Z"); check("Z tempo 60", sim.var("_time_opt") == 60)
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
      and sim.var("_frog_x") == 30
      and sim.var("_frog_row") == 0
      and sim.var("_active_cars") == 6
      and sim.var("_active_logs") == 6,
      "tempo=%d" % sim.var("_time_left"))
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
if MONO:
    desenho = counts[0] > 300 and counts[1] > 10000
elif SG6:
    desenho = counts[1] > 20 and counts[2] > 50
else:
    desenho = counts[1] > 200 and counts[2] > 500 \
        and counts[3] > 200
check("tela de jogo com desenho", desenho, str(counts))


def hop(sim, ch):
    before = (sim.var("_frog_x"), sim.var("_frog_row"),
              sim.var("_deaths_no"), sim.var("_crossings_no"))
    press_poll(sim, ch, lambda: (sim.var("_frog_x"),
               sim.var("_frog_row"), sim.var("_deaths_no"),
               sim.var("_crossings_no")) != before)
    sim.run(0.25)


def road_safe(sim, row):
    lane = row - 1
    fx = sim.var("_frog_x")
    cx = arr(sim, "_car_x", 6)
    for idx in range(2):
        x = cx[lane * 2 + idx]
        if lane % 2 == 0:      # carros p/ direita
            if fx - 7 <= x <= fx + 5:
                return False
        else:                  # carros p/ esquerda
            if fx - 5 <= x <= fx + 9:
                return False
    return True


def log_covers(sim, row, margin=1):
    lane = row - 5
    fx = sim.var("_frog_x")
    w = 10 if lane == 2 else 14
    lx = arr(sim, "_log_x", 6)
    for idx in range(2):
        x = lx[lane * 2 + idx]
        if x <= fx - margin and x + w - 1 >= fx + 2 + margin:
            return True
    return False


def log_any(sim, row):
    lane = row - 5
    fx = sim.var("_frog_x")
    w = 10 if lane == 2 else 14
    lx = arr(sim, "_log_x", 6)
    for idx in range(2):
        x = lx[lane * 2 + idx]
        if fx + 2 >= x and fx <= x + w - 1:
            return True
    return False


# travessia completa ate uma toca
crossed = False
waits = 0
for step in range(1200):
    if sim.var("_crossings_no") >= 1:
        crossed = True
        break
    if sim.var("_game_state") != 2:
        break
    row = sim.var("_frog_row")
    fx = sim.var("_frog_x")
    if row < 4:
        if road_safe(sim, row + 1) if row < 3 else True:
            hop(sim, "A")
        elif row > 0 and not road_safe(sim, row):
            hop(sim, "Z")
        elif row == 0:
            waits += 1
            if waits > 6:
                waits = 0
                hop(sim, "O" if fx > 14 else "P")
            else:
                sim.run(0.2)
        else:
            sim.run(0.2)
    elif row == 4:
        if log_covers(sim, 5):
            hop(sim, "A")
        else:
            sim.run(0.2)
    elif row < 7:
        if log_covers(sim, row + 1):
            hop(sim, "A")
        elif fx < 4 or fx > 56:
            hop(sim, "Z")
        else:
            sim.run(0.2)
    else:  # fileira 7: espera alinhar com toca livre
        homes = [6, 22, 38, 54]
        if any(h - 2 <= fx <= h + 5 for h in homes):
            hop(sim, "A")
        elif fx > 58:
            hop(sim, "Z")
        else:
            sim.run(0.2)
check("travessia enche uma toca", crossed
      and sim.var("_homes_filled") >= 1,
      "tocas=%d mortes=%d pts=%d" % (
          sim.var("_homes_filled"), sim.var("_deaths_no"),
          sim.var("_score")))
check("pontos da travessia", sim.var("_score") >= 100,
      "pts=%d" % sim.var("_score"))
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
for _ in range(8):
    if sim.var("_game_state") == 0: break
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0)
    sim.run(0.5)
check("T volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "Z")
check("Z tempo 20", sim.var("_time_opt") == 20)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("nova partida limpa", sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_time_left") >= 18,
      "tempo=%d" % sim.var("_time_left"))
# carro acerta: sobe p/ pista e espera
for step in range(100):
    if sim.var("_frog_row") == 1:
        break
    if road_safe(sim, 1):
        hop(sim, "A")
    else:
        sim.run(0.2)
check("carro acerta e tira vida",
      wait_until(sim, lambda: sim.var("_hit_no") >= 1, 30.0)
      and sim.var("_lives") == 2,
      "vidas=%d hits=%d" % (sim.var("_lives"),
                            sim.var("_hit_no")))
# partida nova p/ agua (vidas cheias, tempo 20)
for _ in range(8):
    if sim.var("_game_state") == 4: break
    press_poll(sim, "D", lambda: sim.var("_game_state") == 4)
    sim.run(0.5)
for _ in range(8):
    if sim.var("_game_state") == 0: break
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0)
    sim.run(0.5)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("partida da agua limpa", sim.var("_game_state") == 2
      and sim.var("_lives") == 3)
# agua mata: canteiro e salto sem tronco
waits = 0
for step in range(900):
    if sim.var("_drown_no") >= 1:
        break
    if sim.var("_game_state") != 2:
        break
    row = sim.var("_frog_row")
    if row < 4:
        if road_safe(sim, row + 1) if row < 3 else True:
            hop(sim, "A")
        elif row > 0 and not road_safe(sim, row):
            hop(sim, "Z")
        elif row == 0:
            waits += 1
            if waits > 6:
                waits = 0
                hop(sim, "O" if sim.var("_frog_x") > 14 else "P")
            else:
                sim.run(0.2)
        else:
            sim.run(0.2)
    elif row == 4:
        if not log_any(sim, 5):
            hop(sim, "A")
        else:
            sim.run(0.2)
    else:
        hop(sim, "Z")
check("agua mata e tira vida", sim.var("_drown_no") >= 1
      and sim.var("_lives") <= 2,
      "vidas=%d agua=%d timeout=%d" % (
          sim.var("_lives"), sim.var("_drown_no"),
          sim.var("_timeout_no")))
# tempo de 20 s esgota as vidas restantes
wait_until(sim, lambda: sim.var("_game_state") == 4, 120.0)
check("tempo esgotado encerra",
      sim.var("_game_state") == 4
      and sim.var("_timeout_no") >= 1
      and sim.var("_lives") == 0,
      "motivo=%d pts=%d" % (sim.var("_end_reason"),
                            sim.var("_score")))
check("AY reg7 teclado sem violacao",
      sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
sim2.run(1.0)
for _ in range(4):
    if sim2.var("_frog_x") == 26: break
    hop(sim2, "Y")
check("joy esquerda salta", sim2.var("_frog_x") == 26,
      "x=%d" % sim2.var("_frog_x"))
for _ in range(4):
    if sim2.var("_frog_x") == 30: break
    hop(sim2, "1")
check("joy direita salta", sim2.var("_frog_x") == 30,
      "x=%d" % sim2.var("_frog_x"))
hop(sim2, "I")
check("joy cima salta p/ pista", sim2.var("_frog_row") == 1 or sim2.var("_hit_no") >= 1,
      "fileira=%d" % sim2.var("_frog_row"))
hop(sim2, "Q")
check("joy baixo volta (Q)", sim2.var("_frog_row") == 0,
      "fileira=%d" % sim2.var("_frog_row"))
hop(sim2, "9")
check("joy fogo salta p/ cima", sim2.var("_frog_row") == 1,
      "fileira=%d" % sim2.var("_frog_row"))
hop(sim2, "Q")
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
