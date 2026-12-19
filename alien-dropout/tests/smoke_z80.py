#!/usr/bin/env python3
"""Smoke test do binario do ALIEN DROPOUT num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario alien-dropout, porta 0x98), fiel monocromatica RG6/HGR
256x192 (alien-dropout-mono, porta 0x9E) e blocos SG6 64x48 elementos
(alien-dropout-sg6, porta 0x60; detectadas pelo nome). O SG6 e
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
  Y1 (0xFD): Y/joy-esq=08 1/joy-dir=10 9/fogo=20
  Y0 (0xFE): P=04   Y7 (0x7F): O=02   Y5 (0xDF): M=02
  Y4 (0xEF): espaco=08

Cenarios, cada um numa maquina fresca, mesmo roteiro nas tres
variantes: titulo e escolha do nivel 1-6 (O/P); M comeca
(teclado), O/P move o canhao com limites, M laser abate
mariposa na caixa (+10) e entrando; mariposa entra e se acomoda
na coluna em sequencia; coluna cheia (6) solta as mariposas que
descem e explodem no chao; mergulhadora abatida vale +25;
gigante indestrutivel na caixa (tiro ricocheteia) e solta
bombas; 200 abates soltam a gigante, 5 acertos matam e abrem a
fase 2 com abates zerados; bomba/mergulhadora mata o canhao,
morte mantem caixas e placar; game over e recomeco; fogo comeca
no modo joystick (esquerda/direita/fogo).
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "alien-dropout"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/alien-dropout-sg6-screen.ppm" if SG6 else
    "/tmp/alien-dropout-mono-screen.ppm" if MONO else "/tmp/alien-dropout-screen.ppm")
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
for name in ("_player_x", "_skill", "_stage", "_score", "_lives",
             "_kills_small", "_kills_total", "_deaths_count",
             "_extra_lives", "_next_extra", "_column_count",
             "_entry_active", "_entry_x", "_entry_y", "_entry_col",
             "_diver_active", "_diver_x", "_diver_y",
             "_bomb_active", "_bomb_x", "_bomb_y",
             "_shot_active", "_shot_x", "_shot_y",
             "_big_state", "_big_x", "_big_y", "_big_hp",
             "_big_releases", "_big_blocked_hits",
             "_columns_released", "_ground_hits", "_shots_fired",
             "_bombs_dropped", "_game_state", "_entry_timer",
             "_bomb_timer", "_control_joystick_mode", "_ticks"):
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


COL_X = [2, 11, 20, 29, 38, 82, 91, 100, 109, 118]


def quiet(sim):
    """sem entradas, bombas nem mergulhadoras espontaneas"""
    sim.poke("_entry_timer", 30000)
    sim.poke("_bomb_timer", 30000)
    sim.poke("_entry_active", 0)
    for i in range(12):
        poke_idx(sim, "_diver_active", i, 0)
    for i in range(4):
        poke_idx(sim, "_bomb_active", i, 0)


def clear_cols(sim):
    for c in range(10):
        poke_idx(sim, "_column_count", c, 0)


def start_keyboard(skill_presses=0):
    sim = Sim()
    sim.run(3)
    for _ in range(skill_presses):
        sim.press(0, 0x04)              # P: sobe o nivel
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.0)
    return sim


# ---------- cenario 1: titulo e nivel de habilidade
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
check("titulo: estado 0, 3 canhoes, nivel 3, gigante na caixa",
      sim.var("_game_state") == 0 and sim.var("_lives") == 3
      and sim.var("_skill") == 3 and sim.var("_big_state") == 0)
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1500 and sim.colors()[1] > 100
          and sim.colors()[0] > 50,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 12000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (ceu azul)",
          sim.colors()[2] > 5000 and sim.colors()[1] > 300
          and sim.colors()[3] > 50 and sim.colors()[0] > 300,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
sim.press(0, 0x04)                      # P: nivel 4
sim.press(0, 0x04)                      # P: nivel 5
check("P no titulo sobe o nivel de habilidade (1-6)",
      sim.var("_skill") == 5, "nivel=%d" % sim.var("_skill"))
sim.press(7, 0x02)                      # O: nivel 4
check("O no titulo desce o nivel", sim.var("_skill") == 4,
      "nivel=%d" % sim.var("_skill"))

# ---------- cenario 2: M comeca, O/P move com limites
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 canhoes, fase 1, jogando, caixas vazias",
      sim.var("_lives") == 3 and sim.var("_stage") == 1
      and sim.var("_game_state") == 1
      and sum(var_idx(sim, "_column_count", c) for c in range(10)) <= 2)
quiet(sim)
clear_cols(sim)
sim.poke("_player_x", 57)
x0 = sim.var("_player_x")
sim.hold(7, 0x02, 0.6)                  # O: esquerda
check("O move o canhao para a esquerda",
      sim.var("_player_x") < x0 - 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.6)                  # P: direita
check("P move o canhao para a direita",
      sim.var("_player_x") > x0 + 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
sim.hold(7, 0x02, 3.0)
check("canhao para na borda esquerda", sim.var("_player_x") == 0,
      "x=%d" % sim.var("_player_x"))
sim.hold(0, 0x04, 4.0)
check("canhao para na borda direita", sim.var("_player_x") == 114,
      "x=%d" % sim.var("_player_x"))

# preview da tela de jogo: caixas cheias, gigante, mergulhadora
sim = start_keyboard()
quiet(sim)
for c in range(10):
    poke_idx(sim, "_column_count", c, 2 + (c % 4))

def pose(s):
    quiet(s)
    for c in range(10):
        poke_idx(s, "_column_count", c, 2 + (c % 4))
    s.poke("_player_x", 57)
    s.poke("_entry_active", 1)
    s.poke("_entry_x", 16)
    s.poke("_entry_y", 100)
    poke_idx(s, "_diver_active", 0, 1)
    poke_idx(s, "_diver_x", 0, 100)
    poke_idx(s, "_diver_y", 0, 120)
best = [0]
def pose_capture(s):
    pose(s)
    c = s.colors()
    v = c[0] if MONO else c[3]
    if v > best[0]:
        best[0] = v
        save_images(s, PPM, PREVIEW)
sim.run(1.5, sample=pose_capture)
if SG6:
    check("tela de jogo desenhada (mariposas em blocos)",
          sim.colors()[4] > 800 and best[0] > 20, str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (tinta sobre branco)",
          sim.colors()[1] > 12000 and best[0] > 3000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (ceu azul, gigante vermelha)",
          sim.colors()[2] > 5000 and best[0] > 100,
          str(sim.colors()))

# ---------- cenario 3: laser abate na caixa (+10) e entrando
sim = start_keyboard()
quiet(sim)
clear_cols(sim)
poke_idx(sim, "_column_count", 0, 3)

def hold_col0(s):
    quiet(s)
    if s.var("_kills_small") == 0:
        poke_idx(s, "_column_count", 0, 3)
    s.poke("_player_x", COL_X[0] - 3)   # laser alinhado a coluna 0
sim.pressed[5] = 0x02                   # M: laser
sim.run(1.5, sample=hold_col0)
sim.pressed[5] = 0
check("M dispara o laser", sim.var("_shots_fired") >= 1,
      "tiros=%d" % sim.var("_shots_fired"))
check("laser abate mariposa dentro da caixa (+10)",
      sim.var("_kills_small") >= 1 and sim.varu("_score") >= 10
      and var_idx(sim, "_column_count", 0) < 3,
      "abates=%d pontos=%d coluna=%d" % (sim.var("_kills_small"),
      sim.varu("_score"), var_idx(sim, "_column_count", 0)))

sim = start_keyboard()
quiet(sim)
clear_cols(sim)

def hold_entry(s):
    quiet(s)
    if s.var("_kills_small") == 0:
        s.poke("_entry_active", 1)
        s.poke("_entry_x", 60)
        s.poke("_entry_y", 100)
        s.poke("_entry_col", 4)
    s.poke("_player_x", 57)
sim.pressed[5] = 0x02
sim.run(1.5, sample=hold_entry)
sim.pressed[5] = 0
check("laser abate a mariposa que esta entrando",
      sim.var("_kills_small") >= 1, "abates=%d" % sim.var("_kills_small"))

# ---------- cenario 4: entra e se acomoda; coluna cheia desce
sim = start_keyboard()
quiet(sim)
clear_cols(sim)
sim.poke("_entry_timer", 0)
sim.poke("_player_x", 57)
sim.run(4.0)
check("mariposa entra e se acomoda numa caixa",
      sum(var_idx(sim, "_column_count", c) for c in range(10)) >= 1,
      "colunas=%s" % [var_idx(sim, "_column_count", c)
                      for c in range(10)])

sim = start_keyboard()
quiet(sim)
clear_cols(sim)
poke_idx(sim, "_column_count", 9, 5)
sim.poke("_entry_active", 1)
sim.poke("_entry_col", 9)
sim.poke("_entry_x", COL_X[9])
sim.poke("_entry_y", 32 + 5 * 9)        # vaga que completa a coluna
sim.poke("_player_x", 0)
sim.run(0.5)
check("coluna cheia (6) solta as mariposas",
      sim.var("_columns_released") >= 1
      and var_idx(sim, "_column_count", 9) == 0
      and sum(var_idx(sim, "_diver_active", i)
              for i in range(12)) >= 4,
      "soltas=%d mergulhadoras=%d" % (sim.var("_columns_released"),
      sum(var_idx(sim, "_diver_active", i) for i in range(12))))
y0 = max(var_idx(sim, "_diver_y", i) for i in range(12)
         if var_idx(sim, "_diver_active", i))
sim.run(1.0)
check("mariposas soltas descem sobre o canhao",
      sim.var("_ground_hits") >= 1 or
      max([var_idx(sim, "_diver_y", i) for i in range(12)
           if var_idx(sim, "_diver_active", i)] + [0]) > y0,
      "chao=%d" % sim.var("_ground_hits"))
sim.run(9.0)
check("mergulhadoras explodem ao bater no chao",
      sim.var("_ground_hits") >= 4, "chao=%d" % sim.var("_ground_hits"))

# mergulhadora abatida vale +25
sim = start_keyboard()
quiet(sim)
clear_cols(sim)

def hold_diver(s):
    quiet(s)
    if s.var("_kills_small") == 0:
        poke_idx(s, "_diver_active", 0, 1)
        poke_idx(s, "_diver_x", 0, 60)
        poke_idx(s, "_diver_y", 0, 110)
    s.poke("_player_x", 57)
sim.pressed[5] = 0x02
sim.run(1.5, sample=hold_diver)
sim.pressed[5] = 0
check("laser abate mergulhadora (+25)",
      sim.var("_kills_small") >= 1 and sim.varu("_score") >= 25,
      "pontos=%d" % sim.varu("_score"))

# ---------- cenario 5: gigante indestrutivel na caixa, bombas
sim = start_keyboard()
quiet(sim)
clear_cols(sim)

def hold_big(s):
    quiet(s)
    s.poke("_player_x", 57)             # laser no centro da gigante
sim.pressed[5] = 0x02
sim.run(1.5, sample=hold_big)
sim.pressed[5] = 0
check("gigante na caixa e indestrutivel (tiro nao mata)",
      sim.var("_big_blocked_hits") >= 1
      and sim.var("_big_state") == 0 and sim.var("_stage") == 1,
      "bloqueados=%d" % sim.var("_big_blocked_hits"))

sim = start_keyboard()
quiet(sim)
clear_cols(sim)
sim.poke("_bomb_timer", 0)
sim.poke("_player_x", 0)
sim.run(1.0)
check("gigante solta bombas sobre o canhao",
      sim.var("_bombs_dropped") >= 1,
      "bombas=%d" % sim.var("_bombs_dropped"))

# ---------- cenario 6: 200 abates soltam a gigante; matar = fase 2
sim = start_keyboard()
quiet(sim)
clear_cols(sim)
sim.poke("_kills_small", 199)

def hold_200(s):
    quiet(s)
    if s.var("_big_state") == 0:
        poke_idx(s, "_column_count", 0, 1)
    s.poke("_player_x", COL_X[0] - 3)
sim.pressed[5] = 0x02
sim.run(3.5, sample=hold_200)
sim.pressed[5] = 0
check("200 abates soltam a mariposa gigante",
      sim.var("_kills_small") >= 200 and sim.var("_big_state") == 1
      and sim.var("_big_releases") == 1,
      "abates=%d estado=%d" % (sim.var("_kills_small"),
                               sim.var("_big_state")))

def chase_big(s):
    quiet(s)
    s.poke("_player_x", max(0, min(114, s.var("_big_x") + 9)))
sim.pressed[5] = 0x02
sim.run(10.0, sample=chase_big)
sim.pressed[5] = 0
sim.run(4.0)
check("gigante solta morre com os acertos e abre a fase 2",
      sim.var("_stage") == 2 and sim.var("_big_state") == 0
      and sim.var("_kills_small") == 0,
      "fase=%d abates=%d pontos=%d" % (sim.var("_stage"),
      sim.var("_kills_small"), sim.varu("_score")))

# ---------- cenario 7: morte mantem caixas/placar; game over
sim = start_keyboard()
quiet(sim)
clear_cols(sim)
poke_idx(sim, "_column_count", 3, 4)
sim.poke("_score", 300)
sim.run(2.5)                            # passa a invulnerabilidade

def hold_killer(s):
    if s.var("_deaths_count") == 0:
        quiet(s)
        poke_idx(s, "_column_count", 3, 4)
        poke_idx(s, "_bomb_active", 0, 1)
        poke_idx(s, "_bomb_x", 0, s.var("_player_x") + 6)
        poke_idx(s, "_bomb_y", 0, 168)
sim.run(1.0, sample=hold_killer)
sim.run(3.0)
check("bomba mata o canhao; caixas e placar ficam",
      sim.var("_deaths_count") == 1 and sim.var("_lives") == 2
      and sim.varu("_score") == 300
      and var_idx(sim, "_column_count", 3) == 4
      and sim.var("_game_state") == 1,
      "mortes=%d canhoes=%d pontos=%d" % (sim.var("_deaths_count"),
      sim.var("_lives"), sim.varu("_score")))

sim = start_keyboard()
quiet(sim)
clear_cols(sim)
sim.poke("_lives", 1)
sim.run(2.5)
sim.run(1.0, sample=hold_killer)
sim.run(3.0)
check("perder o ultimo canhao encerra a partida",
      sim.var("_lives") == 0 and sim.var("_game_state") == 2,
      "canhoes=%d estado=%d" % (sim.var("_lives"),
                                sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1.5)
check("game over volta ao titulo e recomeca com 3 canhoes",
      sim.var("_lives") == 3 and sim.var("_stage") == 1
      and sim.varu("_score") == 0,
      "canhoes=%d fase=%d pontos=%d" % (sim.var("_lives"),
      sim.var("_stage"), sim.varu("_score")))

# ---------- cenario 8: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(1.5)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3 and sim.var("_game_state") == 1)
quiet(sim)
clear_cols(sim)
sim.poke("_player_x", 57)
x0 = sim.var("_player_x")
sim.hold(1, 0x08, 0.6)                  # joystick esquerda
check("joystick esquerda move o canhao",
      sim.var("_player_x") < x0 - 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
sim.hold(1, 0x10, 0.6)                  # joystick direita
check("joystick direita move o canhao",
      sim.var("_player_x") > x0 + 10,
      "%d -> %d" % (x0, sim.var("_player_x")))
shots0 = sim.var("_shots_fired")
sim.press(1, 0x20)                      # fogo: laser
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
