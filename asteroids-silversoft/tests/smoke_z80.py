#!/usr/bin/env python3
"""Smoke test do binario do ASTEROIDS (SILVERSOFT) num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Variaveis do jogo sao lidas da memoria pelos
enderecos do .map do build (-m).

A simulacao do AY impoe a direcao do registrador 7, comecando de
proposito com reg7=0xFF (IOA entrada, IOB saida): o latch de
linha (reg 14) so e aceito com IOA saida e a leitura da matriz
(reg 15) so devolve dados com IOB entrada. Se o jogo nao
reescrever o reg7 a cada varredura, nenhuma tecla aparece.

Matriz simulada (bits ativos em 0):
  Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
             1/joy-dir=10 9/fogo=20
  Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
  Y4 (0xEF): espaco=08

Uso: smoke_z80.py <binario> <ppm> <rg6|cg6> -- roda a mesma
bateria nas duas versoes (fiel RG6 e colorida CG6), mudando so
a porta de video esperada, a conferencia de pixels e os nomes
das previas.

Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): P/O giram, Q da impulso com
     inercia, M atira; A nao teleporta (sem hiperespaco).
  2. tiro parte grande em 2 medios (+25) e medio em 2
     pequenos (+50); pequeno e destruido (+100).
  3. nave alienigena aparece pelo temporizador, e abatida
     (+300) e colidir com ela custa uma vida.
  4. limpar o campo vira a fase 2 com asteroides novos.
  5. fogo do joystick comeca: gira, impulso, atira.
  6. colisao com asteroide com 1 vida -> fim -> titulo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "asteroids-silversoft-rg6"
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/asteroids-silversoft-screen.ppm"
MODE = sys.argv[3] if len(sys.argv) > 3 else "rg6"  # rg6 | cg6
RG6 = MODE == "rg6"

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_player_x", "_player_y", "_ship_fx",
             "_ship_fy", "_ship_vx", "_ship_vy", "_ship_angle",
             "_score", "_lives", "_fase", "_invuln",
             "_asteroids_alive", "_kills", "_splits",
             "_shots_fired", "_alien_kills", "_deaths",
             "_ast_fx", "_ast_fy", "_ast_on", "_ast_size",
             "_bul_on", "_alien_on", "_alien_fx", "_alien_fy",
             "_alien_vx", "_alien_timer", "_control_joystick_mode",
             "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038, bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
        self.m.pc = 0x0200
        self.m.sp = 0x3FFF
        self.ay_reg = 0
        self.ay_regs = [0] * 16
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
        self.keylatch = 0xFF
        self.video_mode = None
        self.pressed = {line: 0 for line in range(8)}
        self.reg7_writes = 0
        self.latches_seen = set()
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
            if reg == 7:
                self.reg7_writes += 1
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
                    self.latches_seen.add(value)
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

    def run(self, sec, sample=None):
        steps = int(sec * 368)
        for i in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()
            if sample is not None and i % 6 == 0:
                sample(self)

    def press(self, line, mask, sec=0.3):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.3)

    def hold(self, line, mask, sec):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def varu(self, name):
        addr = symbols[name]
        return self.m.memory[addr] | (self.m.memory[addr + 1] << 8)

    def poke(self, name, value):
        self.poke_at(name, 0, value)

    def poke_at(self, name, index, value):
        addr = symbols[name] + index * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_at(self, name, index):
        addr = symbols[name] + index * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke8_at(self, name, index, value):
        self.m.memory[symbols[name] + index] = value & 0xFF

    def colors(self):
        counts = [0, 0, 0, 0]
        for i in range(0x8000, 0x8000 + 6144):
            b = self.m.memory[i]
            for shift in (6, 4, 2, 0):
                counts[(b >> shift) & 3] += 1
        return counts

    def white_bits(self):
        return sum(bin(self.m.memory[i]).count("1")
                   for i in range(0x8000, 0x8000 + 6144))

    def pixel(self, x, y):
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png="preview.png"):
    if RG6:
        # pixel logico: 3 = branco, 0 = preto
        palette = [(0, 0, 0), (240, 240, 240), (240, 240, 240),
                   (240, 240, 240)]
    else:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220),
                   (220, 30, 30)]
    with open(ppm_path, "wb") as f:
        f.write(b"P6\n128 192\n255\n")
        for y in range(192):
            for x in range(128):
                f.write(bytes(palette[sim.pixel(x, y)]))
    try:
        from PIL import Image
    except ImportError:
        return False
    img = Image.new("RGB", (128, 192))
    img.putdata([palette[sim.pixel(x, y)]
                 for y in range(192) for x in range(128)])
    img = img.resize((512, 768), Image.NEAREST)
    img.save(png)
    return True





checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(0.5)
    return sim


def ast_count(sim, size=None):
    n = 0
    for i in range(14):
        if sim.m.memory[symbols["_ast_on"] + i]:
            if size is None or \
                    sim.m.memory[symbols["_ast_size"] + i] == size:
                n += 1
    return n


def clear_field(sim):
    for i in range(14):
        sim.poke8_at("_ast_on", i, 0)
    sim.poke("_asteroids_alive", 0)


def place_ast(sim, idx, size, x, y):
    sim.poke_at("_ast_fx", idx, x * 16)
    sim.poke_at("_ast_fy", idx, y * 16)
    sim.poke8_at("_ast_size", idx, size)
    sim.poke8_at("_ast_on", idx, 1)


def park_ship(sim):
    """Nave parada no centro, apontando p/ cima, invencivel."""
    sim.poke("_ship_fx", 64 * 16)
    sim.poke("_ship_fy", 120 * 16)
    sim.poke("_ship_vx", 0)
    sim.poke("_ship_vy", 0)
    sim.poke("_ship_angle", 0)
    sim.poke("_invuln", 600)


# ---------- cenario 1: titulo, M comeca, gira/impulso/tiro/hiper
sim = Sim()
sim.run(3)
check("video %s (porta 0x80=%s)" % (MODE.upper(),
      "0x9E" if RG6 else "0x98"),
      sim.video_mode == (0x9E if RG6 else 0x98),
      hex(sim.video_mode or 0))
check("reg7 configurado no titulo (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY", sim.direction_violations == 0,
      str(sim.direction_violations))
check("linhas varridas Y0/Y1/Y4/Y5/Y7",
      {0xFE, 0xFD, 0xEF, 0xDF, 0x7F} <= sim.latches_seen,
      str(sorted(hex(x) for x in sim.latches_seen)))
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x103] == 0xFF and mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9
      and mem[0x163] == 0x00 and mem[0x164] == 0x80
      and mem[0x165] == 0x00 and mem[0x166] == 0x82)
check("vetor IM1 aponta para a IRQ propria",
      mem[0x38] == 0xC3 and (mem[0x39] | (mem[0x3A] << 8)) != 0x003B,
      hex(mem[0x39] | (mem[0x3A] << 8)))
if RG6:
    check("titulo vetorial monocromatico (branco sobre preto)",
          300 < sim.white_bits() < 8000, str(sim.white_bits()))
else:
    check("titulo desenhado (ceu azul + verde/amarelo/vermelho)",
          sim.colors()[2] > 18000 and sim.colors()[0] > 100
          and sim.colors()[1] > 100 and sim.colors()[3] > 30,
          str(sim.colors()))
save_images(sim, "/tmp/asteroids-silversoft-title.ppm",
            "preview-title-%s.png" % MODE)
print("preview-title-%s.png atualizado" % MODE)

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(0.5)
check("M comeca no modo teclado: fase 1, 3 vidas, 3 asteroides",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 1 and sim.var("_fase") == 1
      and sim.var("_lives") == 3 and sim.varu("_score") == 0
      and ast_count(sim, 3) == 3,
      "fase=%d vidas=%d grandes=%d" % (sim.var("_fase"),
      sim.var("_lives"), ast_count(sim, 3)))
park_ship(sim)
sim.hold(0, 0x04, 0.8)                  # P gira p/ direita
ang = sim.var("_ship_angle")
check("P gira a nave p/ direita", 1 <= ang <= 8, "angulo=%d" % ang)
sim.hold(7, 0x02, 0.8)                  # O gira de volta
check("O gira a nave p/ esquerda",
      sim.var("_ship_angle") != ang,
      "angulo %d -> %d" % (ang, sim.var("_ship_angle")))
park_ship(sim)
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.8)                  # Q impulso (teclado)
vy = sim.var("_ship_vy")
check("Q da impulso p/ cima (velocidade e posicao)",
      vy < -8 and sim.var("_player_y") < y0 - 2,
      "vy=%d y %d -> %d" % (vy, y0, sim.var("_player_y")))
sim.run(0.8)                            # sem impulso: inercia
check("inercia: continua subindo sem impulso",
      sim.var("_ship_vy") < -4 and sim.var("_player_y") < y0 - 6,
      "vy=%d y=%d" % (sim.var("_ship_vy"), sim.var("_player_y")))
park_ship(sim)
shots0 = sim.var("_shots_fired")
sim.press(5, 0x02, 0.5)                 # M atira
check("M atira", sim.var("_shots_fired") > shots0,
      "tiros=%d" % sim.var("_shots_fired"))
park_ship(sim)
sim.press(1, 0x01, 0.5)                 # A: sem hiperespaco
check("A nao teleporta (sem hiperespaco neste titulo)",
      abs(sim.var("_player_x") - 64) <= 1
      and abs(sim.var("_player_y") - 120) <= 1,
      "pos=(%d,%d)" % (sim.var("_player_x"), sim.var("_player_y")))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# previa de jogo: campo, tiro e nave alienigena em cena
sim = start_keyboard()
park_ship(sim)
sim.poke("_invuln", 600)
sim.poke8_at("_alien_on", 0, 1)
sim.poke("_alien_fx", 30 * 16)
sim.poke("_alien_fy", 60 * 16)
sim.poke("_alien_vx", 22)
sim.press(5, 0x02, 0.3)                 # M atira
best = (-1, None)
for _ in range(60):
    sim.run(0.02)
    snap = bytes(sim.m.memory[0x8000:0x8000 + 6144])
    if RG6:
        score_frame = sum(bin(b).count("1") for b in snap)
    else:
        score_frame = sum(1 for b in snap for sh in (6, 4, 2, 0)
                          if ((b >> sh) & 3) != 2)
    if score_frame > best[0]:
        best = (score_frame, snap)


class Snap:
    def pixel(self, x, y):
        b = best[1][y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


save_images(Snap(), PPM, "preview-%s.png" % MODE)
print("preview-%s.png atualizado (pixels=%d)" %
      (MODE, best[0]))

# ---------- cenario 2: tiro parte o grande em 2 medios
sim2 = start_keyboard()
park_ship(sim2)
clear_field(sim2)
place_ast(sim2, 0, 3, 64, 88)           # grande na mira, acima
sim2.poke("_asteroids_alive", 1)
sim2.press(5, 0x02, 0.25)               # M atira p/ cima
sim2.run(1.2)
check("grande partido em 2 medios: +25 pontos",
      sim2.var("_splits") >= 1 and ast_count(sim2, 2) == 2
      and sim2.varu("_score") >= 25,
      "partidas=%d medios=%d pontos=%d" % (sim2.var("_splits"),
      ast_count(sim2, 2), sim2.varu("_score")))

# medio parte em 2 pequenos; pequeno e destruido
park_ship(sim2)
clear_field(sim2)
place_ast(sim2, 0, 2, 64, 92)
sim2.poke("_asteroids_alive", 1)
score0 = sim2.varu("_score")
sim2.press(5, 0x02, 0.25)
sim2.run(1.2)
check("medio partido em 2 pequenos: +50 pontos",
      ast_count(sim2, 1) == 2 and sim2.varu("_score") >= score0 + 50,
      "pequenos=%d pontos=%d" % (ast_count(sim2, 1),
      sim2.varu("_score")))
park_ship(sim2)
clear_field(sim2)
place_ast(sim2, 0, 1, 64, 100)
place_ast(sim2, 1, 3, 16, 40)           # campo nao fica vazio
sim2.poke("_asteroids_alive", 2)
score0 = sim2.varu("_score")
sim2.press(5, 0x02, 0.25)
sim2.run(1.2)
check("pequeno destruido sem partir: +100 pontos",
      ast_count(sim2, 1) == 0 and sim2.varu("_score") >= score0 + 100,
      "pequenos=%d pontos=%d" % (ast_count(sim2, 1),
      sim2.varu("_score")))

# ---------- cenario 3: nave alienigena aparece e e abatida
sim3 = start_keyboard()
park_ship(sim3)
clear_field(sim3)
place_ast(sim3, 0, 3, 16, 40)           # campo nao fica vazio
sim3.poke("_asteroids_alive", 1)
sim3.poke("_alien_timer", 1)
sim3.run(0.6)
check("nave alienigena aparece pelo temporizador",
      sim3.m.memory[symbols["_alien_on"]] == 1)
sim3.poke("_alien_fx", 64 * 16)         # poe a alienigena na mira
sim3.poke("_alien_fy", 88 * 16)
sim3.poke("_alien_vx", 0)
park_ship(sim3)
sim3.press(5, 0x02, 0.25)               # M atira
sim3.run(1.2)
check("nave alienigena abatida: +300 pontos",
      sim3.var("_alien_kills") >= 1 and sim3.varu("_score") >= 300,
      "alienigenas=%d pontos=%d" % (sim3.var("_alien_kills"),
      sim3.varu("_score")))

park_ship(sim3)
sim3.poke("_invuln", 0)
sim3.poke8_at("_alien_on", 0, 1)
sim3.poke("_alien_fx", 64 * 16)         # alienigena sobre a nave
sim3.poke("_alien_fy", 120 * 16)
sim3.poke("_alien_vx", 0)
lives0 = sim3.var("_lives")
sim3.run(6)
check("colidir com a nave alienigena custa uma vida",
      sim3.var("_lives") == lives0 - 1 and sim3.var("_deaths") >= 1,
      "vidas %d -> %d mortes=%d" % (lives0, sim3.var("_lives"),
      sim3.var("_deaths")))

# ---------- cenario 4: limpar o campo vira a fase
sim4 = start_keyboard()
park_ship(sim4)
clear_field(sim4)
place_ast(sim4, 0, 1, 64, 92)           # ultimo pequeno na mira
sim4.poke("_asteroids_alive", 1)
sim4.press(5, 0x02, 0.25)
sim4.run(2)
check("campo limpo vira a fase 2 com asteroides novos",
      sim4.var("_fase") == 2 and ast_count(sim4, 3) == 4
      and sim4.varu("_score") >= 100,
      "fase=%d grandes=%d pontos=%d" % (sim4.var("_fase"),
      ast_count(sim4, 3), sim4.varu("_score")))

# ---------- cenario 5: fogo do joystick comeca (modo joystick)
sim5 = Sim()
sim5.run(3)
sim5.press(1, 0x20)                     # fogo / tecla 9
sim5.run(0.5)
check("fogo comeca no modo joystick",
      sim5.var("_control_joystick_mode") == 1
      and sim5.var("_game_state") == 1 and sim5.var("_lives") == 3)
park_ship(sim5)
sim5.hold(1, 0x10, 0.8)                 # joystick direita gira
check("joystick direita gira a nave",
      1 <= sim5.var("_ship_angle") <= 8,
      "angulo=%d" % sim5.var("_ship_angle"))
park_ship(sim5)
sim5.hold(1, 0x02, 0.8)                 # joystick cima = impulso
check("joystick cima da impulso",
      sim5.var("_ship_vy") < -8, "vy=%d" % sim5.var("_ship_vy"))
park_ship(sim5)
shots0 = sim5.var("_shots_fired")
sim5.press(1, 0x20, 0.5)                # fogo atira
check("botao do joystick atira",
      sim5.var("_shots_fired") > shots0,
      "tiros=%d" % sim5.var("_shots_fired"))
park_ship(sim5)
sim5.press(1, 0x04, 0.5)                # joystick baixo: sem funcao
check("joystick baixo nao teleporta (sem hiperespaco)",
      abs(sim5.var("_player_x") - 64) <= 1
      and abs(sim5.var("_player_y") - 120) <= 1,
      "pos=(%d,%d)" % (sim5.var("_player_x"), sim5.var("_player_y")))
check("nao travou (halted=False)", not sim5.m.halted)

# ---------- cenario 6: colisao mata, fim de jogo, volta ao titulo
sim6 = start_keyboard()
sim6.poke("_lives", 1)
park_ship(sim6)
sim6.poke("_invuln", 0)
clear_field(sim6)
place_ast(sim6, 0, 3, 64, 120)          # asteroide sobre a nave
sim6.poke("_asteroids_alive", 1)
sim6.run(8)
check("colisao com 1 vida: fim de jogo",
      sim6.var("_lives") == 0 and sim6.var("_game_state") == 2
      and sim6.var("_deaths") >= 1,
      "vidas=%d estado=%d mortes=%d" % (sim6.var("_lives"),
      sim6.var("_game_state"), sim6.var("_deaths")))
sim6.press(5, 0x02, 0.8)                # M volta ao titulo
sim6.run(1)
check("fogo/M volta ao titulo", sim6.var("_game_state") == 0,
      "estado=%d" % sim6.var("_game_state"))

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
