#!/usr/bin/env python3
"""Smoke test do SNAKE (ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D velocidade, inicio teclado, andar sozinha, reverso ignorado, setas 5/6/7/8, pausa, comer maca e crescer, bonus da 5a maca, pomar 2 com obstaculos, morte na parede, recomeco, X, e joystick (fogo comeca/pausa, direcoes com Q descendo, comer maca)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "snake"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/snake-sg6-screen.ppm" if SG6 else
    "/tmp/snake-mono-screen.ppm" if MONO else
    "/tmp/snake-screen.ppm")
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
for name in ("_game_state", "_speed_level", "_score",
             "_lives", "_level", "_apples", "_apples_level",
             "_snake_len", "_head_x", "_head_y", "_dir",
             "_apple_x", "_apple_y", "_bonus_x", "_bonus_y",
             "_bonus_active", "_paused", "_frame_no",
             "_obstacle_count", "_grow_pending",
             "_snake_x", "_snake_y",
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
    sim.pressed[line] = mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = 0


def steer(sim, ch, want_dir):
    hold_key(sim, ch)
    ok = wait_until(sim, lambda: sim.var("_dir") == want_dir, 4.0)
    release(sim, ch)
    sim.run(0.15)
    return ok


def put_apple_ahead(sim):
    d = sim.var("_dir")
    dx, dy = [(1, 0), (0, 1), (-1, 0), (0, -1)][d]
    hx, hy = sim.var("_head_x"), sim.var("_head_y")
    ax, ay = hx + 3 * dx, hy + 3 * dy
    if not (0 <= ax < 30 and 0 <= ay < 34):
        ax, ay = hx - 3 * dx, hy - 3 * dy
    sim.poke("_apple_x", ax)
    sim.poke("_apple_y", ay)
    return ax, ay


def reset_snake_poke(sim):
    # preparo do roteiro: cobra conhecida no centro, p/ direita
    sim.poke("_snake_len", 5)
    sim.poke("_head_x", 15)
    sim.poke("_head_y", 17)
    sim.poke("_dir", 0)
    sim.poke("_grow_pending", 0)
    sim.poke("_paused", 0)
    for i in range(5):
        sim.poke_idx("_snake_x", i, 15 - i)
        sim.poke_idx("_snake_y", i, 17)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


def safe_reset(sim, pause_key=" "):
    # pausa antes de reposicionar, p/ nao brigar com a morte
    press_until(sim, pause_key, lambda: sim.var("_paused") == 1)
    reset_snake_poke(sim)

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com cobra e maca",
      sim.var("_game_state") == 0
      and sim.var("_speed_level") == 1
      and sim.var("_snake_len") == 5
      and sim.var("_head_x") == 15
      and sim.var("_apple_x") == 21
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_speed_level") == 2)
check("D muda velocidade p/ rapido", sim.var("_speed_level") == 2)
press_until(sim, "D", lambda: sim.var("_speed_level") == 0)
press_until(sim, "D", lambda: sim.var("_speed_level") == 1)
check("D volta a normal", sim.var("_speed_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca o jogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_level") == 1)
hx0 = sim.var("_head_x")
check("cobra anda sozinha p/ direita",
      wait_until(sim, lambda: sim.var("_head_x") > hx0, 4.0),
      "head=%d,%d" % (sim.var("_head_x"), sim.var("_head_y")))
hold_key(sim, "5"); sim.run(0.6); release(sim, "5"); sim.run(0.2)
check("reverso ignorado", sim.var("_dir") == 0,
      "dir=%d" % sim.var("_dir"))
check("7 sobe", steer(sim, "7", 3))
check("5 esquerda", steer(sim, "5", 2))
check("6 desce", steer(sim, "6", 1))
check("8 direita", steer(sim, "8", 0))
press_until(sim, " ", lambda: sim.var("_paused") == 1)
hx, hy, fr = sim.var("_head_x"), sim.var("_head_y"), sim.var("_frame_no")
sim.run(1.5)
check("espaco pausa e congela",
      sim.var("_paused") == 1
      and sim.var("_head_x") == hx and sim.var("_head_y") == hy
      and sim.var("_frame_no") == fr)
press_until(sim, " ", lambda: sim.var("_paused") == 0)
check("espaco retoma", sim.var("_paused") == 0)
safe_reset(sim)
len0 = sim.var("_snake_len")
put_apple_ahead(sim)
check("come maca e pontua 10",
      wait_until(sim, lambda: sim.var("_score") == 10, 6.0)
      and sim.var("_apples") == 1
      and sim.var("_apples_level") == 1,
      "score=%d macas=%d" % (sim.var("_score"), sim.var("_apples")))
check("cresce apos comer",
      wait_until(sim, lambda: sim.var("_snake_len") > len0, 6.0),
      "len=%d" % sim.var("_snake_len"))
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
sim.run(0.8)
save_images(sim, PPM, PREVIEW)
safe_reset(sim)
sim.poke("_apples", 4)
put_apple_ahead(sim)
check("5a maca faz surgir bonus",
      wait_until(sim, lambda: sim.var("_bonus_active") == 1, 6.0),
      "score=%d" % sim.var("_score"))
score0 = sim.var("_score")
d = sim.var("_dir")
dx, dy = [(1, 0), (0, 1), (-1, 0), (0, -1)][d]
sim.poke("_bonus_x", sim.var("_head_x") + 3 * dx)
sim.poke("_bonus_y", sim.var("_head_y") + 3 * dy)
check("bonus vale 50",
      wait_until(sim, lambda: sim.var("_score") == score0 + 50, 6.0)
      and sim.var("_bonus_active") == 0,
      "score=%d" % sim.var("_score"))
safe_reset(sim)
sim.poke("_apples_level", 9)
put_apple_ahead(sim)
check("10 macas abrem pomar 2 com obstaculos",
      wait_until(sim, lambda: sim.var("_level") == 2 and sim.var("_obstacle_count") > 0 and sim.var("_head_x") == 15, 8.0)
      and sim.var("_obstacle_count") > 0
      and sim.var("_apples_level") == 0
      and sim.var("_head_x") == 15,
      "level=%d obs=%d" % (sim.var("_level"),
                           sim.var("_obstacle_count")))
safe_reset(sim)
sim.poke("_lives", 1)
check("bater na parede encerra o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3, 20.0)
      and sim.var("_lives") == 0,
      "state=%d lives=%d head=%d,%d" % (
          sim.var("_game_state"), sim.var("_lives"),
          sim.var("_head_x"), sim.var("_head_y")))
sim.run(1.0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M recomeca do zero",
      sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_level") == 1)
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
      and sim2.var("_control_joystick_mode") == 1)
check("joystick sobe (I)", steer(sim2, "I", 3))
check("joystick esquerda (Y)", steer(sim2, "Y", 2))
check("joystick desce (Q)", steer(sim2, "Q", 1))
check("joystick direita (1)", steer(sim2, "1", 0))
press_until(sim2, "9", lambda: sim2.var("_paused") == 1)
check("fogo pausa", sim2.var("_paused") == 1)
press_until(sim2, "9", lambda: sim2.var("_paused") == 0)
check("fogo retoma", sim2.var("_paused") == 0)
safe_reset(sim2, "9")
put_apple_ahead(sim2)
check("joystick come maca",
      wait_until(sim2, lambda: sim2.var("_score") == 10, 6.0))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
