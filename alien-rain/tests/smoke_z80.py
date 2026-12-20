#!/usr/bin/env python3
"""Smoke ALIEN RAIN (substituto de Terminator: Survivors, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "alien-rain"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/alien-rain-sg6-screen.ppm" if SG6 else
    "/tmp/alien-rain-mono-screen.ppm" if MONO else
    "/tmp/alien-rain-screen.ppm")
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
             "_level_no", "_skill_mode",
             "_lives_no", "_kills_no", "_shots_no",
             "_hits_no", "_ship_x", "_ship_y",
             "_alien_count", "_end_reason",
             "_bullet_active", "_alien_x",
             "_alien_y", "_alien_alive",
             "_control_joystick_mode", "_ticks",
             "__BSS_END_head"):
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def hold_only(self, ch):
        self.pressed = {line: 0 for line in range(8)}
        if ch:
            line, mask = KEY_POS[ch]
            self.pressed[line] = mask

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def var_at(self, name, idx):
        addr = symbols[name] + idx * 2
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


def check(name, cond):
    checks.append((name, bool(cond)))
    print(("OK  " if cond else "FALHOU ") + name)



def wait_state(sim, state, max_iter=200):
    for _ in range(max_iter):
        if sim.var("_game_state") == state:
            return True
        sim.run(0.1)
    return sim.var("_game_state") == state


def hold(sim, ch, sec):
    sim.hold_only(ch)
    sim.run(sec)
    sim.hold_only(None)
    sim.run(0.15)


def aim_and_shoot(sim, left, right, fire):
    """Move a nave para baixo do alien vivo mais
    baixo e atira ate abater um (le a memoria,
    sem pokes)."""
    kills0 = sim.var("_kills_no")
    for _ in range(500):
        if sim.var("_kills_no") > kills0:
            return True
        if sim.var("_game_state") != 2:
            return False
        best = None
        for i in range(12):
            if sim.var_at("_alien_alive", i):
                y = sim.var_at("_alien_y", i)
                if best is None or y > best[1]:
                    best = (sim.var_at("_alien_x", i), y)
        if best is None:
            return sim.var("_kills_no") > kills0
        target = best[0] + 2 - 3  # bullet_x=ship_x+3
        ship = sim.var("_ship_x")
        if ship < target - 2:
            hold(sim, right, 0.12)
        elif ship > target + 2:
            hold(sim, left, 0.12)
        else:
            hold(sim, fire, 0.25)
            sim.run(0.7)
    return sim.var("_kills_no") > kills0


def main():
    sim = Sim()
    sim.run(3.0)
    check("porta de video", sim.video_mode == EXPECT_PORT)
    check("titulo estado 0", sim.var("_game_state") == 0)
    check("habilidade inicial 3", sim.var("_skill_mode") == 3)
    save_images(sim, PPM, PREVIEW_TITLE)
    sim.press("A")
    check("A sobe habilidade", sim.var("_skill_mode") == 4)
    sim.press("2")
    check("2 desce habilidade", sim.var("_skill_mode") == 3)
    sim.press("H")
    check("ajuda estado 1", wait_state(sim, 1))
    sim.press("M")
    check("ajuda volta ao titulo", wait_state(sim, 0))
    sim.press("M")
    check("M comeca no teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("onda com 12 aliens e 3 vidas",
          sim.var("_alien_count") == 12
          and sim.var("_lives_no") == 3)
    x0 = sim.var("_ship_x")
    hold(sim, "O", 0.5)
    check("O move a nave p/ esquerda",
          sim.var("_ship_x") < x0)
    x1 = sim.var("_ship_x")
    hold(sim, "P", 0.5)
    check("P move a nave p/ direita",
          sim.var("_ship_x") > x1)
    y0 = sim.var("_ship_y")
    hold(sim, "A", 0.4)
    check("A sobe a nave", sim.var("_ship_y") < y0)
    hold(sim, "Z", 0.6)
    check("Z desce a nave", sim.var("_ship_y") >= y0)
    colors = sim.colors()
    if MONO:
        check("mono preto sobre branco", colors[1] > colors[0])
    else:
        check("cores na tela",
              sum(1 for c in colors if c > 0) >= 3)
    save_images(sim, PPM, PREVIEW)
    check("atira e abate um alien (teclado)",
          aim_and_shoot(sim, "O", "P", "M"))
    check("pontos e tiros registrados",
          sim.var("_score") > 0
          and sim.var("_shots_no") >= 1
          and sim.var("_hits_no") >= 1)
    sim.press("T")
    check("T volta ao titulo", wait_state(sim, 0))
    sim.press("9")
    check("fogo comeca no joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    x0 = sim.var("_ship_x")
    hold(sim, "Y", 0.5)
    check("joystick esquerda move",
          sim.var("_ship_x") < x0)
    x1 = sim.var("_ship_x")
    hold(sim, "1", 0.5)
    check("joystick direita move",
          sim.var("_ship_x") > x1)
    y0 = sim.var("_ship_y")
    hold(sim, "I", 0.4)
    check("I sobe a nave (joystick)",
          sim.var("_ship_y") < y0)
    hold(sim, "Q", 0.6)
    check("Q e baixo do joystick 1",
          sim.var("_ship_y") >= y0)
    check("atira e abate um alien (joystick)",
          aim_and_shoot(sim, "Y", "1", "9"))
    # fim de jogo: ficar parado e deixar pousar /
    # bombas acertarem ate perder as 3 vidas
    ended = False
    for _ in range(300):
        if sim.var("_game_state") == 3:
            ended = True
            break
        sim.run(0.5)
    check("fim de jogo sem vidas", ended
          and sim.var("_lives_no") <= 0
          and sim.var("_end_reason") == 2)
    sim.run(1.0)
    sim.press("T")
    check("T do fim volta ao titulo", wait_state(sim, 0))
    check("AY reg7 sem violacao de direcao",
          sim.direction_violations == 0)
    check("BSS abaixo de $4000",
          symbols["__BSS_END_head"] < 0x4000)
    passed = sum(1 for _n, c in checks if c)
    print("SMOKE %s: %d/%d verificacoes"
          % (BIN, passed, len(checks)))
    sys.exit(0 if passed == len(checks) else 1)


if __name__ == "__main__":
    main()
