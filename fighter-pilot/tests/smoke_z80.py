#!/usr/bin/env python3
"""Smoke test do binario do FIGHTER PILOT num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(fighter-pilot, porta 0x98), fiel monocromatica RG6/HGR
256x192 (fighter-pilot-mono, porta 0x9E) e blocos SG6 64x48
elementos (fighter-pilot-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro: titulo, ajuda, pouso (modo 2) com potencia/banco/nariz/trem/flap/freio/stall, toque suave e rolagem ate parar, acidente sem trem, decolagem do circuito (modo 1), farol, e joystick (fogo comeca, manche, fogo avanca potencia e freia). Encontros exatos por poke.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fighter-pilot"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/fighter-pilot-sg6-screen.ppm" if SG6 else
    "/tmp/fighter-pilot-mono-screen.ppm" if MONO else
    "/tmp/fighter-pilot-screen.ppm")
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
for name in ("_game_state", "_mode", "_phase", "_score",
             "_hi_score", "_level", "_heading", "_speed",
             "_altitude", "_thrust", "_pitch", "_bank",
             "_vspeed", "_pos_x", "_pos_y", "_dist_target",
             "_lateral", "_gear", "_flaps", "_fuel",
             "_airborne", "_stall", "_brake_on", "_result",
             "_crash_reason", "_landing_pts", "_rem_x_cm",
             "_rem_y_cm", "_control_joystick_mode", "_ticks",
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

    def press(self, ch, sec=0.20):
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


def check(name, ok, detail=""):
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.15)


def set_pos(sim, x_m, y_m):
    sim.poke("_pos_x", x_m)
    sim.poke("_pos_y", y_m)
    sim.poke("_rem_x_cm", 0)
    sim.poke("_rem_y_cm", 0)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H")
sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(2.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# modo 2: pouso, comeca na aproximacao
sim.press("2", sec=0.5)
sim.run(2.0)
check("modo pouso na aproximacao", sim.var("_game_state") == 1
      and sim.var("_mode") == 2 and sim.var("_phase") == 2
      and sim.var("_airborne") == 1 and sim.var("_gear") == 1
      and 900 < sim.var("_altitude") < 1400
      and sim.var("_control_joystick_mode") == 0,
      "alt=%d vel=%d" % (sim.var("_altitude"), sim.var("_speed")))
save_images(sim, PPM, PREVIEW)

# potencia Q/A
t0 = sim.var("_thrust")
hold(sim, "Q", 0.5)
check("Q aumenta potencia", sim.var("_thrust") > t0 + 10,
      "pot=%d" % sim.var("_thrust"))
t1 = sim.var("_thrust")
hold(sim, "A", 1.2)
check("A reduz potencia", sim.var("_thrust") < t1 - 10,
      "pot=%d" % sim.var("_thrust"))

# banco O/P e rumo
hold(sim, "O", 1.2)
check("O banco a esquerda", sim.var("_bank") < -4,
      "banco=%d rumo=%d" % (sim.var("_bank"), sim.var("_heading")))
b0 = sim.var("_bank")
hold(sim, "P", 2.2)
check("P banco a direita", sim.var("_bank") > b0 + 12,
      "banco=%d rumo=%d" % (sim.var("_bank"), sim.var("_heading")))
sim.poke("_bank", 0)
sim.poke("_heading", 0)

# nariz I/K e razao de subida
sim.poke("_speed", 170)
sim.poke("_thrust", 60)
hold(sim, "I", 1.2)
check("I nariz sobe", sim.var("_pitch") > 2
      and sim.var("_vspeed") > 0,
      "nariz=%d vs=%d" % (sim.var("_pitch"), sim.var("_vspeed")))
hold(sim, "K", 1.6)
check("K nariz desce", sim.var("_pitch") < -2
      and sim.var("_vspeed") < 0,
      "nariz=%d vs=%d" % (sim.var("_pitch"), sim.var("_vspeed")))
sim.poke("_pitch", 0)

# trem G e flaps F
sim.poke("_altitude", 2000)
sim.poke("_pitch", 0)
sim.poke("_speed", 170)
sim.poke("_thrust", 60)
for _ in range(4):
    if sim.var("_gear") == 0:
        break
    sim.press("G", sec=0.8)
    sim.run(0.8)
check("G recolhe o trem", sim.var("_gear") == 0)
for _ in range(4):
    if sim.var("_gear") == 1:
        break
    sim.press("G", sec=0.8)
    sim.run(0.8)
check("G baixa o trem", sim.var("_gear") == 1)
f0 = sim.var("_flaps")
for _ in range(4):
    if sim.var("_flaps") != f0:
        break
    sim.press("F", sec=0.8)
    sim.run(0.8)
check("F avanca flaps", sim.var("_flaps") == (f0 + 1) % 3,
      "flap=%d" % sim.var("_flaps"))
sim.poke("_flaps", 1)

# stall com velocidade baixa
sim.poke("_speed", 80)
sim.poke("_altitude", 2000)
sim.poke("_pitch", 0)
sim.poke("_thrust", 20)
sim.run(0.8)
check("stall avisa e afunda", sim.var("_stall") == 1
      and sim.var("_vspeed") < 0,
      "vs=%d" % sim.var("_vspeed"))
sim.poke("_speed", 175)
sim.poke("_altitude", 2000)
sim.poke("_thrust", 55)
sim.poke("_pitch", 0)
sim.run(1.5)
check("sai do stall", sim.var("_stall") == 0)

# freio no ar nao atua; toque suave entra em rolagem
line, mask = KEY_POS["M"]
sim.pressed[line] = mask
sim.run(0.4)
check("freio no ar nao atua", sim.var("_brake_on") == 0)
sim.pressed[line] = 0
sim.run(0.2)
set_pos(sim, 10, -300)
sim.poke("_altitude", 6)
sim.poke("_pitch", -4)
sim.poke("_speed", 150)
sim.poke("_thrust", 25)
sim.poke("_heading", 0)
sim.poke("_bank", 0)
sim.poke("_gear", 1)
sim.poke("_flaps", 1)
sim.poke("_fuel", 50)
sim.run(2.5)
check("toque suave na pista", sim.var("_phase") == 3
      and sim.var("_airborne") == 0
      and sim.var("_landing_pts") >= 100,
      "toque=%d pontos=%d" % (sim.var("_landing_pts"),
                              sim.var("_score")))
check("placar espelhado", sim.m.memory[0x0123] ==
      min(255, sim.var("_score") // 10),
      str(sim.m.memory[0x0123]))

# freia ate parar: pouso cumprido, nivel sobe
sim.poke("_thrust", 0)
hold(sim, "M", 5.0)
sim.run(1.0)
check("pouso cumprido", sim.var("_game_state") == 3
      and sim.var("_result") == 1 and sim.var("_level") == 2
      and sim.var("_hi_score") > 0,
      "pontos=%d recorde=%d" % (sim.var("_score"),
                                sim.var("_hi_score")))
sim.press("M")
sim.run(2.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# acidente: toque sem trem
sim.press("2", sec=0.5)
sim.run(2.0)
set_pos(sim, 0, -200)
sim.poke("_altitude", 4)
sim.poke("_pitch", -6)
sim.poke("_speed", 150)
sim.poke("_heading", 0)
sim.poke("_bank", 0)
sim.poke("_gear", 0)
sim.run(2.0)
check("sem trem e acidente", sim.var("_game_state") == 3
      and sim.var("_result") == 0
      and sim.var("_crash_reason") == 1
      and sim.var("_level") == 1)
sim.press("M")
sim.run(2.0)
check("titulo de novo", sim.var("_game_state") == 0)

# modo 1: circuito, decolagem
sim.press("1", sec=0.5)
sim.run(2.0)
check("circuito na pista", sim.var("_game_state") == 1
      and sim.var("_mode") == 1 and sim.var("_phase") == 0
      and sim.var("_airborne") == 0 and sim.var("_speed") < 20)
hold(sim, "Q", 2.5)
check("potencia maxima", sim.var("_thrust") >= 90,
      "pot=%d" % sim.var("_thrust"))
for _ in range(24):
    if sim.var("_speed") > 140:
        break
    sim.run(1.0)
check("velocidade de decolagem", sim.var("_speed") > 140,
      "vel=%d y=%d" % (sim.var("_speed"), sim.var("_pos_y")))
for _ in range(5):
    if sim.var("_airborne") == 1:
        break
    hold(sim, "I", 0.8)
    sim.run(1.5)
check("decolou e pontuou", sim.var("_airborne") == 1
      and sim.var("_phase") == 1 and sim.var("_score") >= 100
      and sim.var("_altitude") > 20,
      "alt=%d pontos=%d" % (sim.var("_altitude"),
                            sim.var("_score")))

# farol contornado abre o retorno
set_pos(sim, 2700, 2700)
sim.poke("_altitude", 2000)
sim.poke("_speed", 180)
sim.poke("_pitch", 0)
sim.poke("_thrust", 60)
sim.poke("_heading", 0)
sim.poke("_bank", 0)
sim.run(1.5)
check("farol ok, voltar e pousar", sim.var("_phase") == 2
      and sim.var("_score") >= 300,
      "pontos=%d dist=%d" % (sim.var("_score"),
                             sim.var("_dist_target")))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca o circuito, manche pilota,
# fogo avanca a potencia e freia com potencia zero
sim = Sim()
sim.run(3.0)
sim.press("9")                          # fogo do joystick
sim.run(2.0)
check("inicio por fogo", sim.var("_game_state") == 1
      and sim.var("_mode") == 1
      and sim.var("_control_joystick_mode") == 1)
sim.press("9", sec=0.5)
sim.run(0.5)
check("fogo avanca potencia", sim.var("_thrust") == 25,
      "pot=%d" % sim.var("_thrust"))
hold(sim, "Y", 0.9)                     # joystick esquerda
check("manche banco a esquerda", sim.var("_bank") < -3,
      "banco=%d" % sim.var("_bank"))
hold(sim, "Q", 0.5)                     # manche para tras
check("manche tras nariz sobe", sim.var("_pitch") > 4,
      "nariz=%d" % sim.var("_pitch"))
for _ in range(8):
    if sim.var("_thrust") == 0:
        break
    sim.press("9", sec=0.8)
    sim.run(0.8)
check("fogo gira a potencia ate zero", sim.var("_thrust") == 0,
      "pot=%d" % sim.var("_thrust"))
sim.poke("_speed", 60)
sim.poke("_pitch", 0)
sim.poke("_bank", 0)
sim.poke("_airborne", 0)
sim.poke("_phase", 0)
sim.poke("_altitude", 0)
line, mask = KEY_POS["9"]
sim.pressed[line] = mask
sim.run(1.2)
check("fogo segurado freia no solo", sim.var("_brake_on") == 1
      and sim.var("_speed") <= 60,
      "vel=%d" % sim.var("_speed"))
sim.pressed[line] = 0
sim.run(0.3)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
