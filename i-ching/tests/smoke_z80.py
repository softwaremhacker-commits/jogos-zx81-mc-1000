#!/usr/bin/env python3
"""Smoke test do I CHING (ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, inicio teclado, pausa, somas digitadas 9 7 7 8 8 8 (hexagrama 11 TAI, linha 1 movel, transforma no 46 SHENG), consulta aos 64 com setas e volta com ENTER, nova consulta lancando moedas com M, X, e joystick (fogo comeca/lanca, direcoes consultam com Q descendo -8)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "i-ching"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/i-ching-sg6-screen.ppm" if SG6 else
    "/tmp/i-ching-mono-screen.ppm" if MONO else
    "/tmp/i-ching-screen.ppm")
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
for name in ("_game_state", "_cast_count", "_primary_no",
             "_changed_no", "_changing_mask", "_browse_no",
             "_browse_active", "_casts_total", "_paused",
             "_frame_no", "_line_val", "_coin_val",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(1.6)


def wait_state(sim, state):
    for _ in range(160):
        if sim.var("_game_state") == state:
            return
        sim.run(0.5)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0)
check("teclado comeca a consulta",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_cast_count") == 0)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# somas digitadas de moedas reais: 9 7 7 8 8 8
for d in "97788":
    sim.press(d, 1.2); sim.run(1.0)
check("cinco linhas lancadas de baixo p cima",
      sim.var("_cast_count") == 5
      and [sim.var_idx("_line_val", i) for i in range(5)]
      == [9, 7, 7, 8, 8],
      str([sim.var_idx("_line_val", i) for i in range(6)]))
sim.press("8", 1.2); sim.run(2.0)
check("leitura: 11 TAI, linha 1 movel, tende a 46 SHENG",
      sim.var("_game_state") == 3
      and sim.var("_primary_no") == 11
      and sim.var("_changing_mask") == 1
      and sim.var("_changed_no") == 46
      and sim.var("_casts_total") == 1,
      "prim=%d mask=%d chg=%d" % (sim.var("_primary_no"),
                                  sim.var("_changing_mask"),
                                  sim.var("_changed_no")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
hold(sim, "8", 0.35)
check("seta direita consulta o 12",
      sim.var("_browse_active") == 1
      and sim.var("_browse_no") == 12)
hold(sim, "7", 0.35)
check("seta cima consulta +8 (20)",
      sim.var("_browse_no") == 20)
hold(sim, "6", 0.35)
check("seta baixo consulta -8 (12)",
      sim.var("_browse_no") == 12)
hold(sim, "5", 0.35)
check("seta esquerda volta ao 11",
      sim.var("_browse_no") == 11)
sim.press("\n", 1.2); sim.run(1.0)
check("ENTER volta a leitura",
      sim.var("_browse_active") == 0
      and sim.var("_game_state") == 3)
# nova consulta lancando as moedas com M
sim.press("M"); sim.run(1.0)
check("M comeca nova consulta",
      sim.var("_game_state") == 2
      and sim.var("_cast_count") == 0)
for _ in range(6):
    hold(sim, "M", 0.3)
    sim.run(3.5)
wait_state(sim, 3)
vals = [sim.var_idx("_line_val", i) for i in range(6)]
check("seis lancamentos de moedas geram leitura",
      sim.var("_game_state") == 3
      and sim.var("_cast_count") == 6
      and all(6 <= v <= 9 for v in vals)
      and 1 <= sim.var("_primary_no") <= 64
      and sim.var("_casts_total") == 2,
      "vals=%s prim=%d chg=%d" % (vals, sim.var("_primary_no"),
                                  sim.var("_changed_no")))
# coerencia: mascara movel bate com as somas 6/9
mask = sum(1 << i for i, v in enumerate(vals) if v in (6, 9))
check("mascara de linhas moveis coerente",
      sim.var("_changing_mask") == mask
      and (sim.var("_changed_no") != 0) == (mask != 0))
sim.press("X"); sim.run(1.0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_cast_count") == 0)
for _ in range(6):
    hold(sim2, "9", 0.3)
    sim2.run(3.5)
wait_state(sim2, 3)
vals2 = [sim2.var_idx("_line_val", i) for i in range(6)]
check("joystick lanca seis linhas e le",
      sim2.var("_game_state") == 3
      and all(6 <= v <= 9 for v in vals2)
      and 1 <= sim2.var("_primary_no") <= 64,
      "vals=%s prim=%d" % (vals2, sim2.var("_primary_no")))
browse0 = sim2.var("_browse_no")
hold(sim2, "1", 0.35)
check("joystick direita consulta +1",
      sim2.var("_browse_active") == 1
      and sim2.var("_browse_no") == browse0 % 64 + 1)
hold(sim2, "Y", 0.35)
check("joystick esquerda consulta -1",
      sim2.var("_browse_no") == browse0)
hold(sim2, "I", 0.35)
check("joystick cima consulta +8",
      sim2.var("_browse_no") == (browse0 + 7) % 64 + 1)
hold(sim2, "Q", 0.35)
check("joystick baixo (Q) consulta -8",
      sim2.var("_browse_no") == browse0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca nova consulta",
      sim2.var("_game_state") == 2
      and sim2.var("_cast_count") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
