#!/usr/bin/env python3
"""Smoke MUGWUMPS (ZX81/TS1000, pacote Games One; troca do Jacks, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, cursor, varredura vazia com distancias, casa repetida, achar mugwump, pausa, desistencia, tentativas esgotadas e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "duck-duck-goose"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/duck-duck-goose-sg6-screen.ppm" if SG6 else
    "/tmp/duck-duck-goose-mono-screen.ppm" if MONO else
    "/tmp/duck-duck-goose-screen.ppm")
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
for name in ("_game_state","_score","_games","_level_opt","_time_opt","_sound_opt","_player_x","_player_y","_lives","_time_left","_round_no","_quota","_stars_no","_dashes_no","_hits_no","_wins_no","_deaths","_result_no","_end_reason","_phase_no","_last_points","_rounds_done","_star_x","_star_y","_star_on","_enemy_x","_enemy_y","_active_enemies","_active_stars","_cursor_x","_cursor_y","_dist_no","_dist_count","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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
save_images(sim, "/tmp/duck-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A rapido", sim.var("_level_opt") == 3)
tap_med(sim, "A"); check("A lento", sim.var("_level_opt") == 1)
tap_med(sim, "A"); check("A normal", sim.var("_level_opt") == 2)
tap_med(sim, "Z"); check("Z rodadas 15", sim.var("_time_opt") == 15)
tap_med(sim, "Z"); check("Z rodadas 5", sim.var("_time_opt") == 5)
tap_med(sim, "Z"); check("Z rodadas 10", sim.var("_time_opt") == 10)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(0.5)
check("teclado comeca limpo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_score") == 0
      and sim.var("_quota") == 10
      and sim.var("_stars_no") == 0
      and sim.var("_lives") == 3
      and sim.var("_phase_no") == 0,
      "rodada=%d" % sim.var("_round_no"))

def wait_phase(s, ph, sec=60.0):
    return wait_until(s, lambda: s.var("_phase_no") == ph
                      or s.var("_game_state") != 2, sec)

# espera o ganso e acerta a tecla sorteada
check("ganso aparece", wait_phase(sim, 1))
sim.run(0.3)
wk = chr(sim.var("_dist_no") & 0xFF)
check("tecla sorteada valida", wk in "ABCDEFGHJKLMNPRSTV", wk)
# preview na janela do ganso
for _ in range(400):
    sim.run(0.005)
    cc = sim.colors()
    if SG6:
        done = cc[1] > 250
    elif MONO:
        done = cc[0] > 5450
    else:
        done = cc[1] > 1600
    if done or sim.var("_phase_no") != 1:
        break
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
if MONO:
    desenho = counts[0] > 300
elif SG6:
    desenho = counts[1] > 20 and counts[3] > 5
else:
    desenho = counts[1] > 200 and counts[2] > 1000 \
        and counts[3] > 10
check("tela do ganso com desenho", desenho, str(counts))
if sim.var("_phase_no") == 1:
    press_poll(sim, wk, lambda: sim.var("_phase_no") == 2)
    sim.run(0.5)
check("acerta e pega o ganso",
      sim.var("_stars_no") == 1
      and sim.var("_hits_no") == 1
      and sim.var("_score") >= 50
      and sim.var("_lives") == 3,
      "pts=%d" % sim.var("_score"))
# largada falsa na rodada seguinte
check("nova rodada patos", wait_phase(sim, 0))
cx0 = sim.var("_cursor_x")
wait_until(sim, lambda: sim.var("_cursor_x") != cx0
           or sim.var("_phase_no") != 0, 30.0)
press_poll(sim, "B", lambda: sim.var("_phase_no") == 2)
sim.run(0.5)
check("largada falsa custa vida",
      sim.var("_lives") == 2
      and sim.var("_end_reason") == 5,
      "motivo=%d" % sim.var("_end_reason"))
# tecla errada na janela
check("ganso de novo", wait_phase(sim, 1))
sim.run(0.3)
wk = chr(sim.var("_dist_no") & 0xFF)
wrong = "B" if wk != "B" else "C"
press_poll(sim, wrong, lambda: sim.var("_phase_no") == 2)
sim.run(0.5)
check("tecla errada custa vida",
      sim.var("_lives") == 1
      and sim.var("_end_reason") == 6,
      "motivo=%d" % sim.var("_end_reason"))
# tempo esgotado encerra (ultima vida)
check("ganso final", wait_phase(sim, 1))
check("tempo esgotado encerra",
      wait_until(sim, lambda: sim.var("_game_state") == 4, 60.0)
      and sim.var("_lives") == 0
      and sim.var("_end_reason") == 7,
      "motivo=%d" % sim.var("_end_reason"))
# nova partida, pausa e desistencia
press_poll(sim, "M", lambda: sim.var("_game_state") == 2)
sim.run(0.5)
check("nova partida limpa", sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3)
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
check("AY reg7 teclado sem violacao",
      sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
sim2.run(0.5)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
check("joy ganso aparece", wait_phase(sim2, 1))
sim2.run(0.3)
joykeys = ["I", "Q", "Y", "1", "9"]
jk = joykeys[sim2.var("_dist_no") % 5]
press_poll(sim2, jk, lambda: sim2.var("_phase_no") == 2)
sim2.run(0.5)
check("joy acerta direcao/fogo",
      sim2.var("_stars_no") == 1
      and sim2.var("_lives") == 3, jk)
check("joy nova rodada", wait_phase(sim2, 0))
cx0 = sim2.var("_cursor_x")
wait_until(sim2, lambda: sim2.var("_cursor_x") != cx0
           or sim2.var("_phase_no") != 0, 30.0)
press_poll(sim2, "I", lambda: sim2.var("_phase_no") == 2)
sim2.run(0.5)
check("joy largada falsa custa vida",
      sim2.var("_lives") == 2
      and sim2.var("_end_reason") == 5)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(9.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(9.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta", sim2.var("_game_state") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
