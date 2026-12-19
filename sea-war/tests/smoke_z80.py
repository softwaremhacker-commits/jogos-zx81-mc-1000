#!/usr/bin/env python3
"""Smoke test do binario do SEA WAR num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario sea-war, porta 0x98), fiel monocromatica RG6/HGR
256x192 (sea-war-mono, porta 0x9E) e blocos SG6 64x48 elementos
(sea-war-sg6, porta 0x60; detectadas pelo nome). O SG6 e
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
  Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y6 (0xBF): N=02
  Y7 (0x7F): O=02   Y4 (0xEF): espaco=08

Cenarios, cada um numa maquina fresca, mesmo roteiro nas tres
variantes: titulo; M comeca (3 subs, deposito pelo navio-mae),
deriva para tras sem avanco, P avanca, Q/A sobe/desce com
limites da superficie e do fundo; torpedo abate U-boat (+20) e
nao helicoptero; missil vertical abate helicoptero (+100) e
navio (+50) e nao U-boat; torpedo raso abate o navio; U-boat
atira, navio atira na diagonal, helicoptero solta carga;
escalada com os tres inimigos; submarino extra a 1000; morte
deposita outro sub mantendo o placar; game over e recomeco;
fogo comeca no modo joystick (cima/baixo/direita avanca/fogo
torpedo/esquerda missil).
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sea-war"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sea-war-sg6-screen.ppm" if SG6 else
    "/tmp/sea-war-mono-screen.ppm" if MONO else "/tmp/sea-war-screen.ppm")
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
for name in ("_player_x", "_player_y", "_scroll_x", "_level",
             "_score", "_lives", "_kills", "_kills_uboat",
             "_kills_ship", "_kills_heli", "_deaths_count",
             "_extra_subs", "_next_extra", "_uboat_active",
             "_uboat_x", "_uboat_y", "_ship_active", "_ship_x",
             "_heli_active", "_heli_x", "_heli_y", "_torp_active",
             "_torp_x", "_torp_y", "_miss_active", "_miss_x",
             "_miss_y", "_eshot_active", "_eshot_x", "_eshot_y",
             "_eshot_vx", "_eshot_vy", "_shots_fired",
             "_missiles_fired", "_enemy_shots", "_game_state",
             "_spawn_timer", "_ship_timer", "_heli_timer",
             "_deposit_timer", "_control_joystick_mode", "_ticks"):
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


def enemies_off(sim):
    for i in range(4):
        poke_idx(sim, "_uboat_active", i, 0)
    for i in range(2):
        poke_idx(sim, "_heli_active", i, 0)
    for i in range(3):
        poke_idx(sim, "_torp_active", i, 0)
        poke_idx(sim, "_miss_active", i, 0)
    for i in range(6):
        poke_idx(sim, "_eshot_active", i, 0)
    sim.poke("_ship_active", 0)
    sim.poke("_spawn_timer", 30000)
    sim.poke("_ship_timer", 30000)
    sim.poke("_heli_timer", 30000)


def place_uboat(sim, idx, x, y):
    poke_idx(sim, "_uboat_active", idx, 1)
    poke_idx(sim, "_uboat_x", idx, x)
    poke_idx(sim, "_uboat_y", idx, y)


def place_heli(sim, idx, x, y):
    poke_idx(sim, "_heli_active", idx, 1)
    poke_idx(sim, "_heli_x", idx, x)
    poke_idx(sim, "_heli_y", idx, y)


def clear_eshots(sim):
    for i in range(6):
        poke_idx(sim, "_eshot_active", i, 0)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(3.5)                        # navio-mae deposita o sub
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
check("linhas varridas Y0/Y1/Y4/Y5/Y6/Y7",
      {0xFE, 0xFD, 0xEF, 0xDF, 0xBF, 0x7F} <= sim.latches_seen,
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
check("titulo: estado 0, 3 submarinos",
      sim.var("_game_state") == 0 and sim.var("_lives") == 3)
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1500 and sim.colors()[1] > 100
          and sim.colors()[0] > 100,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 12000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (mar azul, ceu amarelo)",
          sim.colors()[2] > 5000 and sim.colors()[1] > 1000
          and sim.colors()[3] > 100 and sim.colors()[0] > 500,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

# ---------- cenario 2: M comeca, deposito, deriva/avanco, Q/A
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 subs, nivel 1, jogando, deposito concluido",
      sim.var("_lives") == 3 and sim.var("_level") == 1
      and sim.var("_game_state") == 1
      and sim.var("_deposit_timer") == 0
      and sim.var("_player_y") >= 58,
      "subs=%d nivel=%d y=%d" % (sim.var("_lives"),
      sim.var("_level"), sim.var("_player_y")))
enemies_off(sim)
sim.poke("_player_x", 60)
sim.poke("_player_y", 100)
sim.run(1.0)
check("sem segurar o avanco, deriva de volta p/ esquerda",
      sim.var("_player_x") < 52, "x=%d" % sim.var("_player_x"))
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.8)                  # P: avanca
check("P avanca para a direita",
      sim.var("_player_x") > x0 + 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
sim.poke("_player_y", 100)
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # Q sobe (teclado)
check("Q sobe", sim.var("_player_y") < y0 - 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x01, 0.4)                  # A desce
check("A desce", sim.var("_player_y") > y0 + 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
sim.hold(1, 0x04, 2.0)                  # Q ate a superficie
check("nao sai da agua (para logo abaixo da superficie)",
      sim.var("_player_y") == 58, "y=%d" % sim.var("_player_y"))
sim.hold(1, 0x01, 3.0)                  # A ate o fundo
check("nao atravessa o fundo do mar",
      sim.var("_player_y") == 164, "y=%d" % sim.var("_player_y"))

# preview da tela de jogo com os tres inimigos
sim = start_keyboard()
enemies_off(sim)
sim.poke("_player_x", 16)
sim.poke("_player_y", 96)

def pose_all(s):
    s.poke("_player_x", 16)
    s.poke("_player_y", 96)
    place_uboat(s, 0, 88, 118)
    place_heli(s, 0, 84, 34)
    s.poke("_ship_active", 1)
    s.poke("_ship_x", 52)
    clear_eshots(s)
best_red = [0]
def pose_capture(s):
    pose_all(s)
    c = s.colors()
    red = c[0] if MONO else c[3]
    if red > best_red[0]:
        best_red[0] = red
        save_images(s, PPM, PREVIEW)
sim.run(1.5, sample=pose_capture)
if SG6:
    check("tela de jogo desenhada (inimigos em blocos)",
          sim.colors()[4] > 800 and sim.colors()[0] > 100
          and best_red[0] > 30,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 12000 and best_red[0] > 4000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (mar azul, ceu amarelo)",
          sim.colors()[2] > 5000 and sim.colors()[1] > 1000
          and best_red[0] > 100,
          str(sim.colors()))

# ---------- cenario 3: torpedo abate U-boat (+20), nao heli
sim = start_keyboard()
enemies_off(sim)
sim.poke("_player_x", 20)
sim.poke("_player_y", 100)

def hold_uboat(s):
    if s.var("_kills_uboat") == 0:
        place_uboat(s, 0, 72, 100)
    s.poke("_player_x", 20)
    s.poke("_player_y", 100)
    clear_eshots(s)
sim.pressed[5] = 0x02                   # M: torpedo
sim.run(1.5, sample=hold_uboat)
sim.pressed[5] = 0
check("M dispara torpedos", sim.var("_shots_fired") >= 1,
      "tiros=%d" % sim.var("_shots_fired"))
check("torpedo abate o U-boat (+20)",
      sim.var("_kills_uboat") >= 1 and sim.varu("_score") >= 20,
      "abates=%d pontos=%d" % (sim.var("_kills_uboat"),
                               sim.varu("_score")))

sim = start_keyboard()
enemies_off(sim)

def hold_heli_low(s):
    place_heli(s, 0, 72, 100)           # heli na linha do torpedo
    s.poke("_player_x", 20)
    s.poke("_player_y", 100)
    clear_eshots(s)
sim.pressed[5] = 0x02
sim.run(1.2, sample=hold_heli_low)
sim.pressed[5] = 0
check("torpedo nao abate helicoptero (so o missil)",
      sim.var("_kills_heli") == 0 and var_idx(sim, "_heli_active", 0) == 1,
      "abates heli=%d" % sim.var("_kills_heli"))

# ---------- cenario 4: missil abate heli (+100) e navio (+50),
#            nao U-boat; torpedo raso tambem abate o navio
sim = start_keyboard()
enemies_off(sim)

def hold_heli_above(s):
    if s.var("_kills_heli") == 0:
        place_heli(s, 0, 44, 34)
    s.poke("_player_x", 40)
    s.poke("_player_y", 110)
    clear_eshots(s)
sim.pressed[6] = 0x02                   # N: missil p/ cima
sim.run(1.5, sample=hold_heli_above)
sim.pressed[6] = 0
check("N dispara misseis verticais", sim.var("_missiles_fired") >= 1,
      "misseis=%d" % sim.var("_missiles_fired"))
check("missil abate o helicoptero (+100)",
      sim.var("_kills_heli") >= 1 and sim.varu("_score") >= 100,
      "abates=%d pontos=%d" % (sim.var("_kills_heli"),
                               sim.varu("_score")))

sim = start_keyboard()
enemies_off(sim)

def hold_uboat_above(s):
    place_uboat(s, 0, 44, 70)           # U-boat acima do jogador
    s.poke("_player_x", 40)
    s.poke("_player_y", 120)
    clear_eshots(s)
sim.pressed[6] = 0x02
sim.run(1.2, sample=hold_uboat_above)
sim.pressed[6] = 0
check("missil nao abate U-boat (so o torpedo)",
      sim.var("_kills_uboat") == 0
      and var_idx(sim, "_uboat_active", 0) == 1,
      "abates uboat=%d" % sim.var("_kills_uboat"))

sim = start_keyboard()
enemies_off(sim)

def hold_ship_above(s):
    if s.var("_kills_ship") == 0:
        s.poke("_ship_active", 1)
        s.poke("_ship_x", 36)
    s.poke("_player_x", 40)
    s.poke("_player_y", 110)
    clear_eshots(s)
sim.pressed[6] = 0x02
sim.run(1.5, sample=hold_ship_above)
sim.pressed[6] = 0
check("missil abate o navio de guerra (+50)",
      sim.var("_kills_ship") >= 1 and sim.varu("_score") >= 50,
      "abates=%d pontos=%d" % (sim.var("_kills_ship"),
                               sim.varu("_score")))

sim = start_keyboard()
enemies_off(sim)

def hold_ship_shallow(s):
    if s.var("_kills_ship") == 0:
        s.poke("_ship_active", 1)
        s.poke("_ship_x", 72)
    s.poke("_player_x", 20)
    s.poke("_player_y", 58)             # raso, junto a superficie
    clear_eshots(s)
sim.pressed[5] = 0x02
sim.run(1.5, sample=hold_ship_shallow)
sim.pressed[5] = 0
check("torpedo raso tambem abate o navio (+50)",
      sim.var("_kills_ship") >= 1 and sim.varu("_score") >= 50,
      "abates=%d pontos=%d" % (sim.var("_kills_ship"),
                               sim.varu("_score")))

# ---------- cenario 5: inimigos atiram (torpedo, diagonal, carga)
sim = start_keyboard()
enemies_off(sim)

def hold_shooter(s):
    place_uboat(s, 0, 96, 100)
    s.poke("_player_x", 16)
    s.poke("_player_y", 140)
sim.run(6.0, sample=hold_shooter)
check("U-boat atira torpedos",
      sim.var("_enemy_shots") >= 1,
      "tiros inimigos=%d" % sim.var("_enemy_shots"))

sim = start_keyboard()
enemies_off(sim)
diag = [0]

def hold_ship_fire(s):
    s.poke("_ship_active", 1)
    s.poke("_ship_x", 84)
    s.poke("_player_x", 16)
    s.poke("_player_y", 150)
    for i in range(6):
        if var_idx(s, "_eshot_active", i) and \
                var_idx(s, "_eshot_vx", i) < 0 and \
                var_idx(s, "_eshot_vy", i) > 0:
            diag[0] = 1
sim.run(6.0, sample=hold_ship_fire)
check("navio atira na diagonal (carga p/ baixo-esquerda)",
      sim.var("_enemy_shots") >= 1 and diag[0] == 1,
      "tiros=%d diag=%d" % (sim.var("_enemy_shots"), diag[0]))

sim = start_keyboard()
enemies_off(sim)
drop = [0]

def hold_heli_fire(s):
    place_heli(s, 0, 84, 34)
    s.poke("_player_x", 16)
    s.poke("_player_y", 150)
    for i in range(6):
        if var_idx(s, "_eshot_active", i) and \
                var_idx(s, "_eshot_vx", i) == 0 and \
                var_idx(s, "_eshot_vy", i) > 0:
            drop[0] = 1
sim.run(6.0, sample=hold_heli_fire)
check("helicoptero solta carga de profundidade",
      sim.var("_enemy_shots") >= 1 and drop[0] == 1,
      "tiros=%d carga=%d" % (sim.var("_enemy_shots"), drop[0]))

# ---------- cenario 6: escalada (U-boats, navio, helicoptero)
sim = start_keyboard()
enemies_off(sim)
sim.poke("_spawn_timer", 0)
sim.poke("_ship_timer", 0)
sim.poke("_heli_timer", 0)
sim.poke("_player_y", 150)

def feed(s):
    s.poke("_player_y", 150)
    clear_eshots(s)
sim.run(2.0, sample=feed)
check("escalada: U-boat, navio e helicoptero entram em cena",
      sum(var_idx(sim, "_uboat_active", i) for i in range(4)) >= 1
      and sim.var("_ship_active") == 1
      and sum(var_idx(sim, "_heli_active", i) for i in range(2)) >= 1,
      "uboats=%d navio=%d helis=%d" % (
          sum(var_idx(sim, "_uboat_active", i) for i in range(4)),
          sim.var("_ship_active"),
          sum(var_idx(sim, "_heli_active", i) for i in range(2))))

# ---------- cenario 7: submarino extra a 1000
sim = start_keyboard()
enemies_off(sim)
sim.poke("_score", 990)
sim.pressed[5] = 0x02
sim.run(1.5, sample=hold_uboat)
sim.pressed[5] = 0
check("submarino extra ao passar de 1000 (proximo a 4500)",
      sim.var("_kills_uboat") >= 1 and sim.var("_lives") == 4
      and sim.var("_extra_subs") == 1
      and sim.var("_next_extra") == 4500,
      "pontos=%d subs=%d proximo=%d" % (sim.varu("_score"),
      sim.var("_lives"), sim.var("_next_extra")))

# ---------- cenario 8: morte deposita outro sub, placar fica
sim = start_keyboard()
enemies_off(sim)
sim.poke("_score", 300)
sim.poke("_player_x", 24)
sim.poke("_player_y", 100)

def hold_killer(s):
    if s.var("_deaths_count") == 0:
        place_uboat(s, 0, 26, s.var("_player_y"))
sim.run(0.8, sample=hold_killer)
sim.run(5)
check("morte: um sub a menos, deposito de novo, placar fica",
      sim.var("_deaths_count") == 1 and sim.var("_lives") == 2
      and sim.varu("_score") == 300
      and sim.var("_game_state") == 1
      and sim.var("_deposit_timer") == 0,
      "mortes=%d subs=%d pontos=%d" % (sim.var("_deaths_count"),
      sim.var("_lives"), sim.varu("_score")))

# ---------- cenario 9: game over e recomeco
sim = start_keyboard()
enemies_off(sim)
sim.poke("_lives", 1)
sim.poke("_player_x", 24)
sim.poke("_player_y", 100)
sim.run(0.8, sample=hold_killer)
sim.run(4)
check("perder o ultimo submarino encerra a partida",
      sim.var("_deaths_count") >= 1 and sim.var("_lives") == 0
      and sim.var("_game_state") == 2,
      "mortes=%d subs=%d estado=%d" % (sim.var("_deaths_count"),
                              sim.var("_lives"),
                              sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(3.5)
check("game over volta ao titulo e recomeca com 3 subs",
      sim.var("_lives") == 3 and sim.var("_level") == 1
      and sim.varu("_score") == 0,
      "subs=%d nivel=%d pontos=%d" % (sim.var("_lives"),
      sim.var("_level"), sim.varu("_score")))

# ---------- cenario 10: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(3.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3
      and sim.var("_deposit_timer") == 0)
enemies_off(sim)
sim.poke("_player_x", 40)
sim.poke("_player_y", 100)
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # joystick baixo (Q)
check("joystick baixo desce (Q nao sobe neste modo)",
      sim.var("_player_y") > y0 + 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
y0 = sim.var("_player_y")
sim.hold(1, 0x02, 0.4)                  # joystick cima (I)
check("joystick cima sobe", sim.var("_player_y") < y0 - 5,
      "%d -> %d" % (y0, sim.var("_player_y")))
sim.poke("_player_x", 30)
x0 = sim.var("_player_x")
sim.hold(1, 0x10, 0.8)                  # joystick direita: avanca
check("joystick direita avanca",
      sim.var("_player_x") > x0 + 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
shots0 = sim.var("_shots_fired")
sim.press(1, 0x20)                      # fogo: torpedo
check("fogo do joystick dispara o torpedo",
      sim.var("_shots_fired") > shots0,
      "tiros=%d" % sim.var("_shots_fired"))
miss0 = sim.var("_missiles_fired")
sim.hold(1, 0x08, 0.5)                  # joystick esquerda: missil
check("joystick esquerda dispara o missil vertical",
      sim.var("_missiles_fired") > miss0,
      "misseis=%d" % sim.var("_missiles_fired"))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
