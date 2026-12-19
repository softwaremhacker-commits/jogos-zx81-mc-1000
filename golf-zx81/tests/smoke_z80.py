#!/usr/bin/env python3
"""Smoke test do binario do GOLF (ZX81) num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(golf-zx81, porta 0x98), fiel monocromatica RG6/HGR 256x192
(golf-zx81-mono, porta 0x9E) e blocos SG6 64x48 elementos
(golf-zx81-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map; o campo
empacotado a 3 bits por celula e decodificado aqui. A simulacao
do AY impoe a direcao do registrador 7 (comeca errado de
proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz completa: linha r pelo latch ~(1<<r),
colunas da matriz do MC-1000 (ENTER, espaco e DEL incluidos)
colunas da matriz do MC-1000 (ENTER, espaco, DEL, ponto)

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda, rodada de 2 jogadores e 9 buracos completa --
swing de treino (forca 0), J1 na agua com penalidade, J2 no
mato e na areia com alcance encurtado, putt no green e os dois
embocando buraco a buraco ate o placar final (11 x 11, par 36);
depois novo jogo de 1 jogador e 18 buracos, volta ao titulo e
joystick (fogo abre, direcoes ajustam direcao/forca, fogo
confirma e dispara). O jogador automatico le bola, buraco e
alcance da memoria e digita direcao pelo relogio com decimal e
forca 0-100 como um jogador humano. As previas saem do
framebuffer desse teste.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "golf-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/golf-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/golf-zx81-mono-screen.ppm" if MONO else
    "/tmp/golf-zx81-screen.ppm")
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
for name in ("_game_state", "_players", "_holes_total", "_hole",
             "_par", "_total_par", "_current", "_phase",
             "_dir_hund", "_power", "_ball_x", "_ball_y",
             "_strokes", "_total", "_done", "_pin_x", "_pin_y",
             "_shot_max", "_terrain_ball", "_last_event",
             "_winner", "_busy", "_course", "_control_joystick_mode",
             "_ticks", "__BSS_END_tail"):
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

    def press(self, ch, sec=0.5):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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



checks = []


def check(name, ok, detail=""):
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.15)


FW, FH = 30, 36


def terrain(sim, cx, cy):
    bit = (cy * FW + cx) * 3
    byte = bit >> 3
    addr = symbols["_course"] + byte
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return (v >> (bit & 7)) & 7


def find_cells(sim, t):
    return [(x, y) for y in range(FH) for x in range(FW)
            if terrain(sim, x, y) == t]


def ball(sim, p):
    return (sim.var_idx("_ball_x", p), sim.var_idx("_ball_y", p))


def shoot(sim, tx, ty, power_override=None):
    """Digita direcao (relogio, com decimal) e forca de verdade
    na matriz, mirando a celula (tx, ty), e espera a bola parar."""
    import math
    for _ in range(60):
        if sim.var("_busy") == 0:
            break
        sim.run(0.5)
    sim.run(0.4)
    cur = sim.var("_current")
    bx, by = ball(sim, cur)
    dx = tx * 16 + 8 - bx
    dy = ty * 16 + 8 - by
    dist = math.hypot(dx, dy)
    direction = int(round(math.degrees(math.atan2(dx, -dy)) / 0.3)) % 1200
    smax = sim.var("_shot_max")
    power = int(round(dist / smax * 100)) if smax else 100
    power = max(1, min(100, power))
    if power_override is not None:
        power = power_override
    if direction == 0:
        sim.type_text("0")
    else:
        sim.type_text("%d.%02d" % (direction // 100, direction % 100))
    sim.press("\n")
    sim.run(0.3)
    assert sim.var("_phase") == 1, "fase de forca nao abriu"
    assert sim.var("_dir_hund") == direction, (
        "direcao digitada %d != %d" % (sim.var("_dir_hund"), direction))
    sim.type_text(str(power))
    sim.press("\n")
    for _ in range(120):
        sim.run(0.25)
        if sim.var("_phase") != 2:
            break
    sim.run(0.4)
    return cur, direction, power


def sink(sim):
    px, py = sim.var("_pin_x"), sim.var("_pin_y")
    cur, d, p = shoot(sim, px, py)
    return cur, d, p


check("BSS abaixo de $4000", symbols["__BSS_END_tail"] < 0x4000,
      hex(symbols["__BSS_END_tail"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H")
sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# rodada de 2 jogadores, 9 buracos
sim.press("2")
sim.run(3.0)
check("rodada 2J 9 buracos abre",
      sim.var("_game_state") == 1 and sim.var("_players") == 2
      and sim.var("_holes_total") == 9 and sim.var("_hole") == 1
      and sim.var("_current") == 0 and sim.var("_phase") == 0,
      "strokes=%d event=%d cur=%d phase=%d" % (
          sim.var_idx("_strokes", 0), sim.var("_last_event"),
          sim.var("_current"), sim.var("_phase")))
counts = {t: len(find_cells(sim, t)) for t in range(7)}
check("campo completo (mato/pista/green/areia/agua/arvore/saida)",
      all(counts[t] > 0 for t in range(7)), str(counts))
check("buraco no green",
      terrain(sim, sim.var("_pin_x"), sim.var("_pin_y")) == 2)
sim.run(4.0)
save_images(sim, PPM, PREVIEW)
tee_shot_max = sim.var("_shot_max")
check("alcance da saida positivo", tee_shot_max > 200,
      str(tee_shot_max))

# swing de treino: forca 0 nao conta tacada
sim.type_text("12")
sim.press("\n")
sim.run(0.3)
sim.type_text("0")
sim.press("\n")
sim.run(0.6)
check("forca 0 e treino, sem tacada",
      sim.var_idx("_strokes", 0) == 0
      and sim.var("_last_event") == 5
      and sim.var("_current") == 0 and sim.var("_phase") == 0,
      "strokes=%d event=%d cur=%d phase=%d" % (
          sim.var_idx("_strokes", 0), sim.var("_last_event"),
          sim.var("_current"), sim.var("_phase")))

# J1 joga na agua: penalidade +1 e volta a saida
water = find_cells(sim, 4)
bx, by = ball(sim, 0)
water.sort(key=lambda c: (c[0] * 16 - bx) ** 2 + (c[1] * 16 - by) ** 2)
wx = wy = None
for cx, cy in water:
    clear = True
    for k in range(70, 101, 5):
        lx = int((bx + (cx * 16 + 8 - bx) * k / 100) // 16)
        ly = int((by + (cy * 16 + 8 - by) * k / 100) // 16)
        if terrain(sim, lx, ly) == 5:
            clear = False
    if clear:
        wx, wy = cx, cy
        break
assert wx is not None, "sem agua alcancavel sem arvore na rolagem"
shoot(sim, wx, wy)
check("agua penaliza e devolve a bola",
      sim.var("_last_event") == 1
      and sim.var_idx("_strokes", 0) == 2
      and ball(sim, 0) == (bx, by)
      and sim.var("_current") == 1,
      "strokes=%d event=%d" % (sim.var_idx("_strokes", 0),
                               sim.var("_last_event")))

# J2 no mato: alcance encurta; tacada cheia nao alcanca o green
rough = [(x, y) for (x, y) in find_cells(sim, 0) if y > 28]
rx, ry = rough[0]
sim.poke_idx("_ball_x", 1, rx * 16 + 8)
sim.poke_idx("_ball_y", 1, ry * 16 + 8)
sim.run(0.5)
check("mato encurta o alcance",
      sim.var("_terrain_ball") == 0
      and sim.var("_shot_max") < tee_shot_max * 3 // 4,
      "shot_max=%d tee=%d" % (sim.var("_shot_max"), tee_shot_max))
rough_max = sim.var("_shot_max")
shoot(sim, sim.var("_pin_x"), sim.var("_pin_y"), power_override=100)
check("tacada do mato anda mas nao emboca",
      sim.var_idx("_strokes", 1) == 1
      and sim.var_idx("_done", 1) == 0
      and sim.var("_current") == 0)

# J1 emboca de putt no green
gx = sim.var("_pin_x") + 3
gy = sim.var("_pin_y")
assert terrain(sim, gx, gy) == 2
sim.poke_idx("_ball_x", 0, gx * 16 + 8)
sim.poke_idx("_ball_y", 0, gy * 16 + 8)
sim.run(0.5)
cur, d, p = sink(sim)
check("J1 emboca o buraco 1",
      sim.var_idx("_done", 0) == 1
      and sim.var_idx("_strokes", 0) == 3
      and sim.var_idx("_total", 0) == 3
      and sim.var("_last_event") == 4
      and sim.var("_current") == 1,
      "dir=%d forca=%d" % (d, p))

# J2 na areia: alcance ainda menor
sand = find_cells(sim, 3)
sx, sy = sand[0]
sim.poke_idx("_ball_x", 1, sx * 16 + 8)
sim.poke_idx("_ball_y", 1, sy * 16 + 8)
sim.run(0.5)
check("areia encurta mais que o mato",
      sim.var("_terrain_ball") == 3
      and sim.var("_shot_max") < rough_max,
      "shot_max=%d mato=%d" % (sim.var("_shot_max"), rough_max))
shoot(sim, 15, 35, power_override=10)
check("tacada da areia conta e J2 segue (J1 ja embocou)",
      sim.var_idx("_strokes", 1) == 2
      and sim.var("_current") == 1
      and sim.var("_game_state") == 1)

# J2 no green: putt com o mesmo procedimento emboca
gx = sim.var("_pin_x") - 3
gy = sim.var("_pin_y")
assert terrain(sim, gx, gy) == 2
sim.poke_idx("_ball_x", 1, gx * 16 + 8)
sim.poke_idx("_ball_y", 1, gy * 16 + 8)
sim.run(0.5)
check("green usa alcance de putt",
      sim.var("_terrain_ball") == 2
      and sim.var("_shot_max") == 160,
      str(sim.var("_shot_max")))
cur, d, p = sink(sim)
check("putt emboca e fecha o buraco 1",
      sim.var_idx("_done", 1) == 1
      and sim.var_idx("_strokes", 1) == 3
      and sim.var("_game_state") == 4,
      "dir=%d forca=%d" % (d, p))

# buracos 2 a 9: joga ate os dois embocarem, rodada completa
expected = [3, 3]
for h in range(2, 10):
    sim.press("\n")
    sim.run(2.5)
    check("buraco %d abre" % h,
          sim.var("_game_state") == 1 and sim.var("_hole") == h
          and sim.var("_current") == 0)
    if h == 2:
        sim.run(4.0)
        save_images(sim, PPM, PREVIEW)
    shots = 0
    while sim.var("_game_state") == 1 and shots < 24:
        sink(sim)
        shots += 1
    expected[0] += sim.var_idx("_strokes", 0)
    expected[1] += sim.var_idx("_strokes", 1)
    expect_state = 5 if h == 9 else 4
    check("buraco %d completo" % h,
          sim.var_idx("_done", 0) == 1
          and sim.var_idx("_done", 1) == 1
          and sim.var("_game_state") == expect_state,
          "tacadas J1=%d J2=%d" % (sim.var_idx("_strokes", 0),
                                   sim.var_idx("_strokes", 1)))

check("placar final da rodada de 9",
      sim.var_idx("_total", 0) == expected[0]
      and sim.var_idx("_total", 1) == expected[1]
      and sim.var("_total_par") == 36
      and sim.var("_winner") == (0 if expected[0] == expected[1]
                                 else 1 if expected[0] < expected[1]
                                 else 2),
      "J1=%d J2=%d par=%d" % (sim.var_idx("_total", 0),
                              sim.var_idx("_total", 1),
                              sim.var("_total_par")))
sim.run(2.0)
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == expected[0]
      and sim.m.memory[0x0124] == expected[1],
      "%d %d" % (sim.m.memory[0x0123], sim.m.memory[0x0124]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# novo jogo de 18 buracos, 1 jogador, a partir do fim
sim.press("3")
sim.run(3.0)
check("novo jogo 1J 18 buracos",
      sim.var("_game_state") == 1 and sim.var("_players") == 1
      and sim.var("_holes_total") == 18 and sim.var("_hole") == 1
      and sim.var_idx("_total", 0) == 0)
shots = 0
while sim.var("_game_state") == 1 and shots < 12:
    sink(sim)
    shots += 1
check("1J emboca e vai ao entre-buracos",
      sim.var_idx("_done", 0) == 1
      and sim.var("_game_state") == 4)
sim.press("\n")
sim.run(4.0)
sim.press("T")
sim.run(2.0)
check("T volta ao titulo", sim.var("_game_state") == 0)

# joystick: fogo abre, direcoes ajustam, fogo confirma e tacada sai
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.25)                # fogo do joystick
sim.run(3.0)
for _ in range(60):
    if sim.var("_busy") == 0:
        break
    sim.run(0.5)
check("inicio por fogo (1J 9, joystick)",
      sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_players") == 1)
hold(sim, "Y", 0.6)                     # joystick esquerda
check("joystick gira a direcao",
      sim.var("_dir_hund") > 100,
      "dir=%d" % sim.var("_dir_hund"))
sim.press("9", sec=0.25)
sim.run(0.6)
check("fogo confirma a direcao", sim.var("_phase") == 1)
hold(sim, "Q", 0.6)                     # joystick desce: forca -
check("joystick baixa a forca",
      sim.var("_power") < 50, "forca=%d" % sim.var("_power"))
sim.press("9", sec=0.25)
for _ in range(80):
    sim.run(0.25)
    if sim.var("_phase") != 2:
        break
sim.run(0.5)
check("fogo dispara a tacada",
      sim.var_idx("_strokes", 0) >= 1
      and sim.var("_phase") == 0)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
