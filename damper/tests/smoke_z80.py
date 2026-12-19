#!/usr/bin/env python3
"""Smoke test do binario do DAMPER num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario damper, porta 0x98), fiel monocromatica RG6/HGR
256x192 (damper-mono, porta 0x9E) e blocos SG6 64x48 elementos
(damper-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847 (D7:D6 cor,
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
variantes: titulo; M comeca, droide corre desligando quadrados
pontilhados (viram solidos), sanguessuga persegue, guia nos
quatro sentidos pelo teclado; sanguessuga nao religa quadrado;
tocar nela custa vida e o progresso fica; vida extra aos 3000;
desligar o ultimo quadrado limpa a fase (fases 2 e 3 com mais
sanguessugas); perder as vidas encerra e recomeca; fogo comeca
no modo joystick e guia nos quatro sentidos.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "toupeira"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/toupeira-sg6-screen.ppm" if SG6 else
    "/tmp/toupeira-mono-screen.ppm" if MONO else "/tmp/toupeira-screen.ppm")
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
for name in ("_player_cx", "_player_cy", "_player_dir",
             "_level_no", "_score", "_lives", "_remaining",
             "_damped_count", "_phases_cleared", "_deaths",
             "_active_leeches", "_invuln_timer", "_pause_timer",
             "_grid", "_leech_cx", "_leech_cy",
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


# ---------- cenario 1: titulo
sim = Sim()
sim.run(3.5)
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
          sim.colors()[4] > 1000 and sim.colors()[1] > 50
          and sim.colors()[0] > 3 and sim.colors()[3] > 10,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 8000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[0] > 200
          and sim.colors()[1] > 100 and sim.colors()[3] > 100,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)


def leeches_off(sim):
    sim.poke("_active_leeches", 0)


def poke_byte(sim, name, idx, value):
    sim.m.memory[symbols[name] + idx] = value


def var_byte(sim, name, idx):
    return sim.m.memory[symbols[name] + idx]


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(0.5)
    return sim


# ---------- cenario 2: M comeca, droide desliga, sanguessuga persegue
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: fase 1, 3 vidas, 167 quadrados, 2 sanguessugas",
      sim.var("_level_no") == 1 and sim.var("_lives") == 3
      and 135 <= sim.var("_remaining") <= 167
      and sim.var("_active_leeches") == 2,
      "fase=%d vidas=%d restam=%d sanguessugas=%d" % (
      sim.var("_level_no"), sim.var("_lives"),
      sim.var("_remaining"), sim.var("_active_leeches")))
poke_idx(sim, "_leech_cy", 1, 5)        # fora da fileira do droide
lx0 = var_idx(sim, "_leech_cx", 0)
ly0 = var_idx(sim, "_leech_cy", 0)
sim.run(1.2)
check("droide corre e desliga quadrados ao passar (+10 cada)",
      sim.var("_player_cx") >= 4 and sim.var("_damped_count") >= 5
      and sim.var("_remaining") <= 162
      and sim.varu("_score") >= 40
      and var_byte(sim, "_grid", 11 * 14 + 2) == 0,
      "cx=%d desligados=%d restam=%d pontos=%d" % (
      sim.var("_player_cx"), sim.var("_damped_count"),
      sim.var("_remaining"), sim.varu("_score")))
check("sanguessuga sai do canto perseguindo o droide",
      (var_idx(sim, "_leech_cx", 0), var_idx(sim, "_leech_cy", 0))
      != (lx0, ly0),
      "(%d,%d) -> (%d,%d) droide=(%d,%d)" % (
      lx0, ly0, var_idx(sim, "_leech_cx", 0),
      var_idx(sim, "_leech_cy", 0),
      sim.var("_player_cx"), sim.var("_player_cy")))
leeches_off(sim)
sim.poke("_player_cx", 7)
sim.poke("_player_cy", 6)
sim.poke("_pause_timer", 0)
cy0 = sim.var("_player_cy")
sim.hold(1, 0x04, 0.6)                  # Q sobe (teclado)
check("Q guia o droide para cima", sim.var("_player_cy") < cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
cx0 = sim.var("_player_cx")
sim.hold(7, 0x02, 0.6)                  # O esquerda
check("O guia o droide para a esquerda", sim.var("_player_cx") < cx0,
      "%d -> %d" % (cx0, sim.var("_player_cx")))
cy0 = sim.var("_player_cy")
sim.hold(1, 0x01, 0.6)                  # A desce
check("A guia o droide para baixo", sim.var("_player_cy") > cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
cx0 = sim.var("_player_cx")
sim.hold(0, 0x04, 0.6)                  # P direita
check("P guia o droide para a direita", sim.var("_player_cx") > cx0,
      "%d -> %d" % (cx0, sim.var("_player_cx")))

# preview da tela de jogo com a grade e as sanguessugas
sim = start_keyboard()
poke_idx(sim, "_leech_cy", 1, 5)
sim.run(1.2)
if SG6:
    check("tela de jogo desenhada (preto/amarelo/verde/vermelho)",
          sim.colors()[4] > 1000 and sim.colors()[1] > 50
          and sim.colors()[0] > 5 and sim.colors()[3] > 3,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (pontilhado e solido pretos)",
          sim.colors()[0] > 3000 and sim.colors()[1] > 20000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (grade azul, pontos amarelos)",
          sim.colors()[2] > 8000 and sim.colors()[1] > 200
          and sim.colors()[0] > 50 and sim.colors()[3] > 20,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: sanguessuga NAO religa quadrado desligado
sim = start_keyboard()
sim.run(1)
check("trilha do droide fica desligada (solida)",
      var_byte(sim, "_grid", 11 * 14 + 1) == 0
      and var_byte(sim, "_grid", 11 * 14 + 3) == 0)
poke_idx(sim, "_leech_cx", 0, 2)        # sanguessuga sobre a trilha
poke_idx(sim, "_leech_cy", 0, 9)
sim.poke("_player_cx", 13)
sim.poke("_player_cy", 0)
sim.poke("_player_dir", 1)
sim.run(1.5)
check("sanguessuga passando nao religa o quadrado",
      var_byte(sim, "_grid", 11 * 14 + 2) == 0
      and var_byte(sim, "_grid", 11 * 14 + 1) == 0)

# ---------- cenario 4: tocar na sanguessuga custa vida, progresso fica
sim = start_keyboard()
sim.run(1)
rem0 = sim.var("_remaining")
poke_idx(sim, "_leech_cx", 0, sim.var("_player_cx"))
poke_idx(sim, "_leech_cy", 0, sim.var("_player_cy"))
sim.poke("_invuln_timer", 0)
sim.run(0.6)
check("tocar na sanguessuga perde 1 das 3 vidas e volta ao canto",
      sim.var("_lives") == 2 and sim.var("_deaths") == 1
      and sim.var("_player_cx") == 0 and sim.var("_player_cy") == 11,
      "vidas=%d mortes=%d pos=(%d,%d)" % (
      sim.var("_lives"), sim.var("_deaths"),
      sim.var("_player_cx"), sim.var("_player_cy")))
check("progresso da grade fica apos a morte (sem religar)",
      sim.var("_remaining") <= rem0
      and var_byte(sim, "_grid", 11 * 14 + 2) == 0,
      "restam %d -> %d" % (rem0, sim.var("_remaining")))

# ---------- cenario 5: vida extra aos 3000
sim = start_keyboard()
leeches_off(sim)
sim.poke("_score", 2990)
sim.poke("_player_cx", 5)
sim.poke("_player_cy", 5)
sim.poke("_player_dir", 0)
poke_byte(sim, "_grid", 5 * 14 + 6, 1)
sim.run(0.6)
check("cruzar 3000 pontos da vida extra",
      sim.varu("_score") >= 3000 and sim.var("_lives") == 4,
      "pontos=%d vidas=%d" % (sim.varu("_score"), sim.var("_lives")))

# ---------- cenario 6: desligar o ultimo quadrado limpa a fase
def clear_phase(sim):
    leeches_off(sim)
    for i in range(168):
        poke_byte(sim, "_grid", i, 0)
    poke_byte(sim, "_grid", 5 * 14 + 6, 1)   # so falta este
    sim.poke("_remaining", 1)
    sim.poke("_damped_count", 167)
    sim.poke("_player_cx", 5)
    sim.poke("_player_cy", 5)
    sim.poke("_player_dir", 0)
    sim.poke("_invuln_timer", 0)
    sim.poke("_pause_timer", 0)
    sim.run(4)                          # passo + banner + nova fase

sim = start_keyboard()
clear_phase(sim)
check("desligar todos completa a fase e sobe de nivel",
      sim.var("_phases_cleared") >= 1 and sim.var("_level_no") == 2
      and 150 <= sim.var("_remaining") <= 167
      and sim.var("_active_leeches") == 3,
      "fases=%d nivel=%d restam=%d sanguessugas=%d" % (
      sim.var("_phases_cleared"), sim.var("_level_no"),
      sim.var("_remaining"), sim.var("_active_leeches")))
clear_phase(sim)
check("fase 3 mantem 3 sanguessugas mais rapidas e grade nova",
      sim.var("_level_no") == 3
      and 150 <= sim.var("_remaining") <= 167
      and sim.var("_active_leeches") == 3,
      "nivel=%d sanguessugas=%d" % (sim.var("_level_no"),
                                    sim.var("_active_leeches")))

# ---------- cenario 7: perder as vidas encerra e recomeca
sim = start_keyboard()
sim.poke("_lives", 1)
poke_idx(sim, "_leech_cx", 0, sim.var("_player_cx"))
poke_idx(sim, "_leech_cy", 0, sim.var("_player_cy"))
sim.poke("_invuln_timer", 0)
sim.run(1)
check("perder a ultima vida encerra o jogo",
      sim.var("_lives") == 0 and sim.var("_deaths") >= 1,
      "vidas=%d mortes=%d" % (sim.var("_lives"), sim.var("_deaths")))
sim.run(2)                              # tela de fim desenhada
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(3)                              # titulo redesenhado
sim.press(5, 0x02)                      # M comeca de novo
sim.run(0.5)
check("game over volta ao titulo e recomeca com 3 vidas",
      sim.var("_level_no") == 1 and sim.var("_lives") == 3
      and 150 <= sim.var("_remaining") <= 167,
      "nivel=%d vidas=%d restam=%d" % (sim.var("_level_no"),
                                       sim.var("_lives"),
                                       sim.var("_remaining")))

# ---------- cenario 8: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(0.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3)
leeches_off(sim)
sim.poke("_player_cx", 7)
sim.poke("_player_cy", 5)
sim.poke("_pause_timer", 0)
sim.poke("_invuln_timer", 0)
cy0 = sim.var("_player_cy")
sim.hold(1, 0x02, 0.6)                  # joystick cima
check("joystick cima guia", sim.var("_player_cy") < cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
cx0 = sim.var("_player_cx")
sim.hold(1, 0x08, 0.6)                  # joystick esquerda
check("joystick esquerda guia", sim.var("_player_cx") < cx0,
      "%d -> %d" % (cx0, sim.var("_player_cx")))
cy0 = sim.var("_player_cy")
sim.hold(1, 0x04, 0.6)                  # joystick baixo
check("joystick baixo guia", sim.var("_player_cy") > cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
cx0 = sim.var("_player_cx")
sim.hold(1, 0x10, 0.6)                  # joystick direita
check("joystick direita guia", sim.var("_player_cx") > cx0,
      "%d -> %d" % (cx0, sim.var("_player_cx")))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
