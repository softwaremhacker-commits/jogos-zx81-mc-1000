#!/usr/bin/env python3
"""Smoke test do binario do CROAKA-CRAWLA num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario croaka-crawla, porta 0x98), fiel monocromatica RG6/HGR
256x192 (croaka-crawla-mono, porta 0x9E) e blocos SG6 64x48
elementos (croaka-crawla-sg6, porta 0x60; detectadas pelo nome).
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
variantes: titulo e escolha de velocidade 1-100 com O/P; M
comeca e o sapo pula com O/P/Q; faixa nova pontua; veiculo
atropela; cair no rio mata e tronco carrega; dorso do
crocodilo seguro e cabeca mata; tartaruga mergulhada nao
sustenta; lateral mata; vaga pontua, cerca mata, mosca vale
200; fechar as 5 vagas sobe de fase; vida extra aos 5000;
game over e recomeco; fogo comeca no modo joystick e pula.
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "croaka-crawla"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/croaka-crawla-sg6-screen.ppm" if SG6 else
    "/tmp/croaka-crawla-mono-screen.ppm" if MONO else "/tmp/croaka-crawla-screen.ppm")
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
for name in ("_frog_x", "_frog_lane", "_level_no",
             "_speed_sel", "_score", "_lives", "_homes_filled",
             "_deaths_count", "_phases_cleared", "_hops",
             "_bonus_eaten", "_last_death_cause", "_bonus_home",
             "_game_state", "_homes", "_lane_offset",
             "_frame_no", "_max_lane",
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


# faixas: 0 vagas, 1-5 rio, 6 grama, 7-11 estrada, 12 partida
LANES = {1: (34, 30), 2: (24, 28), 3: (26, 24), 4: (30, 34),
         5: (16, 26), 7: (14, 26), 8: (20, 34), 9: (12, 22),
         10: (14, 28), 11: (20, 36)}


def objects(sim, lane):
    length, gap = LANES[lane]
    period = length + gap
    off = sim.var("_lane_offset")  # placeholder, replaced below
    addr = symbols["_lane_offset"] + lane * 2
    off = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    if off & 0x8000:
        off -= 0x10000
    return [(off + k * period - period, k + 1) for k in range(-1, 4)]


def place(sim, lane, x):
    sim.poke("_frog_lane", lane)
    sim.poke("_frog_x", x)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.0)
    return sim


# ---------- cenario 1: titulo e velocidade 1-100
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
check("titulo: estado 0, velocidade 50, sapo na partida",
      sim.var("_game_state") == 0 and sim.var("_speed_sel") == 50
      and sim.var("_frog_lane") == 12)
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1500 and sim.colors()[1] > 100
          and sim.colors()[2] > 30 and sim.colors()[3] > 30,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 15000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 2000 and sim.colors()[0] > 1000
          and sim.colors()[1] > 200 and sim.colors()[3] > 500,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
sim.press(0, 0x04)                      # P: +1 (mais lenta)
check("P no titulo aumenta a velocidade numerica (mais lenta)",
      sim.var("_speed_sel") == 51, str(sim.var("_speed_sel")))
sim.press(7, 0x02)                      # O: -1 (mais rapida)
check("O no titulo diminui o numero (mais rapida)",
      sim.var("_speed_sel") == 50, str(sim.var("_speed_sel")))
sim.hold(0, 0x04, 2.0)                  # segurar P repete
check("segurar P repete a escolha de velocidade",
      sim.var("_speed_sel") > 55, str(sim.var("_speed_sel")))
sim.run(0.5)

# ---------- cenario 2: M comeca, sapo pula com O/P
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 vidas, fase 1, jogando, sapo na faixa 12",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_game_state") == 1
      and sim.var("_frog_lane") == 12,
      "vidas=%d fase=%d faixa=%d" % (sim.var("_lives"),
      sim.var("_level_no"), sim.var("_frog_lane")))
x0 = sim.var("_frog_x")
sim.press(0, 0x04)                      # P direita
check("P pula para a direita",
      sim.var("_frog_x") == x0 + 8 and sim.var("_hops") >= 1,
      "%d -> %d" % (x0, sim.var("_frog_x")))
sim.press(7, 0x02)                      # O esquerda
check("O pula de volta para a esquerda",
      sim.var("_frog_x") == x0, str(sim.var("_frog_x")))

# preview da tela de jogo (sapo na grama do meio)
sim = start_keyboard()
place(sim, 6, 59)
sim.run(0.5)
if SG6:
    check("tela de jogo desenhada (blocos sobre preto)",
          sim.colors()[4] > 2000 and sim.colors()[3] > 200
          and sim.colors()[0] > 100 and sim.colors()[1] > 100
          and sim.colors()[2] > 50,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 10000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (rio azul, estrada vermelha)",
          sim.colors()[2] > 2000 and sim.colors()[3] > 2000
          and sim.colors()[0] > 1000 and sim.colors()[1] > 200,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: pulo para faixa nova pontua
sim = start_keyboard()
place(sim, 6, 59)
sim.poke("_max_lane", 12)
sim.press(1, 0x04)                      # Q sobe p/ faixa 5
check("Q pula para cima e faixa nova pontua",
      sim.var("_frog_lane") <= 5 and sim.varu("_score") >= 70,
      "faixa=%d pontos=%d" % (sim.var("_frog_lane"),
                              sim.varu("_score")))

# ---------- cenario 4: veiculo atropela
sim = start_keyboard()
ox = [o for o, k in objects(sim, 9) if 10 < o < 100][0]
place(sim, 9, ox + 1)
sim.run(4.0)
check("veiculo atropela e custa uma vida",
      sim.var("_lives") == 2 and sim.var("_deaths_count") == 1
      and sim.var("_last_death_cause") == 1
      and sim.var("_frog_lane") == 12,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))

# ---------- cenario 5: cair no rio mata; tronco carrega
sim = start_keyboard()
objs = objects(sim, 1)
gap_x = None
for ox, k in objs:
    cand = ox + 34 + 6                 # centro no vao apos o tronco
    if 10 < cand < 110:
        gap_x = cand - 5
        break
place(sim, 1, gap_x)
sim.run(4.0)
check("cair no rio custa uma vida",
      sim.var("_lives") == 2 and sim.var("_last_death_cause") == 2,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))
sim = start_keyboard()
ox = [o for o, k in objects(sim, 1) if -20 < o < 60][0]
place(sim, 1, max(ox + 4, 2))
x0 = sim.var("_frog_x")
sim.run(1.4)
check("tronco carrega o sapo rio abaixo sem matar",
      sim.var("_lives") == 3 and sim.var("_frog_x") > x0 + 8,
      "x %d -> %d vidas=%d" % (x0, sim.var("_frog_x"),
                               sim.var("_lives")))

# ---------- cenario 6: crocodilo - dorso seguro, cabeca mata
sim = start_keyboard()
ox = [o for o, k in objects(sim, 4) if 5 < o < 90][0]
place(sim, 4, ox + 15)                  # centro sobre o dorso
sim.run(0.8)
check("dorso do crocodilo e seguro e carrega",
      sim.var("_lives") == 3, "vidas=%d" % sim.var("_lives"))
sim = start_keyboard()
ox = [o for o, k in objects(sim, 4) if 5 < o < 90][0]
place(sim, 4, ox - 1)                   # centro na cabeca (esq.)
sim.run(4.0)
check("cabeca do crocodilo mata",
      sim.var("_lives") == 2 and sim.var("_last_death_cause") == 5,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))

# ---------- cenario 7: tartaruga mergulhada nao sustenta
sim = start_keyboard()
ox, obj = [(o, k) for o, k in objects(sim, 5) if 10 < o < 90][0]
# fase de mergulho: (frame/100 + obj + lane) % 4 == 3
want = (3 - obj - 5) % 4
sim.poke("_frame_no", want * 100 + 10)
place(sim, 5, ox + 3)
sim.run(4.0)
check("tartaruga mergulhada deixa o sapo cair",
      sim.var("_lives") == 2 and sim.var("_last_death_cause") == 2,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))

# ---------- cenario 8: lateral mata
sim = start_keyboard()
place(sim, 6, 2)
sim.press(7, 0x02)                      # O: pula para fora
sim.run(3.5)
check("tocar a lateral custa uma vida",
      sim.var("_lives") == 2 and sim.var("_last_death_cause") == 3,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))

# ---------- cenario 9: vaga, cerca e mosca
sim = start_keyboard()
place(sim, 1, 57)                       # centro 62 = vaga 2
sim.press(1, 0x04)                      # Q entra na vaga
sim.run(1.5)
check("entrar na vaga pontua 50 e volta a partida",
      sim.var("_homes_filled") == 1 and sim.varu("_score") >= 50
      and sim.var("_frog_lane") == 12 and sim.var("_lives") == 3,
      "vagas=%d pontos=%d" % (sim.var("_homes_filled"),
                              sim.varu("_score")))
sim = start_keyboard()
place(sim, 1, 21)                       # centro 26 = cerca
sim.press(1, 0x04)
sim.run(3.5)
check("bater na cerca entre vagas mata",
      sim.var("_lives") == 2 and sim.var("_last_death_cause") == 4,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))
sim = start_keyboard()
sim.poke("_bonus_home", 2)
place(sim, 1, 57)
sim.press(1, 0x04)
sim.run(1.5)
check("mosca na vaga vale 200 extras",
      sim.var("_bonus_eaten") == 1 and sim.varu("_score") >= 250,
      "moscas=%d pontos=%d" % (sim.var("_bonus_eaten"),
                               sim.varu("_score")))

# ---------- cenario 10: fechar as 5 vagas sobe de fase
sim = start_keyboard()
addr = symbols["_homes"]
for i in range(4):
    sim.m.memory[addr + i] = 1
sim.poke("_homes_filled", 4)
place(sim, 1, 105)                      # centro 110 = vaga 4
sim.press(1, 0x04)
sim.run(3.0)
check("fechar as 5 vagas sobe de fase com bonus",
      sim.var("_phases_cleared") == 1 and sim.var("_level_no") == 2
      and sim.varu("_score") >= 1050
      and sim.var("_homes_filled") == 0,
      "fases=%d nivel=%d pontos=%d" % (sim.var("_phases_cleared"),
      sim.var("_level_no"), sim.varu("_score")))

# ---------- cenario 11: vida extra aos 5000
sim = start_keyboard()
sim.poke("_score", 4990)
place(sim, 1, 57)
sim.press(1, 0x04)
sim.run(1.5)
check("vida extra ao cruzar 5000 pontos",
      sim.var("_lives") == 4 and sim.varu("_score") >= 5040,
      "vidas=%d pontos=%d" % (sim.var("_lives"),
                              sim.varu("_score")))

# ---------- cenario 12: game over e recomeco
sim = start_keyboard()
sim.poke("_lives", 1)
ox = [o for o, k in objects(sim, 9) if 10 < o < 100][0]
place(sim, 9, ox + 1)
sim.run(3.5)
check("perder a ultima vida encerra a partida",
      sim.var("_lives") == 0 and sim.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim.var("_lives"),
                              sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1)
check("game over volta ao titulo e recomeca com 3 vidas",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_frog_lane") == 12,
      "vidas=%d fase=%d" % (sim.var("_lives"), sim.var("_level_no")))

# ---------- cenario 13: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(1.0)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3
      and sim.var("_frog_lane") == 12)
x0 = sim.var("_frog_x")
sim.press(1, 0x10)                      # joystick direita
check("joystick direita pula",
      sim.var("_frog_x") == x0 + 8,
      "%d -> %d" % (x0, sim.var("_frog_x")))
sim.press(1, 0x08)                      # joystick esquerda
check("joystick esquerda pula de volta",
      sim.var("_frog_x") == x0, str(sim.var("_frog_x")))
sim.hold(1, 0x02, 1.2)                  # joystick sobe
sim.run(0.3)
check("joystick sobe pula para a estrada",
      sim.var("_hops") >= 3 and sim.var("_frog_lane") <= 11,
      "pulos=%d faixa=%d" % (sim.var("_hops"),
                             sim.var("_frog_lane")))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
