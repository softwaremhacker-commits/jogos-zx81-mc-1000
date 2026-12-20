#!/usr/bin/env python3
"""Smoke DOUBLE BREAKOUT (substituto de NieR: Automata, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: piloto automatico em malha fechada segue a bola com a raquete, quebra tijolos das duas paredes e depois desvia para perder uma bola."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dbreak"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dbreak-sg6-screen.ppm" if SG6 else
    "/tmp/dbreak-mono-screen.ppm" if MONO else
    "/tmp/dbreak-screen.ppm")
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
             "_player_x", "_player_y", "_bat_y",
             "_ball_x", "_ball_y", "_ball_vx",
             "_bricks_left", "_bricks_broken",
             "_deaths", "_boosts", "_end_reason",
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


def tap(sim, ch, sec=0.6):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.55)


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
    # espera a virada do quadro p/ nao fotografar no meio
    # do redesenho do cabecalho/mensagem
    f = sim.var("_frame_no")
    for _ in range(20000):
        if sim.var("_frame_no") != f:
            break
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
    save_images(sim, ppm, png)


KB = {"up": "K", "down": "S", "fire": "M"}
JOY = {"up": "I", "down": "Q", "fire": "9"}


def track(sim, keys, want_broken, max_steps=4000, shot=False):
    """Malha fechada: alinha o centro da raquete com a bola
    (preve a altura na raquete quando ela vem para a esquerda).
    Sem pokes. Para ao quebrar want_broken tijolos."""
    shot_done = False
    for step in range(max_steps):
        if sim.var("_game_state") != 2:
            return False, shot_done
        if sim.var("_bricks_broken") >= want_broken:
            return True, shot_done
        if shot and not shot_done and sim.var("_bricks_broken") >= 3:
            capture(sim, PPM, PREVIEW)
            shot_done = True
        by = sim.var("_ball_y")
        bat_c = sim.var("_bat_y") + 3
        if by < bat_c:
            hold(sim, [keys["up"]], 0.05)
        elif by > bat_c:
            hold(sim, [keys["down"]], 0.05)
        else:
            hold(sim, [], 0.05)
    return sim.var("_bricks_broken") >= want_broken, shot_done


def dodge(sim, keys, max_steps=3000):
    """Foge da bola para perde-la: estaciona no extremo
    oposto ao da bola quando ela se aproxima. Sem pokes."""
    balls0 = sim.var("_lives")
    for step in range(max_steps):
        if sim.var("_lives") < balls0:
            return True
        if sim.var("_game_state") != 2:
            return False
        by = sim.var("_ball_y")
        bat_y = sim.var("_bat_y")
        target = 35 if by < 24 else 7
        if bat_y < target:
            hold(sim, [keys["down"]], 0.05)
        elif bat_y > target:
            hold(sim, [keys["up"]], 0.05)
        else:
            hold(sim, [], 0.05)
    return sim.var("_lives") < balls0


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
    check("nivel padrao 4 (medio)", sim.var("_skill_mode") == 4,
          "nivel=%d" % sim.var("_skill_mode"))
    tap(sim, "A", sec=0.4); sim.run(1.5); s5 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.5); s6 = sim.var("_skill_mode")
    check("A gira nivel 4-5-6 (de 7)",
          (s5, s6) == (5, 6), "%d %d" % (s5, s6))
    for _ in range(5):
        tap(sim, "A", sec=0.4); sim.run(1.0)
    check("A volta ao nivel 4 apos o 7 e o 1",
          sim.var("_skill_mode") == 4,
          "nivel=%d" % sim.var("_skill_mode"))
    tap(sim, "H", sec=0.4); sim.run(1.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M", sec=0.4); sim.run(0.3)
    check("inicio pelo teclado, 9 bolas, 128 tijolos",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 9
          and sim.var("_bricks_left") == 128,
          "bolas=%d tijolos=%d"
          % (sim.var("_lives"), sim.var("_bricks_left")))
    y0 = sim.var("_bat_y")
    hold(sim, ["K"], 0.8)
    check("K sobe a raquete", sim.var("_bat_y") < y0,
          "y %d->%d" % (y0, sim.var("_bat_y")))
    y1 = sim.var("_bat_y")
    hold(sim, ["S"], 1.2)
    check("S desce a raquete", sim.var("_bat_y") > y1,
          "y %d->%d" % (y1, sim.var("_bat_y")))
    # piloto: segue a bola e quebra tijolos
    ok, shot = track(sim, KB, 8, shot=True)
    check("piloto quebra 8+ tijolos",
          ok and sim.var("_score") >= 80
          and sim.var("_boosts") >= 2,
          "tijolos=%d pts=%d rebatidas=%d bolas=%d"
          % (sim.var("_bricks_broken"), sim.var("_score"),
             sim.var("_boosts"), sim.var("_lives")))
    if not shot:
        capture(sim, PPM, PREVIEW)
    lost = dodge(sim, KB)
    check("desviar perde uma bola (9->8 ou menos)",
          lost and sim.var("_deaths") >= 1,
          "bolas=%d mortes=%d"
          % (sim.var("_lives"), sim.var("_deaths")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    sim.run(3.0)  # espera o saque da proxima bola
    tap(sim, "T", sec=0.4); sim.run(1.5)
    check("T volta ao titulo",
          sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    # joystick: fogo comeca, I sobe, Q e o baixo
    sim = Sim(); sim.run(3.0); tap(sim, "9", sec=0.4)
    sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 9)
    y0 = sim.var("_bat_y")
    hold(sim, ["I"], 0.8)
    check("joystick cima sobe a raquete",
          sim.var("_bat_y") < y0,
          "y %d->%d" % (y0, sim.var("_bat_y")))
    y1 = sim.var("_bat_y")
    hold(sim, ["Q"], 1.2)          # Q = baixo do joystick 1
    check("Q (baixo do joystick) desce a raquete",
          sim.var("_bat_y") > y1,
          "y %d->%d" % (y1, sim.var("_bat_y")))
    ok, _ = track(sim, JOY, 4)
    check("joystick quebra 4+ tijolos",
          ok and sim.var("_score") >= 40,
          "tijolos=%d pts=%d bolas=%d"
          % (sim.var("_bricks_broken"), sim.var("_score"),
             sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
