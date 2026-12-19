#!/usr/bin/env python3
"""Smoke test do binario do SPACE RAIDERS num emulador Z80 generico.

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
  Y4 (0xEF): espaco=08

Uso: smoke_z80.py <binario> <ppm> <cg6|rg6|sg6> -- a mesma
bateria roda nas tres versoes (colorida CG6, fiel monocromatica
RG6 e fiel-colorida SG6 de blocos 64x48). O SG6 e decodificado
aqui (harness proprio: o EMU1000 so renderiza SG4): byte da
celula 2x3 blocos, bits 7-6 cor CSS=0, bits 5-0 blocos acesos.

Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): fase 1, 50 invasores, nave
     move com O/P, um tiro por vez, tiro abate invasor da
     fileira de baixo pontuando 10, formacao da passo, bate na
     borda e desce, escudo desgasta com o tiro.
  2. aceleracao: com 10 vivos a formacao da mais passos que
     com 50 no mesmo tempo.
  3. nave-mae: aparece, e abatida e paga bonus >= 50.
  4. vida extra aos 1500 pontos.
  5. fim de fase: ultimo invasor abatido -> fase 2, 50 de novo.
  6. fogo do joystick comeca (modo joystick): direita move,
     fogo atira.
  7. morte: bomba na nave com 1 vida -> fim de jogo -> titulo.
  8. invasao: formacao na altura da nave -> fim de jogo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "space-raiders-rg6"
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/space-raiders.ppm"
MODE = sys.argv[3] if len(sys.argv) > 3 else "rg6"
RG6 = MODE == "rg6"
SG6 = MODE == "sg6"
WANT_PORT = {"cg6": 0x98, "rg6": 0x9E, "sg6": 0x60}[MODE]

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_player_x", "_score", "_lives", "_fase",
             "_aliens_alive", "_kills", "_shots_fired", "_form_off",
             "_form_y", "_form_dir", "_step_count", "_step_timer",
             "_shield_pixels", "_mothership_on", "_mothership_x",
             "_mothership_timer", "_mothership_kills", "_shot_x",
             "_shot_y", "_shot_on", "_bomb_x", "_bomb_y", "_bomb_on",
             "_alien_state", "_control_joystick_mode", "_ticks"):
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

    def sg6_block(self, bx, by, mem=None):
        """(aceso, cor) do bloco SG6; harness proprio."""
        if mem is None:
            mem = self.m.memory
        row, sub = divmod(by, 3)
        b = mem[0x8000 + row * 32 + (bx >> 1)] \
            if mem is self.m.memory else mem[row * 32 + (bx >> 1)]
        bit = 1 << (sub * 2 + (bx & 1))
        return (1 if b & bit else 0), (b >> 6) & 3

    def sg6_counts(self):
        counts = [0, 0, 0, 0]
        lit = 0
        for by in range(48):
            for bx in range(64):
                on, c = self.sg6_block(bx, by)
                if on:
                    lit += 1
                    counts[c] += 1
        return lit, counts


PALETTE = [(0, 200, 0), (240, 220, 0), (0, 60, 220), (220, 30, 30)]


def save_images(sim, ppm_path, png):
    from PIL import Image
    if SG6:
        img = Image.new("RGB", (64, 48))
        px = []
        for by in range(48):
            for bx in range(64):
                on, c = sim.sg6_block(bx, by)
                px.append(PALETTE[c] if on else (0, 0, 0))
        img.putdata(px)
        img = img.resize((512, 384), Image.NEAREST)
    else:
        if RG6:
            palette = [(0, 0, 0), (240, 240, 240), (240, 240, 240),
                       (240, 240, 240)]
        else:
            palette = PALETTE
        img = Image.new("RGB", (128, 192))
        img.putdata([palette[sim.pixel(x, y)]
                     for y in range(192) for x in range(128)])
        img = img.resize((512, 768), Image.NEAREST)
    img.save(png)
    img.save(ppm_path)


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def start_keyboard():
    sim = Sim()
    sim.run(5)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(2.2)                        # passa o banner da fase
    return sim


def poke_shot(sim, x, y):
    """Posiciona o tiro sem cair no meio do laco do tiro
    anterior (que sobrescreveria shot_y ao terminar)."""
    sim.poke8_at("_shot_on", 0, 0)
    sim.run(0.15)
    sim.poke("_shot_x", x << 4)
    sim.poke("_shot_y", y << 4)
    sim.poke8_at("_shot_on", 0, 1)


def shoot_alien(sim, idx):
    """Posiciona o tiro sob o invasor idx (formacao atual);
    tenta de novo se o quadro comer o tiro (morte/banner)."""
    kills0 = sim.var("_kills")
    for _ in range(4):
        sim.poke("_step_timer", 9999)   # congela a marcha
        ax = 14 + (idx % 10) * 10 + sim.var("_form_off")
        ay = 28 + (idx // 10) * 12 + sim.var("_form_y")
        poke_shot(sim, ax + 3, ay + 9)
        for _ in range(20):
            sim.run(0.1)
            if sim.var("_kills") > kills0:
                return
            if not sim.m.memory[symbols["_shot_on"]]:
                break


# ---------- cenario 1: titulo, M comeca, mover/atirar/abater
sim = Sim()
sim.run(5)
check("video %s (porta 0x80=%s)" % (MODE.upper(), hex(WANT_PORT)),
      sim.video_mode == WANT_PORT, hex(sim.video_mode or 0))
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
    lit, counts = sim.sg6_counts()
    check("titulo SG6 em letras de bloco (colorido sobre preto)",
          lit > 250 and counts[1] > 80 and counts[0] > 20,
          "blocos=%d cores=%s" % (lit, counts))
elif RG6:
    check("titulo monocromatico desenhado (branco sobre preto)",
          500 < sim.white_bits() < 20000, str(sim.white_bits()))
else:
    check("titulo desenhado (ceu azul + amarelo + vermelho + verde)",
          sim.colors()[2] > 8000 and sim.colors()[1] > 200
          and sim.colors()[3] > 50 and sim.colors()[0] > 100,
          str(sim.colors()))
save_images(sim, "/tmp/space-raiders-title.ppm",
            "preview-title-%s.png" % MODE)
print("preview-title-%s.png atualizado" % MODE)

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(2.2)
check("M comeca no modo teclado: fase 1, 3 vidas, 50 invasores",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 1 and sim.var("_fase") == 1
      and sim.var("_lives") == 3 and sim.varu("_score") == 0
      and sim.var("_aliens_alive") == 50,
      "fase=%d vidas=%d invasores=%d" % (sim.var("_fase"),
      sim.var("_lives"), sim.var("_aliens_alive")))
check("escudos inteiros no inicio", sim.var("_shield_pixels") > 400,
      str(sim.var("_shield_pixels")))
best = None
for _ in range(25):
    sim.run(0.04)
    if SG6:
        metric = sim.sg6_counts()
        key = metric[0]
    elif RG6:
        metric = sim.white_bits()
        key = metric
    else:
        metric = sim.colors()
        key = metric[1] + metric[3]
    if best is None or key > best[0]:
        best = (key, metric)
if SG6:
    lit, counts = best[1]
    check("formacao+escudos SG6 desenhados (blocos por cor)",
          lit > 400 and counts[3] > 20 and counts[1] > 20
          and counts[0] > 50, "blocos=%d cores=%s" % (lit, counts))
elif RG6:
    check("formacao RG6 desenhada (branco sobre preto)",
          1000 < best[1] < 20000, str(best[1]))
else:
    c = best[1]
    check("formacao CG6 desenhada (azul + fileiras por cor)",
          c[2] > 8000 and c[1] > 200 and c[3] > 50 and c[0] > 200,
          str(c))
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
shots0 = sim.var("_shots_fired")
for _ in range(15):
    sim.hold(5, 0x02, 0.1)              # M atira
    if sim.var("_shots_fired") > shots0:
        break
check("M atira", sim.var("_shots_fired") > shots0,
      "tiros=%d" % sim.var("_shots_fired"))
sim.run(1.2)
poke_shot(sim, 0, 110)
shots0 = sim.var("_shots_fired")
sim.press(5, 0x02, 0.25)
check("um tiro por vez (M com tiro ativo nao dispara outro)",
      sim.var("_shots_fired") == shots0,
      "tiros=%d" % sim.var("_shots_fired"))
sim.run(1.2)
kills0, score0 = sim.var("_kills"), sim.varu("_score")
shoot_alien(sim, 49)                    # fileira de baixo: 10
check("tiro abate invasor da formacao e pontua 10",
      sim.var("_kills") > kills0
      and sim.varu("_score") >= score0 + 10
      and sim.var("_aliens_alive") < 50,
      "abates=%d pontos=%d vivos=%d" % (sim.var("_kills"),
      sim.varu("_score"), sim.var("_aliens_alive")))
steps0 = sim.var("_step_count")
sim.poke("_step_timer", 1)
for _ in range(30):
    sim.run(0.1)
    if sim.var("_step_count") > steps0:
        break
check("formacao da passo (marcha lateral)",
      sim.var("_step_count") > steps0,
      "passos=%d form_off=%d" % (sim.var("_step_count"),
      sim.var("_form_off")))
sim.poke("_form_off", 12)
sim.poke("_form_dir", 1)
y0 = sim.var("_form_y")
sim.poke("_step_timer", 1)
for _ in range(30):
    sim.run(0.1)
    if sim.var("_form_y") != y0:
        break
check("na borda a formacao desce e inverte",
      sim.var("_form_y") == y0 + 4 and sim.var("_form_dir") == -1,
      "form_y %d -> %d dir=%d" % (y0, sim.var("_form_y"),
      sim.var("_form_dir")))
# escudo desgasta: tiro de dentro do escudo 0 para cima
pix0 = sim.var("_shield_pixels")
poke_shot(sim, 19, 141)
for _ in range(20):
    sim.run(0.1)
    if not sim.m.memory[symbols["_shot_on"]]:
        break
check("tiro desgasta o escudo (pixels somem, tiro consumido)",
      sim.var("_shield_pixels") < pix0
      and sim.m.memory[symbols["_shot_on"]] == 0,
      "pixels %d -> %d" % (pix0, sim.var("_shield_pixels")))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# previa de jogo: formacao, nave-mae, bomba, tiro e nave
sim = start_keyboard()
for _ in range(60):                     # banner fora da foto
    sim.run(0.1)
    if sim.var("_step_count") >= 2:
        break
sim.poke("_mothership_timer", 1)
for _ in range(60):
    sim.run(0.05)
    if sim.var("_mothership_on") and 30 < sim.var("_mothership_x") < 80:
        break
sim.poke_at("_bomb_x", 0, 70 << 4)
sim.poke_at("_bomb_y", 0, 110 << 4)
sim.poke8_at("_bomb_on", 0, 1)
poke_shot(sim, sim.var("_player_x") + 5, 150)
for _ in range(60):
    sim.run(0.05)
    # nave e nave-mae visiveis na VRAM (nao so nas variaveis)
    if SG6:
        player_seen = sum(
            sim.sg6_block(bx, by)[0]
            for by in range(41, 43)
            for bx in range(sim.var("_player_x") >> 1,
                            (sim.var("_player_x") >> 1) + 6))
        mother_seen = sum(
            sim.sg6_block(bx, by)[0]
            for by in range(5, 7)
            for bx in range(64))
    else:
        bg = 0 if RG6 else 2
        player_seen = sum(
            1 for y in range(164, 172)
            for x in range(sim.var("_player_x"),
                           sim.var("_player_x") + 12)
            if sim.pixel(x, y) != bg)
        mother_seen = sum(
            1 for y in range(20, 27) for x in range(128)
            if sim.pixel(x, y) != bg)
    if (mother_seen > 10 and player_seen > 5
            and sim.m.memory[symbols["_shot_on"]]):
        break
save_images(sim, PPM, "preview-%s.png" % MODE)
print("preview-%s.png atualizado" % MODE)

# ---------- cenario 2: aceleracao ao ser abatida
simA = start_keyboard()
s0 = simA.var("_step_count")
simA.run(3.6)
steps_full = simA.var("_step_count") - s0
simB = start_keyboard()
simB.poke("_aliens_alive", 10)
s0 = simB.var("_step_count")
simB.run(3.6)
steps_few = simB.var("_step_count") - s0
check("formacao acelera conforme e abatida (10 vivos > 50)",
      steps_few > steps_full + 2,
      "passos/3,6s: 50 vivos=%d, 10 vivos=%d"
      % (steps_full, steps_few))

# ---------- cenario 3: nave-mae de bonus
sim3 = start_keyboard()
sim3.poke("_mothership_timer", 1)
for _ in range(60):
    sim3.run(0.05)
    if sim3.var("_mothership_on") and 20 < sim3.var("_mothership_x") < 90:
        break
check("nave-mae cruza o topo", sim3.var("_mothership_on") == 1,
      "x=%d" % sim3.var("_mothership_x"))
score0 = sim3.varu("_score")
sim3.poke8_at("_shot_on", 0, 0)
sim3.run(0.15)
# mira depois da espera, sem nova espera (nave-mae anda)
sim3.poke("_shot_x", (sim3.var("_mothership_x") + 7) << 4)
sim3.poke("_shot_y", 27 << 4)
sim3.poke8_at("_shot_on", 0, 1)
for _ in range(20):
    sim3.run(0.1)
    if sim3.var("_mothership_kills"):
        break
check("nave-mae abatida paga bonus de 50 a 300",
      sim3.var("_mothership_kills") >= 1
      and 50 <= sim3.varu("_score") - score0 <= 300,
      "bonus=%d" % (sim3.varu("_score") - score0))

# ---------- cenario 4: vida extra aos 1500
sim4 = start_keyboard()
sim4.poke("_score", 1490)
shoot_alien(sim4, 49)
check("vida extra ao cruzar 1500 pontos",
      sim4.varu("_score") >= 1500 and sim4.var("_lives") == 4,
      "pontos=%d vidas=%d" % (sim4.varu("_score"),
      sim4.var("_lives")))

# ---------- cenario 5: ultimo abate vira a fase
sim5 = start_keyboard()
for i in range(49):
    sim5.poke8_at("_alien_state", i, 0)
shoot_alien(sim5, 49)
sim5.run(5)
check("formacao abatida: fase 2 com 50 invasores de novo",
      sim5.var("_fase") == 2 and sim5.var("_aliens_alive") == 50,
      "fase=%d vivos=%d" % (sim5.var("_fase"),
      sim5.var("_aliens_alive")))

# ---------- cenario 6: fogo do joystick comeca (modo joystick)
sim6 = Sim()
sim6.run(5)
sim6.press(1, 0x20)                     # fogo / tecla 9
sim6.run(2.2)
check("fogo comeca no modo joystick",
      sim6.var("_control_joystick_mode") == 1
      and sim6.var("_game_state") == 1 and sim6.var("_lives") == 3
      and sim6.var("_aliens_alive") == 50)
x0 = sim6.var("_player_x")
sim6.hold(1, 0x10, 0.6)                 # joystick direita
check("joystick direita move a nave",
      sim6.var("_player_x") >= x0 + 8,
      "player_x %d -> %d" % (x0, sim6.var("_player_x")))
shots0 = sim6.var("_shots_fired")
for _ in range(15):
    sim6.hold(1, 0x20, 0.1)             # fogo atira
    if sim6.var("_shots_fired") > shots0:
        break
check("fogo do joystick atira", sim6.var("_shots_fired") > shots0,
      "tiros=%d" % sim6.var("_shots_fired"))
check("nao travou (halted=False)", not sim6.m.halted)

# ---------- cenario 7: bomba mata, fim de jogo, volta ao titulo
sim7 = start_keyboard()
sim7.poke("_lives", 1)
cx = sim7.var("_player_x")
sim7.poke_at("_bomb_x", 0, (cx + 5) << 4)
sim7.poke_at("_bomb_y", 0, 160 << 4)
sim7.poke8_at("_bomb_on", 0, 1)
sim7.run(6)
check("bomba na nave com 1 vida: fim de jogo",
      sim7.var("_lives") == 0 and sim7.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim7.var("_lives"),
      sim7.var("_game_state")))
sim7.press(5, 0x02)                     # M volta ao titulo
sim7.run(0.5)
check("fogo/M volta ao titulo", sim7.var("_game_state") == 0,
      "estado=%d" % sim7.var("_game_state"))

# ---------- cenario 8: invasao encerra a partida
sim8 = start_keyboard()
sim8.poke("_form_y", 90)                # formacao na nave
sim8.poke("_step_timer", 1)
sim8.run(6)
check("invasao (formacao alcanca a nave): fim de jogo",
      sim8.var("_lives") == 0 and sim8.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim8.var("_lives"),
      sim8.var("_game_state")))

ok = all(checks)
print("SMOKE TEST %s:" % MODE.upper(), "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
