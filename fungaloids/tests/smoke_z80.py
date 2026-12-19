#!/usr/bin/env python3
"""Smoke test do binario do FUNGALOIDS num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000, coordenadas logicas 128x192). Variaveis do jogo
sao lidas da memoria pelos enderecos do .map do build (-m).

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

Uso: smoke_z80.py <binario> <ppm> <cg6|rg6> -- roda a mesma
bateria nas duas versoes (colorida CG6 e monocromatica RG6),
mudando so a porta de video esperada, a conferencia de pixels
e os nomes das previas.

Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): fase 1, recursos, fungos
     plantados, nave nos quatro sentidos (O/P/Q/A), M solta
     bomba consumindo o estoque.
  2. fungos crescem com o tempo.
  3. bomba destroi fungo: pontua, cota cai, reabastece
     combustivel e bombas e lanca esporos.
  4. bombardear instalacao propria penaliza.
  5. ultima instalacao destruida = fim de jogo.
  6. combustivel zerado mata e renasce reabastecido.
  7. sem bombas mata e renasce com bombas.
  8. cota cumprida vira a fase (instalacoes refeitas).
  9. fogo do joystick comeca (modo joystick): move, sobe,
     fogo solta bomba.
 10. esporo mata com 1 vida -> fim de jogo -> titulo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fungaloids-cg6"
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/fungaloids-screen.ppm"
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
             "_lives", "_fase", "_fuel", "_bombs_stock",
             "_bombs_dropped", "_kills", "_quota_left",
             "_spores_spawned", "_installations_alive",
             "_installations_lost", "_hit_reason", "_grow_timer",
             "_fungus_h", "_slot_dirty", "_bomb_x", "_bomb_y",
             "_bomb_on", "_spore_x", "_spore_y", "_spore_on",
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


def fungus_h(sim, i):
    return sim.var_at("_fungus_h", i)


def drop_bomb_on(sim, slot, height=None):
    """Posiciona uma bomba caindo sobre a coluna `slot`."""
    cx = 10 + slot * 12
    if height is not None:
        sim.poke_at("_fungus_h", slot, height)
        top = 176 - height * 7
    elif slot in (1, 5, 8):
        top = 176 - 21
    else:
        top = 176 - fungus_h(sim, slot) * 7
    sim.poke_at("_bomb_x", 0, (cx - 1) << 4)
    sim.poke_at("_bomb_y", 0, (top - 12) << 4)
    sim.poke8_at("_bomb_on", 0, 1)
    sim.run(1.5)


# ---------- cenario 1: titulo, M comeca, mover/bombardear
sim = Sim()
sim.run(3.4)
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
          500 < sim.white_bits() < 30000, str(sim.white_bits()))
else:
    check("titulo desenhado (ceu azul + amarelo + vermelho + verde)",
          sim.colors()[2] > 5000 and sim.colors()[1] > 200
          and sim.colors()[3] > 100 and sim.colors()[0] > 100,
          str(sim.colors()))
save_images(sim, "/tmp/fungaloids-title.ppm",
            "preview-title-%s.png" % MODE)
print("preview-title-%s.png atualizado" % MODE)

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(2.2)
check("M comeca no modo teclado: fase 1, 3 vidas, recursos cheios",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 1 and sim.var("_fase") == 1
      and sim.var("_lives") == 3 and sim.varu("_score") == 0
      and sim.var("_fuel") > 90 and sim.var("_bombs_stock") == 24
      and sim.var("_quota_left") == 12
      and sim.var("_installations_alive") == 3,
      "fase=%d vidas=%d comb=%d bombas=%d faltam=%d inst=%d" %
      (sim.var("_fase"), sim.var("_lives"), sim.var("_fuel"),
       sim.var("_bombs_stock"), sim.var("_quota_left"),
       sim.var("_installations_alive")))
check("fungos plantados nas colunas livres",
      sum(1 for i in range(10) if fungus_h(sim, i) > 0) >= 5,
      str([fungus_h(sim, i) for i in range(10)]))
if RG6:
    best_white = sim.white_bits()
    for _ in range(25):
        sim.run(0.04)
        best_white = max(best_white, sim.white_bits())
    check("campo RG6 desenhado (branco sobre preto)",
          1000 < best_white < 30000, str(best_white))
else:
    best_colors = sim.colors()
    for _ in range(25):
        sim.run(0.04)
        c = sim.colors()
        if c[1] > best_colors[1]:
            best_colors = c
    check("campo CG6 desenhado (azul + amarelo + vermelho + verde)",
          best_colors[2] > 3000 and best_colors[1] > 300
          and best_colors[3] > 200 and best_colors[0] > 200,
          str(best_colors))
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.6)                  # P direita
check("P move a nave para a direita",
      sim.var("_player_x") >= x0 + 8,
      "player_x %d -> %d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
sim.hold(7, 0x02, 0.6)                  # O esquerda
check("O move a nave para a esquerda",
      sim.var("_player_x") <= x1 - 8,
      "player_x %d -> %d" % (x1, sim.var("_player_x")))
y0 = sim.var("_player_y")
sim.hold(1, 0x01, 0.5)                  # A desce (teclado)
check("A desce a nave (teclado)",
      sim.var("_player_y") >= y0 + 6,
      "player_y %d -> %d" % (y0, sim.var("_player_y")))
y1 = sim.var("_player_y")
sim.hold(1, 0x04, 0.5)                  # Q sobe (teclado)
check("Q sobe a nave (teclado; Q nao e o baixo aqui)",
      sim.var("_player_y") <= y1 - 6,
      "player_y %d -> %d" % (y1, sim.var("_player_y")))
dropped0, stock0 = sim.var("_bombs_dropped"), sim.var("_bombs_stock")
sim.press(5, 0x02, 0.25)                # M solta bomba
check("M solta bomba e consome o estoque",
      sim.var("_bombs_dropped") > dropped0
      and sim.var("_bombs_stock") < stock0,
      "soltas=%d estoque=%d" % (sim.var("_bombs_dropped"),
      sim.var("_bombs_stock")))
sim.run(2)                              # bomba explode no solo
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# ---------- cenario 2: fungo cresce com o tempo
sim2 = start_keyboard()
for i in range(10):
    if i not in (1, 5, 8):
        sim2.poke_at("_fungus_h", i, 4)
h0 = sum(fungus_h(sim2, i) for i in range(10))
sim2.poke("_grow_timer", 1)
sim2.run(4)
check("fungos crescem em direcao ao ceu",
      sum(fungus_h(sim2, i) for i in range(10)) > h0,
      "altura total %d -> %d" %
      (h0, sum(fungus_h(sim2, i) for i in range(10))))

# ---------- cenario 3: destruir fungo reabastece e lanca esporo
sim3 = start_keyboard()
sim3.poke("_fuel", 50)
sim3.poke("_bombs_stock", 10)
kills0, quota0 = sim3.var("_kills"), sim3.var("_quota_left")
spores0 = sim3.var("_spores_spawned")
drop_bomb_on(sim3, 0, height=3)         # dano 3: destroi
check("bomba destroi o fungo e pontua",
      sim3.var("_kills") > kills0 and fungus_h(sim3, 0) == 0
      and sim3.varu("_score") >= 150
      and sim3.var("_quota_left") == quota0 - 1,
      "abates=%d pontos=%d faltam=%d" % (sim3.var("_kills"),
      sim3.varu("_score"), sim3.var("_quota_left")))
check("fungo destruido reabastece combustivel e bombas",
      sim3.var("_fuel") > 50 and sim3.var("_bombs_stock") >= 12,
      "comb=%d bombas=%d" % (sim3.var("_fuel"),
      sim3.var("_bombs_stock")))
check("fungo destruido lanca esporos para o ar",
      sim3.var("_spores_spawned") > spores0,
      "esporos=%d" % sim3.var("_spores_spawned"))

# previa de jogo: fungos altos, nave e bomba na tela
sim = start_keyboard()
for i, h in enumerate([8, 0, 12, 6, 10, 0, 14, 7, 0, 11]):
    sim.poke_at("_fungus_h", i, h)
    sim.poke8_at("_slot_dirty", i, 1)
sim.run(0.3)
sim.press(5, 0x02, 0.3)                 # M solta bomba
best = (0, None)
for _ in range(40):
    sim.run(0.02)
    red = sum(1 for y in range(22, 176) for x in range(128)
              if sim.pixel(x, y) == 3)
    if any(sim.m.memory[symbols["_bomb_on"] + i] for i in range(3)):
        red += 1000
    if red > best[0]:
        best = (red, bytes(sim.m.memory[0x8000:0x8000 + 6144]))


class Snap:
    def pixel(self, x, y):
        b = best[1][y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


save_images(Snap(), PPM, "preview-%s.png" % MODE)
print("preview-%s.png atualizado" % MODE)

# ---------- cenario 4: bombardear instalacao penaliza
sim4 = start_keyboard()
sim4.poke("_score", 1000)
sim4.poke("_fuel", 80)
sim4.poke("_bombs_stock", 20)
drop_bomb_on(sim4, 1)                   # instalacao da coluna 1
check("bombardear instalacao: perde a instalacao e penaliza",
      sim4.var("_installations_alive") == 2
      and sim4.var("_installations_lost") == 1
      and sim4.varu("_score") < 1000
      and sim4.var("_fuel") < 70
      and sim4.var("_bombs_stock") <= 16,
      "inst=%d pontos=%d comb=%d bombas=%d" %
      (sim4.var("_installations_alive"), sim4.varu("_score"),
       sim4.var("_fuel"), sim4.var("_bombs_stock")))

# ---------- cenario 5: ultima instalacao cai = fim de jogo
sim5 = start_keyboard()
sim5.poke("_installations_alive", 1)
drop_bomb_on(sim5, 1)
sim5.run(4)
check("todas as instalacoes destruidas: fim de jogo",
      sim5.var("_lives") == 0 and sim5.var("_game_state") == 2
      and sim5.var("_hit_reason") == 5,
      "vidas=%d estado=%d motivo=%d" % (sim5.var("_lives"),
      sim5.var("_game_state"), sim5.var("_hit_reason")))

# ---------- cenario 6: combustivel zerado mata e renasce
sim6 = start_keyboard()
sim6.poke("_fuel", 1)
sim6.run(4)
check("combustivel zerado: perde vida e renasce reabastecido",
      sim6.var("_lives") == 2 and sim6.var("_fuel") >= 60
      and sim6.var("_game_state") == 1,
      "vidas=%d comb=%d" % (sim6.var("_lives"), sim6.var("_fuel")))

# ---------- cenario 7: sem bombas mata e renasce
sim7 = start_keyboard()
sim7.poke("_bombs_stock", 0)
sim7.run(4)
check("sem bombas: perde vida e renasce com bombas",
      sim7.var("_lives") == 2 and sim7.var("_bombs_stock") >= 12
      and sim7.var("_game_state") == 1,
      "vidas=%d bombas=%d" % (sim7.var("_lives"),
      sim7.var("_bombs_stock")))

# ---------- cenario 8: cota cumprida vira a fase
sim8 = start_keyboard()
sim8.poke("_quota_left", 1)
drop_bomb_on(sim8, 0, height=3)
sim8.run(3)
check("cota de fungos cumprida: fase 2, instalacoes refeitas",
      sim8.var("_fase") == 2 and sim8.var("_quota_left") == 14
      and sim8.var("_installations_alive") == 3,
      "fase=%d faltam=%d inst=%d" % (sim8.var("_fase"),
      sim8.var("_quota_left"), sim8.var("_installations_alive")))

# ---------- cenario 9: fogo do joystick comeca (modo joystick)
sim9 = Sim()
sim9.run(3)
sim9.press(1, 0x20)                     # fogo / tecla 9
sim9.run(2.2)
check("fogo comeca no modo joystick",
      sim9.var("_control_joystick_mode") == 1
      and sim9.var("_game_state") == 1 and sim9.var("_lives") == 3
      and sim9.var("_quota_left") == 12)
x0 = sim9.var("_player_x")
sim9.hold(1, 0x10, 0.6)                 # joystick direita
check("joystick direita move a nave",
      sim9.var("_player_x") >= x0 + 8,
      "player_x %d -> %d" % (x0, sim9.var("_player_x")))
sim9.hold(1, 0x01, 0.5)                 # A/baixo? A e tecla: desce
y0 = sim9.var("_player_y")
sim9.hold(1, 0x02, 0.5)                 # joystick sobe (I)
check("joystick sobe a nave",
      sim9.var("_player_y") <= y0 - 6,
      "player_y %d -> %d" % (y0, sim9.var("_player_y")))
dropped0 = sim9.var("_bombs_dropped")
sim9.press(1, 0x20, 0.25)               # fogo solta bomba
check("fogo do joystick solta bomba",
      sim9.var("_bombs_dropped") > dropped0,
      "soltas=%d" % sim9.var("_bombs_dropped"))
check("nao travou (halted=False)", not sim9.m.halted)

# ---------- cenario 10: esporo mata, fim de jogo, volta ao titulo
sim10 = start_keyboard()
sim10.poke("_lives", 1)
cx, cy = sim10.var("_player_x"), sim10.var("_player_y")
sim10.poke_at("_spore_x", 0, (cx + 6) << 4)
sim10.poke_at("_spore_y", 0, (cy + 3) << 4)
sim10.poke8_at("_spore_on", 0, 1)
sim10.run(6)
check("esporo na nave com 1 vida: fim de jogo",
      sim10.var("_lives") == 0 and sim10.var("_game_state") == 2
      and sim10.var("_hit_reason") == 1,
      "vidas=%d estado=%d motivo=%d" % (sim10.var("_lives"),
      sim10.var("_game_state"), sim10.var("_hit_reason")))
sim10.press(5, 0x02)                    # M volta ao titulo
sim10.run(0.5)
check("fogo/M volta ao titulo", sim10.var("_game_state") == 0,
      "estado=%d" % sim10.var("_game_state"))

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
