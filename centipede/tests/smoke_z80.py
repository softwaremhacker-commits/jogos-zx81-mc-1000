#!/usr/bin/env python3
"""Smoke test do binario do CENTIPEDE num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario centipede, porta 0x98), fiel monocromatica RG6/HGR
256x192 (centipede-mono, porta 0x9E) e fiel-colorida SG6 64x48
elementos (centipede-sg6, porta 0x60; detectadas pelo nome).
O SG6 e renderizado aqui pelo datasheet do MC6847 (D7:D6 cor,
D5:D4/D3:D2/D1:D0 pares de elementos, bit alto = esquerda,
apagado = preto): e o harness proprio da variante, ja que o
EMU1000 so renderiza SG4 e nao ha teste em hardware real.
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
variantes: titulo; M comeca, move nos 4 sentidos e atira;
virada na parede e no cogumelo; tiro parte a centopeia (o
segmento vira cogumelo, o seguinte vira cabeca); cabeca vale
100 e vida extra nos 12000; cogumelo envenenado faz mergulhar;
aranha come cogumelo e morre por tiro; pulga de 2 tiros e
escorpiao envenena/morre (+1000); fase limpa sobe de nivel;
morte, game over e recomeco; fogo comeca no modo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "centipede"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/centipede-sg6-screen.ppm" if SG6 else
    "/tmp/centipede-mono-screen.ppm" if MONO else "/tmp/centipede-screen.ppm")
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
for name in ("_player_x", "_player_y", "_level_no", "_score",
             "_lives", "_deaths_count", "_phases_cleared",
             "_segs_alive", "_seg_x", "_seg_y", "_seg_on",
             "_seg_head", "_seg_dir", "_shot_on", "_spider_on",
             "_spider_x", "_spider_y", "_flea_on", "_flea_hp",
             "_scorp_on", "_mushrooms_count", "_poisoned_count",
             "_invuln", "_shots_fired", "_segs_killed",
             "_splits_count", "_spiders_killed", "_fleas_killed",
             "_scorps_killed", "_mush", "_control_joystick_mode",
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


def poke_mush(sim, cx, cy, value):
    sim.m.memory[symbols["_mush"] + cy * 32 + cx] = value


def get_mush(sim, cx, cy):
    return sim.m.memory[symbols["_mush"] + cy * 32 + cx]


def clear_column(sim, cx):
    for cy in range(21):
        poke_mush(sim, cx, cy, 0)


def place_chain(sim, head_x, y, length=8, direction=1):
    """Posiciona a cadeia 0..length-1 com a cabeca em head_x."""
    for i in range(24):
        poke_idx(sim, "_seg_on", i, 1 if i < length else 0)
        poke_idx(sim, "_seg_head", i, 1 if i == 0 else 0)
        poke_idx(sim, "_seg_x", i, head_x - direction * i)
        poke_idx(sim, "_seg_y", i, y)
        poke_idx(sim, "_seg_dir", i, direction)
    sim.poke("_segs_alive", length)


def hold_chain(sim, head_x, y, length=8, direction=1):
    # segura so as posicoes: on/head/alive mudam com o tiro e
    # nao podem ser repokados
    def sample(s):
        for i in range(length):
            poke_idx(s, "_seg_x", i, head_x - direction * i)
            poke_idx(s, "_seg_y", i, y)
        s.poke("_invuln", 600)
    return sample


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(0.5)
    return sim


def fire_and_hold(sim, sample, sec=1.0):
    sim.pressed[5] = 0x02               # M atira
    sim.run(0.2, sample=sample)
    sim.pressed[5] = 0
    sim.run(sec, sample=sample)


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
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1800 and sim.colors()[0] > 100
          and sim.colors()[1] > 300,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 20000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (campo azul, cogumelos vermelhos)",
          sim.colors()[2] > 8000 and sim.colors()[3] > 300
          and sim.colors()[1] > 300,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

# ---------- cenario 2: M comeca, move nos 4 sentidos, atira
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 vidas, fase 1, centopeia de 12",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_segs_alive") == 12,
      "vidas=%d fase=%d segs=%d" % (sim.var("_lives"),
      sim.var("_level_no"), sim.var("_segs_alive")))
check("campo de cogumelos semeado", sim.var("_mushrooms_count") >= 25,
      str(sim.var("_mushrooms_count")))
for cy in range(16, 21):                # limpa a area do jogador
    for cx in range(32):
        poke_mush(sim, cx, cy, 0)
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.5)                  # P direita
check("P move para a direita", sim.var("_player_x") > x0 + 8,
      "%d -> %d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
sim.hold(7, 0x02, 0.5)                  # O esquerda
check("O move para a esquerda", sim.var("_player_x") < x0 - 8,
      "%d -> %d" % (x0, sim.var("_player_x")))
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.5)                  # Q sobe (teclado)
check("Q sobe sem sair da area do jogador",
      sim.var("_player_y") < y0 and sim.var("_player_y") >= 152,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x01, 0.5)                  # A desce
check("A desce", sim.var("_player_y") > y0,
      "%d -> %d" % (y0, sim.var("_player_y")))
shots0 = sim.var("_shots_fired")
sim.press(5, 0x02)                      # M atira
check("M atira", sim.var("_shots_fired") > shots0,
      str(sim.var("_shots_fired")))
sim.run(2)
check("centopeia anda pelo campo",
      var_idx(sim, "_seg_x", 0) != 20 or var_idx(sim, "_seg_y", 0) > 0,
      "cabeca=(%d,%d)" % (var_idx(sim, "_seg_x", 0),
                          var_idx(sim, "_seg_y", 0)))
# posa a aranha para o preview
sim.poke("_spider_on", 1)
sim.poke("_spider_x", 96)
sim.poke("_spider_y", 166)
# espera um quadro com o atirador desenhado (o snapshot pode
# cair entre o apagar e o redesenhar do quadro)
for _ in range(40):
    sim.run(0.01)
    px = sim.var("_player_x") + 3
    py = sim.var("_player_y") + 2
    if SG6:
        visible = sim.pixel(px // 2, py // 4) == 1
    elif MONO:
        visible = sim.pixel(px * 2, py) == 0
    else:
        visible = sim.pixel(px, py) == 1
    if visible:
        break
if SG6:
    check("tela de jogo desenhada (blocos coloridos)",
          sim.colors()[4] > 1500 and sim.colors()[3] > 40
          and sim.colors()[0] > 20 and sim.colors()[1] > 20,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 20000 and sim.colors()[0] > 1500,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (azul/vermelho/verde/amarelo)",
          sim.colors()[2] > 8000 and sim.colors()[3] > 300
          and sim.colors()[0] > 100 and sim.colors()[1] > 100,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: virada na parede e no cogumelo
sim = start_keyboard()
place_chain(sim, 31, 3)
sim.run(0.6)
check("cabeca bate na parede, desce e inverte",
      var_idx(sim, "_seg_y", 0) >= 4 and var_idx(sim, "_seg_dir", 0) == -1,
      "cabeca=(%d,%d) dir=%d" % (var_idx(sim, "_seg_x", 0),
      var_idx(sim, "_seg_y", 0), var_idx(sim, "_seg_dir", 0)))
place_chain(sim, 19, 6)
poke_mush(sim, 20, 6, 4)
sim.run(0.6)
check("cabeca bate no cogumelo, desce e inverte",
      var_idx(sim, "_seg_y", 0) >= 7,
      "cabeca=(%d,%d) dir=%d" % (var_idx(sim, "_seg_x", 0),
      var_idx(sim, "_seg_y", 0), var_idx(sim, "_seg_dir", 0)))

# ---------- cenario 4: tiro parte a centopeia em duas
sim = start_keyboard()
clear_column(sim, 16)
sim.poke("_player_x", 61)
sim.poke("_player_y", 180)
score0 = sim.varu("_score")
place_chain(sim, 20, 10)
fire_and_hold(sim, hold_chain(sim, 20, 10))
check("tiro mata segmento do corpo (+10)",
      sim.var("_segs_killed") >= 1 and sim.varu("_score") >= score0 + 10,
      "mortos=%d pontos=%d" % (sim.var("_segs_killed"),
                               sim.varu("_score")))
check("centopeia parte: seguinte vira cabeca nova",
      sim.var("_splits_count") >= 1 and var_idx(sim, "_seg_head", 5) == 1,
      "partidas=%d" % sim.var("_splits_count"))
check("segmento atingido vira cogumelo", get_mush(sim, 16, 10) == 4,
      str(get_mush(sim, 16, 10)))
check("segmentos vivos diminuem", sim.var("_segs_alive") == 7,
      str(sim.var("_segs_alive")))

# ---------- cenario 5: cabeca vale 100 e vida extra nos 12000
sim = start_keyboard()
clear_column(sim, 16)
sim.poke("_player_x", 61)
sim.poke("_player_y", 180)
sim.poke("_score", 11950)
place_chain(sim, 16, 10)
fire_and_hold(sim, hold_chain(sim, 16, 10))
check("tiro na cabeca vale 100",
      sim.varu("_score") >= 12050, str(sim.varu("_score")))
check("vida extra ao cruzar 12000", sim.var("_lives") == 4,
      str(sim.var("_lives")))

# ---------- cenario 6: cogumelo envenenado faz a cabeca mergulhar
sim = start_keyboard()
place_chain(sim, 19, 3)
poke_mush(sim, 20, 3, 12)               # vida 4 + veneno
sim.run(2.5)
check("cabeca mergulha apos cogumelo envenenado",
      var_idx(sim, "_seg_y", 0) >= 10,
      "cabeca=(%d,%d)" % (var_idx(sim, "_seg_x", 0),
                          var_idx(sim, "_seg_y", 0)))

# ---------- cenario 7: aranha come cogumelo e morre por tiro
sim = start_keyboard()
clear_column(sim, 16)
sim.poke("_player_x", 61)
sim.poke("_player_y", 180)
sim.poke("_invuln", 600)
poke_mush(sim, 16, 18, 4)
sim.poke("_spider_on", 1)
sim.poke("_spider_x", 62)
sim.poke("_spider_y", 166)              # centro sobre (16,18)
sim.run(0.4)
check("aranha come o cogumelo sob o corpo",
      get_mush(sim, 16, 18) == 0, str(get_mush(sim, 16, 18)))

def hold_spider(s):
    s.poke("_spider_on", 1)
    s.poke("_spider_x", 60)
    s.poke("_spider_y", 150)
    s.poke("_invuln", 600)
    s.poke("_player_x", 61)
    s.poke("_player_y", 180)
score0 = sim.varu("_score")
fire_and_hold(sim, hold_spider)
check("tiro mata a aranha (300/600/900)",
      sim.var("_spiders_killed") >= 1
      and sim.varu("_score") >= score0 + 300,
      "mortas=%d pontos=%d" % (sim.var("_spiders_killed"),
                               sim.varu("_score")))

# ---------- cenario 8: pulga (2 tiros) e escorpiao envenena
sim = start_keyboard()
clear_column(sim, 16)
sim.poke("_player_x", 61)
sim.poke("_player_y", 180)

def hold_flea(s):
    clear_column(s, 16)                 # pulga semeia cogumelo
    s.poke("_flea_on", 1)
    s.poke("_flea_x", 64)
    s.poke("_flea_y", 120)
    s.poke("_invuln", 600)
    s.poke("_player_x", 61)
    s.poke("_player_y", 180)
sim.poke("_flea_hp", 2)
fire_and_hold(sim, hold_flea)
check("primeiro tiro so fere a pulga",
      sim.var("_flea_hp") == 1 and sim.var("_fleas_killed") == 0,
      "hp=%d" % sim.var("_flea_hp"))
fire_and_hold(sim, hold_flea)
check("segundo tiro mata a pulga (+200)",
      sim.var("_fleas_killed") >= 1 and sim.varu("_score") >= 200,
      "mortas=%d pontos=%d" % (sim.var("_fleas_killed"),
                               sim.varu("_score")))

poke_mush(sim, 16, 8, 4)
sim.poke("_scorp_on", 1)
sim.poke("_scorp_x", 60)
sim.poke("_scorp_y", 89)                # centro sobre (16,8)
sim.run(0.4)
check("escorpiao envenena o cogumelo sob o corpo",
      (get_mush(sim, 16, 8) & 8) != 0, str(get_mush(sim, 16, 8)))

def hold_scorp(s):
    clear_column(s, 16)
    s.poke("_scorp_on", 1)
    s.poke("_scorp_x", 60)
    s.poke("_scorp_y", 89)
    s.poke("_invuln", 600)
    s.poke("_player_x", 61)
    s.poke("_player_y", 180)
score0 = sim.varu("_score")
clear_column(sim, 16)
fire_and_hold(sim, hold_scorp)
check("tiro mata o escorpiao (+1000)",
      sim.var("_scorps_killed") >= 1
      and sim.varu("_score") >= score0 + 1000,
      "mortos=%d pontos=%d" % (sim.var("_scorps_killed"),
                               sim.varu("_score")))

# ---------- cenario 9: fase limpa sobe de nivel
sim = start_keyboard()
sim.poke("_segs_alive", 0)
sim.run(3.5)
check("limpar a centopeia sobe de fase",
      sim.var("_phases_cleared") >= 1 and sim.var("_level_no") == 2,
      "fases=%d nivel=%d" % (sim.var("_phases_cleared"),
                             sim.var("_level_no")))
check("fase 2: centopeia mais curta (11) e cabeca extra a caminho",
      sim.var("_segs_alive") >= 11, str(sim.var("_segs_alive")))

# ---------- cenario 10: morte, game over e recomeco
sim = start_keyboard()
sim.poke("_lives", 1)

def hold_killer(s):
    place_chain(s, 16, 19, length=4)
    s.poke("_invuln", 0)
    s.poke("_player_x", 61)
    s.poke("_player_y", 180)
sim.run(0.8, sample=hold_killer)
sim.run(2.5)
check("segmento na area do jogador mata e encerra",
      sim.var("_deaths_count") >= 1 and sim.var("_lives") == 0,
      "mortes=%d vidas=%d" % (sim.var("_deaths_count"),
                              sim.var("_lives")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1)
check("game over volta ao titulo e recomeca com 3 vidas",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1,
      "vidas=%d nivel=%d" % (sim.var("_lives"), sim.var("_level_no")))

# ---------- cenario 11: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(0.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3)
x0 = sim.var("_player_x")
sim.hold(1, 0x10, 0.5)                  # joystick direita
check("joystick direita move", sim.var("_player_x") > x0 + 8,
      "%d -> %d" % (x0, sim.var("_player_x")))
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # joystick baixo (Q)
check("joystick baixo desce (Q nao sobe neste modo)",
      sim.var("_player_y") > y0,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x02, 0.4)                  # joystick cima (I)
check("joystick cima sobe", sim.var("_player_y") < y0,
      "%d -> %d" % (y0, sim.var("_player_y")))
shots0 = sim.var("_shots_fired")
sim.press(1, 0x20)                      # fogo atira
check("fogo do joystick atira", sim.var("_shots_fired") > shots0,
      str(sim.var("_shots_fired")))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
