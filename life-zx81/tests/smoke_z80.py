#!/usr/bin/env python3
"""Smoke LIFE (substituto de Celeste, sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes: editor com cursor, toque liga/desliga celula, G roda, blinker montado a mao e avancado com V, sopa, padrao, joystick com Q=baixo e segurar fogo p/ rodar."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "life"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/life-sg6-screen.ppm" if SG6 else
    "/tmp/life-mono-screen.ppm" if MONO else
    "/tmp/life-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_round_no", "_games", "_frame_no",
             "_skill_mode", "_gen_no", "_pop_no",
             "_births_no", "_deaths_no", "_running",
             "_cursor_x", "_cursor_y", "_preset_no",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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


def tap(sim, ch, sec=0.5):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.85)


def hold(sim, chars, sec=0.1):
    for line in sim.pressed:
        sim.pressed[line] = 0
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for line in sim.pressed:
        sim.pressed[line] = 0


def capture(sim, ppm, png):
    f = sim.var("_frame_no")
    for _ in range(20000):
        if sim.var("_frame_no") != f:
            break
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
    save_images(sim, ppm, png)


KB = {"up": "K", "down": "S", "left": "O", "right": "P",
      "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y", "right": "1",
       "fire": "9"}


def tap_until(sim, ch, var, want, tries=4):
    for _ in range(tries):
        if sim.var(var) == want:
            return True
        tap(sim, ch)
        sim.run(0.5)
    return sim.var(var) == want


def goto_cursor(sim, keys, tx, ty, max_steps=400):
    """Malha fechada: leva o cursor a (tx,ty) sem pokes."""
    for _ in range(max_steps):
        cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
        if cx == tx and cy == ty:
            return True
        if cy > ty:
            hold(sim, [keys["up"]], 0.04)
        elif cy < ty:
            hold(sim, [keys["down"]], 0.04)
        elif cx > tx:
            hold(sim, [keys["left"]], 0.04)
        else:
            hold(sim, [keys["right"]], 0.04)
        sim.run(0.03)
    return (sim.var("_cursor_x") == tx
            and sim.var("_cursor_y") == ty)


def main():
    sim = Sim()
    sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X"
          % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"),
                PREVIEW_TITLE)
    check("velocidade padrao 2", sim.var("_skill_mode") == 2,
          "vel=%d" % sim.var("_skill_mode"))
    tap(sim, "A"); s3 = sim.var("_skill_mode")
    tap(sim, "A"); s4 = sim.var("_skill_mode")
    check("A gira velocidade 2-3-4", (s3, s4) == (3, 4),
          "%d %d" % (s3, s4))
    tap(sim, "A"); tap(sim, "A")
    check("A volta a velocidade 2",
          sim.var("_skill_mode") == 2,
          "vel=%d" % sim.var("_skill_mode"))
    tap(sim, "H"); sim.run(2.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M")
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.3)
    check("inicio teclado: pausa, padrao 1, pop 21",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_running") == 0
          and sim.var("_pop_no") == 21
          and sim.var("_gen_no") == 0,
          "pop=%d ger=%d" % (sim.var("_pop_no"),
                             sim.var("_gen_no")))
    x0, y0 = sim.var("_cursor_x"), sim.var("_cursor_y")
    check("cursor vai e volta (K/S/O/P)",
          goto_cursor(sim, KB, x0 - 3, y0 - 2)
          and goto_cursor(sim, KB, x0, y0),
          "cursor=%d,%d" % (sim.var("_cursor_x"),
                            sim.var("_cursor_y")))
    tap(sim, "M", sec=0.25)
    check("toque M liga celula (21->22)",
          sim.var("_pop_no") == 22,
          "pop=%d" % sim.var("_pop_no"))
    tap(sim, "M", sec=0.25)
    check("toque M apaga celula (22->21)",
          sim.var("_pop_no") == 21,
          "pop=%d" % sim.var("_pop_no"))
    check("G roda", tap_until(sim, "G", "_running", 1))
    sim.run(2.0)
    capture(sim, PPM, PREVIEW)
    sim.run(3.0)
    check("geracoes avancam, nascimentos e mortes, pop 21-24",
          sim.var("_gen_no") >= 7
          and sim.var("_births_no") >= 50
          and sim.var("_deaths_no") >= 50
          and 21 <= sim.var("_pop_no") <= 24,
          "ger=%d nasc=%d mortes=%d pop=%d"
          % (sim.var("_gen_no"), sim.var("_births_no"),
             sim.var("_deaths_no"), sim.var("_pop_no")))
    tap_until(sim, "G", "_running", 0)
    g0 = sim.var("_gen_no")
    sim.run(1.2)
    check("G pausa (geracao parada)",
          sim.var("_running") == 0
          and sim.var("_gen_no") == g0,
          "ger=%d" % sim.var("_gen_no"))
    tap(sim, "C")
    check("C limpa a grade", sim.var("_pop_no") == 0,
          "pop=%d" % sim.var("_pop_no"))
    # monta um blinker a mao: 3 celulas em linha
    ok = True
    for tx in (27, 28, 29):
        ok = goto_cursor(sim, KB, tx, 16) and ok
        tap(sim, "M", sec=0.25)
    check("blinker montado a mao (pop 3)",
          ok and sim.var("_pop_no") == 3,
          "pop=%d" % sim.var("_pop_no"))
    b0, d0 = sim.var("_births_no"), sim.var("_deaths_no")
    tap(sim, "V")
    check("V: blinker gira (2 nasc, 2 mortes, pop 3)",
          sim.var("_pop_no") == 3
          and sim.var("_births_no") == b0 + 2
          and sim.var("_deaths_no") == d0 + 2,
          "pop=%d nasc+%d mortes+%d"
          % (sim.var("_pop_no"), sim.var("_births_no") - b0,
             sim.var("_deaths_no") - d0))
    tap(sim, "V")
    check("V de novo: blinker volta (pop 3)",
          sim.var("_pop_no") == 3,
          "pop=%d ger=%d" % (sim.var("_pop_no"),
                             sim.var("_gen_no")))
    tap(sim, "R"); sim.run(2.0)
    check("R sopa aleatoria (pop > 40)",
          sim.var("_pop_no") > 40,
          "pop=%d" % sim.var("_pop_no"))
    tap(sim, "N")
    check("N padrao 2 R-pentomino (pop 5)",
          sim.var("_preset_no") == 1
          and sim.var("_pop_no") == 5,
          "padrao=%d pop=%d" % (sim.var("_preset_no") + 1,
                                sim.var("_pop_no")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "T")
    check("T volta ao titulo", sim.var("_game_state") == 0)
    # joystick: fogo comeca, I/Q/Y/1 movem, segurar roda
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick, em pausa",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_running") == 0
          and sim.var("_pop_no") == 21)
    x0, y0 = sim.var("_cursor_x"), sim.var("_cursor_y")
    check("joystick move cursor (I/Q/Y/1, Q=baixo)",
          goto_cursor(sim, JOY, x0 + 3, y0 + 2)
          and goto_cursor(sim, JOY, x0, y0),
          "cursor=%d,%d" % (sim.var("_cursor_x"),
                            sim.var("_cursor_y")))
    tap(sim, "9", sec=0.25)
    check("toque fogo liga celula (21->22)",
          sim.var("_pop_no") == 22,
          "pop=%d" % sim.var("_pop_no"))
    tap(sim, "9", sec=0.25)
    check("toque fogo apaga celula (22->21)",
          sim.var("_pop_no") == 21,
          "pop=%d" % sim.var("_pop_no"))
    hold(sim, ["9"], 2.2); sim.run(0.5)
    check("segurar fogo roda", sim.var("_running") == 1,
          "rodando=%d pop=%d" % (sim.var("_running"),
                                 sim.var("_pop_no")))
    sim.run(5.0)
    check("joystick: geracoes avancam",
          sim.var("_gen_no") >= 5
          and sim.var("_births_no") >= 5,
          "ger=%d nasc=%d pop=%d"
          % (sim.var("_gen_no"), sim.var("_births_no"),
             sim.var("_pop_no")))
    hold(sim, ["9"], 2.2); sim.run(0.5)
    check("segurar fogo pausa", sim.var("_running") == 0)
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
