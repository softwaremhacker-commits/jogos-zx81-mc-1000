#!/usr/bin/env python3
"""Smoke test do FASTLIFE (ZX81, Jeff Minter 1981; troca declarada do Super Mario Bros, sem edicao ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo evoluindo, ajuda, D padroes 1-4, inicio teclado, cursor 5/6/7/8, M liga/desliga celula, B passo (piscador gira), P evolui e para, A limpa, extincao, bloco estavel, R sopa, D troca padrao, X e joystick (fogo comeca e alterna celula, Y/Q/1/I cursor, fogo+baixo evolui/para)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fastlife"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/fastlife-sg6-screen.ppm" if SG6 else
    "/tmp/fastlife-mono-screen.ppm" if MONO else
    "/tmp/fastlife-screen.ppm")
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
for name in ("_game_state", "_start_level",
             "_paused", "_frame_no", "_won",
             "_score", "_lives", "_level",
             "_pop", "_gen", "_cursor_x", "_cursor_y",
             "_running", "_births", "_deaths",
             "_stable", "_pattern", "_steps", "_grid",
             "_control_joystick_mode",
             "_ticks", "__BSS_END_head"):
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
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4                    # preto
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


def wait_until(sim, cond, timeout=12.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def hold_key(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] &= ~mask


def press_until(sim, ch, cond, tries=10):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


def tap_until(sim, ch, cond, tries=12):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.25)
        sim.run(0.25)
    return cond()


def combo_pause(sim, want):
    for _ in range(10):
        if sim.var("_paused") == want:
            return True
        hold_key(sim, "9")
        hold_key(sim, "Q")
        sim.run(0.6)
        release(sim, "9")
        release(sim, "Q")
        sim.run(0.6)
    return sim.var("_paused") == want


def pause(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 1)
    return press_until(sim, "P", lambda: sim.var("_paused") == 1)


def resume(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 0)
    return press_until(sim, "P", lambda: sim.var("_paused") == 0)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def hold_until(sim, keys, cond, timeout=8.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok


def tap(sim, ch):
    # SG6 redesenha mais devagar (blocos): toque mais longo,
    # mesmo roteiro nas tres versoes
    d = 0.6 if SG6 else 0.25
    if SG6:
        sim.run(0.5)   # deixa o redesenho SG6 terminar
    sim.press(ch, d)
    sim.run(d)




check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))


def cell(sim, x, y):
    return sim.var_idx("_grid", y * 32 + x)


def poke_cell(sim, x, y, v=1):
    sim.poke_idx("_grid", y * 32 + x, v)


def combo_run(sim, want):
    for _ in range(10):
        if sim.var("_running") == want:
            return True
        hold_key(sim, "9")
        hold_key(sim, "Q")
        sim.run(0.6)
        release(sim, "9")
        release(sim, "Q")
        sim.run(0.6)
    return sim.var("_running") == want


sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com padrao 1 e colonia viva",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_pop") > 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "pop=%d cores=%s" % (sim.var("_pop"), sim.colors()))
g0 = sim.var("_gen")
check("titulo evolui sozinho",
      wait_until(sim, lambda: sim.var("_gen") > g0, 10.0),
      "ger=%d->%d" % (g0, sim.var("_gen")))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda padrao", sim.var("_start_level") == 2)
press_until(sim, "D", lambda: sim.var("_start_level") == 1,
            tries=20)
check("D gira 1-4 e volta", sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca no editor",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_running") == 0
      and sim.var("_pop") == 17
      and sim.var("_gen") == 0,
      "pop=%d" % sim.var("_pop"))
x0 = sim.var("_cursor_x")
check("8 cursor direita",
      hold_until(sim, ["8"], lambda: sim.var("_cursor_x") > x0, 6.0))
x0 = sim.var("_cursor_x")
check("5 cursor esquerda",
      hold_until(sim, ["5"], lambda: sim.var("_cursor_x") < x0, 6.0))
y0 = sim.var("_cursor_y")
check("6 cursor desce",
      hold_until(sim, ["6"], lambda: sim.var("_cursor_y") > y0, 6.0))
y0 = sim.var("_cursor_y")
check("7 cursor sobe",
      hold_until(sim, ["7"], lambda: sim.var("_cursor_y") < y0, 6.0))
sim.poke("_cursor_x", 16)
sim.poke("_cursor_y", 8)
p0 = sim.var("_pop")
press_until(sim, "M", lambda: sim.var("_pop") == p0 + 1)
check("M liga celula", sim.var("_pop") == p0 + 1
      and cell(sim, 16, 8) == 1)
press_until(sim, "M", lambda: sim.var("_pop") == p0)
check("M desliga celula", sim.var("_pop") == p0
      and cell(sim, 16, 8) == 0)
press_until(sim, "A", lambda: sim.var("_pop") == 0)
check("A limpa a grade", sim.var("_pop") == 0)
# piscador horizontal vira vertical num passo (Conway)
poke_cell(sim, 15, 8)
poke_cell(sim, 16, 8)
poke_cell(sim, 17, 8)
press_until(sim, "B", lambda: sim.var("_gen") >= 1)
check("B passo: piscador gira",
      cell(sim, 16, 7) == 1 and cell(sim, 16, 8) == 1
      and cell(sim, 16, 9) == 1 and cell(sim, 15, 8) == 0
      and sim.var("_pop") == 3
      and sim.var("_births") == 2 and sim.var("_deaths") == 2,
      "pop=%d nasc=%d mort=%d" % (sim.var("_pop"),
                                  sim.var("_births"),
                                  sim.var("_deaths")))
press_until(sim, "B", lambda: sim.var("_gen") >= 2)
check("segundo passo volta ao horizontal",
      cell(sim, 15, 8) == 1 and cell(sim, 16, 7) == 0)
# bloco 2x2 e estavel
press_until(sim, "A", lambda: sim.var("_pop") == 0)
poke_cell(sim, 10, 7)
poke_cell(sim, 11, 7)
poke_cell(sim, 10, 8)
poke_cell(sim, 11, 8)
press_until(sim, "B", lambda: sim.var("_stable") == 1)
check("bloco estavel detectado",
      sim.var("_stable") == 1 and sim.var("_won") == 1
      and sim.var("_pop") == 4)
# celula sozinha morre: extincao
press_until(sim, "A", lambda: sim.var("_pop") == 0)
poke_cell(sim, 16, 8)
press_until(sim, "B", lambda: sim.var("_pop") == 0
            and sim.var("_stable") == 1)
check("extincao detectada",
      sim.var("_pop") == 0 and sim.var("_stable") == 1)
press_until(sim, "R", lambda: sim.var("_pop") > 20)
check("R sopa aleatoria", sim.var("_pop") > 20
      and sim.var("_pattern") == 3,
      "pop=%d" % sim.var("_pop"))
press_until(sim, "P", lambda: sim.var("_running") == 1)
check("P evolui", sim.var("_running") == 1)
check("geracoes avancam sozinhas",
      wait_until(sim, lambda: sim.var("_gen") >= 3, 12.0),
      "ger=%d pop=%d" % (sim.var("_gen"), sim.var("_pop")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
press_until(sim, "P", lambda: sim.var("_running") == 0)
check("P para no editor", sim.var("_running") == 0)
press_until(sim, "D", lambda: sim.var("_pattern") == 2)
check("D troca padrao no editor",
      sim.var("_pattern") == 2 and sim.var("_gen") == 0)
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_running") == 0)
x0 = sim2.var("_cursor_x")
check("joystick direita (1) move cursor",
      hold_until(sim2, ["1"],
                 lambda: sim2.var("_cursor_x") > x0, 6.0))
x0 = sim2.var("_cursor_x")
check("joystick esquerda (Y) move cursor",
      hold_until(sim2, ["Y"],
                 lambda: sim2.var("_cursor_x") < x0, 6.0))
y0 = sim2.var("_cursor_y")
check("joystick baixo (Q) move cursor",
      hold_until(sim2, ["Q"],
                 lambda: sim2.var("_cursor_y") > y0, 6.0))
y0 = sim2.var("_cursor_y")
check("joystick cima (I) move cursor",
      hold_until(sim2, ["I"],
                 lambda: sim2.var("_cursor_y") < y0, 6.0))
sim2.poke("_cursor_x", 16)
sim2.poke("_cursor_y", 8)
p0 = sim2.var("_pop")
press_until(sim2, "9", lambda: sim2.var("_pop") != p0)
check("fogo alterna celula", sim2.var("_pop") != p0)
check("fogo+baixo evolui", combo_run(sim2, 1))
g0 = sim2.var("_gen")
check("joystick: geracoes avancam",
      wait_until(sim2, lambda: sim2.var("_gen") > g0, 12.0),
      "ger=%d->%d" % (g0, sim2.var("_gen")))
check("fogo+baixo para", combo_run(sim2, 0))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
