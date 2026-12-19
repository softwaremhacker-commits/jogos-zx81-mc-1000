#!/usr/bin/env python3
"""Smoke test do binario do ROCKET MAN num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(rocket-man, porta 0x98), fiel monocromatica RG6/HGR
256x192 (rocket-man-mono, porta 0x9E) e blocos SG6 64x48
elementos (rocket-man-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado (M), andar, subir
escada, lata valendo 100 e reabastecendo, ligar o foguete
com M, voar e pousar, diamante valendo 1000, Bubloid pegando,
splash na agua sem combustivel, fase completa com vida extra
aos 10000, fase 4 do abutre, game over e recomeço; em maquina
fresca, inicio por fogo (joystick) andando, voando com fogo e
descendo. Posicoes sao forcadas por poke onde o roteiro
precisa de um encontro exato (lata, diamante, Bubloid).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "rocket-man"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/rocket-man-sg6-screen.ppm" if SG6 else
    "/tmp/rocket-man-mono-screen.ppm" if MONO else
    "/tmp/rocket-man-screen.ppm")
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
for name in ("_game_state", "_player_x", "_player_y", "_bub_x",
             "_bub_y", "_score", "_hi_score", "_lives", "_level",
             "_fuel", "_diamonds", "_flying", "_climbing",
             "_deaths", "_extra_lives", "_msg_kind",
             "_invuln_timer", "_bub_type", "_can_x", "_standing",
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


def hold_until(sim, ch, cond, timeout=6.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    t = 0.0
    while t < timeout and not cond(sim):
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] = 0
    sim.run(0.15)
    return cond(sim)


def tap_fire(sim):
    sim.press("M", sec=0.12)


# BSS abaixo de $4000 (limite 16 KB)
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
sim.run(3.0)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(3.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# inicio por teclado
sim.press("M")
sim.run(3.0)
check("inicio fase 1", sim.var("_game_state") == 1
      and sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_fuel") == 25
      and sim.var("_control_joystick_mode") == 0,
      "x=%d y=%d" % (sim.var("_player_x"), sim.var("_player_y")))
x0 = sim.var("_player_x")
hold(sim, "O", 0.4)
check("anda para a esquerda", sim.var("_player_x") < x0 - 8,
      "x=%d" % sim.var("_player_x"))
hold(sim, "P", 0.4)
check("anda para a direita", sim.var("_player_x") > x0 - 8,
      "x=%d" % sim.var("_player_x"))
save_images(sim, PPM, PREVIEW)

# escada da fase 1 entre as fileiras 4 e 3 fica em x=100
hold_until(sim, "O", lambda s: s.var("_player_x") <= 99)
hold_until(sim, "Q", lambda s: s.var("_player_y") <= 120)
check("sobe escada", sim.var("_player_y") == 120
      and sim.var("_climbing") == 0,
      "y=%d" % sim.var("_player_y"))
hold_until(sim, "A", lambda s: s.var("_player_y") >= 148)
check("desce escada", sim.var("_player_y") == 148,
      "y=%d" % sim.var("_player_y"))

# lata: forca posicao sobre a lata da fileira 3 (y=132)
can3 = sim.var_idx("_can_x", 3)
sim.poke("_player_x", can3)
sim.poke("_player_y", 120)
sim.poke("_standing", 3)
sim.poke("_invuln_timer", 300)
sim.run(0.5)
check("lata vale 100 e reabastece", sim.var("_score") == 100
      and sim.var("_fuel") == 55,
      "pontos=%d comb=%d" % (sim.var("_score"), sim.var("_fuel")))
check("placar espelhado", sim.m.memory[0x0123] == 10)
sim.run(2.5)   # redesenho apos a coleta

# foguete: liga com M, voa para a esquerda e pousa
tap_fire(sim)
check("foguete liga", sim.var("_flying") == 1)
hold(sim, "O", 0.5)
check("voa para a esquerda", sim.var("_player_x") < can3 - 10
      and sim.var("_fuel") < 55,
      "x=%d comb=%d" % (sim.var("_player_x"), sim.var("_fuel")))
hold_until(sim, "A",
           lambda s: s.var("_flying") == 0, timeout=4.0)
check("pousa desligando o voo", sim.var("_flying") == 0
      and sim.var("_game_state") == 1)

# diamante do saliente do meio (fileira 2, y=104)
sim.poke("_player_x", 9)
sim.poke("_player_y", 92)
sim.poke("_standing", 11)
sim.poke("_invuln_timer", 300)
sim.run(0.5)
check("diamante vale 1000", sim.var("_diamonds") == 1
      and sim.var("_score") == 1100,
      "pontos=%d" % sim.var("_score"))
sim.run(2.5)

# Bubloid pega (sem invulnerabilidade)
sim.poke("_invuln_timer", 0)
sim.poke("_bub_x", sim.var("_player_x"))
sim.poke("_bub_y", sim.var("_player_y"))
sim.run(2.2)
check("bubloid pega", sim.var("_deaths") == 1
      and sim.var("_lives") == 2 and sim.var("_msg_kind") == 2,
      "vidas=%d mortes=%d msg=%d estado=%d" % (
          sim.var("_lives"), sim.var("_deaths"),
          sim.var("_msg_kind"), sim.var("_game_state")))
sim.run(4.0)
check("renasce apos bubloid", sim.var("_game_state") == 1)

# splash: sem combustivel sobre a agua
sim.poke("_fuel", 0)
sim.poke("_player_x", 34)
sim.poke("_player_y", 150)
sim.poke("_standing", -1)
sim.poke("_invuln_timer", 300)
sim.run(2.0)
check("splash na agua", sim.var("_deaths") == 2
      and sim.var("_lives") == 1 and sim.var("_msg_kind") == 1)
sim.run(4.0)
check("renasce apos splash", sim.var("_game_state") == 1
      and sim.var("_fuel") >= 30)

# fase completa com vida extra: 2 diamantes restantes e
# placar encostando nos 10000
sim.poke("_score", 8200)
sim.poke("_player_x", 9)
sim.poke("_player_y", 36)
sim.poke("_standing", 10)
sim.poke("_invuln_timer", 600)
sim.run(0.6)
check("segundo diamante", sim.var("_diamonds") == 2)
sim.run(2.5)
sim.poke("_player_x", 9)
sim.poke("_player_y", 148)
sim.poke("_standing", 12)
sim.poke("_invuln_timer", 600)
sim.run(3.2)
check("fase completa com vida extra",
      sim.var("_game_state") == 4 and sim.var("_msg_kind") == 4
      and sim.var("_extra_lives") == 1
      and sim.var("_lives") == 2,
      "vidas=%d mortes=%d msg=%d estado=%d extra=%d" % (
          sim.var("_lives"), sim.var("_deaths"),
          sim.var("_msg_kind"), sim.var("_game_state"),
          sim.var("_extra_lives")))
sim.run(5.0)
check("avanca para a fase 2", sim.var("_game_state") == 1
      and sim.var("_level") == 2 and sim.var("_diamonds") == 0
      and sim.var("_bub_type") == 1)

# fase 4: abutre e pernas de carneiro (mesma mecanica)
sim.poke("_level", 3)
sim.poke("_diamonds", 2)
sim.poke("_player_x", 9)
sim.poke("_player_y", 36)
sim.poke("_standing", 10)
sim.poke("_invuln_timer", 600)
sim.run(8.0)
check("fase 4 do abutre", sim.var("_game_state") == 1
      and sim.var("_level") == 4 and sim.var("_bub_type") == 0)
can0 = sim.var_idx("_can_x", 0)
sim.poke("_player_x", can0)
sim.poke("_player_y", 36)
sim.poke("_standing", 0)
sim.poke("_invuln_timer", 300)
fuel_before = sim.var("_fuel")
sim.run(0.5)
check("perna de carneiro reabastece",
      sim.var("_fuel") > fuel_before)

# game over: ultima vida no Bubloid
sim.poke("_lives", 0)
sim.poke("_invuln_timer", 0)
sim.poke("_bub_x", sim.var("_player_x"))
sim.poke("_bub_y", sim.var("_player_y"))
sim.run(1.5)
sim.run(4.0)
check("game over", sim.var("_game_state") == 3
      and sim.var("_hi_score") >= 10200,
      "recorde=%d" % sim.var("_hi_score"))
sim.run(2.5)
sim.press("M")
sim.run(3.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, direcoes andam, fogo voa
sim = Sim()
sim.run(3.0)
sim.press("9")                          # fogo do joystick
sim.run(3.0)
check("inicio por fogo", sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1)
x0 = sim.var("_player_x")
hold(sim, "Y", 0.4)                     # joystick esquerda
check("joystick anda", sim.var("_player_x") < x0 - 8,
      "x=%d" % sim.var("_player_x"))
sim.press("9", sec=0.12)                # fogo liga o foguete
check("fogo liga o foguete", sim.var("_flying") == 1)
hold(sim, "I", 0.4)                     # joystick sobe
check("joystick sobe voando", sim.var("_player_y") < 140,
      "y=%d" % sim.var("_player_y"))
hold_until(sim, "Q",                    # joystick desce
           lambda s: s.var("_flying") == 0, timeout=4.0)
check("joystick pousa", sim.var("_flying") == 0
      and sim.var("_game_state") == 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
