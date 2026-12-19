#!/usr/bin/env python3
"""Smoke test do QS INVADERS MC-1000 num emulador Z80 generico.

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

Cenarios (mesmo roteiro nas tres variantes): titulo e nivel
1-3 com O/P e trava nas pontas; M comeca no teclado, O/P movem,
M atira e desgasta o escudo do meio; tiro posicionado abate
invasor da fileira de baixo por 10 pontos; formacao marcha,
desce e inverte na borda; disco misterioso aparece e e abatido
por 50-300; bomba acerta o canhao; limpar a onda 5 da o canhao
bonus na onda 6; invasao na linha do canhao encerra o jogo;
recomeco limpo; maquina fresca comecando pelo fogo do joystick,
movendo e atirando.
"""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "qs-invaders"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/qs-invaders-sg6-screen.ppm" if SG6 else
    "/tmp/qs-invaders-mono-screen.ppm" if MONO else "/tmp/qs-invaders-screen.ppm")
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
for name in ("_game_state", "_player_x", "_score", "_lives",
             "_wave", "_skill_sel", "_aliens_alive", "_kills",
             "_shots_fired", "_form_x", "_form_y", "_form_dir",
             "_form_timer", "_shot_on", "_shot_x", "_shot_y",
             "_saucer_on", "_saucer_x", "_saucer_hits",
             "_saucer_timer", "_shield_hp", "_deaths",
             "_bonus_awarded", "_bomb_on", "_bomb_x", "_bomb_y",
             "_bomb_timer", "_alien_alive",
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



# ---------- cenario ----------
sim = Sim()
sim.run(4.5)   # desenho do titulo (91 invasores)
check("titulo", sim.var("_game_state") == 0, sim.var("_game_state"))
check("modo de video", sim.video_mode == (0x60 if SG6 else
      0x9E if MONO else 0x98), hex(sim.video_mode or 0))
check("nivel inicial 2", sim.var("_skill_sel") == 2)
check("formacao 7x13 no titulo", sim.var("_aliens_alive") == 91,
      sim.var("_aliens_alive"))
cols = sim.colors()
check("titulo desenhado", sum(1 for c in cols if c > 50) >= 2, cols)
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)

# nivel 1-3 com O/P, com trava nas pontas
sim.press(0, 0x04)                      # P
check("P sobe nivel p/ 3", sim.var("_skill_sel") == 3)
sim.press(0, 0x04)
check("nivel trava em 3", sim.var("_skill_sel") == 3)
sim.press(7, 0x02)                      # O
sim.press(7, 0x02)
check("O desce nivel p/ 1", sim.var("_skill_sel") == 1)
sim.press(7, 0x02)
check("nivel trava em 1", sim.var("_skill_sel") == 1)
sim.press(0, 0x04)
check("nivel de volta a 2", sim.var("_skill_sel") == 2)


def stabilize(s):
    s.poke("_form_timer", 999)
    s.poke("_bomb_timer", 9999)
    s.poke("_saucer_timer", 9999)


# comeca pelo teclado (M)
sim.press(5, 0x02)                      # M
sim.run(3.4)                            # desenho inicial + banner
stabilize(sim)
check("jogando apos M", sim.var("_game_state") == 1)
check("modo teclado", sim.var("_control_joystick_mode") == 0)
check("3 canhoes, onda 1", sim.var("_lives") == 3 and
      sim.var("_wave") == 1)
check("91 invasores", sim.var("_aliens_alive") == 91)
check("3 escudos inteiros (138 celulas)",
      sim.var("_shield_hp") == 138, sim.var("_shield_hp"))
# espera um quadro completo (canhao visivel) p/ o preview
for _ in range(240):
    if SG6:
        strip = sum(1 for ey in range(41, 46) for ex in range(64)
                    if sim.pixel(ex, ey) != 4)
    elif MONO:
        strip = sum(1 for y in range(165, 184) for x in range(256)
                    if sim.pixel(x, y) == 0)
    else:
        strip = sum(1 for y in range(165, 184) for x in range(128)
                    if sim.pixel(x, y) != 2)
    if SG6:
        form = sum(1 for ey in range(7, 23) for ex in range(64)
                   if sim.pixel(ex, ey) != 4)
        banner = sum(1 for ey in range(24, 30) for ex in range(64)
                     if sim.pixel(ex, ey) != 4)
        if strip > 8 and form > 500 and banner < 60:
            break
    elif strip > 30:
        break
    sim.run(0.11)
stabilize(sim)
save_images(sim, PPM, PREVIEW)

x0 = sim.var("_player_x")
sim.hold(0, 0x04, 0.5)                  # P direita
check("P move p/ direita", sim.var("_player_x") > x0,
      (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
sim.hold(7, 0x02, 0.5)                  # O esquerda
check("O move p/ esquerda", sim.var("_player_x") < x1,
      (x1, sim.var("_player_x")))
stabilize(sim)

# fogo pelo teclado: um tiro por vez, desgasta o escudo do meio
sim.poke("_player_x", 58)               # sob o escudo do meio
hp0 = sim.var("_shield_hp")
sim.hold(5, 0x02, 0.25)                 # M atira
check("M atira", sim.var("_shots_fired") >= 1, sim.var("_shots_fired"))
sim.run(0.8)
stabilize(sim)
check("tiro desgasta escudo", sim.var("_shield_hp") < hp0,
      (hp0, sim.var("_shield_hp")))

# abate: tiro posicionado sob a fileira de baixo
k0, s0 = sim.var("_kills"), sim.varu("_score")
sim.poke("_shot_on", 1)
sim.poke("_shot_x", sim.var("_form_x") + 2)
sim.poke("_shot_y", sim.var("_form_y") + 6 * 9 + 8)
sim.run(0.4)
stabilize(sim)
check("tiro abate invasor (10 pts)", sim.var("_kills") == k0 + 1 and
      sim.varu("_score") == s0 + 10,
      (sim.var("_kills"), sim.varu("_score") - s0))
check("90 invasores restantes", sim.var("_aliens_alive") == 90)

# marcha e descida na borda
fx = sim.var("_form_x")
sim.poke("_form_timer", 1)
sim.run(1.6)
check("formacao marcha", sim.var("_form_x") != fx,
      (fx, sim.var("_form_x")))
fy = sim.var("_form_y")
sim.poke("_form_x", 12)
sim.poke("_form_dir", 1)
sim.poke("_form_timer", 1)
sim.run(1.6)
check("borda: desce e inverte", sim.var("_form_dir") == -1 and
      sim.var("_form_y") == fy + 5,
      (sim.var("_form_dir"), fy, sim.var("_form_y")))
sim.poke("_form_x", 7)
sim.poke("_form_y", 28)
sim.poke("_form_dir", 1)
stabilize(sim)
sim.run(0.2)

# disco misterioso
s0 = sim.varu("_score")
sim.poke("_saucer_timer", 1)
sim.run(0.3)
check("disco aparece", sim.var("_saucer_on") == 1)
sim.poke("_saucer_x", 60)
sim.poke("_shot_on", 1)
sim.poke("_shot_x", 66)
sim.poke("_shot_y", 26)
sim.run(0.4)
stabilize(sim)
check("disco abatido, pontos misteriosos",
      sim.var("_saucer_hits") == 1 and
      50 <= sim.varu("_score") - s0 <= 300,
      sim.varu("_score") - s0)

# bomba dos invasores acerta o canhao
sim.poke("_invuln_frames", 0) if "_invuln_frames" in symbols else None
addr = symbols["_bomb_on"]
sim.m.memory[addr] = 1
sim.poke("_bomb_x", sim.var("_player_x") + 5)
sim.poke("_bomb_y", 164)
sim.run(1.6)                            # queda + explosao
stabilize(sim)
check("bomba custa um canhao", sim.var("_lives") == 2 and
      sim.var("_deaths") == 1, (sim.var("_lives"), sim.var("_deaths")))

# cinco conjuntos: onda 5 limpa -> canhao bonus na onda 6
sim.poke("_wave", 5)
base = symbols["_alien_alive"]
for i in range(91):
    sim.m.memory[base + i] = 0
sim.run(1.8)                            # transicao + banner
stabilize(sim)
check("onda 6 apos limpar a 5", sim.var("_wave") == 6, sim.var("_wave"))
check("canhao bonus apos 5 conjuntos", sim.var("_lives") == 3 and
      sim.var("_bonus_awarded") == 1, sim.var("_lives"))
check("formacao nova de 91", sim.var("_aliens_alive") == 91)

# invasao alcanca a linha do canhao: fim de jogo
sim.poke("_form_y", 120)
sim.run(1.8)
check("invasao vence: fim de jogo", sim.var("_game_state") == 2 and
      sim.var("_lives") == 0, sim.var("_game_state"))
sim.run(1.6)                            # desenho do fim de jogo
sim.press(5, 0x02)                      # M volta ao titulo
sim.run(6.5)                            # desenho do titulo
check("fogo volta ao titulo", sim.var("_game_state") == 0)
sim.press(5, 0x02)                      # M recomeca
sim.run(1.4)
stabilize(sim)
check("recomeco limpo", sim.var("_game_state") == 1 and
      sim.var("_lives") == 3 and sim.var("_wave") == 1 and
      sim.varu("_score") == 0,
      (sim.var("_game_state"), sim.var("_lives"),
       sim.var("_wave"), sim.varu("_score")))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, sim.direction_violations)
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      sim.reg7_writes)

# ---------- joystick (maquina fresca) ----------
joy = Sim()
joy.run(4.5)
joy.press(1, 0x20)                      # fogo do joystick
joy.run(1.4)
stabilize(joy)
check("fogo comeca no joystick", joy.var("_game_state") == 1 and
      joy.var("_control_joystick_mode") == 1)
x0 = joy.var("_player_x")
joy.hold(1, 0x08, 0.5)                  # esquerda
check("joystick esquerda", joy.var("_player_x") < x0,
      (x0, joy.var("_player_x")))
x1 = joy.var("_player_x")
joy.hold(1, 0x10, 0.5)                  # direita
check("joystick direita", joy.var("_player_x") > x1,
      (x1, joy.var("_player_x")))
stabilize(joy)
joy.hold(1, 0x20, 0.25)                 # fogo
check("fogo do joystick atira", joy.var("_shots_fired") >= 1,
      joy.var("_shots_fired"))

print()
ok = sum(1 for c in checks if c)
print("SMOKE TEST: %d/%d verificacoes" % (ok, len(checks)))
sys.exit(0 if ok == len(checks) else 1)
