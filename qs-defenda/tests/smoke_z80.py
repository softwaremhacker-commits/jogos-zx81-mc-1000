#!/usr/bin/env python3
"""Smoke test do binario do QS DEFENDA num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario qs-defenda, porta 0x98), fiel monocromatica RG6/HGR
256x192 (qs-defenda-mono, porta 0x9E) e blocos SG6 64x48
elementos (qs-defenda-sg6, porta 0x60; detectadas pelo nome).
O SG6 e renderizado aqui pelo datasheet do MC6847 (D7:D6 cor,
D5:D4/D3:D2/D1:D0 pares de elementos, bit alto = esquerda,
apagado = preto): e o harness proprio da variante, ja que o
EMU1000 nao renderiza SG6 e nao ha teste em hardware real.
Variaveis do jogo sao lidas da memoria pelos enderecos do .map.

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

Cenarios, cada um numa maquina fresca, mesmo roteiro nas tres
variantes: titulo; M comeca (9 naves, onda 1), rolagem constante
sem thrust, Q/A sobe/desce, P thrust acelera e soltar volta a
base; missel dispara e abate (+100), no maximo 6 misseis do
defensor e 4 alienigenas, missel nao destroi missel; alienigena
atira e o que escapa reentra; onda limpa sobe; morte apaga a
tela e recomeca com uma nave a menos, mesma onda e placar;
colisao com a superficie mata; game over e recomeco; fogo
comeca no modo joystick (cima/baixo/direita thrust/fogo).
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "qs-defenda"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/qs-defenda-sg6-screen.ppm" if SG6 else
    "/tmp/qs-defenda-mono-screen.ppm" if MONO else "/tmp/qs-defenda-screen.ppm")
PREVIEW = ("preview-sg6.png" if SG6 else
           "preview-mono.png" if MONO else "preview.png")
PREVIEW_TITLE = ("preview-title-sg6.png" if SG6 else
                 "preview-title-mono.png" if MONO
                 else "preview-title.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_player_y", "_thrust_level", "_scroll_x",
             "_wave_no", "_score", "_lives", "_kills",
             "_deaths_count", "_waves_cleared", "_wave_kills",
             "_aliens_active", "_aliens_spawned", "_wave_quota",
             "_aliens_escaped", "_alien_active", "_alien_x",
             "_alien_y", "_bolt_active", "_bolt_x", "_bolt_y",
             "_abolt_active", "_abolt_x", "_abolt_y",
             "_shots_fired", "_shots_hit", "_alien_shots",
             "_game_state", "_spawn_timer",
             "_control_joystick_mode", "_ticks"):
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
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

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


def save_images(sim, ppm_path, png=None):
    if png is None:
        png = PREVIEW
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
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)




def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_idx(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value



def aliens_off(sim):
    for i in range(8):
        poke_idx(sim, "_alien_active", i, 0)
    for i in range(6):
        poke_idx(sim, "_bolt_active", i, 0)
    for i in range(4):
        poke_idx(sim, "_abolt_active", i, 0)
    sim.poke("_aliens_spawned", 0)
    sim.poke("_wave_quota", 99)
    sim.poke("_wave_kills", 0)
    sim.poke("_spawn_timer", 30000)


def place_alien(sim, idx, x, y):
    poke_idx(sim, "_alien_active", idx, 1)
    poke_idx(sim, "_alien_x", idx, x)
    poke_idx(sim, "_alien_y", idx, y)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.5)
    return sim


# ---------- cenario 1: titulo
sim = Sim()
sim.run(3)
check("video %s (porta 0x80=0x%02X)" % (
      "SG6 blocos" if SG6 else "RG6/HGR mono" if MONO else "CG6",
      0x60 if SG6 else 0x9E if MONO else 0x98),
      sim.video_mode == (0x60 if SG6 else 0x9E if MONO else 0x98),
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
check("titulo: estado 0, 9 naves",
      sim.var("_game_state") == 0 and sim.var("_lives") == 9)
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1500 and sim.colors()[1] > 200
          and sim.colors()[0] > 200,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 15000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[0] > 500
          and sim.colors()[1] > 200 and sim.colors()[3] > 200,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

# ---------- cenario 2: M comeca, rolagem, Q/A, thrust
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 9 naves, onda 1, cota 8, jogando",
      sim.var("_lives") == 9 and sim.var("_wave_no") == 1
      and sim.var("_wave_quota") == 8
      and sim.var("_game_state") == 1,
      "naves=%d onda=%d cota=%d" % (sim.var("_lives"),
      sim.var("_wave_no"), sim.var("_wave_quota")))
aliens_off(sim)
sim.poke("_player_y", 80)
sim.poke("_thrust_level", 0)
x0 = sim.var("_scroll_x")
sim.run(1.0)
check("rolagem constante mesmo sem thrust (nunca para)",
      sim.var("_scroll_x") > x0 + 10 and sim.var("_thrust_level") == 0,
      "%d -> %d" % (x0, sim.var("_scroll_x")))
base_rate = sim.var("_scroll_x") - x0
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # Q sobe (teclado)
check("Q sobe", sim.var("_player_y") < y0 - 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x01, 0.4)                  # A desce
check("A desce", sim.var("_player_y") > y0 + 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
sim.poke("_player_y", 80)
x0 = sim.var("_scroll_x")
sim.hold(0, 0x04, 1.2)                  # P: thrust
check("P thrust acelera o avanco",
      sim.var("_thrust_level") >= 2
      and sim.var("_scroll_x") - x0 > base_rate * 2,
      "thrust=%d avanco=%d base=%d" % (sim.var("_thrust_level"),
      sim.var("_scroll_x") - x0, base_rate))
sim.run(1.5)
check("soltar o thrust volta a velocidade base",
      sim.var("_thrust_level") == 0, str(sim.var("_thrust_level")))

# preview da tela de jogo com alienigena na tela
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_y", 80)
place_alien(sim, 0, 88, 72)
sim.run(0.5)
if SG6:
    check("tela de jogo desenhada (superficie em blocos)",
          sim.colors()[4] > 800 and sim.colors()[0] > 200
          and sim.colors()[1] > 50,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 15000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (azul/verde/amarelo)",
          sim.colors()[2] > 5000 and sim.colors()[0] > 500
          and sim.colors()[1] > 100,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: missel dispara, abate +100, teto de 6
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_y", 50)
place_alien(sim, 0, 70, 50)

def hold_alien(s):
    if s.var("_kills") == 0:
        place_alien(s, 0, 70, 50)
    s.poke("_player_y", 50)
max_bolts = [0]

def watch_bolts(s):
    hold_alien(s)
    n = sum(var_idx(s, "_bolt_active", i) for i in range(6))
    if n > max_bolts[0]:
        max_bolts[0] = n
sim.pressed[5] = 0x02                   # M: missel
sim.run(1.5, sample=watch_bolts)
sim.pressed[5] = 0
check("M dispara misseis", sim.var("_shots_fired") >= 1,
      "tiros=%d" % sim.var("_shots_fired"))
check("missel abate o alienigena (+100)",
      sim.var("_kills") >= 1 and sim.var("_shots_hit") >= 1
      and sim.varu("_score") >= 100 and sim.var("_wave_kills") >= 1,
      "abates=%d pontos=%d" % (sim.var("_kills"),
                               sim.varu("_score")))
check("no maximo 6 misseis do defensor na tela",
      max_bolts[0] <= 6, "max=%d" % max_bolts[0])

# ---------- cenario 4: alienigena atira (teto 4), escapa e reentra
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_y", 40)
place_alien(sim, 0, 90, 100)
max_abolts = [0]

def watch_abolts(s):
    place_alien(s, 0, 90, 100)
    s.poke("_player_y", 40)
    n = sum(var_idx(s, "_abolt_active", i) for i in range(4))
    if n > max_abolts[0]:
        max_abolts[0] = n
sim.run(8.0, sample=watch_abolts)
check("alienigena atira misseis",
      sim.var("_alien_shots") >= 1,
      "tiros alienigenas=%d" % sim.var("_alien_shots"))
check("no maximo 4 misseis alienigenas na tela",
      max_abolts[0] <= 4, "max=%d" % max_abolts[0])
aliens_off(sim)
sim.poke("_player_y", 40)
place_alien(sim, 0, -13, 100)
sim.run(1.0)
check("alienigena que escapa reentra pela direita",
      sim.var("_aliens_escaped") >= 1
      and var_idx(sim, "_alien_x", 0) > 50,
      "escaparam=%d x=%d" % (sim.var("_aliens_escaped"),
                             var_idx(sim, "_alien_x", 0)))

# ---------- cenario 5: missel nao destroi missel
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_y", 40)
poke_idx(sim, "_bolt_active", 0, 1)
poke_idx(sim, "_bolt_x", 0, 60)
poke_idx(sim, "_bolt_y", 0, 80)
poke_idx(sim, "_abolt_active", 0, 1)
poke_idx(sim, "_abolt_x", 0, 72)
poke_idx(sim, "_abolt_y", 0, 80)
sim.run(0.35)
check("missel do jogador cruza o alienigena sem destrui-lo",
      var_idx(sim, "_bolt_active", 0) == 1
      and var_idx(sim, "_abolt_active", 0) == 1
      and var_idx(sim, "_bolt_x", 0) > var_idx(sim, "_abolt_x", 0),
      "bolt x=%d abolt x=%d" % (var_idx(sim, "_bolt_x", 0),
                                var_idx(sim, "_abolt_x", 0)))

# ---------- cenario 6: onda cheia (ate 8) e onda limpa
sim = start_keyboard()
sim.poke("_wave_no", 6)
sim.poke("_aliens_spawned", 0)
sim.poke("_wave_quota", 99)
sim.poke("_wave_kills", 0)
sim.poke("_player_y", 40)
max_aliens = [0]

def feed_wave(s):
    s.poke("_spawn_timer", 0)
    s.poke("_player_y", 40)
    for i in range(4):
        poke_idx(s, "_abolt_active", i, 0)
    for i in range(8):
        if var_idx(s, "_alien_active", i):
            poke_idx(s, "_alien_y", i, 110)
    n = sum(var_idx(s, "_alien_active", i) for i in range(8))
    if n > max_aliens[0]:
        max_aliens[0] = n
sim.run(5.0, sample=feed_wave)
check("ondas cheias chegam a 8 alienigenas na tela",
      max_aliens[0] == 8, "max=%d" % max_aliens[0])

sim = start_keyboard()
aliens_off(sim)
sim.poke("_wave_kills", 8)
sim.poke("_wave_quota", 8)
sim.run(3.5)
check("limpar a onda sobe para a proxima (cota maior)",
      sim.var("_waves_cleared") >= 1 and sim.var("_wave_no") == 2
      and sim.var("_wave_quota") == 10,
      "ondas=%d nivel=%d cota=%d" % (sim.var("_waves_cleared"),
      sim.var("_wave_no"), sim.var("_wave_quota")))

# ---------- cenario 7: morte apaga a tela e recomeca limpo
sim = start_keyboard()
aliens_off(sim)
sim.poke("_score", 300)
sim.poke("_player_y", 60)

def hold_killer(s):
    if s.var("_deaths_count") == 0:
        place_alien(s, 0, 24, s.var("_player_y"))
sim.run(0.8, sample=hold_killer)
sim.run(6)
check("morte: uma nave a menos, mesma onda e placar, tela limpa",
      sim.var("_deaths_count") == 1 and sim.var("_lives") == 8
      and sim.var("_wave_no") == 1 and sim.varu("_score") == 300
      and sim.var("_game_state") == 1,
      "mortes=%d naves=%d pontos=%d" % (sim.var("_deaths_count"),
      sim.var("_lives"), sim.varu("_score")))

# ---------- cenario 8: superficie mata
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_y", 176)
sim.run(1.0)
check("bater na superficie planetaria derruba a nave",
      sim.var("_deaths_count") >= 1,
      "mortes=%d naves=%d" % (sim.var("_deaths_count"),
                              sim.var("_lives")))

# ---------- cenario 9: game over e recomeco
sim = start_keyboard()
aliens_off(sim)
sim.poke("_lives", 1)
sim.poke("_player_y", 60)
sim.run(0.8, sample=hold_killer)
sim.run(4)
check("perder a ultima nave encerra a partida",
      sim.var("_deaths_count") >= 1 and sim.var("_lives") == 0
      and sim.var("_game_state") == 2,
      "mortes=%d naves=%d estado=%d" % (sim.var("_deaths_count"),
                              sim.var("_lives"),
                              sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1)
check("game over volta ao titulo e recomeca com 9 naves",
      sim.var("_lives") == 9 and sim.var("_wave_no") == 1
      and sim.varu("_score") == 0,
      "naves=%d onda=%d pontos=%d" % (sim.var("_lives"),
      sim.var("_wave_no"), sim.varu("_score")))

# ---------- cenario 10: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(1.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 9)
aliens_off(sim)
sim.poke("_player_y", 80)
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # joystick baixo (Q)
check("joystick baixo desce (Q nao sobe neste modo)",
      sim.var("_player_y") > y0 + 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x02, 0.4)                  # joystick cima (I)
check("joystick cima sobe", sim.var("_player_y") < y0 - 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
sim.poke("_player_y", 80)
sim.poke("_thrust_level", 0)
sim.hold(1, 0x10, 1.0)                  # joystick direita = thrust
check("joystick direita e o thrust",
      sim.var("_thrust_level") >= 2,
      "thrust=%d" % sim.var("_thrust_level"))
shots0 = sim.var("_shots_fired")
sim.press(1, 0x20)                      # fogo do joystick atira
check("fogo do joystick dispara o missel",
      sim.var("_shots_fired") > shots0,
      "tiros=%d" % sim.var("_shots_fired"))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
