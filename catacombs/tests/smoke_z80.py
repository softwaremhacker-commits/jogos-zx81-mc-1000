#!/usr/bin/env python3
"""Smoke test do binario do CATACOMBS num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario catacombs, porta 0x98), fiel monocromatica RG6/HGR
256x192 (catacombs-mono, porta 0x9E) e fiel-colorida SG6 64x48
elementos (catacombs-sg6, porta 0x60; detectadas pelo nome).
O SG6 e renderizado aqui pelo datasheet do MC6847: e o harness
proprio da variante, ja que o EMU1000 so renderiza SG4 e nao ha
teste em hardware real. Variaveis lidas pelos enderecos do .map.
A simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz: Y1 (0xFD) A=01 I/joy-sobe=02 Q/joy-desce=04
Y/joy-esq=08 1/joy-dir=10 9/fogo=20; Y0 (0xFE) P=04; Y5 (0xDF)
M=02; Y7 (0x7F) O=02; Y4 (0xEF) espaco=08.
Cenarios, mesmo roteiro nas tres variantes: titulo; nivel gerado
(salas/comida/ouro/armadilhas/monstros/saida) com mapa quase todo
inexplorado; forca cai parado; 4 sentidos + diagonal e mapa
crescendo; comida/ouro/armadilha; parede barra e M+direcao
escava; monstro persegue/golpeia/morre, fantasma atravessa
parede, monstro nao pisa na saida; sair pelo X sobe de nivel;
forca zero mata, fim de jogo e recomeco; fogo comeca no joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "catacombs"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/catacombs-sg6-screen.ppm" if SG6 else
    "/tmp/catacombs-mono-screen.ppm" if MONO else "/tmp/catacombs-screen.ppm")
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
             "_gold", "_strength", "_lives", "_deaths_count",
             "_levels_cleared", "_monsters_alive", "_mon_x",
             "_mon_y", "_mon_on", "_mon_hp", "_mon_type",
             "_mon_atk", "_food_count", "_gold_count",
             "_trap_count", "_explored_count", "_tunnels_dug",
             "_traps_sprung", "_kills", "_food_eaten",
             "_gold_taken", "_exit_x", "_exit_y", "_rooms_count",
             "_stuck", "_dungeon", "_control_joystick_mode",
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


def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_idx(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke_cell(sim, cx, cy, value):
    sim.m.memory[symbols["_dungeon"] + cy * 32 + cx] = value


def get_cell(sim, cx, cy):
    return sim.m.memory[symbols["_dungeon"] + cy * 32 + cx]


def clear_monsters(sim):
    for i in range(8):
        poke_idx(sim, "_mon_on", i, 0)
    sim.poke("_monsters_alive", 0)


def arena(sim, px=16, py=10):
    """Area livre 9x7, jogador no centro, sem monstros/saida perto."""
    clear_monsters(sim)
    for cy in range(py - 3, py + 4):
        for cx in range(px - 4, px + 5):
            poke_cell(sim, cx, cy, 1)
    sim.poke("_player_x", px)
    sim.poke("_player_y", py)
    sim.poke("_exit_x", 1)
    sim.poke("_exit_y", 1)
    sim.poke("_stuck", 0)
    sim.poke("_strength", 120)
    for name in ("_gold", "_score", "_food_eaten", "_gold_taken",
                 "_traps_sprung", "_tunnels_dug", "_kills"):
        sim.poke(name, 0)
    sim.run(0.2)


def start_keyboard():
    sim = Sim()
    sim.run(4.5)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(2.0)                        # gera e desenha o nivel
    return sim


# ---------- cenario 1: titulo
sim = Sim()
sim.run(4.5)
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
    check("titulo desenhado (letras de bloco sobre preto)",
          sim.colors()[4] > 1800 and sim.colors()[1] > 80
          and sim.colors()[0] > 40, str(sim.colors()))
elif MONO:
    check("titulo desenhado (branco/preto, mapa revelado atras)",
          sim.colors()[1] > 12000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("titulo desenhado (vazio azul, painel, letras amarelas)",
          sim.colors()[2] > 15000 and sim.colors()[1] > 300
          and sim.colors()[0] > 1000 and sim.colors()[3] > 50,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

# ---------- cenario 2: comeca, nivel gerado, sombra do mapa
sim = start_keyboard()
check("M comeca no teclado, nivel 1, forca cheia, ouro zero",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_level_no") == 1
      and 115 <= sim.var("_strength") <= 120
      and sim.varu("_gold") == 0,
      "forca=%d" % sim.var("_strength"))
check("nivel gerado: salas, comida, ouro, armadilhas, monstros",
      5 <= sim.var("_rooms_count") <= 9
      and sim.var("_food_count") == 4
      and sim.var("_gold_count") == 5
      and sim.var("_trap_count") == 3
      and sim.var("_monsters_alive") == 4,
      "salas=%d monstros=%d" % (sim.var("_rooms_count"),
                                sim.var("_monsters_alive")))
ex, ey = sim.var("_exit_x"), sim.var("_exit_y")
px, py = sim.var("_player_x"), sim.var("_player_y")
check("saida X longe da entrada e jogador em chao",
      get_cell(sim, ex, ey) == 5
      and abs(ex - px) + abs(ey - py) >= 8
      and get_cell(sim, px, py) == 1,
      "saida=(%d,%d) jogador=(%d,%d)" % (ex, ey, px, py))
check("mapa comeca quase todo inexplorado (sombra)",
      9 <= sim.var("_explored_count") <= 25,
      str(sim.var("_explored_count")))
if SG6:
    check("jogo desenhado SG6 (vazio azul domina)",
          sim.colors()[2] > 1500, str(sim.colors()))
elif MONO:
    check("jogo desenhado mono (vazio branco domina)",
          sim.colors()[1] > 25000, str(sim.colors()))
else:
    check("jogo desenhado CG6 (vazio azul domina)",
          sim.colors()[2] > 12000, str(sim.colors()))
# anda um pouco para o preview mostrar a sombra crescendo
clear_monsters(sim)
sim.poke("_strength", 200)
sim.hold(0, 0x04, 1.5)
sim.hold(1, 0x04, 1.5)
sim.hold(7, 0x02, 1.5)
sim.hold(1, 0x01, 1.0)
save_images(sim, PPM, PREVIEW)

# forca cai em tempo real, parado
arena(sim)
s0 = sim.var("_strength")
sim.run(2.3)
check("forca cai parado (tempo real)", sim.var("_strength") <= s0 - 2,
      "%d -> %d" % (s0, sim.var("_strength")))

# movimento nos 4 sentidos + diagonal, mapa cresce
arena(sim)
exp0 = sim.var("_explored_count")
sim.hold(0, 0x04, 0.55)                 # P direita
x1 = sim.var("_player_x")
check("P anda para a direita e o mapa revelado cresce",
      x1 > 16 and sim.var("_explored_count") > exp0,
      "x=%d explorado %d->%d" % (x1, exp0, sim.var("_explored_count")))
sim.hold(7, 0x02, 0.55)                 # O esquerda
check("O anda para a esquerda", sim.var("_player_x") < x1,
      "x=%d" % sim.var("_player_x"))
arena(sim)
sim.hold(1, 0x04, 0.55)                 # Q sobe (teclado)
y1 = sim.var("_player_y")
check("Q sobe no modo teclado", y1 < 10, "y=%d" % y1)
sim.hold(1, 0x01, 0.55)                 # A desce
check("A desce", sim.var("_player_y") > y1,
      "y=%d" % sim.var("_player_y"))
arena(sim)
sim.pressed[1] = 0x04                   # Q+P diagonal
sim.pressed[0] = 0x04
sim.run(0.55)
sim.pressed[1] = 0
sim.pressed[0] = 0
check("diagonal Q+P (8 direcoes como no original)",
      sim.var("_player_x") > 16 and sim.var("_player_y") < 10,
      "(%d,%d)" % (sim.var("_player_x"), sim.var("_player_y")))

# ---------- cenario 3: comida, ouro, armadilha
arena(sim)
sim.poke("_strength", 50)
poke_cell(sim, 17, 10, 2)               # comida F
sim.hold(0, 0x04, 0.4)
check("comida F restaura forca",
      sim.var("_food_eaten") == 1 and sim.var("_strength") > 60,
      "forca=%d" % sim.var("_strength"))
arena(sim)
poke_cell(sim, 17, 10, 3)               # ouro $
sim.hold(0, 0x04, 0.4)
check("ouro $ soma no placar",
      sim.var("_gold_taken") == 1 and 10 <= sim.varu("_gold") <= 90
      and sim.varu("_score") == sim.varu("_gold"),
      "ouro=%d" % sim.varu("_gold"))
arena(sim)
poke_cell(sim, 17, 10, 4)               # armadilha
sim.hold(0, 0x04, 0.4)
check("armadilha fere e prende",
      sim.var("_traps_sprung") == 1 and sim.var("_strength") < 115
      and sim.var("_stuck") > 0,
      "forca=%d preso=%d" % (sim.var("_strength"), sim.var("_stuck")))

# ---------- cenario 4: parede barra, fogo+direcao escava
arena(sim)
poke_cell(sim, 17, 10, 0)
sim.hold(0, 0x04, 0.5)
check("parede barra sem escavar", sim.var("_player_x") == 16
      and get_cell(sim, 17, 10) == 0, "x=%d" % sim.var("_player_x"))
s0 = sim.var("_strength")
sim.pressed[5] = 0x02                   # M + P escava
sim.pressed[0] = 0x04
sim.run(0.5)
sim.pressed[5] = 0
sim.pressed[0] = 0
check("M+direcao escava a parede custando forca",
      sim.var("_tunnels_dug") >= 1 and get_cell(sim, 17, 10) == 1
      and sim.var("_strength") < s0,
      "escavados=%d forca %d->%d" % (sim.var("_tunnels_dug"), s0,
                                     sim.var("_strength")))

# ---------- cenario 5: monstros perseguem, lutam, morrem
arena(sim)
poke_idx(sim, "_mon_on", 0, 1)
poke_idx(sim, "_mon_x", 0, 20)
poke_idx(sim, "_mon_y", 0, 10)
poke_idx(sim, "_mon_type", 0, 0)
poke_idx(sim, "_mon_hp", 0, 200)
poke_idx(sim, "_mon_atk", 0, 3)
sim.run(2.0)
check("monstro persegue e golpeia ao encostar",
      var_idx(sim, "_mon_x", 0) < 20 or sim.var("_strength") < 118,
      "mon_x=%d forca=%d" % (var_idx(sim, "_mon_x", 0),
                             sim.var("_strength")))
arena(sim)
poke_idx(sim, "_mon_on", 0, 1)
poke_idx(sim, "_mon_x", 0, 17)
poke_idx(sim, "_mon_y", 0, 10)
poke_idx(sim, "_mon_type", 0, 0)
poke_idx(sim, "_mon_hp", 0, 4)
poke_idx(sim, "_mon_atk", 0, 1)
sim.hold(0, 0x04, 0.8)                  # anda contra: luta
check("andar contra o monstro mata e rende ouro/forca",
      sim.var("_kills") == 1 and var_idx(sim, "_mon_on", 0) == 0
      and sim.varu("_gold") >= 5,
      "mortes=%d ouro=%d" % (sim.var("_kills"), sim.varu("_gold")))
# fantasma atravessa parede
arena(sim)
for cy in range(7, 14):
    poke_cell(sim, 14, cy, 0)
poke_idx(sim, "_mon_on", 0, 1)
poke_idx(sim, "_mon_x", 0, 13)
poke_idx(sim, "_mon_y", 0, 10)
poke_idx(sim, "_mon_type", 0, 4)
poke_idx(sim, "_mon_hp", 0, 200)
poke_idx(sim, "_mon_atk", 0, 1)
sim.run(2.5)
check("fantasma atravessa a parede atras do jogador",
      var_idx(sim, "_mon_x", 0) >= 14,
      "mon_x=%d" % var_idx(sim, "_mon_x", 0))
# monstro nao cruza os degraus da saida
arena(sim)
poke_cell(sim, 17, 10, 5)
sim.poke("_exit_x", 17)
sim.poke("_exit_y", 10)
poke_idx(sim, "_mon_on", 0, 1)
poke_idx(sim, "_mon_x", 0, 18)
poke_idx(sim, "_mon_y", 0, 10)
poke_idx(sim, "_mon_type", 0, 0)
poke_idx(sim, "_mon_hp", 0, 200)
poke_idx(sim, "_mon_atk", 0, 1)
sim.run(2.0)
check("monstro nao pisa nos degraus da saida",
      not (var_idx(sim, "_mon_x", 0) == 17
           and var_idx(sim, "_mon_y", 0) == 10),
      "mon=(%d,%d)" % (var_idx(sim, "_mon_x", 0),
                       var_idx(sim, "_mon_y", 0)))

# ---------- cenario 6: sair pelo X sobe de nivel
arena(sim)
poke_cell(sim, 17, 10, 5)
sim.poke("_exit_x", 17)
sim.poke("_exit_y", 10)
sim.hold(0, 0x04, 0.6)
sim.run(2.5)                            # gera o nivel 2
check("sair pelo X gera nivel 2 com mais monstros",
      sim.var("_level_no") == 2 and sim.var("_levels_cleared") == 1
      and sim.var("_monsters_alive") == 5,
      "nivel=%d monstros=%d" % (sim.var("_level_no"),
                                sim.var("_monsters_alive")))

# ---------- cenario 7: forca zero = morte, game over, recomeco
arena(sim)
sim.poke("_strength", 2)
sim.run(4.0)
check("forca zero mata e abre o fim de jogo",
      sim.var("_deaths_count") == 1 and sim.var("_lives") == 0,
      "mortes=%d" % sim.var("_deaths_count"))
sim.press(5, 0x02)                      # M volta ao titulo
sim.run(4.0)                            # titulo gera outro nivel
sim.press(5, 0x02)                      # M recomeca
sim.run(2.0)
check("recomeco apos o fim: nivel 1, forca cheia, ouro zero",
      sim.var("_level_no") == 1 and sim.var("_strength") >= 115
      and sim.varu("_gold") == 0,
      "forca=%d" % sim.var("_strength"))

# ---------- cenario 8: fogo comeca no joystick
sim = Sim()
sim.run(4.5)
sim.press(1, 0x20)                      # fogo do joystick 1
sim.run(2.0)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1 and sim.var("_level_no") == 1)
arena(sim)
sim.hold(1, 0x10, 0.55)                 # joystick direita
check("joystick direita anda", sim.var("_player_x") > 16,
      "x=%d" % sim.var("_player_x"))
arena(sim)
sim.hold(1, 0x04, 0.55)                 # Q = baixo do joystick
check("no joystick, a linha do Q desce (sem cancelar)",
      sim.var("_player_y") > 10, "y=%d" % sim.var("_player_y"))

print()
print("SMOKE TEST %s: %d/%d verificacoes" % (
      "SG6" if SG6 else "MONO" if MONO else "CG6",
      sum(1 for c in checks if c), len(checks)))
sys.exit(0 if all(checks) else 1)
