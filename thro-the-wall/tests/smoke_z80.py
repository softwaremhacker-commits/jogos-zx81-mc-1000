#!/usr/bin/env python3
"""Smoke test do binario do THRO THE WALL num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario thro-the-wall, porta 0x98), fiel monocromatica RG6/HGR
256x192 (thro-the-wall-mono, porta 0x9E) e blocos SG6 64x48
elementos (thro-the-wall-sg6, porta 0x60; detectadas pelo nome).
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
variantes: titulo e escolha de velocidade com O/P; M comeca,
raquete anda com O/P e a bola acompanha no saque; M saca;
tijolo derrubado pontua e rebate; raquete rebate com angulo;
parede lateral rebate; teto encolhe a raquete; bola perdida
custa vida e volta ao saque; parede limpa sobe de fase com
desenho novo; vida extra aos 3000; game over e recomeco;
fogo comeca no modo joystick, move e saca.
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "thro-the-wall"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/thro-the-wall-sg6-screen.ppm" if SG6 else
    "/tmp/thro-the-wall-mono-screen.ppm" if MONO else "/tmp/thro-the-wall-screen.ppm")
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
for name in ("_player_x", "_paddle_w", "_ball_x", "_ball_y",
             "_ball_vx", "_ball_vy", "_ball_state", "_level_no",
             "_difficulty", "_score", "_lives", "_bricks_left",
             "_bricks_broken", "_deaths_count", "_phases_cleared",
             "_launches", "_paddle_hits", "_wall_hits",
             "_top_hits", "_game_state", "_brick_hp",
             "_ball_x16", "_ball_y16",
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




def place_ball(sim, x, y, vx, vy):
    sim.poke("_ball_state", 1)
    sim.poke("_ball_x", x)
    sim.poke("_ball_y", y)
    sim.poke("_ball_x16", x * 16)
    sim.poke("_ball_y16", y * 16)
    sim.poke("_ball_vx", vx)
    sim.poke("_ball_vy", vy)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.0)
    return sim


# ---------- cenario 1: titulo e velocidade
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
check("titulo: estado 0, velocidade normal (1), parede cheia",
      sim.var("_game_state") == 0 and sim.var("_difficulty") == 1
      and sim.var("_bricks_left") == 54)
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1500 and sim.colors()[1] > 200
          and sim.colors()[3] > 50,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 15000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[0] > 300
          and sim.colors()[1] > 300 and sim.colors()[3] > 300,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
sim.press(0, 0x04)                      # P: rapida
check("P no titulo sobe a velocidade", sim.var("_difficulty") == 2,
      str(sim.var("_difficulty")))
sim.press(0, 0x04)                      # P: super
sim.press(0, 0x04)                      # gira de volta a normal
check("velocidade gira 3 -> 1", sim.var("_difficulty") == 1,
      str(sim.var("_difficulty")))
sim.press(7, 0x02)                      # O: desce (gira p/ super)
check("O no titulo desce a velocidade (gira p/ 3)",
      sim.var("_difficulty") == 3, str(sim.var("_difficulty")))
sim.press(0, 0x04)                      # volta a normal p/ os testes
sim.run(0.5)

# ---------- cenario 2: M comeca, raquete anda, bola acompanha, saca
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 vidas, fase 1, 54 tijolos, jogando",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_bricks_left") == 54
      and sim.var("_game_state") == 1,
      "vidas=%d fase=%d tijolos=%d" % (sim.var("_lives"),
      sim.var("_level_no"), sim.var("_bricks_left")))
check("saque: bola sobre a raquete, raquete larga",
      sim.var("_ball_state") == 0 and sim.var("_paddle_w") == 24
      and sim.var("_ball_y") == 172)
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.5)                  # P direita
check("P move a raquete para a direita e a bola acompanha",
      sim.var("_player_x") > x0 + 10
      and sim.var("_ball_x") > x0 + 10
      and sim.var("_ball_state") == 0,
      "%d -> %d bola=%d" % (x0, sim.var("_player_x"),
                            sim.var("_ball_x")))
x0 = sim.var("_player_x")
sim.hold(7, 0x02, 0.7)                  # O esquerda
check("O move a raquete para a esquerda",
      sim.var("_player_x") < x0 - 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
sim.press(5, 0x02)                      # M saca
check("M saca a bola (voando, velocidade normal)",
      sim.var("_launches") >= 1 and sim.var("_ball_state") == 1
      and abs(sim.var("_ball_vy")) == 28,
      "saques=%d vy=%d" % (sim.var("_launches"),
                           sim.var("_ball_vy")))

# preview da tela de jogo com a bola em voo
sim = start_keyboard()
sim.press(5, 0x02)
sim.run(0.35)
if SG6:
    check("tela de jogo desenhada (parede em blocos)",
          sim.colors()[4] > 800 and sim.colors()[3] > 50
          and sim.colors()[1] > 100 and sim.colors()[0] > 100,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 10000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 3000 and sim.colors()[0] > 300
          and sim.colors()[1] > 300 and sim.colors()[3] > 300,
          str(sim.colors()))
for _ in range(60):
    px = sim.var("_player_x") + sim.var("_paddle_w") // 2
    if SG6:
        seen = sim.pixel(px // 2, 45) in (1, 3)
    elif MONO:
        seen = sim.pixel(px * 2, 179) == 0
    else:
        seen = sim.pixel(px, 179) == 1
    if seen:
        break
    sim.run(0.03)
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: tijolo derrubado pontua e rebate
sim = start_keyboard()
# bola sob o tijolo inferior esquerdo (fileira 5, vale 10), subindo
place_ball(sim, 12, 101, 0, -28)
sim.run(0.5)
check("bola derruba tijolo da fileira de baixo (+10)",
      sim.var("_bricks_left") == 53
      and sim.var("_bricks_broken") == 1
      and sim.varu("_score") == 10,
      "restam=%d pontos=%d" % (sim.var("_bricks_left"),
                               sim.varu("_score")))
check("bola rebate para baixo apos o tijolo",
      sim.var("_ball_vy") > 0, str(sim.var("_ball_vy")))

# ---------- cenario 4: raquete rebate com angulo
sim = start_keyboard()
sim.poke("_player_x", 52)               # centro em 64
place_ball(sim, 70, 166, 0, 28)         # cai na metade direita
sim.run(0.5)
check("raquete rebate a bola para cima",
      sim.var("_paddle_hits") >= 1 and sim.var("_ball_vy") < 0,
      "rebatidas=%d vy=%d" % (sim.var("_paddle_hits"),
                              sim.var("_ball_vy")))
check("ponto de impacto define o angulo (sai p/ direita)",
      sim.var("_ball_vx") > 0, str(sim.var("_ball_vx")))

# ---------- cenario 5: parede lateral e teto
sim = start_keyboard()
place_ball(sim, 9, 120, -20, 28)
sim.run(0.4)
check("parede lateral rebate a bola",
      sim.var("_wall_hits") >= 1 and sim.var("_ball_vx") > 0
      and sim.var("_ball_x") >= 8,
      "paredes=%d vx=%d x=%d" % (sim.var("_wall_hits"),
      sim.var("_ball_vx"), sim.var("_ball_x")))
# teto: maquina fresca (pokear a bola no meio da varredura de
# tijolos do SG6 geraria um impacto fantasma com locais velhos);
# limpa a fileira de cima e manda a bola ao teto
sim = start_keyboard()
addr = symbols["_brick_hp"]
for c in range(9):
    sim.m.memory[addr + c] = 0
sim.poke("_bricks_left", 45)
place_ball(sim, 60, 31, 0, -28)
sim.run(0.4)
check("bater no teto encolhe a raquete",
      sim.var("_top_hits") >= 1 and sim.var("_paddle_w") == 16,
      "teto=%d raquete=%d" % (sim.var("_top_hits"),
                              sim.var("_paddle_w")))

# ---------- cenario 6: bola perdida custa vida e volta ao saque
sim = start_keyboard()
sim.poke("_player_x", 90)               # longe da bola
place_ball(sim, 12, 184, 0, 28)
sim.run(3.5)
check("bola que passa pela raquete custa uma vida",
      sim.var("_lives") == 2 and sim.var("_deaths_count") == 1,
      "vidas=%d mortes=%d" % (sim.var("_lives"),
                              sim.var("_deaths_count")))
check("apos perder, bola volta ao saque com raquete larga",
      sim.var("_ball_state") == 0 and sim.var("_paddle_w") == 24
      and sim.var("_game_state") == 1)

# ---------- cenario 7: parede limpa sobe de fase (desenho novo)
sim = start_keyboard()
addr = symbols["_brick_hp"]
for i in range(54):
    sim.m.memory[addr + i] = 0
sim.m.memory[addr + 45] = 1             # so o tijolo inferior esq.
sim.poke("_bricks_left", 1)
place_ball(sim, 12, 101, 0, -28)
sim.run(4.5)
check("limpar a parede sobe de fase com bonus",
      sim.var("_phases_cleared") == 1 and sim.var("_level_no") == 2
      and sim.varu("_score") >= 110,
      "fases=%d nivel=%d pontos=%d" % (sim.var("_phases_cleared"),
      sim.var("_level_no"), sim.varu("_score")))
check("fase 2 tem desenho xadrez (40 tijolos, canto vazio)",
      sim.var("_bricks_left") == 40
      and sim.m.memory[addr] == 0
      and sim.var("_ball_state") == 0,
      "tijolos=%d" % sim.var("_bricks_left"))

# ---------- cenario 8: vida extra aos 3000
sim = start_keyboard()
sim.poke("_score", 2990)
place_ball(sim, 12, 101, 0, -28)
sim.run(0.5)
check("vida extra ao cruzar 3000 pontos",
      sim.var("_lives") == 4 and sim.varu("_score") == 3000,
      "vidas=%d pontos=%d" % (sim.var("_lives"),
                              sim.varu("_score")))

# ---------- cenario 9: velocidade super no saque
sim = Sim()
sim.run(3)
sim.press(0, 0x04)
sim.press(0, 0x04)                      # super
sim.press(5, 0x02)                      # M comeca
sim.run(1.0)
sim.press(5, 0x02)                      # M saca
check("velocidade super: bola sai mais rapida",
      sim.var("_difficulty") == 3
      and abs(sim.var("_ball_vy")) == 52,
      "vy=%d" % sim.var("_ball_vy"))

# ---------- cenario 10: game over e recomeco
sim = start_keyboard()
sim.poke("_lives", 1)
sim.poke("_player_x", 90)
place_ball(sim, 12, 184, 0, 28)
sim.run(4)
check("perder a ultima bola encerra a partida",
      sim.var("_lives") == 0 and sim.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim.var("_lives"),
                              sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1)
check("game over volta ao titulo e recomeca com 3 vidas",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_bricks_left") == 54,
      "vidas=%d fase=%d tijolos=%d" % (sim.var("_lives"),
      sim.var("_level_no"), sim.var("_bricks_left")))

# ---------- cenario 11: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(1.0)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3
      and sim.var("_ball_state") == 0)
x0 = sim.var("_player_x")
sim.hold(1, 0x10, 0.5)                  # joystick direita
check("joystick direita move a raquete",
      sim.var("_player_x") > x0 + 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
sim.hold(1, 0x08, 0.7)                  # joystick esquerda
check("joystick esquerda move a raquete",
      sim.var("_player_x") < x0 - 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
sim.press(1, 0x20)                      # fogo saca
check("fogo do joystick saca a bola",
      sim.var("_launches") >= 1 and sim.var("_ball_state") == 1,
      "saques=%d" % sim.var("_launches"))

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
