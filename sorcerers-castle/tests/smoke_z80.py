#!/usr/bin/env python3
"""Smoke test do binario do SORCERER'S CASTLE num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario sorcerers-castle, porta 0x98), fiel monocromatica RG6/HGR
256x192 (sorcerers-castle-mono, porta 0x9E) e blocos SG6 64x48
elementos (sorcerers-castle-sg6, porta 0x60; detectadas pelo nome).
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
variantes: titulo; M comeca e move nos 4 sentidos; parede para;
tesouro, pocao, chave e espada recolhidos; porta trancada sem
chave e aberta com chave; combate corpo a corpo (matar monstro,
monstro fere e persegue); pocao bebida cura; feiticeiro morto
deixa a coroa, escada sem coroa nao sai e com coroa sobe de
andar; vitoria no 3o andar; morte, game over e recomeco; fogo
comeca no modo joystick e move nas 4 direcoes.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sorcerers-castle"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sorcerers-castle-sg6-screen.ppm" if SG6 else
    "/tmp/sorcerers-castle-mono-screen.ppm" if MONO else "/tmp/sorcerers-castle-screen.ppm")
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
for name in ("_player_x", "_player_y", "_player_hp", "_level_no",
             "_score", "_lives", "_deaths_count", "_phases_cleared",
             "_victory", "_gold", "_potions", "_has_key",
             "_has_sword", "_has_crown", "_kills",
             "_treasures_found", "_turns", "_msg_code",
             "_boss_x", "_boss_y", "_boss_hp", "_boss_alive",
             "_mon_x", "_mon_y", "_mon_hp", "_mon_alive", "_grid",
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



def monsters_off(sim):
    for i in range(5):
        poke_idx(sim, "_mon_alive", i, 0)


def place_player(sim, cx, cy):
    sim.poke("_player_x", cx)
    sim.poke("_player_y", cy)


def pos(sim):
    return (sim.var("_player_x"), sim.var("_player_y"))


def start_keyboard():
    sim = Sim()
    sim.run(6)
    sim.press(5, 0x02, sec=0.75)         # M comeca (teclado)
    sim.run(3)
    return sim


# ---------- cenario 1: titulo
sim = Sim()
sim.run(6)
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
          sim.colors()[4] > 1800 and sim.colors()[1] > 300
          and sim.colors()[0] > 100,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 20000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[0] > 500
          and sim.colors()[1] > 200 and sim.colors()[3] > 10,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

# ---------- cenario 2: M comeca, move nos 4 sentidos, parede para
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: andar 1, HP 20, 1 pocao, feiticeiro vivo",
      sim.var("_level_no") == 1 and sim.var("_player_hp") == 20
      and sim.var("_potions") == 1 and sim.var("_boss_alive") == 1
      and pos(sim) == (1, 1),
      "andar=%d hp=%d pos=%s" % (sim.var("_level_no"),
                                 sim.var("_player_hp"), pos(sim)))
monsters_off(sim)
sim.press(0, 0x04, sec=0.75)                      # P direita
check("P move para a direita", pos(sim) == (2, 1), str(pos(sim)))
sim.press(7, 0x02, sec=0.75)                      # O esquerda
check("O move para a esquerda", pos(sim) == (1, 1), str(pos(sim)))
sim.press(1, 0x01, sec=0.75)                      # A desce
check("A desce", pos(sim) == (1, 2), str(pos(sim)))
sim.press(1, 0x04, sec=0.75)                      # Q sobe (teclado)
check("Q sobe", pos(sim) == (1, 1), str(pos(sim)))
turns0 = sim.var("_turns")
sim.press(7, 0x02, sec=0.75)                      # O contra a parede
check("parede para e nao gasta turno",
      pos(sim) == (1, 1) and sim.var("_turns") == turns0,
      "pos=%s turnos=%d" % (pos(sim), sim.var("_turns")))

# preview da tela de jogo com monstros e feiticeiro
sim = start_keyboard()
sim.run(0.5)
if SG6:
    check("tela de jogo desenhada (paredes vermelhas, cavaleiro amarelo)",
          sim.colors()[4] > 1500 and sim.colors()[3] > 400
          and sim.colors()[1] > 50 and sim.colors()[0] > 10,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 15000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[3] > 1000
          and sim.colors()[1] > 100 and sim.colors()[0] > 50,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: tesouro, pocao, chave e espada
sim = start_keyboard()
monsters_off(sim)
place_player(sim, 4, 5)
sim.press(0, 0x04, sec=0.75)                      # tesouro em (5,5)
check("tesouro: +150 pontos, +50 de ouro",
      sim.var("_treasures_found") == 1 and sim.var("_gold") == 50
      and sim.varu("_score") >= 150,
      "ouro=%d pontos=%d" % (sim.var("_gold"), sim.varu("_score")))
place_player(sim, 5, 3)
sim.press(0, 0x04, sec=0.75)                      # pocao em (6,3)
check("pocao recolhida", sim.var("_potions") == 2,
      str(sim.var("_potions")))
place_player(sim, 1, 6)
sim.press(1, 0x01, sec=0.75)                      # chave em (1,7)
check("chave recolhida", sim.var("_has_key") == 1)
place_player(sim, 4, 10)
sim.press(0, 0x04, sec=0.75)                      # espada em (5,10)
check("espada recolhida", sim.var("_has_sword") == 1)

# ---------- cenario 4: porta trancada e aberta com a chave
sim = start_keyboard()
monsters_off(sim)
place_player(sim, 10, 3)
sim.press(0, 0x04, sec=0.75)                      # porta em (11,3) sem chave
check("porta trancada sem a chave",
      pos(sim) == (10, 3) and sim.var("_msg_code") == 2,
      "pos=%s msg=%d" % (pos(sim), sim.var("_msg_code")))
sim.poke("_has_key", 1)
sim.press(0, 0x04, sec=0.75)
check("com a chave a porta abre (+50)",
      sim.varu("_score") >= 50 and sim.var("_msg_code") == 3,
      "pontos=%d msg=%d" % (sim.varu("_score"), sim.var("_msg_code")))
sim.press(0, 0x04, sec=0.75)
check("atravessa a porta aberta para a camara",
      pos(sim) == (11, 3), str(pos(sim)))

# ---------- cenario 5: combate, monstro fere e persegue
sim = start_keyboard()
monsters_off(sim)
poke_idx(sim, "_mon_alive", 0, 1)
poke_idx(sim, "_mon_x", 0, 3)
poke_idx(sim, "_mon_y", 0, 1)
poke_idx(sim, "_mon_hp", 0, 1)
place_player(sim, 2, 1)
score0 = sim.varu("_score")
sim.press(0, 0x04, sec=0.75)                      # anda no monstro: ataca
check("andar no monstro ataca e mata (+100)",
      var_idx(sim, "_mon_alive", 0) == 0 and sim.var("_kills") == 1
      and sim.varu("_score") >= score0 + 100 and pos(sim) == (2, 1),
      "mortos=%d pontos=%d" % (sim.var("_kills"), sim.varu("_score")))
poke_idx(sim, "_mon_alive", 0, 1)
poke_idx(sim, "_mon_x", 0, 3)
poke_idx(sim, "_mon_y", 0, 1)
poke_idx(sim, "_mon_hp", 0, 99)
hp0 = sim.var("_player_hp")
sim.press(0, 0x04, sec=0.75)                      # ataca, monstro revida
check("monstro ao lado fere no turno dele",
      sim.var("_player_hp") < hp0,
      "hp %d -> %d" % (hp0, sim.var("_player_hp")))
poke_idx(sim, "_mon_x", 0, 5)
poke_idx(sim, "_mon_y", 0, 1)
sim.poke("_player_hp", 10)
sim.poke("_potions", 2)
sim.press(5, 0x02, sec=0.75)                      # M bebe pocao (fogo)
check("fogo bebe pocao e cura 8",
      sim.var("_player_hp") == 18 and sim.var("_potions") == 1,
      "hp=%d pocoes=%d" % (sim.var("_player_hp"), sim.var("_potions")))
check("monstro persegue no turno dele",
      var_idx(sim, "_mon_x", 0) < 5,
      "monstro x=%d" % var_idx(sim, "_mon_x", 0))

# ---------- cenario 6: feiticeiro, coroa e escada
sim = start_keyboard()
monsters_off(sim)
place_player(sim, 12, 3)
sim.press(0, 0x04, sec=0.9)                      # escada em (13,3) sem coroa
check("escada sem coroa nao sai do andar",
      sim.var("_level_no") == 1 and sim.var("_phases_cleared") == 0,
      "andar=%d msg=%d" % (sim.var("_level_no"), sim.var("_msg_code")))
sim.poke("_boss_hp", 1)
place_player(sim, 13, 1)
score0 = sim.varu("_score")
sim.press(0, 0x04, sec=0.9)                      # ataca o feiticeiro em (14,1)
check("matar o feiticeiro deixa a coroa (+1000)",
      sim.var("_boss_alive") == 0 and sim.var("_has_crown") == 1
      and sim.varu("_score") >= score0 + 1000,
      "coroa=%d pontos=%d" % (sim.var("_has_crown"),
                              sim.varu("_score")))
place_player(sim, 12, 3)
sim.press(0, 0x04, sec=0.9)                      # escada com a coroa
sim.run(4)
check("com a coroa a escada sobe de andar",
      sim.var("_level_no") == 2 and sim.var("_phases_cleared") == 1
      and sim.var("_boss_alive") == 1,
      "andar=%d fases=%d" % (sim.var("_level_no"),
                             sim.var("_phases_cleared")))

# ---------- cenario 7: vitoria no 3o andar
sim = start_keyboard()
monsters_off(sim)
sim.poke("_level_no", 3)
sim.poke("_has_crown", 1)
place_player(sim, 12, 3)
sim.press(0, 0x04, sec=0.75)
sim.run(1)
check("sair com a coroa no 3o andar vence o jogo",
      sim.var("_victory") == 1, str(sim.var("_victory")))
sim.press(5, 0x02, sec=0.75)                      # fogo volta ao titulo
sim.run(4)
sim.press(5, 0x02, sec=0.75)                      # M comeca de novo
sim.run(3)
check("vitoria volta ao titulo e recomeca no andar 1",
      sim.var("_level_no") == 1 and sim.var("_player_hp") == 20,
      "andar=%d hp=%d" % (sim.var("_level_no"), sim.var("_player_hp")))

# ---------- cenario 8: morte, game over e recomeco
sim = start_keyboard()
monsters_off(sim)
poke_idx(sim, "_mon_alive", 0, 1)
poke_idx(sim, "_mon_x", 0, 3)
poke_idx(sim, "_mon_y", 0, 1)
poke_idx(sim, "_mon_hp", 0, 99)
place_player(sim, 2, 1)
sim.poke("_player_hp", 1)
sim.press(0, 0x04, sec=0.75)                      # ataca e o revide mata
sim.run(1)
check("HP zerado mata e encerra",
      sim.var("_deaths_count") >= 1 and sim.var("_lives") == 0
      and sim.var("_player_hp") == 0,
      "mortes=%d vidas=%d" % (sim.var("_deaths_count"),
                              sim.var("_lives")))
sim.press(5, 0x02, sec=0.75)                      # fogo volta ao titulo
sim.run(4)
sim.press(5, 0x02, sec=0.75)                      # M comeca de novo
sim.run(3)
check("game over volta ao titulo e recomeca com HP cheio",
      sim.var("_level_no") == 1 and sim.var("_player_hp") == 20
      and sim.var("_lives") == 1,
      "andar=%d hp=%d" % (sim.var("_level_no"), sim.var("_player_hp")))

# ---------- cenario 9: fogo comeca no modo joystick
sim = Sim()
sim.run(6)
sim.press(1, 0x20, sec=0.75)             # fogo do joystick
sim.run(3)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_level_no") == 1)
monsters_off(sim)
sim.press(1, 0x10, sec=0.75)                      # joystick direita
check("joystick direita move", pos(sim) == (2, 1), str(pos(sim)))
sim.press(1, 0x08, sec=0.75)                      # joystick esquerda
check("joystick esquerda move", pos(sim) == (1, 1), str(pos(sim)))
sim.press(1, 0x04, sec=0.75)                      # joystick baixo (Q)
check("joystick baixo desce (Q nao sobe neste modo)",
      pos(sim) == (1, 2), str(pos(sim)))
sim.press(1, 0x02, sec=0.75)                      # joystick cima (I)
check("joystick cima sobe", pos(sim) == (1, 1), str(pos(sim)))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
