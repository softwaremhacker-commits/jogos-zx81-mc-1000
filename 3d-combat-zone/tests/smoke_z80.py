#!/usr/bin/env python3
"""Smoke test do binario do 3D COMBAT ZONE num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000, CG6 128x192). Variaveis do jogo sao lidas da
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

Uso: smoke_z80.py <binario> <ppm> <cg6|rg6> -- roda a mesma
bateria nas duas versoes (colorida CG6 e monocromatica RG6),
mudando so a porta de video esperada, a conferencia de pixels
e os nomes das previas.

Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): onda 1, casco 5, tanque
     surge e avanca (z cai, y cresce), mira O/P/Q/A, tiro
     na mira destroi e pontua; projetil inimigo interceptado.
  2. projetil inimigo que chega danifica o casco.
  3. onda limpa: bonus, reparo e onda 2.
  4. fogo do joystick comeca (modo joystick): mira e atira.
  5. tanque que chega com casco 2 -> fim de jogo -> titulo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "3d-combat-zone-rg6"
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/3d-combat-zone-screen.ppm"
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
for name in ("_game_state", "_cross_x", "_cross_y", "_score",
             "_lives", "_wave", "_kills", "_hits_taken",
             "_shots_fired", "_tanks_spawned", "_spawn_left",
             "_spawn_timer", "_tank_x", "_tank_y", "_tank_z",
             "_tank_state", "_shell_x", "_shell_y", "_shell_z",
             "_shell_state", "_shell_sx", "_shell_sy",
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
    sim.run(2.2)                        # passa o banner da onda
    return sim


def tank_state(sim, idx):
    return sim.m.memory[symbols["_tank_state"] + idx]


def active_tank(sim):
    for i in range(4):
        if tank_state(sim, i) == 1:
            return i
    return -1


def ensure_tank(sim):
    i = active_tank(sim)
    if i < 0:
        sim.poke("_spawn_timer", 1)
        for _ in range(30):
            sim.run(0.1)
            i = active_tank(sim)
            if i >= 0:
                break
    return i


# ---------- cenario 1: titulo, M comeca, mira/tiro/abate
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
    check("titulo desenhado (ceu azul + campo verde + amarelo + vermelho)",
          sim.colors()[2] > 2000 and sim.colors()[0] > 2000
          and sim.colors()[1] > 200 and sim.colors()[3] > 100,
          str(sim.colors()))
save_images(sim, "/tmp/3d-combat-zone-title.ppm",
            "preview-title-%s.png" % MODE)
print("preview-title-%s.png atualizado" % MODE)

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(2.2)
check("M comeca no modo teclado: onda 1, casco 5",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 1 and sim.var("_wave") == 1
      and sim.var("_lives") == 5 and sim.varu("_score") == 0,
      "onda=%d casco=%d" % (sim.var("_wave"), sim.var("_lives")))
i = ensure_tank(sim)
check("tanque surge na onda", i >= 0 and sim.var("_tanks_spawned") >= 1,
      "surgidos=%d" % sim.var("_tanks_spawned"))
if RG6:
    check("cenario RG6 desenhado (branco sobre preto)",
          800 < sim.white_bits() < 20000, str(sim.white_bits()))
else:
    check("cenario CG6 desenhado (azul + verde + amarelo + vermelho)",
          sim.colors()[2] > 2000 and sim.colors()[0] > 2000
          and sim.colors()[1] > 200 and sim.colors()[3] > 50,
          str(sim.colors()))
z0, y0 = sim.var_at("_tank_z", i), sim.var_at("_tank_y", i)
sim.run(1.5)
check("tanque avanca em perspectiva (z cai, y desce)",
      tank_state(sim, i) != 1 or
      (sim.var_at("_tank_z", i) < z0 - 100
       and sim.var_at("_tank_y", i) > y0),
      "z %d->%d y %d->%d" % (z0, sim.var_at("_tank_z", i),
      y0, sim.var_at("_tank_y", i)))
x0 = sim.var("_cross_x")
sim.hold(0, 0x04, 0.6)                  # P direita
check("P move a mira para a direita",
      sim.var("_cross_x") >= x0 + 8,
      "cross_x %d -> %d" % (x0, sim.var("_cross_x")))
x1 = sim.var("_cross_x")
sim.hold(7, 0x02, 0.6)                  # O esquerda
check("O move a mira para a esquerda",
      sim.var("_cross_x") <= x1 - 8,
      "cross_x %d -> %d" % (x1, sim.var("_cross_x")))
y1 = sim.var("_cross_y")
sim.hold(1, 0x04, 0.6)                  # Q sobe (teclado)
check("Q sobe a mira", sim.var("_cross_y") <= y1 - 8,
      "cross_y %d -> %d" % (y1, sim.var("_cross_y")))
y2 = sim.var("_cross_y")
sim.hold(1, 0x01, 0.6)                  # A desce
check("A desce a mira", sim.var("_cross_y") >= y2 + 8,
      "cross_y %d -> %d" % (y2, sim.var("_cross_y")))
# tiro certeiro: mira sobre o tanque ativo e M atira
i = ensure_tank(sim)
kills0, score0, shots0 = (sim.var("_kills"), sim.varu("_score"),
                          sim.var("_shots_fired"))
sim.poke("_cross_x", sim.var_at("_tank_x", i))
sim.poke("_cross_y", sim.var_at("_tank_y", i))
sim.press(5, 0x02, 0.25)                # M atira
check("M atira e destroi o tanque na mira, pontuando",
      sim.var("_shots_fired") > shots0
      and sim.var("_kills") > kills0
      and sim.varu("_score") > score0,
      "tiros=%d abates=%d pontos=%d" % (sim.var("_shots_fired"),
      sim.var("_kills"), sim.varu("_score")))
# interceptacao: projetil plantado no fim da trajetoria
# (sx=64, sy=172 e o alvo: ele fica parado sob a mira)
sim.run(1.2)                            # espera a recarga
score0 = sim.varu("_score")
sim.pressed[5] = 0x02
for _ in range(12):
    sim.poke_at("_shell_x", 0, 64)
    sim.poke_at("_shell_y", 0, 172)
    sim.poke_at("_shell_sx", 0, 64)
    sim.poke_at("_shell_sy", 0, 172)
    sim.poke_at("_shell_z", 0, 200)
    sim.poke8_at("_shell_state", 0, 1)
    sim.poke("_cross_x", 64)
    sim.poke("_cross_y", 164)
    sim.run(0.15)
    if sim.varu("_score") >= score0 + 25:
        break
sim.pressed[5] = 0
sim.run(0.3)
check("tiro intercepta projetil inimigo (+25)",
      sim.m.memory[symbols["_shell_state"]] == 0
      and sim.varu("_score") >= score0 + 25,
      "pontos %d -> %d" % (score0, sim.varu("_score")))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# previa de jogo: partida fresca com tanques em varias distancias
sim = start_keyboard()
sim.poke("_spawn_timer", 1)
sim.run(3.5)
sim.poke("_spawn_timer", 1)
sim.run(2.5)
i = active_tank(sim)
if i >= 0:
    sim.poke("_cross_x", sim.var_at("_tank_x", i))
    sim.poke("_cross_y", sim.var_at("_tank_y", i))
best = (0, None)
for _ in range(30):
    sim.poke("_lives", 5)
    sim.run(0.03)
    if sim.pixel(1, 100) == (3 if RG6 else 3):
        continue                    # clarão de impacto: pula
    n = sum(1 for yy in range(14, 165) for xx in range(128)
            if sim.pixel(xx, yy) == (3 if RG6 else 1))
    if n > best[0]:
        best = (n, bytes(sim.m.memory[0x8000:0x8000 + 6144]))


class Snap:
    def pixel(self, x, y):
        b = best[1][y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


save_images(Snap(), PPM, "preview-%s.png" % MODE)
print("preview-%s.png atualizado" % MODE)

# ---------- cenario 2: projetil inimigo danifica o casco
sim2 = start_keyboard()
sim2.poke_at("_shell_x", 0, 64)
sim2.poke_at("_shell_y", 0, 160)
sim2.poke_at("_shell_sx", 0, 64)
sim2.poke_at("_shell_sy", 0, 160)
sim2.poke_at("_shell_z", 0, 10)
sim2.poke8_at("_shell_state", 0, 1)
hull0, hits0 = sim2.var("_lives"), sim2.var("_hits_taken")
sim2.run(1.0)
check("projetil que chega danifica o casco (-1)",
      sim2.var("_lives") == hull0 - 1
      and sim2.var("_hits_taken") == hits0 + 1,
      "casco %d -> %d" % (hull0, sim2.var("_lives")))

# ---------- cenario 3: onda limpa vira a onda 2 com bonus
sim3 = start_keyboard()
sim3.poke("_spawn_left", 0)
for j in range(4):
    sim3.poke8_at("_tank_state", j, 0)
    sim3.poke8_at("_shell_state", j, 0)
sim3.poke("_lives", 3)
score0 = sim3.varu("_score")
sim3.run(3)
check("onda limpa: bonus, reparo +1 e onda 2",
      sim3.var("_wave") == 2 and sim3.varu("_score") >= score0 + 100
      and sim3.var("_lives") == 4 and sim3.var("_spawn_left") > 0,
      "onda=%d pontos=%d casco=%d por_surgir=%d" % (sim3.var("_wave"),
      sim3.varu("_score"), sim3.var("_lives"),
      sim3.var("_spawn_left")))

# ---------- cenario 4: fogo do joystick comeca (modo joystick)
sim4 = Sim()
sim4.run(3)
sim4.press(1, 0x20)                     # fogo / tecla 9
sim4.run(2.2)
check("fogo comeca no modo joystick",
      sim4.var("_control_joystick_mode") == 1
      and sim4.var("_game_state") == 1 and sim4.var("_lives") == 5
      and sim4.var("_wave") == 1)
x0 = sim4.var("_cross_x")
sim4.hold(1, 0x10, 0.6)                 # joystick direita
check("joystick direita move a mira",
      sim4.var("_cross_x") >= x0 + 8,
      "cross_x %d -> %d" % (x0, sim4.var("_cross_x")))
y0 = sim4.var("_cross_y")
sim4.hold(1, 0x02, 0.6)                 # joystick sobe
check("joystick sobe move a mira para cima",
      sim4.var("_cross_y") <= y0 - 8,
      "cross_y %d -> %d" % (y0, sim4.var("_cross_y")))
shots0 = sim4.var("_shots_fired")
sim4.press(1, 0x20, 0.25)               # fogo atira
check("fogo do joystick atira", sim4.var("_shots_fired") > shots0,
      "tiros=%d" % sim4.var("_shots_fired"))
check("nao travou (halted=False)", not sim4.m.halted)

# ---------- cenario 5: tanque chega, fim de jogo, titulo
sim5 = start_keyboard()
i = ensure_tank(sim5)
sim5.poke("_lives", 2)
sim5.poke_at("_tank_z", i, 2)
sim5.run(6)
check("tanque que chega com casco 2: fim de jogo",
      sim5.var("_lives") <= 0 and sim5.var("_game_state") == 2,
      "casco=%d estado=%d" % (sim5.var("_lives"),
      sim5.var("_game_state")))
sim5.press(5, 0x02)                     # M volta ao titulo
sim5.run(0.5)
check("fogo/M volta ao titulo", sim5.var("_game_state") == 0,
      "estado=%d" % sim5.var("_game_state"))

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
