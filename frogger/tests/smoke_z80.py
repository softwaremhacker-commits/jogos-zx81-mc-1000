#!/usr/bin/env python3
"""Smoke test do binario do FROGGER num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: paralela colorida CG6
128x192 (binario frogger, porta 0x98), fiel monocromatica RG6/HGR
256x192 (frogger-mono, porta 0x9E) e fiel-colorida SG6 64x48
elementos (frogger-sg6, porta 0x60; detectadas pelo nome).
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
variantes: titulo; M comeca (teclado) e sapo pula nos quatro
sentidos pontuando o avanco; atropelamento na pista; tronco
carrega o sapo no rio; agua sem apoio mata; tartaruga submersa
derruba o sapo; casa ocupada com mosca de bonus e vida extra
nos 10000; cerca entre casas mata; casa ja ocupada mata; cinco
casas viram a fase; tempo esgotado mata; fogo comeca no modo
joystick e pula nos quatro sentidos; morte com 1 vida, fim de
jogo e volta ao titulo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "frogger"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/frogger-sg6-screen.ppm" if SG6 else
    "/tmp/frogger-mono-screen.ppm" if MONO else
    "/tmp/frogger-screen.ppm")
PREVIEW = ("preview-sg6.png" if SG6 else
           "preview-mono.png" if MONO else "preview.png")
PREVIEW_TITLE = ("preview-title-sg6.png" if SG6 else
                 "preview-title-mono.png" if MONO
                 else "preview-title.png")
VIDEO = 0x60 if SG6 else 0x9E if MONO else 0x98

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_frog_x", "_frog_row", "_score",
             "_lives", "_fase", "_homes_mask", "_homes_filled",
             "_deaths_count", "_death_kind", "_hops_count",
             "_time_left", "_fly_home", "_fly_timer", "_dive_clock",
             "_turtles_submerged", "_obj_x",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)


class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038,
                                bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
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

    def run(self, sec):
        steps = int(sec * 368)
        for _ in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()

    def press(self, line, mask, sec=0.3):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.3)

    def tap(self, line, mask):
        """Segura ate o pulo registrar (amostragem de entrada e
        de ~10 Hz), solta e espera o cooldown: um pulo so."""
        hops0 = self.var("_hops_count")
        self.pressed[line] = mask
        for _ in range(30):
            self.run(0.05)
            if self.var("_hops_count") > hops0:
                break
        self.pressed[line] = 0
        self.run(0.15)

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

    def obj_x(self, lane, i):
        addr = symbols["_obj_x"] + (lane * 4 + i) * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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


def save_images(sim, ppm_path, png):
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


def start_keyboard():
    sim = Sim()
    sim.run(2)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.8)                        # passa o banner da fase
    return sim


def find_obj(sim, lane, length):
    """Objeto da faixa bem dentro da tela."""
    for i in range(4):
        x = sim.obj_x(lane, i) >> 4
        if 4 <= x and x + length <= 124:
            return x
    return sim.obj_x(lane, 0) >> 4



def enter_home(sim, frog_x):
    """Posiciona o sapo na fileira 1 sobre um tronco alinhado
    com o centro desejado e segura Q ate entrar na casa (poke
    sem apoio no meio do quadro afogaria o sapo)."""
    cx = frog_x + 5
    for _ in range(100):
        if any((sim.obj_x(0, i) >> 4) + 4 <= cx
               <= (sim.obj_x(0, i) >> 4) + 42 for i in range(4)):
            break
        sim.run(0.1)
    sim.poke("_frog_row", 1)
    sim.poke("_frog_x", frog_x << 4)
    sim.pressed[1] = 0x04               # Q segurado
    sim.run(0.5)
    sim.pressed[1] = 0
    sim.run(0.3)

def safe_x(sim, lane, length):
    """x do sapo atras de um veiculo da faixa (sentido -1: o
    proximo veiculo vem da direita), maximizando o tempo ate
    o proximo chegar, para os toques seguintes nao terminarem
    em atropelamento."""
    centers = [(sim.obj_x(lane, i) >> 4) + length // 2
               for i in range(4)
               if -length < (sim.obj_x(lane, i) >> 4) < 128]
    best, best_d = 59, -1
    for x in range(8, 111):
        if any(abs((x + 5) - c) < length // 2 + 6 for c in centers):
            continue
        ahead = [c - (x + 5) for c in centers if c > x + 5]
        d = min(ahead) if ahead else 200
        if d > best_d:
            best, best_d = x, d
    return best


def wait_safe_lane(sim):
    """Espera um vao na faixa rapida (fileira 11) para subir e
    descer sem ser atropelado no caminho."""
    for _ in range(60):
        centers = [(sim.obj_x(9, i) >> 4) + 7 for i in range(2)]
        ahead = [c - 64 for c in centers if c > 64]
        if all(abs(c - 64) > 18 for c in centers) and \
                (not ahead or min(ahead) > 45):
            return
        sim.run(0.1)

# ---------- cenario 1: titulo, M comeca, pulos nos 4 sentidos
sim = Sim()
sim.run(2)
check("video porta 0x80=%s" % hex(VIDEO),
      sim.video_mode == VIDEO, hex(sim.video_mode or 0))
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
c = sim.colors()
if SG6:
    check("titulo SG6 desenhado (blocos coloridos + preto)",
          c[0] > 100 and c[1] > 100 and c[2] > 300 and c[3] > 300
          and c[4] > 100, str(c))
elif MONO:
    check("titulo monocromatico desenhado (preto sobre branco)",
          c[0] > 2000 and c[1] > 20000, str(c))
else:
    check("titulo CG6 desenhado (azul + vermelho + verde + amarelo)",
          c[2] > 3000 and c[3] > 2000 and c[0] > 500 and c[1] > 500,
          str(c))
save_images(sim, "/tmp/frogger-title.ppm", PREVIEW_TITLE)
print(PREVIEW_TITLE, "atualizado")

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(1.8)
check("M comeca no modo teclado: fase 1, 3 vidas, sapo na partida",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 1 and sim.var("_fase") == 1
      and sim.var("_lives") == 3 and sim.var("_frog_row") == 12
      and sim.var("_homes_filled") == 0,
      "fase=%d vidas=%d fileira=%d" % (sim.var("_fase"),
      sim.var("_lives"), sim.var("_frog_row")))
wait_safe_lane(sim)
sim.tap(1, 0x04)                        # Q sobe
check("Q pula para cima e pontua o avanco (10)",
      sim.var("_frog_row") == 11 and sim.varu("_score") == 10,
      "fileira=%d pontos=%d" % (sim.var("_frog_row"),
      sim.varu("_score")))
sim.tap(1, 0x01)                        # A desce (sai da pista)
check("A pula para baixo, de volta a partida",
      sim.var("_frog_row") == 12 and sim.var("_deaths_count") == 0,
      "fileira=%d mortes=%d" % (sim.var("_frog_row"),
      sim.var("_deaths_count")))
x0 = sim.var("_frog_x")
sim.tap(7, 0x02)                        # O esquerda
check("O pula para a esquerda",
      sim.var("_frog_x") == x0 - (8 << 4),
      "x %d -> %d" % (x0 >> 4, sim.var("_frog_x") >> 4))
sim.tap(0, 0x04)                        # P direita
check("P pula para a direita",
      sim.var("_frog_x") == x0,
      "x=%d" % (sim.var("_frog_x") >> 4))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# previa de jogo: sapo no canteiro, pista e rio andando
sim.poke("_frog_row", 6)
sim.poke("_frog_x", 59 << 4)
best = None
for _ in range(30):
    sim.run(0.05)
    c = sim.colors()
    score_img = (c[0] + c[1]) if not MONO else c[0]
    if best is None or score_img > best[0]:
        best = (score_img, bytes(sim.m.memory[0x8000:0x8000 + 6144]))
sim.m.set_memory_block(0x8000, best[1])
save_images(sim, PPM, PREVIEW)
print(PREVIEW, "atualizado")

# ---------- cenario 2: atropelamento na pista
sim2 = start_keyboard()
vx = find_obj(sim2, 5, 16)              # faixa 5 = fileira 7
sim2.poke("_frog_row", 7)
sim2.poke("_frog_x", vx << 4)
sim2.run(3.5)
check("veiculo atropela: perde vida e renasce na partida",
      sim2.var("_deaths_count") == 1 and sim2.var("_death_kind") == 1
      and sim2.var("_lives") == 2 and sim2.var("_frog_row") == 12,
      "mortes=%d tipo=%d vidas=%d" % (sim2.var("_deaths_count"),
      sim2.var("_death_kind"), sim2.var("_lives")))

# ---------- cenario 3: tronco carrega, agua sem apoio mata
sim3 = start_keyboard()
lx = find_obj(sim3, 0, 46)              # tronco da fileira 1
sim3.poke("_frog_row", 1)
sim3.poke("_frog_x", (lx + 12) << 4)
x0 = sim3.var("_frog_x")
sim3.run(0.7)
check("tronco carrega o sapo rio abaixo (para a direita)",
      sim3.var("_frog_x") > x0 + (5 << 4)
      and sim3.var("_deaths_count") == 0,
      "x %d -> %d" % (x0 >> 4, sim3.var("_frog_x") >> 4))
# centro sem apoio: logo atras de um tronco (ele se afasta
# para a direita, o vao continua vao ate o proximo tronco)
gap = None
for i in range(4):
    cx = (sim3.obj_x(0, i) >> 4) - 3
    if 6 <= cx <= 122 and all(
            not (sim3.obj_x(0, j) >> 4) + 1 <= cx
            <= (sim3.obj_x(0, j) >> 4) + 45 for j in range(4)):
        gap = cx
        break
sim3.poke("_frog_x", (gap - 5) << 4)
sim3.run(3.5)
check("agua sem apoio: sapo se afoga e perde vida",
      sim3.var("_deaths_count") == 1 and sim3.var("_death_kind") == 2
      and sim3.var("_lives") == 2,
      "vao cx=%d mortes=%d tipo=%d" % (gap, sim3.var("_deaths_count"),
      sim3.var("_death_kind")))

# ---------- cenario 4: tartaruga submersa derruba o sapo
sim4 = start_keyboard()
tx = find_obj(sim4, 1, 30)              # tartarugas da fileira 2
sim4.poke("_frog_row", 2)
sim4.poke("_frog_x", (tx + 8) << 4)
sim4.poke("_dive_clock", 305)           # fase submersa da faixa
sim4.run(1.0)
check("tartarugas submersas no ciclo de mergulho",
      sim4.var("_turtles_submerged") >= 1,
      "submersas=%d" % sim4.var("_turtles_submerged"))
sim4.run(3.0)
check("sapo sobre tartaruga submersa se afoga",
      sim4.var("_deaths_count") == 1 and sim4.var("_death_kind") == 2,
      "mortes=%d tipo=%d" % (sim4.var("_deaths_count"),
      sim4.var("_death_kind")))

# ---------- cenario 5: casa com mosca, bonus e vida extra
sim5 = start_keyboard()
sim5.poke("_score", 9950)
sim5.poke("_fly_home", 2)
sim5.poke("_fly_timer", 10000)
enter_home(sim5, 57)                    # centro da casa 2
check("casa ocupada com mosca: bonus e vida extra nos 10000",
      sim5.var("_homes_filled") == 1
      and sim5.var("_homes_mask") == 0x04
      and sim5.var("_fly_home") == -1
      and sim5.varu("_score") >= 9950 + 300
      and sim5.var("_lives") == 4 and sim5.var("_frog_row") == 12,
      "casas=%d pontos=%d vidas=%d" % (sim5.var("_homes_filled"),
      sim5.varu("_score"), sim5.var("_lives")))

# ---------- cenario 6: cerca entre casas mata
sim6 = start_keyboard()
enter_home(sim6, 21)                    # centro na cerca
sim6.run(3.0)
check("pular na cerca entre as casas mata",
      sim6.var("_deaths_count") == 1 and sim6.var("_death_kind") == 4
      and sim6.var("_homes_filled") == 0,
      "mortes=%d tipo=%d" % (sim6.var("_deaths_count"),
      sim6.var("_death_kind")))

# ---------- cenario 7: casa ja ocupada mata
sim7 = start_keyboard()
sim7.poke("_homes_mask", 0x01)
sim7.poke("_homes_filled", 1)
enter_home(sim7, 9)                     # centro da casa 0
sim7.run(3.0)
check("pular em casa ja ocupada mata",
      sim7.var("_deaths_count") == 1 and sim7.var("_death_kind") == 4
      and sim7.var("_homes_filled") == 1,
      "mortes=%d tipo=%d casas=%d" % (sim7.var("_deaths_count"),
      sim7.var("_death_kind"), sim7.var("_homes_filled")))

# ---------- cenario 8: cinco casas viram a fase
sim8 = start_keyboard()
sim8.poke("_homes_mask", 0x0F)
sim8.poke("_homes_filled", 4)
enter_home(sim8, 105)                   # centro da casa 4
sim8.run(1.0)
check("cinco casas: fase 2, casas livres, bonus de 1000",
      sim8.var("_fase") == 2 and sim8.var("_homes_filled") == 0
      and sim8.var("_homes_mask") == 0
      and sim8.varu("_score") >= 1000
      and sim8.var("_frog_row") == 12,
      "fase=%d casas=%d pontos=%d" % (sim8.var("_fase"),
      sim8.var("_homes_filled"), sim8.varu("_score")))

# ---------- cenario 9: tempo esgotado mata
sim9 = start_keyboard()
sim9.poke("_time_left", 3)
sim9.run(3.5)
check("tempo esgotado mata e o relogio recomeca",
      sim9.var("_deaths_count") == 1 and sim9.var("_death_kind") == 3
      and sim9.var("_lives") == 2 and sim9.var("_time_left") > 900,
      "mortes=%d tipo=%d tempo=%d" % (sim9.var("_deaths_count"),
      sim9.var("_death_kind"), sim9.var("_time_left")))

# ---------- cenario 10: fogo comeca (joystick), pulos
sim10 = Sim()
sim10.run(2)
sim10.press(1, 0x20)                    # fogo / tecla 9
sim10.run(1.8)
check("fogo comeca no modo joystick",
      sim10.var("_control_joystick_mode") == 1
      and sim10.var("_game_state") == 1
      and sim10.var("_frog_row") == 12)
wait_safe_lane(sim10)
sim10.tap(1, 0x02)                     # joystick sobe
check("joystick cima pula para a pista",
      sim10.var("_frog_row") == 11,
      "fileira=%d" % sim10.var("_frog_row"))
sim10.tap(1, 0x04)                     # joystick desce (Q)
check("joystick baixo volta a partida sem morrer",
      sim10.var("_frog_row") == 12
      and sim10.var("_deaths_count") == 0,
      "fileira=%d mortes=%d" % (sim10.var("_frog_row"),
      sim10.var("_deaths_count")))
x0 = sim10.var("_frog_x")
sim10.tap(1, 0x08)                     # joystick esquerda
sim10.tap(1, 0x10)                     # joystick direita
check("joystick esquerda/direita pula e volta",
      sim10.var("_frog_x") == x0, "x=%d" % (sim10.var("_frog_x") >> 4))
check("nao travou (halted=False)", not sim10.m.halted)

# ---------- cenario 11: morte com 1 vida, fim, volta ao titulo
sim11 = start_keyboard()
sim11.poke("_lives", 1)
vx = find_obj(sim11, 5, 16)
sim11.poke("_frog_row", 7)
sim11.poke("_frog_x", vx << 4)
sim11.run(4)
check("atropelado com 1 vida: fim de jogo",
      sim11.var("_lives") == 0 and sim11.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim11.var("_lives"),
      sim11.var("_game_state")))
sim11.press(5, 0x02)                    # M volta ao titulo
sim11.run(0.5)
check("fogo/M volta ao titulo", sim11.var("_game_state") == 0,
      "estado=%d" % sim11.var("_game_state"))

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
