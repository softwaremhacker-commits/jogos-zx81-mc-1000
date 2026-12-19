#!/usr/bin/env python3
"""Smoke test do FORTY NINER MC-1000 num emulador Z80 generico.

Carrega o binario em 0x0100, entra em 0x0200 (gaming/TLOAD),
simula AY-3-8910 (com reg7 errado de proposito: o latch de linha
so e aceito com IOA saida e a matriz so le com IOB entrada) e a
porta 0x80, dispara a IRQ de 368 Hz e confere a VRAM. Tres
variantes pelo nome: CG6 (porta 0x98), mono RG6 (0x9E) e SG6
(0x60, renderizado aqui pelo datasheet do MC6847, ja que o
EMU1000 nao renderiza SG6). Variaveis lidas pelo .map.

Matriz: Y1(0xFD) A=01 I/joy-cima=02 Q/joy-baixo=04 Y/joy-esq=08
1/joy-dir=10 9/fogo=20; Y0(0xFE) P=04; Y5(0xDF) M=02;
Y7(0x7F) O=02; Y4(0xEF) espaco=08.

Cenarios (maquina fresca, mesmo roteiro nas tres variantes):
titulo e nivel 1-5 com O/P; M comeca, desce o poco e cava;
pepita pontua; M derruba escora e desmorona; toca solta a cobra
que sobe sem pegar quem foge; rato pega o mineiro; cobra devora
rato na toca; depositar terra reabastece o monte e monte zerado
solta o gremlin, que pega o mineiro; ultima pepita abre a porta
e atravessar sobe de fase; vida extra aos 5000; game over e
recomeco; fogo comeca no joystick e move/cava.
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "forty-niner"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/forty-niner-sg6-screen.ppm" if SG6 else
    "/tmp/forty-niner-mono-screen.ppm" if MONO else "/tmp/forty-niner-screen.ppm")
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
for name in ("_player_x", "_player_y", "_level_no", "_skill_sel",
             "_score", "_lives", "_nuggets_left", "_nuggets_got",
             "_deaths_count", "_phases_cleared", "_last_death_cause",
             "_game_state", "_pile", "_soil_carried", "_rats_alive",
             "_rats_killed", "_snakes_released", "_snake_active_count",
             "_supports_knocked", "_door_open", "_gremlin_in",
             "_gremlin_x", "_gremlin_y", "_grid", "_rat_x", "_rat_y",
             "_rat_alive_arr", "_rat_timer", "_snake_x", "_snake_y",
             "_control_joystick_mode", "_frame_no", "_ticks"):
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



# tipos de celula
EARTH, TUNNEL, NUGGET, SUPPORT, PIT = 0, 1, 2, 3, 4
RUBBLE, DOOR, SURFACE, PILE, BEDROCK = 5, 6, 7, 8, 9


def tap(sim, line, mask):
    sim.pressed[line] = mask
    sim.run(0.25)
    sim.pressed[line] = 0
    sim.run(0.45)


def cell(sim, cx, cy):
    return sim.m.memory[symbols["_grid"] + cy * 16 + cx]


def find_cell(sim, t, x0=2, x1=13):
    for cy in range(1, 12):
        for cx in range(x0, x1 + 1):
            if cell(sim, cx, cy) == t:
                return cx, cy
    return None


def count_cell(sim, t):
    return sum(1 for cy in range(13) for cx in range(16)
               if cell(sim, cx, cy) == t)


def place(sim, cx, cy):
    sim.poke("_player_x", cx)
    sim.poke("_player_y", cy)


def freeze_rats(sim):
    addr = symbols["_rat_alive_arr"]
    for i in range(5):
        sim.m.memory[addr + i * 2] = 0
        sim.m.memory[addr + i * 2 + 1] = 0
    sim.poke("_rats_alive", 0)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def start_keyboard():
    sim = Sim()
    sim.run(3)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(1.5)
    return sim


def collect_nugget(sim):
    cx, cy = find_cell(sim, NUGGET)
    place(sim, cx - 1, cy)
    tap(sim, 0, 0x04)                   # P cava a pepita
    sim.run(0.5)
    return cx, cy


# ---------- cenario 1: titulo e nivel 1-5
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
check("titulo: estado 0, nivel 2, mineiro na entrada",
      sim.var("_game_state") == 0 and sim.var("_skill_sel") == 2
      and sim.var("_player_x") == 7 and sim.var("_player_y") == 0)
check("mina gerada: pepitas, tocas, escoras e ratos",
      count_cell(sim, NUGGET) == sim.var("_nuggets_left") >= 8
      and count_cell(sim, PIT) >= 1
      and count_cell(sim, SUPPORT) >= 4
      and sim.var("_rats_alive") == 2,
      "ouro=%d tocas=%d escoras=%d ratos=%d" % (
          count_cell(sim, NUGGET), count_cell(sim, PIT),
          count_cell(sim, SUPPORT), sim.var("_rats_alive")))
if SG6:
    check("tela de titulo desenhada (blocos sobre preto)",
          sim.colors()[4] > 1500 and sim.colors()[1] > 100
          and sim.colors()[3] > 50,
          str(sim.colors()))
elif MONO:
    check("tela de titulo desenhada (fundo branco, tinta preta)",
          sim.colors()[1] > 10000 and sim.colors()[0] > 5000,
          str(sim.colors()))
else:
    check("tela de titulo desenhada (azul/verde/amarelo/vermelho)",
          sim.colors()[2] > 1000 and sim.colors()[0] > 500
          and sim.colors()[1] > 100 and sim.colors()[3] > 1000,
          str(sim.colors()))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
tap(sim, 0, 0x04)                       # P: nivel +1
check("P no titulo sobe o nivel", sim.var("_skill_sel") == 3,
      str(sim.var("_skill_sel")))
tap(sim, 7, 0x02)                       # O: nivel -1
check("O no titulo desce o nivel", sim.var("_skill_sel") == 2,
      str(sim.var("_skill_sel")))

# ---------- cenario 2: M comeca, desce e cava
sim = start_keyboard()
check("M comeca no modo teclado", sim.var("_control_joystick_mode") == 0)
check("partida: 3 vidas, fase 1, jogando, monte 70",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_game_state") == 1 and sim.var("_pile") == 70)
freeze_rats(sim)
tap(sim, 1, 0x01)                       # A desce o poco
check("A desce pelo poco de entrada",
      sim.var("_player_x") == 7 and sim.var("_player_y") == 1,
      "(%d,%d)" % (sim.var("_player_x"), sim.var("_player_y")))
tap(sim, 0, 0x04)                       # P cava a terra
check("P cava terra, carrega solo e pontua",
      sim.var("_player_x") == 8 and sim.var("_soil_carried") == 2
      and sim.varu("_score") >= 5 and cell(sim, 8, 1) == TUNNEL,
      "x=%d solo=%d pontos=%d" % (sim.var("_player_x"),
      sim.var("_soil_carried"), sim.varu("_score")))
tap(sim, 7, 0x02)                       # O volta pelo tunel
check("O volta pelo tunel cavado", sim.var("_player_x") == 7)

# preview da mina
sim = start_keyboard()
freeze_rats(sim)
place(sim, 7, 3)
tap(sim, 1, 0x01)                       # desce a galeria (redesenha)
sim.run(0.5)
if SG6:
    check("tela de jogo desenhada (terra vermelha em blocos)",
          sim.colors()[4] > 900 and sim.colors()[3] > 500
          and sim.colors()[0] > 50 and sim.colors()[1] > 30,
          str(sim.colors()))
elif MONO:
    check("tela de jogo desenhada (terra preta, tunel branco)",
          sim.colors()[0] > 8000 and sim.colors()[1] > 5000,
          str(sim.colors()))
else:
    check("tela de jogo desenhada (terra vermelha, tunel azul)",
          sim.colors()[3] > 3000 and sim.colors()[2] > 1000
          and sim.colors()[0] > 300 and sim.colors()[1] > 100,
          str(sim.colors()))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: pepita pontua
sim = start_keyboard()
freeze_rats(sim)
left0 = sim.var("_nuggets_left")
collect_nugget(sim)
check("cavar a pepita recolhe e vale 100",
      sim.var("_nuggets_got") == 1
      and sim.var("_nuggets_left") == left0 - 1
      and sim.varu("_score") >= 100,
      "ouro=%d restam=%d pontos=%d" % (sim.var("_nuggets_got"),
      sim.var("_nuggets_left"), sim.varu("_score")))

# ---------- cenario 4: derrubar escora desmorona
sim = start_keyboard()
freeze_rats(sim)
cx, cy = find_cell(sim, SUPPORT)
place(sim, cx - 1, cy)
tap(sim, 0, 0x04)                       # P encara a escora
tap(sim, 5, 0x02)                       # M derruba
sim.run(0.5)
check("M derruba a escora da frente e vira entulho",
      sim.var("_supports_knocked") == 1
      and cell(sim, cx, cy) == RUBBLE
      and sim.var("_lives") == 3,
      "escoras=%d celula=%d" % (sim.var("_supports_knocked"),
                                cell(sim, cx, cy)))

# ---------- cenario 5: toca solta a cobra, que sobe
sim = start_keyboard()
freeze_rats(sim)
cx, cy = find_cell(sim, PIT)
place(sim, cx - 1, cy)
tap(sim, 0, 0x04)                       # P cava a toca
check("cavar a toca solta a cobra",
      sim.var("_snakes_released") >= 1
      and sim.var("_snake_active_count") >= 1,
      "cobras=%d" % sim.var("_snakes_released"))
tap(sim, 1, 0x01)                       # A foge para baixo
sim.run(2.5)
check("cobra sobe devorando e nao pega quem fugiu",
      sim.var("_lives") == 3
      and (sim.var("_snake_active_count") == 0
           or sim.var("_snake_y") < cy),
      "vidas=%d cobra_y=%d toca_y=%d" % (sim.var("_lives"),
      sim.var("_snake_y"), cy))

# ---------- cenario 6: rato pega o mineiro
sim = start_keyboard()
place(sim, 7, 2)
poke_arr(sim, "_rat_x", 0, 7)
poke_arr(sim, "_rat_y", 0, 2)
sim.run(3.5)
check("rato alcancando o mineiro custa uma vida",
      sim.var("_lives") == 2 and sim.var("_deaths_count") == 1
      and sim.var("_last_death_cause") == 1
      and sim.var("_player_y") == 0,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))

# ---------- cenario 7: cobra devora o rato na toca
sim = start_keyboard()
cx, cy = find_cell(sim, PIT)
poke_arr(sim, "_rat_x", 0, cx)
poke_arr(sim, "_rat_y", 0, cy)
poke_arr(sim, "_rat_timer", 0, 300)     # rato parado sobre a toca
addr = symbols["_rat_alive_arr"]
sim.m.memory[addr + 2] = 0              # so o rato 0
sim.m.memory[addr + 3] = 0
sim.run(3.0)
check("cobra solta na toca devora o rato e vale 200",
      sim.var("_rats_killed") >= 1 and sim.varu("_score") >= 200
      and sim.var("_lives") == 3,
      "ratos mortos=%d pontos=%d" % (sim.var("_rats_killed"),
                                     sim.varu("_score")))

# ---------- cenario 8: monte de terra e gremlin
sim = start_keyboard()
freeze_rats(sim)
sim.poke("_pile", 50)
sim.poke("_soil_carried", 20)
place(sim, 8, 0)
tap(sim, 7, 0x02)                       # O volta a superficie
check("voltar a superficie deposita a terra no monte",
      sim.var("_pile") == 70 and sim.var("_soil_carried") == 0,
      "monte=%d solo=%d" % (sim.var("_pile"),
                            sim.var("_soil_carried")))
sim.poke("_pile", 1)
sim.run(2.5)
check("monte zerado deixa o gremlin entrar",
      sim.var("_gremlin_in") == 1 and sim.var("_pile") == 0,
      "gremlin=%d monte=%d" % (sim.var("_gremlin_in"),
                               sim.var("_pile")))
sim.poke("_gremlin_x", sim.var("_player_x"))
sim.poke("_gremlin_y", sim.var("_player_y"))
sim.run(3.5)
check("gremlin alcancando o mineiro custa uma vida",
      sim.var("_lives") == 2 and sim.var("_last_death_cause") == 3,
      "vidas=%d causa=%d" % (sim.var("_lives"),
                             sim.var("_last_death_cause")))

# ---------- cenario 9: ultima pepita abre a porta, sobe de fase
sim = start_keyboard()
freeze_rats(sim)
sim.poke("_nuggets_left", 1)
collect_nugget(sim)
check("ultima pepita faz a porta aparecer",
      sim.var("_door_open") == 1 and cell(sim, 2, 0) == DOOR)
place(sim, 3, 0)
tap(sim, 7, 0x02)                       # O atravessa a porta
sim.run(3.5)
check("atravessar a porta sobe de fase com bonus",
      sim.var("_phases_cleared") == 1 and sim.var("_level_no") == 2
      and sim.var("_nuggets_left") >= 8
      and sim.varu("_score") >= 600,
      "fases=%d nivel=%d pontos=%d" % (sim.var("_phases_cleared"),
      sim.var("_level_no"), sim.varu("_score")))

# ---------- cenario 10: vida extra aos 5000
sim = start_keyboard()
freeze_rats(sim)
sim.poke("_score", 4950)
collect_nugget(sim)
check("vida extra ao cruzar 5000 pontos",
      sim.var("_lives") == 4 and sim.varu("_score") >= 5050,
      "vidas=%d pontos=%d" % (sim.var("_lives"),
                              sim.varu("_score")))

# ---------- cenario 11: game over e recomeco
sim = start_keyboard()
sim.poke("_lives", 1)
place(sim, 7, 2)
poke_arr(sim, "_rat_x", 0, 7)
poke_arr(sim, "_rat_y", 0, 2)
sim.run(3.5)
check("perder a ultima vida encerra a partida",
      sim.var("_lives") == 0 and sim.var("_game_state") == 2,
      "vidas=%d estado=%d" % (sim.var("_lives"),
                              sim.var("_game_state")))
sim.press(5, 0x02)                      # fogo volta ao titulo
sim.run(2)
sim.press(5, 0x02)                      # M comeca de novo
sim.run(1)
check("game over volta ao titulo e recomeca com 3 vidas",
      sim.var("_lives") == 3 and sim.var("_level_no") == 1
      and sim.var("_player_y") == 0,
      "vidas=%d fase=%d" % (sim.var("_lives"), sim.var("_level_no")))

# ---------- cenario 12: fogo comeca no modo joystick
sim = Sim()
sim.run(3)
sim.press(1, 0x20)                      # fogo do joystick
sim.run(1.0)
check("fogo comeca no modo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_lives") == 3 and sim.var("_player_y") == 0)
freeze_rats(sim)
tap(sim, 1, 0x04)                       # joystick baixo
check("joystick baixo desce o poco", sim.var("_player_y") == 1,
      "y=%d" % sim.var("_player_y"))
tap(sim, 1, 0x10)                       # joystick direita cava
check("joystick direita cava a terra",
      sim.var("_player_x") == 8 and sim.var("_soil_carried") == 2,
      "x=%d solo=%d" % (sim.var("_player_x"),
                        sim.var("_soil_carried")))
tap(sim, 1, 0x08)                       # joystick esquerda volta
tap(sim, 1, 0x20)                       # fogo sem escora a frente
check("joystick esquerda volta e fogo sem escora nao derruba",
      sim.var("_player_x") == 7
      and sim.var("_supports_knocked") == 0)

print()
if all(checks):
    print("SMOKE TEST: %d/%d OK (%s)" % (len(checks), len(checks),
          "SG6" if SG6 else "mono RG6" if MONO else "CG6"))
else:
    print("SMOKE TEST: FALHOU (%d de %d)" % (
        len(checks) - sum(checks), len(checks)))
    sys.exit(1)
