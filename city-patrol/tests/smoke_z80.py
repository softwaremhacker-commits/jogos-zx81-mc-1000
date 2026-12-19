#!/usr/bin/env python3
"""Smoke test do binario do CITY PATROL num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario city-patrol, porta 0x98), fiel monocromatica RG6/HGR
256x192 (city-patrol-mono, porta 0x9E) e blocos SG6 64x48
elementos (city-patrol-sg6, porta 0x60; detectadas pelo nome).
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
variantes: titulo e escolha de nivel com O/P; M comeca e move
nos 4 sentidos com aceleracao; troca de setor pela borda;
laser dispara, abate suicida e e barrado pelo predio da
frente; suicida desce (inclusive em outro setor) e, ao pousar,
destroi o predio e danifica vizinhos; onda limpa sobe de
nivel e repara; vida extra aos 5000; cidade cai a 50%;
morte, game over e recomeco; fogo comeca no modo joystick e
move nas 4 direcoes.
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "city-patrol"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/city-patrol-sg6-screen.ppm" if SG6 else
    "/tmp/city-patrol-mono-screen.ppm" if MONO else "/tmp/city-patrol-screen.ppm")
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
for name in ("_player_x", "_player_y", "_player_sector",
             "_player_vx", "_facing", "_level_no", "_difficulty",
             "_score", "_lives", "_kills", "_deaths_count",
             "_waves_cleared", "_buildings_down", "_integrity",
             "_aliens_active", "_aliens_spawned", "_wave_quota",
             "_alien_active", "_alien_x", "_alien_y",
             "_alien_depth", "_bolt_active", "_shots_fired",
             "_shots_hit", "_bolts_blocked", "_rank_no",
             "_game_state", "_city_fallen", "_city_h", "_spawn_timer",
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
    for i in range(4):
        poke_idx(sim, "_alien_active", i, 0)
    sim.poke("_aliens_spawned", 0)
    sim.poke("_wave_quota", 99)
    sim.poke("_spawn_timer", 30000)


def place_alien(sim, idx, wx, y, depth):
    poke_idx(sim, "_alien_active", idx, 1)
    poke_idx(sim, "_alien_x", idx, wx)
    poke_idx(sim, "_alien_y", idx, y)
    poke_idx(sim, "_alien_depth", idx, depth)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.5)
    return sim


# ---------- cenario 1: titulo e nivel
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
check("titulo: estado 0, nivel medio (1)",
      sim.var("_game_state") == 0 and sim.var("_difficulty") == 1)
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1800 and sim.colors()[1] > 300
          and sim.colors()[0] > 300,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 15000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[0] > 500
          and sim.colors()[1] > 200 and sim.colors()[3] > 500,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
sim.press(0, 0x04)                      # P: sobe o nivel
check("P no titulo sobe a dificuldade", sim.var("_difficulty") == 2,
      str(sim.var("_difficulty")))
sim.press(0, 0x04)
sim.press(0, 0x04)                      # gira de volta ao medio
check("dificuldade gira 3 -> 1", sim.var("_difficulty") == 1,
      str(sim.var("_difficulty")))
sim.press(7, 0x02)                      # O: desce (gira p/ impossivel)
check("O no titulo desce a dificuldade (gira p/ 3)",
      sim.var("_difficulty") == 3, str(sim.var("_difficulty")))
sim.press(0, 0x04)                      # volta ao medio p/ os testes
sim.run(0.5)

# ---------- cenario 2: M comeca, move nos 4 sentidos, acelera
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 vidas, onda 1, cidade 100%, jogando",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_integrity") == 100
      and sim.var("_game_state") == 1,
      "vidas=%d onda=%d cidade=%d" % (sim.var("_lives"),
      sim.var("_level_no"), sim.var("_integrity")))
check("primeiro suicida surge no setor do jogador",
      sim.var("_aliens_spawned") >= 1,
      "surgidos=%d ativos=%d" % (sim.var("_aliens_spawned"),
                                 sim.var("_aliens_active")))
aliens_off(sim)
sim.poke("_player_x", 40)
sim.poke("_player_vx", 0)
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.6)                  # P direita (segurar acelera)
check("P move para a direita e acelera",
      sim.var("_player_x") > x0 + 10 and sim.var("_player_vx") >= 2,
      "%d -> %d vx=%d" % (x0, sim.var("_player_x"),
                           sim.var("_player_vx")))
x0 = sim.var("_player_x")
sim.hold(7, 0x02, 0.8)                  # O esquerda
check("O move para a esquerda", sim.var("_player_x") < x0 - 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
sim.poke("_player_y", 80)
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # Q sobe (teclado)
check("Q sobe", sim.var("_player_y") < y0 - 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x01, 0.4)                  # A desce
check("A desce", sim.var("_player_y") > y0 + 5,
      "%d -> %d" % (y0, sim.var("_player_y")))

# preview da tela de jogo com suicida descendo
sim = start_keyboard()
sim.run(1.0)
if SG6:
    check("tela de jogo desenhada (cidade em blocos)",
          sim.colors()[4] > 600 and sim.colors()[3] > 200
          and sim.colors()[1] > 50,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 10000 and sim.colors()[0] > 8000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 2000 and sim.colors()[0] > 500
          and sim.colors()[1] > 100 and sim.colors()[3] > 1000,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: troca de setor pela borda
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_x", 112)
sim.poke("_player_vx", 3)
sim.hold(0, 0x04, 0.8)                  # P atravessa a borda
check("atravessar a borda troca de setor",
      sim.var("_player_sector") == 1,
      "setor=%d x=%d" % (sim.var("_player_sector"),
                         sim.var("_player_x")))
sim.poke("_player_x", 2)
sim.poke("_player_vx", -3)
sim.hold(7, 0x02, 0.8)                  # O volta
check("borda esquerda volta de setor",
      sim.var("_player_sector") == 0,
      "setor=%d x=%d" % (sim.var("_player_sector"),
                         sim.var("_player_x")))

# ---------- cenario 4: laser dispara e abate
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_x", 20)
sim.poke("_player_y", 50)
sim.poke("_player_vx", 0)
sim.poke("_facing", 1)
place_alien(sim, 0, 70, 50, 3)          # suicida na linha do laser

def hold_alien(s):
    if s.var("_kills") == 0:
        place_alien(s, 0, 70, 50, 3)
    s.poke("_player_x", 20)
    s.poke("_player_y", 50)
    s.poke("_player_vx", 0)
sim.pressed[5] = 0x02                   # M: laser
sim.run(1.2, sample=hold_alien)
sim.pressed[5] = 0
check("M dispara o laser", sim.var("_shots_fired") >= 1,
      "tiros=%d" % sim.var("_shots_fired"))
check("laser abate o suicida (+100 na rua da frente)",
      sim.var("_kills") >= 1 and sim.var("_shots_hit") >= 1
      and sim.varu("_score") >= 100,
      "abates=%d pontos=%d" % (sim.var("_kills"),
                               sim.varu("_score")))

# ---------- cenario 5: predio da frente barra o laser
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_x", 4)
sim.poke("_player_y", 170)              # baixo, atras de predio alto
sim.poke("_player_vx", 0)
sim.poke("_facing", 1)

def hold_low(s):
    s.poke("_player_x", 4)
    s.poke("_player_y", 170)
    s.poke("_player_vx", 0)
sim.pressed[5] = 0x02
sim.run(1.0, sample=hold_low)
sim.pressed[5] = 0
check("laser baixo e barrado pelo predio da frente",
      sim.var("_bolts_blocked") >= 1 and sim.var("_kills") == 0,
      "barrados=%d tiros=%d" % (sim.var("_bolts_blocked"),
                                sim.var("_shots_fired")))

# ---------- cenario 6: suicida desce, pousa e destroi
sim = start_keyboard()
aliens_off(sim)
sim.poke("_player_x", 100)              # fora da rota do suicida
place_alien(sim, 0, 40, 40, 2)
y0 = var_idx(sim, "_alien_y", 0)
sim.run(1.5)
check("suicida desce em direcao a cidade",
      var_idx(sim, "_alien_y", 0) > y0 + 3,
      "%d -> %d" % (y0, var_idx(sim, "_alien_y", 0)))
# suicida em outro setor tambem desce (patrulha importa)
place_alien(sim, 1, 128 + 40, 40, 1)
y0 = var_idx(sim, "_alien_y", 1)
sim.run(1.5)
check("suicida em outro setor continua descendo",
      var_idx(sim, "_alien_y", 1) > y0 + 3,
      "%d -> %d" % (y0, var_idx(sim, "_alien_y", 1)))
aliens_off(sim)
down0 = sim.var("_buildings_down")
# pouso na rua da frente (base 188, altura 8): y=179 desce e explode
place_alien(sim, 0, 40, 179, 3)
sim.run(1.5)
check("suicida que pousa destroi o predio",
      sim.var("_buildings_down") > down0
      and var_idx(sim, "_alien_active", 0) == 0,
      "caidos=%d cidade=%d" % (sim.var("_buildings_down"),
                               sim.var("_integrity")))
check("integridade da cidade cai com a destruicao",
      sim.var("_integrity") < 100, str(sim.var("_integrity")))

# ---------- cenario 7: onda limpa sobe de nivel e repara
sim = start_keyboard()
aliens_off(sim)
sim.poke("_buildings_down", 2)
sim.poke("_integrity", 98)
# dois predios em ruina para a equipe reparar
addr = symbols["_city_h"]
sim.m.memory[addr] = 6
sim.m.memory[addr + 1] = 6
sim.poke("_aliens_spawned", 99)
sim.poke("_wave_quota", 99)
sim.run(3.5)
check("limpar a onda sobe de nivel",
      sim.var("_waves_cleared") >= 1 and sim.var("_level_no") == 2,
      "ondas=%d nivel=%d" % (sim.var("_waves_cleared"),
                             sim.var("_level_no")))
check("equipes reparam predios entre ondas",
      sim.var("_buildings_down") == 0
      and sim.var("_integrity") == 100,
      "caidos=%d cidade=%d" % (sim.var("_buildings_down"),
                               sim.var("_integrity")))

# ---------- cenario 8: vida extra aos 5000
sim = start_keyboard()
aliens_off(sim)
sim.poke("_score", 4950)
sim.poke("_player_x", 20)
sim.poke("_player_y", 50)
sim.poke("_player_vx", 0)
sim.poke("_facing", 1)
sim.pressed[5] = 0x02
sim.run(1.2, sample=hold_alien)
sim.pressed[5] = 0
check("vida extra ao cruzar 5000 pontos",
      sim.var("_lives") == 4 and sim.varu("_score") >= 5000,
      "vidas=%d pontos=%d" % (sim.var("_lives"),
                              sim.varu("_score")))

# ---------- cenario 9: cidade cai a 50%
sim = start_keyboard()
aliens_off(sim)
sim.poke("_buildings_down", 63)
sim.poke("_integrity", 51)
place_alien(sim, 0, 40, 179, 3)
sim.run(2.5)
check("cidade a 50% cai e encerra a partida",
      sim.var("_city_fallen") == 1 and sim.var("_game_state") == 2,
      "caiu=%d estado=%d cidade=%d" % (sim.var("_city_fallen"),
      sim.var("_game_state"), sim.var("_integrity")))

# ---------- cenario 10: morte, game over e recomeco
sim = start_keyboard()
aliens_off(sim)
sim.poke("_lives", 1)

def hold_killer(s):
    place_alien(s, 0, s.var("_player_sector") * 128
                + s.var("_player_x") + 2, s.var("_player_y"), 3)
sim.run(0.8, sample=hold_killer)
sim.run(4)
check("colisao com suicida mata e encerra",
      sim.var("_deaths_count") >= 1 and sim.var("_lives") == 0
      and sim.var("_game_state") == 2,
      "mortes=%d vidas=%d estado=%d" % (sim.var("_deaths_count"),
                              sim.var("_lives"),
                              sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1)
check("game over volta ao titulo e recomeca com 3 vidas",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_integrity") == 100,
      "vidas=%d nivel=%d cidade=%d" % (sim.var("_lives"),
      sim.var("_level_no"), sim.var("_integrity")))

# ---------- cenario 11: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(1.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3)
aliens_off(sim)
sim.poke("_player_x", 40)
sim.poke("_player_vx", 0)
x0 = sim.var("_player_x")
sim.hold(1, 0x10, 0.6)                  # joystick direita
check("joystick direita move", sim.var("_player_x") > x0 + 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
sim.hold(1, 0x08, 0.8)                  # joystick esquerda
check("joystick esquerda move", sim.var("_player_x") < x0 - 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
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
shots0 = sim.var("_shots_fired")
sim.press(1, 0x20)                      # fogo do joystick atira
check("fogo do joystick dispara o laser",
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
