#!/usr/bin/env python3
"""Smoke test do binario do KONGS REVENGE num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas variantes: colorida CG6 128x192
(binario kongs-revenge, porta 0x98, previews preview*.png) e
monocromatica fiel RG6/HGR 256x192 (binario kongs-revenge-mono,
porta 0x9E, previews preview*-mono.png; detectada pelo "mono"
no nome) e semigrafica SG6 64x48 elementos (binario
kongs-revenge-sg6, porta 0x60, previews preview*-sg6.png;
detectada pelo "sg6" no nome). O SG6 e renderizado aqui pelo
datasheet do MC6847 (D7:D6 cor, D5:D4/D3:D2/D1:D0 pares de
elementos, bit alto = esquerda, apagado = preto): e o harness
proprio da variante, ja que o EMU1000 so renderiza SG4 e nao
ha teste em hardware real. As coordenadas logicas e os
cenarios sao os mesmos nas tres.
Variaveis do jogo sao lidas da
memoria pelos enderecos do .map do build (-m).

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

Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): 5 vidas, P corre, Q pula,
     escada sobe sozinha ao entrar, A nao desce.
  2. gorila rola barris; barril cai da ponta e inverte o sentido.
  3. barril mata e renasce no pe da estrutura.
  4. pular por cima do barril pontua +100.
  5. pular por uma escada a destroi (+50, vida extra); bola de
     fogo sobe e destroi escada; contato com fogo mata e a morte
     restaura as escadas.
  6. resgatar a moca vence a fase, soma o bonus, acelera e a
     tela 2 tem elevador que carrega o heroi.
  7. bonus esgotado perde vida.
  8. game over: M recomeca da fase atual, O volta ao titulo.
  9. fogo do joystick comeca: direita corre, cima pula, baixo
     nao desce escada, escada sobe sozinha.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "kongs-revenge"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/kongs-sg6-screen.ppm" if SG6 else
    "/tmp/kongs-mono-screen.ppm" if MONO else "/tmp/kongs-screen.ppm")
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
for name in ("_hero_x", "_hero_y", "_hero_level", "_level_no",
             "_score", "_lives", "_hero_state", "_jumps_count",
             "_barrels_jumped", "_ladders_destroyed", "_deaths_count",
             "_phases_cleared", "_continue_level", "_bonus",
             "_ladder_on", "_fire_x", "_fire_y", "_fire_on",
             "_fire_level", "_fire_climb", "_lift_active",
             "_lift_seg", "_lift_xpos", "_lift_y",
             "_phase_speed", "_barrel_x", "_barrel_y", "_barrel_on",
             "_barrel_level", "_barrel_dir", "_invuln",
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


def poke_hold(sim, values, sec=0.25):
    def sample(s):
        for name, value in values.items():
            s.poke(name, value)
    sim.run(sec, sample=sample)


def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(0.5)
    return sim


# ---------- cenario 1: titulo, M comeca, correr/pular/escada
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
          sim.colors()[4] > 1800 and sim.colors()[0] > 150
          and sim.colors()[1] > 400,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 20000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (noite azul + vigas vermelhas)",
          sim.colors()[2] > 8000 and sim.colors()[3] > 1500
          and sim.colors()[1] > 800,
          str(sim.colors()))
save_images(sim, "/tmp/kongs-title.ppm", PREVIEW_TITLE)
print(PREVIEW_TITLE, "atualizado")

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(0.5)
check("M comeca no modo teclado: 0 pts, 5 vidas, fase 1, bonus 4000",
      sim.var("_control_joystick_mode") == 0
      and sim.varu("_score") == 0 and sim.var("_lives") == 5
      and sim.var("_level_no") == 1 and sim.var("_bonus") >= 3900,
      "pontos=%d vidas=%d bonus=%d" % (sim.varu("_score"),
      sim.var("_lives"), sim.var("_bonus")))
if SG6:
    check("estrutura SG6 desenhada (vigas vermelhas, fundo preto)",
          sim.colors()[3] > 400 and sim.colors()[4] > 1500
          and sim.colors()[0] > 50 and sim.colors()[1] > 50,
          str(sim.colors()))
elif MONO:
    check("estrutura RG6 desenhada (preto sobre branco)",
          sim.colors()[0] > 4000 and sim.colors()[1] > 20000,
          str(sim.colors()))
else:
    check("estrutura CG6 desenhada (4 cores presentes)",
          sim.colors()[0] > 300 and sim.colors()[1] > 1000
          and sim.colors()[2] > 5000 and sim.colors()[3] > 1500,
          str(sim.colors()))
x0 = sim.var("_hero_x")
sim.hold(0, 0x04, 0.8)                  # P direita
check("P corre para a direita pela viga inclinada",
      sim.var("_hero_x") >= x0 + 8,
      "hero_x %d -> %d" % (x0, sim.var("_hero_x")))
sim.run(0.3)
y_ground = sim.var("_hero_y")
jumps0 = sim.var("_jumps_count")
min_y = [y_ground]
sim.pressed[1] = 0x04                   # Q pula (fora da escada)
sim.run(0.5, sample=lambda s: min_y.__setitem__(
    0, min(min_y[0], s.var("_hero_y"))))
sim.pressed[1] = 0
sim.run(0.8)
check("Q pula sem cancelar (sobe e volta a viga)",
      sim.var("_jumps_count") > jumps0 and min_y[0] <= y_ground - 9
      and sim.var("_hero_y") == y_ground,
      "hero_y %d -> min %d -> %d" % (y_ground, min_y[0],
      sim.var("_hero_y")))
# escada da viga 0 para a 1 fica em x=104; pes da viga 1 ali = 158
poke_hold(sim, {"_hero_x": 103, "_hero_y": 168,
                "_hero_level": 0}, 0.2)
sim.run(1.5)                            # sem tecla: sobe sozinha
check("escada sobe sozinha a viga seguinte (sem tecla)",
      sim.var("_hero_level") == 1 and sim.var("_hero_y") == 144,
      "nivel=%d hero_y=%d estado=%d" % (sim.var("_hero_level"),
      sim.var("_hero_y"), sim.var("_hero_state")))
sim.hold(1, 0x01, 0.8)                 # A: nao desce escada
check("nao da para descer a escada (A no topo nao desce)",
      sim.var("_hero_level") == 1,
      "nivel=%d" % sim.var("_hero_level"))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# previa de jogo: heroi na viga 2 com bolas de fogo, barris descendo
def preview_sample(s):
    s.poke("_hero_x", 70)
    s.poke("_hero_y", 114)
    s.poke("_hero_level", 2)
    poke_idx(s, "_fire_on", 0, 1)
    poke_idx(s, "_fire_x", 0, 30)
    poke_idx(s, "_fire_y", 0, 118)
    poke_idx(s, "_fire_level", 0, 2)
    s.poke("_invuln", 0)
    for idx, (bx, by, bl, bd) in enumerate([
            (88, 120, 2, -1), (40, 92, 3, 1), (96, 64, 4, -1),
            (52, 34, 5, 1), (24, 148, 1, 1)]):
        poke_idx(s, "_barrel_on", idx, 1)
        poke_idx(s, "_barrel_x", idx, bx)
        poke_idx(s, "_barrel_y", idx, by)
        poke_idx(s, "_barrel_level", idx, bl)
        poke_idx(s, "_barrel_dir", idx, bd)

sim.run(0.4, sample=preview_sample)
best = (0, None)
for _ in range(20):
    sim.run(0.02, sample=preview_sample)
    ink = sim.colors()[0] if MONO else sim.colors()[1]
    # SG6: VRAM de 512 bytes; o snapshot abaixo le so o inicio
    if ink > best[0]:
        best = (ink, bytes(sim.m.memory[0x8000:0x8000 + 6144]))


class Snap:
    def pixel(self, x, y):
        if SG6:
            b = best[1][(y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
            return (b >> 6) & 3
        if MONO:
            b = best[1][y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = best[1][y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


save_images(Snap(), PPM)
print(PREVIEW, "atualizado")

# ---------- cenario 2: gorila rola barril, que desce e inverte
sim2 = start_keyboard()
sim2.run(3)
check("gorila rola barris sozinho",
      any(sim2.var("_barrel_on") or
          (sim2.m.memory[symbols["_barrel_on"] + i * 2])
          for i in range(6)),
      "barrel_on[0]=%d x=%d nivel=%d" % (sim2.var("_barrel_on"),
      sim2.var("_barrel_x"), sim2.var("_barrel_level")))
poke_hold(sim2, {"_barrel_on": 1, "_barrel_x": 112,
                 "_barrel_y": 38, "_barrel_level": 5,
                 "_barrel_dir": 1}, 0.15)
sim2.run(1.2)
check("barril cai da ponta da viga e rola ao contrario na de baixo",
      sim2.var("_barrel_level") == 4 and sim2.var("_barrel_dir") == -1
      and sim2.var("_barrel_x") < 112,
      "nivel=%d dir=%d x=%d y=%d" % (sim2.var("_barrel_level"),
      sim2.var("_barrel_dir"), sim2.var("_barrel_x"),
      sim2.var("_barrel_y")))

# ---------- cenario 3: barril mata e renasce
sim3 = start_keyboard()
poke_hold(sim3, {"_barrel_on": 1, "_barrel_x": 18,
                 "_barrel_y": 176, "_barrel_level": 0,
                 "_barrel_dir": -1, "_invuln": 0}, 0.3)
sim3.run(2.5)
check("barril mata e renasce no pe da estrutura",
      sim3.var("_lives") == 4 and sim3.var("_deaths_count") == 1
      and sim3.var("_hero_level") == 0 and sim3.var("_hero_x") == 18,
      "vidas=%d mortes=%d pos=(%d,%d)" % (sim3.var("_lives"),
      sim3.var("_deaths_count"), sim3.var("_hero_x"),
      sim3.var("_hero_y")))

# ---------- cenario 4: pular o barril pontua
sim4 = start_keyboard()
sim4.run(0.3)
y_ground = sim4.var("_hero_y")
sim4.pressed[1] = 0x04                  # Q pula
sim4.run(0.15)
sim4.pressed[1] = 0
poke_hold(sim4, {"_barrel_on": 1, "_barrel_x": 20,
                 "_barrel_y": y_ground + 6, "_barrel_level": 0,
                 "_barrel_dir": -1, "_invuln": 0}, 0.15)
sim4.poke("_barrel_on", 0)              # barril ja passou
sim4.poke("_invuln", 90)
sim4.run(0.8)
check("pular por cima do barril pontua (+100) sem morrer",
      sim4.var("_barrels_jumped") >= 1
      and sim4.varu("_score") >= 100 and sim4.var("_lives") == 5,
      "pulados=%d pontos=%d vidas=%d" % (sim4.var("_barrels_jumped"),
      sim4.varu("_score"), sim4.var("_lives")))

# ---------- cenario 5: pular por escada destroi; fogo destroi e mata
sim5 = start_keyboard()
sim5.poke("_score", 9980)
poke_hold(sim5, {"_hero_x": 92, "_hero_y": 170,
                 "_hero_level": 0, "_invuln": 90}, 0.2)
sim5.pressed[0] = 0x04                  # P direita
sim5.pressed[1] = 0x04                  # Q pula por cima da escada
sim5.run(0.4)
sim5.pressed[0] = 0
sim5.pressed[1] = 0
sim5.run(0.8)
check("pular por uma escada a destroi (+50, vida extra nos 10000)",
      sim5.var("_ladder_on") == 0
      and sim5.var("_ladders_destroyed") >= 1
      and sim5.varu("_score") >= 10030 and sim5.var("_lives") == 6,
      "escada0=%d destruidas=%d pontos=%d vidas=%d" % (
      sim5.var("_ladder_on"), sim5.var("_ladders_destroyed"),
      sim5.varu("_score"), sim5.var("_lives")))
# bola de fogo subindo a escada 1 (x=16) a destroi no topo
for _n, _v in (("_fire_on", 1), ("_fire_x", 15), ("_fire_y", 148),
               ("_fire_level", 1), ("_fire_climb", 1),
               ("_invuln", 900), ("_bonus", 4000)):
    sim5.poke(_n, _v)
for _i in range(6):
    poke_idx(sim5, "_barrel_on", _i, 0)
sim5.run(3)
check("bola de fogo sobe e destroi a escada que atinge",
      sim5.var("_fire_level") == 2
      and sim5.m.memory[symbols["_ladder_on"] + 2] == 0
      and sim5.var("_ladders_destroyed") >= 2,
      "fogo_nivel=%d escada1=%d destruidas=%d" % (
      sim5.var("_fire_level"),
      sim5.m.memory[symbols["_ladder_on"] + 2],
      sim5.var("_ladders_destroyed")))
# contato com fogo mata (pular nao protege)
lives5 = sim5.var("_lives")
poke_hold(sim5, {"_fire_on": 1, "_fire_x": sim5.var("_hero_x"),
                 "_fire_y": sim5.var("_hero_y") + 4,
                 "_fire_climb": 0, "_invuln": 0}, 0.3)
sim5.run(2.5)
check("contato com a bola de fogo mata e restaura as escadas",
      sim5.var("_lives") == lives5 - 1
      and sim5.var("_ladder_on") == 1,
      "vidas %d -> %d escada0=%d" % (lives5, sim5.var("_lives"),
      sim5.var("_ladder_on")))

# ---------- cenario 6: resgate vence a fase, bonus soma, acelera
sim6 = start_keyboard()
speed1 = sim6.var("_phase_speed")
bonus1 = sim6.var("_bonus")
poke_hold(sim6, {"_hero_x": 40, "_hero_y": 28,
                 "_hero_level": 5, "_invuln": 90}, 0.3)
sim6.run(3)
check("resgatar a moca vence a fase e soma o bonus",
      sim6.var("_level_no") == 2 and sim6.var("_phases_cleared") == 1
      and sim6.varu("_score") >= bonus1 - 500,
      "fase=%d vencidas=%d pontos=%d" % (sim6.var("_level_no"),
      sim6.var("_phases_cleared"), sim6.varu("_score")))
check("tela 2 tem elevador ativo",
      sim6.var("_lift_active") == 1 and sim6.var("_lift_seg") == 1,
      "ativo=%d seg=%d x=%d" % (sim6.var("_lift_active"),
      sim6.var("_lift_seg"), sim6.var("_lift_xpos")))
poke_hold(sim6, {"_hero_x": 104, "_hero_y": 144, "_hero_level": 1,
                 "_lift_y": 158, "_invuln": 200}, 0.2)
lift_min = [999]
lift_state = [0]
def lift_sample(s):
    lift_min[0] = min(lift_min[0], s.var("_hero_y"))
    if s.var("_hero_state") == 2:
        lift_state[0] = 1
sim6.run(4, sample=lift_sample)
check("elevador carrega o heroi para a viga de cima",
      lift_state[0] == 1 and lift_min[0] <= 118,
      "estado_elevador=%d hero_y_min=%d" % (lift_state[0],
      lift_min[0]))
check("fase seguinte e mais rapida",
      sim6.var("_phase_speed") > speed1,
      "velocidade %d -> %d" % (speed1, sim6.var("_phase_speed")))

# ---------- cenario 7: bonus esgotado mata
sim7 = start_keyboard()
sim7.poke("_bonus", 100)
sim7.run(3.5)
check("bonus esgotado perde vida e renasce com bonus novo",
      sim7.var("_lives") == 4 and sim7.var("_deaths_count") == 1
      and sim7.var("_bonus") > 3000,
      "vidas=%d mortes=%d bonus=%d" % (sim7.var("_lives"),
      sim7.var("_deaths_count"), sim7.var("_bonus")))

# ---------- cenario 8: game over, continuar na fase / titulo
sim8 = start_keyboard()
sim8.poke("_lives", 1)
sim8.poke("_level_no", 3)
poke_hold(sim8, {"_barrel_on": 1, "_barrel_x": 18,
                 "_barrel_y": 176, "_barrel_level": 0,
                 "_barrel_dir": -1, "_invuln": 0}, 0.3)
sim8.run(3)
check("perder a ultima vida encerra o jogo",
      sim8.var("_lives") == 0 and sim8.var("_deaths_count") == 1,
      "vidas=%d mortes=%d" % (sim8.var("_lives"),
      sim8.var("_deaths_count")))
sim8.press(5, 0x02)                     # M: recomeca na mesma fase
sim8.run(1)
check("M apos o fim recomeca da fase atual com 5 vidas",
      sim8.var("_lives") == 5 and sim8.varu("_score") == 0
      and sim8.var("_level_no") == 3
      and sim8.var("_continue_level") == 1,
      "vidas=%d fase=%d pontos=%d" % (sim8.var("_lives"),
      sim8.var("_level_no"), sim8.varu("_score")))
sim8.poke("_lives", 1)
poke_hold(sim8, {"_barrel_on": 1, "_barrel_x": 18,
                 "_barrel_y": 176, "_barrel_level": 0,
                 "_barrel_dir": -1, "_invuln": 0}, 0.3)
sim8.run(3)
sim8.press(7, 0x02)                     # O: volta ao titulo
sim8.run(0.5)
sim8.press(5, 0x02)                     # M: recomeca da fase 1
sim8.run(1)
check("O apos o fim volta ao titulo e recomeca da fase 1",
      sim8.var("_lives") == 5 and sim8.var("_level_no") == 1,
      "vidas=%d fase=%d" % (sim8.var("_lives"),
      sim8.var("_level_no")))

# ---------- cenario 9: fogo do joystick comeca (modo joystick)
sim9 = Sim()
sim9.run(3)
sim9.press(1, 0x20)                     # fogo / tecla 9
sim9.run(0.5)
check("fogo comeca no modo joystick",
      sim9.var("_control_joystick_mode") == 1
      and sim9.var("_lives") == 5)
x0 = sim9.var("_hero_x")
sim9.hold(1, 0x10, 0.8)                 # joystick direita
check("joystick direita corre", sim9.var("_hero_x") >= x0 + 8,
      "hero_x %d -> %d" % (x0, sim9.var("_hero_x")))
sim9.run(0.3)
jumps0 = sim9.var("_jumps_count")
sim9.press(1, 0x02, 0.2)                # joystick cima pula
sim9.run(0.8)
check("joystick cima pula fora da escada",
      sim9.var("_jumps_count") > jumps0,
      "pulos=%d" % sim9.var("_jumps_count"))
poke_hold(sim9, {"_hero_x": 103, "_hero_y": 144,
                 "_hero_level": 1}, 0.2)
sim9.hold(1, 0x04, 1.0)                 # joystick baixo (bit Q)
sim9.run(0.3)
check("joystick baixo nao desce a escada",
      sim9.var("_hero_level") == 1,
      "nivel=%d hero_y=%d estado=%d" % (sim9.var("_hero_level"),
      sim9.var("_hero_y"), sim9.var("_hero_state")))
poke_hold(sim9, {"_hero_x": 103, "_hero_y": 168,
                 "_hero_level": 0}, 0.2)
sim9.run(1.5)
check("escada sobe sozinha tambem no modo joystick",
      sim9.var("_hero_level") == 1,
      "nivel=%d hero_y=%d" % (sim9.var("_hero_level"),
      sim9.var("_hero_y")))
check("nao travou (halted=False)", not sim9.m.halted)

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
