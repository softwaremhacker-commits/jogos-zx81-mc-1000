#!/usr/bin/env python3
"""Smoke test do REBOUND ZX81 (troca declarada do Arkanoid, que e do ZX Spectrum 48K, nao do ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D fase, inicio teclado, raquete O/P, lancamento, bola quebrando tijolo, capsulas E/M/L forcadas, laser atirando, fase limpa forcada, pausa, perda de vida, fim de jogo forcado, recomeco, X, e joystick (fogo comeca/lanca, direcoes)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "rebound-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/rebound-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/rebound-zx81-mono-screen.ppm" if MONO else
    "/tmp/rebound-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_lives", "_level",
             "_start_level", "_paused", "_frame_no",
             "_paddle_x", "_paddle_w", "_ball_stuck",
             "_balls_active", "_bricks_left",
             "_bricks_broken", "_powerups_caught",
             "_laser_on", "_cap_on", "_cap_type",
             "_cap_x", "_cap_y", "_ball_x", "_ball_y",
             "_ball_vx", "_ball_vy", "_ball_on", "_bricks",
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
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def var16(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def place_ball(sim, px, py, vx, vy):
    poke16(sim, "_ball_x", 0, px << 2)
    poke16(sim, "_ball_y", 0, py << 2)
    poke16(sim, "_ball_vx", 0, vx)
    poke16(sim, "_ball_vy", 0, vy)
    sim.poke("_ball_stuck", 0)


def drop_cap(sim, cap_type):
    """capsula forcada logo acima da raquete, alinhada"""
    sim.poke("_cap_on", 1)
    sim.poke("_cap_type", cap_type)
    sim.poke("_cap_x", sim.var("_paddle_x") + 4)
    sim.poke("_cap_y", 168)
    sim.run(1.2)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo fase 1",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.5); sim.run(0.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.5); sim.run(0.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("D", 0.5); sim.run(0.5)
check("D sobe fase inicial p/ 2", sim.var("_start_level") == 2)
for _ in range(7):
    sim.press("D", 0.4); sim.run(0.3)
check("D gira de volta a fase 1", sim.var("_start_level") == 1,
      "fase=%d" % sim.var("_start_level"))
sim.press("M", 0.5); sim.run(0.5)
check("teclado comeca, bola grudada, 3 vidas",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_ball_stuck") == 1
      and sim.var("_bricks_left") > 30,
      "tijolos=%d" % sim.var("_bricks_left"))
x0 = sim.var("_paddle_x")
hold(sim, "O", 0.3)
check("O move raquete p/ esquerda", sim.var("_paddle_x") < x0,
      "x %d->%d" % (x0, sim.var("_paddle_x")))
x1 = sim.var("_paddle_x")
hold(sim, "P", 0.3)
check("P move raquete p/ direita", sim.var("_paddle_x") > x1,
      "x %d->%d" % (x1, sim.var("_paddle_x")))
# lancamento com M: bola sobe e quebra tijolo da parede
sim.press("M", 0.4); sim.run(0.4)
check("M lanca a bola", sim.var("_ball_stuck") == 0
      and var16(sim, "_ball_vy", 0) < 0)
broken0 = sim.var("_bricks_broken")
for _ in range(10):
    sim.run(0.5)
    if sim.var("_bricks_broken") > broken0:
        break
    # segue a bola com a raquete p/ nao perde-la
    bx = var16(sim, "_ball_x", 0) >> 2
    sim.poke("_paddle_x", max(4, min(100, bx - 10)))
check("bola quebra tijolo e pontua",
      sim.var("_bricks_broken") > broken0
      and sim.var("_score") > 0,
      "quebrados=%d pts=%d" % (sim.var("_bricks_broken"),
                               sim.var("_score")))
sim.run(0.3)
save_images(sim, PPM, PREVIEW)
# capsula E forcada: raquete alarga
w0 = sim.var("_paddle_w")
drop_cap(sim, 0)
check("capsula E alarga a raquete",
      sim.var("_paddle_w") > w0
      and sim.var("_powerups_caught") >= 1,
      "largura %d->%d" % (w0, sim.var("_paddle_w")))
# capsula M forcada: multibola
place_ball(sim, 60, 120, 2, -8)
drop_cap(sim, 2)
check("capsula M multiplica a bola",
      sim.var("_balls_active") >= 2,
      "bolas=%d" % sim.var("_balls_active"))
# capsula L forcada + tiro laser quebra tijolo
drop_cap(sim, 3)
check("capsula L arma o laser", sim.var("_laser_on") == 1)
# estaciona as bolas longe e limpa a coluna do tiro
place_ball(sim, 8, 150, 0, -8)
for i in (1, 2):
    poke16(sim, "_ball_on", i, 0)
sim.poke("_balls_active", 1)
sim.poke("_paddle_x", 52)
broken0 = sim.var("_bricks_broken")
sim.press("M", 0.3)
for _ in range(8):
    sim.run(0.5)
    if sim.var("_bricks_broken") > broken0:
        break
check("tiro laser quebra tijolo",
      sim.var("_bricks_broken") > broken0,
      "quebrados %d->%d" % (broken0, sim.var("_bricks_broken")))
# fase limpa forcada: resta 1 tijolo e a bola o atinge
sim.poke("_bricks_left", 1)
lv0 = sim.var("_level")
place_ball(sim, 60, 66, 0, -8)   # sobe p/ a parede (linhas 0-5)
for _ in range(10):
    sim.run(0.5)
    if sim.var("_level") != lv0:
        break
check("limpar a fase avanca de fase",
      sim.var("_level") == lv0 + 1
      and sim.var("_ball_stuck") == 1
      and sim.var("_bricks_left") > 10,
      "fase %d->%d tijolos=%d" % (lv0, sim.var("_level"),
                                  sim.var("_bricks_left")))
# pausa com ENTER congela o relogio de quadros
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# perda de vida forcada: bola cai pelo fundo longe da raquete
sim.poke("_paddle_x", 4)
place_ball(sim, 110, 184, 0, 8)
lives0 = sim.var("_lives")
for _ in range(8):
    sim.run(0.5)
    if sim.var("_lives") < lives0:
        break
check("bola perdida custa uma vida e gruda de novo",
      sim.var("_lives") == lives0 - 1
      and sim.var("_ball_stuck") == 1
      and sim.var("_game_state") == 2,
      "vidas %d->%d" % (lives0, sim.var("_lives")))
# fim de jogo forcado: ultima vida, bola pelo fundo
sim.poke("_lives", 1)
sim.poke("_paddle_x", 4)
place_ball(sim, 110, 184, 0, 8)
for _ in range(10):
    sim.run(0.5)
    if sim.var("_game_state") == 3:
        break
check("ultima bola encerra o jogo", sim.var("_game_state") == 3,
      "state=%d" % sim.var("_game_state"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3)
sim.press("X", 0.4); sim.run(0.8)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9", 0.4); sim2.run(0.6)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_ball_stuck") == 1)
x0 = sim2.var("_paddle_x")
hold(sim2, "Y", 0.3)
check("joystick esquerda move raquete",
      sim2.var("_paddle_x") < x0,
      "x %d->%d" % (x0, sim2.var("_paddle_x")))
x1 = sim2.var("_paddle_x")
hold(sim2, "1", 0.3)
check("joystick direita move raquete",
      sim2.var("_paddle_x") > x1,
      "x %d->%d" % (x1, sim2.var("_paddle_x")))
sim2.press("9", 0.4); sim2.run(0.5)
check("fogo lanca a bola",
      sim2.var("_ball_stuck") == 0
      and var16(sim2, "_ball_vy", 0) < 0)
# joystick baixo (Q) nao quebra o jogo
hold(sim2, "Q", 0.4)
check("joystick baixo (Q) sem efeito colateral",
      sim2.var("_game_state") == 2)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
