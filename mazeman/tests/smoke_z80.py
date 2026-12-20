#!/usr/bin/env python3
"""Smoke MAZEMAN (substituto de Unreal, sem edicao ZX81 confirmada). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mazeman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mazeman-sg6-screen.ppm" if SG6 else
    "/tmp/mazeman-mono-screen.ppm" if MONO else
    "/tmp/mazeman-screen.ppm")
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
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y", "_dots_left",
             "_dots_eaten", "_ghosts_eaten", "_deaths",
             "_boosts", "_frightened",
             "_control_joystick_mode", "_air_left", "_torp_on",
             "_ticks","_dist_no","_bomb_on", "__BSS_END_head"):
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


def tap(sim, ch, sec=0.25):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.4)


# teclado: A/L/K/S move, M fogo (acelera);
# joystick: I/Q/Y/1 + fogo 9 (Q = baixo do joy 1)
KB = {"up": "K", "down": "S", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def hold_until(sim, ch, cond, max_iter=200):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(max_iter):
        sim.run(0.05)
        if cond():
            break
    sim.pressed[line] &= ~mask
    sim.run(0.03)
    return cond()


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
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.6)
    sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M")
    sim.run(0.3)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("labirinto, pontos e 3 vidas",
          sim.var("_lives") == 3
          and sim.var("_dots_left") > 100,
          "vidas=%d pos=%d,%d restantes=%d"
          % (sim.var("_lives"), sim.var("_player_x"),
             sim.var("_player_y"), sim.var("_dots_left")))
    hold_until(sim, KB["left"],
               lambda: sim.var("_player_x") <= 3
               or sim.var("_game_state") != 2)
    check("A move e come pontos",
          sim.var("_player_x") <= 3
          and sim.var("_dots_eaten") >= 3
          and sim.var("_score") >= 30,
          "pos=%d,%d comidos=%d pontos=%d"
          % (sim.var("_player_x"), sim.var("_player_y"),
             sim.var("_dots_eaten"), sim.var("_score")))
    sim.run(1.5)
    save_images(sim, PPM, PREVIEW)
    check("anda sem parar ate a parede",
          sim.var("_player_x") <= 1,
          "pos=%d,%d" % (sim.var("_player_x"),
                         sim.var("_player_y")))
    hold_until(sim, KB["down"],
               lambda: sim.var("_frightened") > 0
               or sim.var("_game_state") != 2, 200)
    check("capsula do canto torna fantasmas vulneraveis",
          sim.var("_frightened") > 0,
          "capsula=%d pos=%d,%d pontos=%d"
          % (sim.var("_frightened"), sim.var("_player_x"),
             sim.var("_player_y"), sim.var("_score")))
    hold_until(sim, KB["fire"],
               lambda: sim.var("_boosts") >= 1, 100)
    check("fogo acelera", sim.var("_boosts") >= 1,
          "aceleradas=%d" % sim.var("_boosts"))
    hold_until(sim, KB["up"],
               lambda: sim.var("_player_y") <= 13
               or sim.var("_game_state") != 2, 200)
    y1 = sim.var("_player_y")
    for _ in range(4):
        if sim.var("_player_y") == 13:
            break
        if sim.var("_player_y") < 13:
            hold_until(sim, KB["down"],
                       lambda: sim.var("_player_y") >= 13, 100)
        else:
            hold_until(sim, KB["up"],
                       lambda: sim.var("_player_y") <= 13, 100)
    hold_until(sim, KB["right"],
               lambda: sim.var("_player_x") >= 5
               or sim.var("_game_state") != 2, 200)
    check("K sobe e L move a direita",
          y1 <= 13 and sim.var("_player_x") >= 4,
          "y=%d pos=%d,%d" % (y1, sim.var("_player_x"),
                              sim.var("_player_y")))
    deaths0 = sim.var("_deaths")
    for _ in range(4000):
        if sim.var("_deaths") > deaths0 \
                or sim.var("_game_state") == 5:
            break
        sim.run(0.1)
    check("fantasma pega e custa uma vida",
          sim.var("_deaths") > deaths0
          or sim.var("_game_state") == 5,
          "mortes=%d vidas=%d estado=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_game_state")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))

    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(0.3)
    for _ in range(800):
        if sim.var("_game_state") == 5:
            break
        sim.run(0.5)
    check("3 vidas perdidas encerram o jogo",
          sim.var("_game_state") == 5
          and sim.var("_lives") <= 0
          and sim.var("_deaths") >= 3,
          "vidas=%d mortes=%d estado=%d"
          % (sim.var("_lives"), sim.var("_deaths"),
             sim.var("_game_state")))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.6)
        sim.run(1.0)
    check("fim de jogo volta ao titulo",
          sim.var("_game_state") == 0)

    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    hold_until(sim, JOY["left"],
               lambda: sim.var("_player_x") <= 3
               or sim.var("_game_state") != 2)
    check("joystick move e come pontos",
          sim.var("_player_x") <= 3
          and sim.var("_dots_eaten") >= 3,
          "pos=%d,%d comidos=%d"
          % (sim.var("_player_x"), sim.var("_player_y"),
             sim.var("_dots_eaten")))
    tap(sim, JOY["fire"], sec=0.3)
    sim.run(0.5)
    check("fogo do joystick acelera",
          sim.var("_boosts") >= 1)
    sim.run(0.5)
    hold_until(sim, JOY["down"],
               lambda: sim.var("_frightened") > 0
               or sim.var("_game_state") != 2, 200)
    check("joystick desce (Q) ate a capsula",
          sim.var("_frightened") > 0,
          "capsula=%d pos=%d,%d"
          % (sim.var("_frightened"), sim.var("_player_x"),
             sim.var("_player_y")))
    hold_until(sim, JOY["up"],
               lambda: sim.var("_player_y") <= 13
               or sim.var("_game_state") != 2, 200)
    for _ in range(4):
        if sim.var("_player_y") == 13:
            break
        if sim.var("_player_y") < 13:
            hold_until(sim, JOY["down"],
                       lambda: sim.var("_player_y") >= 13, 100)
        else:
            hold_until(sim, JOY["up"],
                       lambda: sim.var("_player_y") <= 13, 100)
    hold_until(sim, JOY["right"],
               lambda: sim.var("_player_x") >= 5
               or sim.var("_game_state") != 2, 200)
    check("joystick sobe (I) e move a direita",
          sim.var("_player_y") <= 13
          and sim.var("_player_x") >= 4,
          "pos=%d,%d" % (sim.var("_player_x"),
                         sim.var("_player_y")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
