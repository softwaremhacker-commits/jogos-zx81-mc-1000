#!/usr/bin/env python3
"""Smoke test do binario do QS SCRAMBLE num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Variaveis do jogo sao lidas da memoria pelos
enderecos do .map do build (-m).

A simulacao do AY impoe a direcao do registrador 7, comecando de
proposito com reg7=0xFF (IOA entrada, IOB saida): o latch de
linha (reg 14) so e aceito com IOA saida e a leitura da matriz
(reg 15) so devolve dados com IOB entrada. Se o jogo nao
reescrever o reg7 a cada varredura, nenhuma tecla aparece.

Matriz simulada (bits ativos em 0):
  Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
             1/joy-dir=10 9/fogo=20
  Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
  Y4 (0xEF): espaco=08 (bomba)

Uso: smoke_z80.py <binario> <ppm> <cg6|rg6> -- roda a mesma
bateria nas duas versoes (colorida CG6 e monocromatica RG6),
mudando so a porta de video esperada, a conferencia de pixels
e os nomes das previas.

Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): fase 1, combustivel cheio,
     rolagem andando, Q/A/O/P movem, M atira, espaco bomba.
  2. tanque destruido pelo tiro: +150 pontos e reabastece.
  3. foguete no solo decola quando a nave se aproxima.
  4. combustivel zerado mata e renasce com tanque cheio.
  5. caverna: a base aparece no trecho final e passar dela
     vira a fase 2.
  6. fogo do joystick comeca (modo joystick): direcoes movem
     e o botao unico atira e solta bomba.
  7. colisao com o terreno com 1 vida -> fim de jogo -> titulo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "qs-scramble-cg6"
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/qs-scramble-screen.ppm"
MODE = sys.argv[3] if len(sys.argv) > 3 else "cg6"  # cg6 | rg6
RG6 = MODE == "rg6"

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_player_x", "_player_y", "_score",
             "_lives", "_fase", "_fuel", "_scroll_col", "_section",
             "_kills", "_shots_fired", "_bombs_dropped",
             "_tanks_hit", "_rockets_launched", "_fuel_deaths",
             "_bases_hit", "_obj_x", "_obj_y", "_obj_type",
             "_obj_state", "_bullet_on", "_bomb_on", "_invuln",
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
        self.poke_at(name, 0, value)

    def poke_at(self, name, index, value):
        addr = symbols[name] + index * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_at(self, name, index):
        addr = symbols[name] + index * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke8_at(self, name, index, value):
        self.m.memory[symbols[name] + index] = value & 0xFF

    def colors(self):
        counts = [0, 0, 0, 0]
        for i in range(0x8000, 0x8000 + 6144):
            b = self.m.memory[i]
            for shift in (6, 4, 2, 0):
                counts[(b >> shift) & 3] += 1
        return counts

    def white_bits(self):
        return sum(bin(self.m.memory[i]).count("1")
                   for i in range(0x8000, 0x8000 + 6144))

    def pixel(self, x, y):
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png="preview.png"):
    if RG6:
        # pixel logico: 3 = branco, 0 = preto
        palette = [(0, 0, 0), (240, 240, 240), (240, 240, 240),
                   (240, 240, 240)]
    else:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220),
                   (220, 30, 30)]
    with open(ppm_path, "wb") as f:
        f.write(b"P6\n128 192\n255\n")
        for y in range(192):
            for x in range(128):
                f.write(bytes(palette[sim.pixel(x, y)]))
    try:
        from PIL import Image
    except ImportError:
        return False
    img = Image.new("RGB", (128, 192))
    img.putdata([palette[sim.pixel(x, y)]
                 for y in range(192) for x in range(128)])
    img = img.resize((512, 768), Image.NEAREST)
    img.save(png)
    return True




checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(2.2)                        # passa o banner da fase
    return sim


def obj_count(sim, tipo=None):
    n = 0
    for i in range(10):
        if sim.m.memory[symbols["_obj_state"] + i] != 0:
            if tipo is None or \
                    sim.m.memory[symbols["_obj_type"] + i] == tipo:
                n += 1
    return n


def place_obj(sim, idx, tipo, x, y):
    sim.poke_at("_obj_x", idx, x)
    sim.poke_at("_obj_y", idx, y)
    sim.poke8_at("_obj_type", idx, tipo)
    sim.poke8_at("_obj_state", idx, 1)


# ---------- cenario 1: titulo, M comeca, mover/atirar/bombar
sim = Sim()
sim.run(3)
check("video %s (porta 0x80=%s)" % (MODE.upper(),
      "0x9E" if RG6 else "0x98"),
      sim.video_mode == (0x9E if RG6 else 0x98),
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
if RG6:
    check("titulo monocromatico desenhado (branco sobre preto)",
          500 < sim.white_bits() < 20000, str(sim.white_bits()))
else:
    check("titulo desenhado (ceu azul + solo verde + amarelo)",
          sim.colors()[2] > 6000 and sim.colors()[0] > 1000
          and sim.colors()[1] > 200 and sim.colors()[3] > 100,
          str(sim.colors()))
save_images(sim, "/tmp/qs-scramble-title.ppm",
            "preview-title-%s.png" % MODE)
print("preview-title-%s.png atualizado" % MODE)

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(2.2)
check("M comeca no modo teclado: fase 1, 3 vidas, tanque cheio",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 1 and sim.var("_fase") == 1
      and sim.var("_lives") == 3 and sim.varu("_score") == 0
      and sim.var("_fuel") > 80,
      "fase=%d vidas=%d comb=%d" % (sim.var("_fase"),
      sim.var("_lives"), sim.var("_fuel")))
sim.poke8_at("_invuln", 0, 250)  # foguete nao interrompe o teste
col0 = sim.var("_scroll_col")
sim.run(1.5)
check("rolagem horizontal andando (scroll_col avanca)",
      sim.var("_scroll_col") >= col0 + 4,
      "col %d -> %d" % (col0, sim.var("_scroll_col")))
if RG6:
    check("terreno RG6 desenhado (contorno branco sobre preto)",
          800 < sim.white_bits() < 20000, str(sim.white_bits()))
else:
    check("terreno CG6 desenhado (ceu azul + solo verde)",
          sim.colors()[2] > 6000 and sim.colors()[0] > 1000,
          str(sim.colors()))
y0 = sim.var("_player_y")
sim.hold(1, 0x04, 0.4)                  # Q sobe (teclado)
check("Q sobe a nave", sim.var("_player_y") <= y0 - 6,
      "player_y %d -> %d" % (y0, sim.var("_player_y")))
y1 = sim.var("_player_y")
sim.hold(1, 0x01, 0.4)                  # A desce
check("A desce a nave", sim.var("_player_y") >= y1 + 6,
      "player_y %d -> %d" % (y1, sim.var("_player_y")))
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.4)                  # P direita
check("P move a nave para a direita",
      sim.var("_player_x") >= x0 + 6,
      "player_x %d -> %d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
sim.hold(7, 0x02, 0.4)                  # O esquerda
check("O move a nave para a esquerda",
      sim.var("_player_x") <= x1 - 6,
      "player_x %d -> %d" % (x1, sim.var("_player_x")))
shots0 = sim.var("_shots_fired")
sim.press(5, 0x02, 0.25)                # M atira
check("M atira", sim.var("_shots_fired") > shots0,
      "tiros=%d" % sim.var("_shots_fired"))
bombs0 = sim.var("_bombs_dropped")
sim.press(4, 0x08, 0.25)                # espaco solta bomba
check("espaco solta a bomba", sim.var("_bombs_dropped") > bombs0,
      "bombas=%d" % sim.var("_bombs_dropped"))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# previa de jogo: partida fresca com objetos, tiro e bomba
sim = start_keyboard()
sim.run(2.5)
sim.press(5, 0x02, 0.3)                 # M atira
sim.press(4, 0x08, 0.3)                 # espaco bomba
best = (-1, None)
for _ in range(50):
    sim.run(0.02)
    score_frame = obj_count(sim) * 100
    if any(sim.m.memory[symbols["_bullet_on"] + i] for i in range(3)):
        score_frame += 50
    if any(sim.m.memory[symbols["_bomb_on"] + i] for i in range(2)):
        score_frame += 50
    if score_frame > best[0]:
        best = (score_frame,
                bytes(sim.m.memory[0x8000:0x8000 + 6144]))


class Snap:
    def pixel(self, x, y):
        b = best[1][y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


save_images(Snap(), PPM, "preview-%s.png" % MODE)
print("preview-%s.png atualizado (objetos=%d)" %
      (MODE, best[0] // 100))

# ---------- cenario 2: tanque destruido reabastece e pontua
sim2 = start_keyboard()
sim2.poke("_fuel", 50)
place_obj(sim2, 0, 2, sim2.var("_player_x") + 30,
          sim2.var("_player_y"))        # tanque na linha do tiro
sim2.press(5, 0x02, 0.25)               # M atira
sim2.run(1)
check("tanque destruido: +150 pontos e combustivel sobe",
      sim2.var("_tanks_hit") >= 1 and sim2.varu("_score") >= 150
      and sim2.var("_fuel") > 60,
      "tanques=%d pontos=%d comb=%d" % (sim2.var("_tanks_hit"),
      sim2.varu("_score"), sim2.var("_fuel")))

# ---------- cenario 3: foguete decola com a nave perto
sim3 = start_keyboard()
place_obj(sim3, 0, 1, sim3.var("_player_x") + 36,
          sim3.var("_player_y") + 30)
sim3.run(2.5)
check("foguete no solo decola quando a nave se aproxima",
      sim3.var("_rockets_launched") >= 1,
      "decolagens=%d" % sim3.var("_rockets_launched"))

# ---------- cenario 4: combustivel zerado mata e renasce
sim4 = start_keyboard()
sim4.poke("_fuel", 1)
sim4.run(5)
check("combustivel zerado: perde vida e renasce abastecido",
      sim4.var("_fuel_deaths") >= 1 and sim4.var("_lives") == 2
      and sim4.var("_fuel") > 80 and sim4.var("_game_state") == 1,
      "mortes=%d vidas=%d comb=%d" % (sim4.var("_fuel_deaths"),
      sim4.var("_lives"), sim4.var("_fuel")))

# ---------- cenario 5: caverna, base e virada de fase
sim5 = start_keyboard()
sim5.poke("_scroll_col", 490)           # trecho final da caverna
sim5.run(2)
check("secao da caverna com a base no fim",
      sim5.var("_section") == 4 and obj_count(sim5, 5) >= 1,
      "secao=%d bases=%d col=%d" % (sim5.var("_section"),
      obj_count(sim5, 5), sim5.var("_scroll_col")))
sim5.poke("_scroll_col", 518)
sim5.run(2.5)
check("passar a base vira a fase 2 e recomeca a rolagem",
      sim5.var("_fase") == 2 and sim5.var("_scroll_col") < 100,
      "fase=%d col=%d" % (sim5.var("_fase"),
      sim5.var("_scroll_col")))

# ---------- cenario 6: fogo do joystick comeca (modo joystick)
sim6 = Sim()
sim6.run(3)
sim6.press(1, 0x20)                     # fogo / tecla 9
sim6.run(2.2)
check("fogo comeca no modo joystick",
      sim6.var("_control_joystick_mode") == 1
      and sim6.var("_game_state") == 1 and sim6.var("_lives") == 3)
x0 = sim6.var("_player_x")
sim6.hold(1, 0x10, 0.4)                 # joystick direita
check("joystick direita move a nave",
      sim6.var("_player_x") >= x0 + 6,
      "player_x %d -> %d" % (x0, sim6.var("_player_x")))
y0 = sim6.var("_player_y")
sim6.hold(1, 0x02, 0.4)                 # joystick sobe
check("joystick sobe a nave", sim6.var("_player_y") <= y0 - 6,
      "player_y %d -> %d" % (y0, sim6.var("_player_y")))
y1 = sim6.var("_player_y")
sim6.hold(1, 0x04, 0.4)                 # joystick desce
check("joystick desce a nave", sim6.var("_player_y") >= y1 + 6,
      "player_y %d -> %d" % (y1, sim6.var("_player_y")))
shots0 = sim6.var("_shots_fired")
bombs0 = sim6.var("_bombs_dropped")
sim6.press(1, 0x20, 0.4)                # fogo: tiro + bomba
check("botao do joystick atira e solta bomba",
      sim6.var("_shots_fired") > shots0
      and sim6.var("_bombs_dropped") > bombs0,
      "tiros=%d bombas=%d" % (sim6.var("_shots_fired"),
      sim6.var("_bombs_dropped")))
check("nao travou (halted=False)", not sim6.m.halted)

# ---------- cenario 7: terreno mata, fim de jogo, volta ao titulo
sim7 = start_keyboard()
sim7.poke("_lives", 1)
sim7.poke8_at("_invuln", 0, 0)
sim7.poke("_player_y", 172)             # dentro do solo
sim7.run(6)
check("colisao com o terreno com 1 vida: fim de jogo",
      sim7.var("_lives") == 0 and sim7.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim7.var("_lives"),
      sim7.var("_game_state")))
sim7.press(5, 0x02)                     # M volta ao titulo
sim7.run(0.5)
check("fogo/M volta ao titulo", sim7.var("_game_state") == 0,
      "estado=%d" % sim7.var("_game_state"))

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
