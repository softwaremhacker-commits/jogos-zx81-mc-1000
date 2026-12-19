#!/usr/bin/env python3
"""Smoke test do binario do GULPMAN num emulador Z80 generico.

Mesmo harness das sequencias 01-07: nao usa a BIOS do MC-1000,
carrega o binario em 0x0100, entra em 0x0200 (modo gaming/TLOAD
do z88dk), simula as portas do AY-3-8910 (com reg7 comecando
errado de proposito) e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Roda nas tres variantes:
colorida CG6 128x192 (gulpman, porta 0x98), fiel monocromatica
RG6/HGR 256x192 (gulpman-mono, porta 0x9E) e blocos SG6 64x48
elementos (gulpman-sg6, porta 0x60; detectadas pelo nome). O
SG6 e renderizado aqui pelo datasheet do MC6847: e o harness
proprio da variante, ja que o EMU1000 nao renderiza SG6 e nao
ha teste em hardware real. Variaveis lidas pelos enderecos do
.map.

Matriz simulada (bits ativos em 0):
  Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
             1/joy-dir=10 9/fogo=20
  Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
  Y4 (0xEF): espaco=08

Cenarios, cada um numa maquina fresca, mesmo roteiro nas tres
variantes: titulo com escolha de labirinto/tempo; M comeca no
teclado (9 vidas, 24 lasers, 4 Wormoids nos cantos); andar
quadrado a quadrado comendo macas (+10) e parede barrando;
Wormoid perseguindo pelo labirinto; laser mandando Wormoid da
linha de tiro de volta ao canto e gastando carga (e sem carga
nao atira); toque custando vida com as macas comidas ficando;
comer a ultima maca limpa o pomar (+8 lasers, proximo
labirinto); perder as 9 vidas encerra e recomeca; fogo comeca
no modo joystick, move nos quatro sentidos e atira.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "gulpman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gulpman-sg6-screen.ppm" if SG6 else
    "/tmp/gulpman-mono-screen.ppm" if MONO else "/tmp/gulpman-screen.ppm")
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
             "_level_no", "_maze_sel", "_tempo", "_score",
             "_lives", "_remaining", "_lasers",
             "_mazes_cleared", "_deaths", "_worms_zapped",
             "_lasers_fired", "_invuln_timer", "_pause_timer",
             "_grid", "_worm_cx", "_worm_cy", "_worm_stun",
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


# ---------- cenario 1: titulo e escolha labirinto/tempo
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
          sim.colors()[4] > 1000 and sim.colors()[0] > 100
          and sim.colors()[1] > 100 and sim.colors()[3] > 10,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 8000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (verde/azul/vermelho/amarelo)",
          sim.colors()[0] > 3000 and sim.colors()[2] > 200
          and sim.colors()[3] > 100 and sim.colors()[1] > 100,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("titulo comeca no labirinto 1, tempo 5",
      sim.var("_maze_sel") == 1 and sim.var("_tempo") == 5)
sim.press(0, 0x04)                      # P: labirinto 2
sim.press(0, 0x04)                      # P: labirinto 3
sim.press(7, 0x02)                      # O: volta ao 2
sim.press(1, 0x04)                      # Q: tempo 6
sim.press(1, 0x01)                      # A: tempo 5
sim.press(1, 0x01)                      # A: tempo 4
check("O/P escolhem labirinto e Q/A o tempo no titulo",
      sim.var("_maze_sel") == 2 and sim.var("_tempo") == 4,
      "lab=%d tempo=%d" % (sim.var("_maze_sel"), sim.var("_tempo")))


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


def stun_worms(sim):
    # atordoa os Wormoids onde estao (nao pokar invuln_timer:
    # o sccz80 o mantem em registrador no laco principal)
    for i in range(4):
        poke_idx(sim, "_worm_stun", i, 3000)


def worms_home(sim):
    return [(var_idx(sim, "_worm_cx", i), var_idx(sim, "_worm_cy", i))
            for i in range(4)]


# ---------- cenario 2: M comeca, come macas, parede barra
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: labirinto 1, 9 vidas, 24 lasers, 87 macas",
      sim.var("_level_no") == 1 and sim.var("_lives") == 9
      and sim.var("_lasers") == 24 and sim.var("_remaining") == 87
      and sim.var("_player_cx") == 6 and sim.var("_player_cy") == 10,
      "lab=%d vidas=%d lasers=%d macas=%d pos=(%d,%d)" % (
      sim.var("_level_no"), sim.var("_lives"), sim.var("_lasers"),
      sim.var("_remaining"), sim.var("_player_cx"),
      sim.var("_player_cy")))
check("4 Wormoids partem dos quatro cantos",
      all(abs(x - hx) + abs(y - hy) <= 2
          for (x, y), (hx, hy) in zip(worms_home(sim),
          [(1, 1), (12, 1), (1, 10), (12, 10)])),
      str(worms_home(sim)))
stun_worms(sim)                         # sem morrer neste cenario
sim.hold(0, 0x04, 1.2)                  # P: anda p/ direita comendo
check("segurar P anda quadrado a quadrado comendo macas (+10)",
      sim.var("_player_cx") >= 9 and sim.varu("_score") >= 30
      and sim.var("_remaining") <= 84
      and var_byte(sim, "_grid", 10 * 14 + 8) == 0,
      "cx=%d pontos=%d macas=%d" % (sim.var("_player_cx"),
      sim.varu("_score"), sim.var("_remaining")))
cx0 = sim.var("_player_cx")
sim.hold(7, 0x02, 1.0)                  # O: volta p/ esquerda
check("O anda para a esquerda sem recontar maca comida",
      sim.var("_player_cx") < cx0, "%d -> %d" % (cx0,
      sim.var("_player_cx")))
# parede: (6,9) -> (7,9) livre, (8,9) e parede no labirinto 1
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 9)
sim.hold(0, 0x04, 0.8)
check("parede barra o passo (fica na celula, vira p/ ela)",
      sim.var("_player_cx") == 7 and sim.var("_player_dir") == 0)
cy0 = sim.var("_player_cy")
sim.hold(1, 0x04, 0.8)                  # Q sobe
check("Q anda para cima", sim.var("_player_cy") < cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
cy0 = sim.var("_player_cy")
sim.hold(1, 0x01, 0.8)                  # A desce
check("A anda para baixo", sim.var("_player_cy") > cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))

# preview da tela de jogo
sim = start_keyboard()
stun_worms(sim)
sim.hold(0, 0x04, 0.7)
sim.run(0.5)
if SG6:
    check("tela de jogo desenhada (preto/verde/vermelho/amarelo)",
          sim.colors()[4] > 500 and sim.colors()[0] > 100
          and sim.colors()[3] > 20 and sim.colors()[1] > 3,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (paredes e macas pretas)",
          sim.colors()[0] > 3000 and sim.colors()[1] > 20000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (pomar verde, paredes azuis)",
          sim.colors()[0] > 5000 and sim.colors()[2] > 1000
          and sim.colors()[3] > 100 and sim.colors()[1] > 20,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: Wormoid persegue pelo labirinto
sim = start_keyboard()
antes = worms_home(sim)
sim.run(2.5)
depois = worms_home(sim)
check("Wormoids saem dos cantos perseguindo o jogador",
      all(a != b for a, b in zip(antes, depois)),
      "%s -> %s" % (antes, depois))

# ---------- cenario 4: laser manda Wormoid ao canto, gasta carga
sim = start_keyboard()
stun_worms(sim)
# jogador na fileira de baixo olhando p/ direita, Wormoid na linha
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 10)
sim.poke("_player_dir", 0)
poke_idx(sim, "_worm_cx", 0, 9)
poke_idx(sim, "_worm_cy", 0, 10)
poke_idx(sim, "_worm_cx", 3, 12)        # fora da linha de tiro
poke_idx(sim, "_worm_cy", 3, 1)
sim.run(1.5)                            # cena/quadros assentam
sim.hold(5, 0x02, 0.9)                  # M atira o laser
sim.run(0.5)
check("laser na linha de tiro manda o Wormoid ao seu canto",
      (var_idx(sim, "_worm_cx", 0), var_idx(sim, "_worm_cy", 0))
      == (1, 1) and sim.var("_worms_zapped") == 1,
      "worm=(%d,%d) zapped=%d" % (var_idx(sim, "_worm_cx", 0),
      var_idx(sim, "_worm_cy", 0), sim.var("_worms_zapped")))
check("tiro gasta 1 carga do laser",
      sim.var("_lasers") == 23 and sim.var("_lasers_fired") == 1)
# sem carga, nao atira
sim.poke("_lasers", 0)
poke_idx(sim, "_worm_cx", 0, 9)
poke_idx(sim, "_worm_cy", 0, 10)
sim.hold(5, 0x02, 0.9)
sim.run(0.5)
check("sem carga o laser nao atira nem move o Wormoid",
      sim.var("_lasers_fired") == 1 and sim.var("_worms_zapped") == 1
      and var_idx(sim, "_worm_cx", 0) == 9)
# parede protege: Wormoid atras de parede nao e atingido
sim.poke("_lasers", 5)
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 9)               # (8,9) e parede no lab 1
sim.poke("_player_dir", 0)
poke_idx(sim, "_worm_cx", 0, 9)
poke_idx(sim, "_worm_cy", 0, 9)
sim.hold(5, 0x02, 0.9)
sim.run(0.5)
check("feixe para na parede: Wormoid atras dela nao e atingido",
      sim.var("_worms_zapped") == 1
      and var_idx(sim, "_worm_cx", 0) == 9
      and sim.var("_lasers") == 4)

# ---------- cenario 5: toque custa vida, macas comidas ficam
sim = start_keyboard()
stun_worms(sim)
sim.hold(0, 0x04, 0.8)                  # come algumas macas
rem0 = sim.var("_remaining")
score0 = sim.varu("_score")
sim.poke("_invuln_timer", 0)
poke_idx(sim, "_worm_cx", 0, sim.var("_player_cx"))
poke_idx(sim, "_worm_cy", 0, sim.var("_player_cy"))
for _ in range(25):                     # pausa do sorriso + reset
    sim.run(0.2)
    if sim.var("_lives") == 8 and sim.var("_pause_timer") == 0:
        break
check("Wormoid pegando custa 1 das 9 vidas e volta a partida",
      sim.var("_lives") == 8 and sim.var("_deaths") == 1
      and sim.var("_player_cx") == 6 and sim.var("_player_cy") == 10,
      "vidas=%d mortes=%d pos=(%d,%d)" % (sim.var("_lives"),
      sim.var("_deaths"), sim.var("_player_cx"),
      sim.var("_player_cy")))
check("macas ja comidas continuam comidas apos a morte",
      sim.var("_remaining") == rem0 and sim.varu("_score") == score0,
      "macas %d -> %d" % (rem0, sim.var("_remaining")))
check("Wormoids de volta aos cantos apos a morte",
      worms_home(sim) == [(1, 1), (12, 1), (1, 10), (12, 10)],
      str(worms_home(sim)))

# ---------- cenario 6: ultima maca limpa o pomar (+8 lasers)
sim = start_keyboard()
stun_worms(sim)
for i in range(14 * 12):
    if var_byte(sim, "_grid", i) == 1:
        poke_byte(sim, "_grid", i, 0)
poke_byte(sim, "_grid", 10 * 14 + 7, 1)  # so falta esta
sim.poke("_remaining", 1)
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 10)
lasers0 = sim.var("_lasers")
sim.hold(0, 0x04, 0.6)
sim.run(3)                              # banner + proximo labirinto
check("comer todas as macas limpa o pomar e avanca o labirinto",
      sim.var("_mazes_cleared") == 1 and sim.var("_level_no") == 2
      and sim.var("_remaining") == 88,
      "limpos=%d lab=%d macas=%d" % (sim.var("_mazes_cleared"),
      sim.var("_level_no"), sim.var("_remaining")))
check("limpar o pomar rende lasers de bonus (+8)",
      sim.var("_lasers") == lasers0 + 8,
      "lasers %d -> %d" % (lasers0, sim.var("_lasers")))

# ---------- cenario 7: perder as vidas encerra e recomeca
sim = start_keyboard()
sim.poke("_lives", 1)
for _ in range(15):
    poke_idx(sim, "_worm_cx", 0, sim.var("_player_cx"))
    poke_idx(sim, "_worm_cy", 0, sim.var("_player_cy"))
    sim.run(0.3)
    if sim.var("_lives") == 0:
        break
check("perder a ultima vida encerra o jogo",
      sim.var("_lives") == 0 and sim.var("_deaths") >= 1,
      "vidas=%d mortes=%d" % (sim.var("_lives"), sim.var("_deaths")))
sim.run(2)                              # tela de fim desenhada
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(3)                              # titulo redesenhado
sim.press(5, 0x02)                      # M comeca de novo
sim.run(0.5)
check("game over volta ao titulo e recomeca com 9 vidas",
      sim.var("_level_no") == 1 and sim.var("_lives") == 9
      and sim.var("_remaining") == 87 and sim.var("_lasers") == 24,
      "lab=%d vidas=%d macas=%d lasers=%d" % (sim.var("_level_no"),
      sim.var("_lives"), sim.var("_remaining"), sim.var("_lasers")))

# ---------- cenario 8: fogo comeca no modo joystick e atira
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(0.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 9)
stun_worms(sim)
cx0 = sim.var("_player_cx")
sim.hold(1, 0x10, 0.8)                  # joystick direita
check("joystick direita anda comendo", sim.var("_player_cx") > cx0,
      "%d -> %d" % (cx0, sim.var("_player_cx")))
cx0 = sim.var("_player_cx")
sim.hold(1, 0x08, 0.8)                  # joystick esquerda
check("joystick esquerda anda", sim.var("_player_cx") < cx0,
      "%d -> %d" % (cx0, sim.var("_player_cx")))
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 10)
cy0 = sim.var("_player_cy")
sim.hold(1, 0x02, 0.8)                  # joystick cima
check("joystick cima anda", sim.var("_player_cy") < cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 9)
cy0 = sim.var("_player_cy")
sim.hold(1, 0x04, 0.8)                  # joystick baixo
check("joystick baixo anda", sim.var("_player_cy") > cy0,
      "%d -> %d" % (cy0, sim.var("_player_cy")))
# fogo do joystick atira na direcao que olha (baixo)
sim.poke("_player_cx", 6)
sim.poke("_player_cy", 8)
sim.poke("_player_dir", 2)
poke_idx(sim, "_worm_cx", 0, 6)
poke_idx(sim, "_worm_cy", 0, 10)
sim.press(1, 0x20)
sim.run(0.5)
check("fogo do joystick atira o laser e manda o Wormoid ao canto",
      sim.var("_lasers_fired") == 1 and sim.var("_worms_zapped") == 1
      and (var_idx(sim, "_worm_cx", 0), var_idx(sim, "_worm_cy", 0))
      == (1, 1))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
