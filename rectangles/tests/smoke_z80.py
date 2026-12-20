#!/usr/bin/env python3
"""Smoke RECTANGLES (ZX81, Michael Orwin Cassette Two; troca do Stratego sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, cursor, canto, retangulo 5x4, CPU, ocupado, cancela, pausa, desistencia, partida completa de 6 rodadas e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "rectangles"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/rectangles-sg6-screen.ppm" if SG6 else
    "/tmp/rectangles-mono-screen.ppm" if MONO else
    "/tmp/rectangles-screen.ppm")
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
for name in ("_game_state","_score","_games","_level_opt","_rounds_opt","_sound_opt","_board_no","_cursor_x","_cursor_y","_anchor_x","_anchor_y","_player_score","_cpu_score","_placed_no","_cpu_placed","_wins_no","_deaths","_result_no","_end_reason","_last_area","_last_cpu_area","_phase_no","_sel_w","_sel_h","_sel_area","_sel_ok","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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





def board(sim):
    return arr(sim, "_board_no", 96)


def goto(sim, tx, ty):
    for _ in range(40):
        cx = sim.var("_cursor_x"); cy = sim.var("_cursor_y")
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            press_poll(sim, "P",
                       lambda: sim.var("_cursor_x") != cx)
        elif cx > tx:
            press_poll(sim, "O",
                       lambda: sim.var("_cursor_x") != cx)
        elif cy < ty:
            press_poll(sim, "Z",
                       lambda: sim.var("_cursor_y") != cy)
        else:
            press_poll(sim, "A",
                       lambda: sim.var("_cursor_y") != cy)
        sim.run(0.3)
    return sim.var("_cursor_x") == tx and sim.var("_cursor_y") == ty


def free_cell(sim):
    b = board(sim)
    for i, v in enumerate(b):
        if v == 0:
            return i % 12, i // 12
    return None


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho",
      sum(counts[1:]) > 200 if not MONO
      else counts[0] > 200, str(counts))
save_images(sim, "/tmp/rectangles-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A nivel 3", sim.var("_level_opt") == 3)
tap_med(sim, "A"); check("A nivel 1", sim.var("_level_opt") == 1)
tap_med(sim, "Z"); check("Z rodadas 14", sim.var("_rounds_opt") == 14)
tap_med(sim, "Z"); check("Z rodadas 6", sim.var("_rounds_opt") == 6)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("teclado comeca limpo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_player_score") == 0
      and sim.var("_cursor_x") == 0
      and sim.var("_anchor_x") == -1)
check("cursor vai a 2,2", goto(sim, 2, 2))
press_poll(sim, "M", lambda: sim.var("_anchor_x") == 2)
check("M marca canto", sim.var("_anchor_x") == 2
      and sim.var("_anchor_y") == 2)
check("cursor vai a 6,5", goto(sim, 6, 5))
sim.run(1.0)
check("selecao 5x4 area 20 valida",
      sim.var("_sel_w") == 5 and sim.var("_sel_h") == 4
      and sim.var("_sel_area") == 20
      and sim.var("_sel_ok") == 1,
      "%dx%d ok=%d" % (sim.var("_sel_w"), sim.var("_sel_h"),
                       sim.var("_sel_ok")))
press_poll(sim, "M", lambda: sim.var("_placed_no") == 1)
sim.run(0.6)
b = board(sim)
check("retangulo do jogador pontua 20",
      sim.var("_player_score") == 20
      and sim.var("_last_area") == 20
      and b.count(1) == 20)
check("CPU jogou e pontuou a area dela",
      sim.var("_cpu_placed") == 1
      and sim.var("_cpu_score") == sim.var("_last_cpu_area")
      and b.count(2) == sim.var("_cpu_score")
      and 0 < sim.var("_cpu_score") <= 8,
      "cpu=%d" % sim.var("_cpu_score"))
sim.run(6.0)
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
check("tela de jogo com desenho",
      sum(counts[1:]) > 300 if not MONO
      else counts[0] > 300, str(counts))
# canto em casa ocupada nao marca
goto(sim, 2, 2)
press_poll(sim, "M", lambda: False)
sim.run(0.4)
check("casa ocupada nao marca canto",
      sim.var("_anchor_x") == -1)
# marca e cancela com X
fc = free_cell(sim)
goto(sim, fc[0], fc[1])
press_poll(sim, "M", lambda: sim.var("_anchor_x") >= 0)
check("marca canto livre", sim.var("_anchor_x") == fc[0])
press_poll(sim, "X", lambda: sim.var("_anchor_x") == -1)
check("X cancela canto", sim.var("_anchor_x") == -1
      and sim.var("_placed_no") == 1)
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
# nova partida completa: 6 rodadas de 1x1
for _ in range(8):
    if sim.var("_game_state") == 2: break
    press_poll(sim, "M", lambda: sim.var("_game_state") == 2)
    sim.run(0.5)
check("nova partida limpa", sim.var("_game_state") == 2
      and sim.var("_player_score") == 0
      and sim.var("_placed_no") == 0)
sim.run(5.0)
ok = True
for r in range(6):
    if sim.var("_game_state") != 2:
        ok = False; break
    fc = free_cell(sim)
    if fc is None:
        ok = False; break
    goto(sim, fc[0], fc[1])
    before = sim.var("_placed_no")
    press_poll(sim, "M", lambda: sim.var("_anchor_x") >= 0)
    sim.run(3.0)
    press_poll(sim, "M",
               lambda: sim.var("_placed_no") > before)
    sim.run(3.0)
check("6 rodadas jogadas", ok and sim.var("_placed_no") == 6,
      "placed=%d cpu=%d" % (sim.var("_placed_no"),
                            sim.var("_cpu_placed")))
b = board(sim)
check("fim confere placar e tabuleiro",
      sim.var("_game_state") == 4
      and sim.var("_player_score") == 6
      and b.count(1) == 6
      and b.count(2) == sim.var("_cpu_score")
      and sim.var("_cpu_placed") == 5,
      "voce=%d cpu=%d res=%d" % (sim.var("_player_score"),
                                 sim.var("_cpu_score"),
                                 sim.var("_result_no")))
exp = 1 if 6 > sim.var("_cpu_score") else (
    2 if sim.var("_cpu_score") > 6 else 3)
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
sim2.run(5.0)
press_poll(sim2, "1", lambda: sim2.var("_cursor_x") == 1)
check("joy direita cursor", sim2.var("_cursor_x") == 1)
press_poll(sim2, "Y", lambda: sim2.var("_cursor_x") == 0)
check("joy esquerda cursor", sim2.var("_cursor_x") == 0)
press_poll(sim2, "Q", lambda: sim2.var("_cursor_y") == 1)
check("joy baixo Q cursor", sim2.var("_cursor_y") == 1)
press_poll(sim2, "I", lambda: sim2.var("_cursor_y") == 0)
check("joy cima cursor", sim2.var("_cursor_y") == 0)
press_poll(sim2, "9", lambda: sim2.var("_anchor_x") >= 0)
check("joy fogo marca canto", sim2.var("_anchor_x") == 0)
press_poll(sim2, "1", lambda: sim2.var("_cursor_x") == 1)
press_poll(sim2, "9", lambda: sim2.var("_placed_no") == 1)
sim2.run(3.0)
check("joy fogo confirma e CPU joga",
      sim2.var("_placed_no") == 1
      and sim2.var("_player_score") == 2
      and sim2.var("_cpu_placed") == 1,
      "voce=%d cpu=%d" % (sim2.var("_player_score"),
                          sim2.var("_cpu_score")))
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
