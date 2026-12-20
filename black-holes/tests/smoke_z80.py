#!/usr/bin/env python3
"""Smoke BLACK HOLES (substituto de Cuphead, sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes: propulsores nas 4 direcoes, freio, morte no nucleo do buraco, travessia ate o planeta em malha fechada, teclado e joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "black-holes"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/black-holes-sg6-screen.ppm" if SG6 else
    "/tmp/black-holes-mono-screen.ppm" if MONO else
    "/tmp/black-holes-screen.ppm")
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
             "_skill_mode", "_lives", "_player_x",
             "_player_y", "_fuel_no", "_speed",
             "_vel_y", "_deaths", "_brakes_no",
             "_thrusts_no",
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


def steer_to(sim, keys, tx, ty, var="_deaths", want=None,
             max_steps=600):
    """Malha fechada sem pokes: propulsores rumo a (tx,ty)."""
    for _ in range(max_steps):
        if want is not None and sim.var(var) >= want:
            return True
        px, py = sim.var("_player_x"), sim.var("_player_y")
        if px == tx and py == ty:
            return True
        chars = []
        if px < tx - 1:
            chars.append(keys["right"])
        elif px > tx + 1:
            chars.append(keys["left"])
        if py < ty - 1:
            chars.append(keys["down"])
        elif py > ty + 1:
            chars.append(keys["up"])
        if not chars:
            chars = [keys["fire"]]
        hold(sim, chars, 0.05)
        sim.run(0.02)
    return want is not None and sim.var(var) >= want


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
    check("gravidade padrao 1", sim.var("_skill_mode") == 1)
    tap(sim, "A"); s2 = sim.var("_skill_mode")
    tap(sim, "A"); s3 = sim.var("_skill_mode")
    tap(sim, "A")
    check("A gira gravidade 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M")
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.3)
    check("inicio teclado: nivel 1, 3 vidas, comb 900",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_round_no") == 1
          and sim.var("_lives") == 3
          and sim.var("_fuel_no") > 850,
          "nave=%d,%d comb=%d" % (sim.var("_player_x"),
                                  sim.var("_player_y"),
                                  sim.var("_fuel_no")))
    x0 = sim.var("_player_x")
    hold(sim, ["P"], 0.8); sim.run(0.5)
    check("propulsor P move p/ direita e gasta comb",
          sim.var("_player_x") > x0
          and sim.var("_thrusts_no") > 0
          and sim.var("_fuel_no") < 900,
          "x %d->%d comb=%d" % (x0, sim.var("_player_x"),
                                sim.var("_fuel_no")))
    y0 = sim.var("_player_y")
    hold(sim, ["K"], 0.8); sim.run(0.5)
    check("propulsor K sobe", sim.var("_player_y") < y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    hold(sim, ["M"], 1.2)
    y0 = sim.var("_player_y")
    hold(sim, ["S"], 2.6); sim.run(0.5)
    check("propulsor S desce", sim.var("_player_y") > y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x0 = sim.var("_player_x")
    hold(sim, ["O"], 1.2); sim.run(0.5)
    check("propulsor O esquerda", sim.var("_player_x") < x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    # freio: acelera p/ direita e freia com M
    hold(sim, ["P"], 0.8)
    v0 = abs(sim.var("_speed"))
    hold(sim, ["M"], 1.0)
    check("freio M reduz velocidade",
          sim.var("_brakes_no") > 0
          and abs(sim.var("_speed")) < v0,
          "vel %d->%d freios=%d" % (v0, sim.var("_speed"),
                                    sim.var("_brakes_no")))
    capture(sim, PPM, PREVIEW)
    # rumo ao nucleo do buraco 1 do nivel 1 (20,11): morre
    ok = steer_to(sim, KB, 20, 11, want=1)
    check("gravidade/nucleo: engolido, perde vida",
          ok and sim.var("_deaths") >= 1
          and sim.var("_lives") == 2,
          "mortes=%d vidas=%d nave=%d,%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_player_x"), sim.var("_player_y")))
    sim.run(0.5)
    check("renasce a esquerda com comb cheio",
          sim.var("_player_x") < 12
          and sim.var("_fuel_no") > 800,
          "nave=%d,%d comb=%d" % (sim.var("_player_x"),
                                  sim.var("_player_y"),
                                  sim.var("_fuel_no")))
    # atravessa ate o planeta (59,23) em malha fechada
    ok = steer_to(sim, KB, 59, 23, var="_round_no", want=2,
                  max_steps=1600)
    check("chega ao planeta: nivel 2 e bonus",
          ok and sim.var("_round_no") == 2
          and sim.var("_score") > 500,
          "nivel=%d pts=%d vidas=%d"
          % (sim.var("_round_no"), sim.var("_score"),
             sim.var("_lives")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    for _ in range(4):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "T"); sim.run(0.5)
    check("T volta ao titulo", sim.var("_game_state") == 0, "estado=%d nave=%d,%d" % (sim.var("_game_state"), sim.var("_player_x"), sim.var("_player_y")))
    # joystick: fogo comeca, I/Q/Y/1 propulsores, fogo freia
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3)
    x0 = sim.var("_player_x")
    hold(sim, ["1"], 0.8); sim.run(0.5)
    check("joystick direita (1)", sim.var("_player_x") > x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    y0 = sim.var("_player_y")
    hold(sim, ["I"], 0.8); sim.run(0.5)
    check("joystick sobe (I)", sim.var("_player_y") < y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    hold(sim, ["9"], 1.2)
    y0 = sim.var("_player_y")
    hold(sim, ["Q"], 3.2); sim.run(0.5)
    check("joystick desce (Q=baixo)",
          sim.var("_player_y") > y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    hold(sim, ["9"], 1.2)
    x0 = sim.var("_player_x")
    hold(sim, ["Y"], 2.2); sim.run(0.5)
    check("joystick esquerda (Y)", sim.var("_player_x") < x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    hold(sim, ["1"], 0.8)
    v0 = abs(sim.var("_speed"))
    hold(sim, ["9"], 1.0)
    check("fogo do joystick freia",
          sim.var("_brakes_no") > 0
          and abs(sim.var("_speed")) < v0,
          "vel %d->%d" % (v0, sim.var("_speed")))
    ok = steer_to(sim, JOY, 59, 23, var="_round_no", want=2,
                  max_steps=1600)
    check("joystick chega ao planeta: nivel 2",
          ok and sim.var("_score") > 500,
          "nivel=%d pts=%d mortes=%d"
          % (sim.var("_round_no"), sim.var("_score"),
             sim.var("_deaths")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
