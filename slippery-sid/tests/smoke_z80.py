#!/usr/bin/env python3
"""Smoke test do binario do SLIPPERY SID num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (slippery-sid, porta 0x98), fiel monocromatica RG6/HGR
256x192 (slippery-sid-mono, porta 0x9E) e blocos SG6 64x48
(slippery-sid-sg6, porta 0x60; renderizado aqui pelo datasheet
do MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado, rumos
Q O A P em quadrado, meia-volta recusada, maca comida com
crescimento, maca dourada, parede matando e relancando,
corpo matando, nivel subindo a cada 8 macas, pausa, fim de
jogo, abandono com T e, em maquina fresca, inicio pelo fogo
com os quatro rumos do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "slippery-sid"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/slippery-sid-sg6-screen.ppm" if SG6 else
    "/tmp/slippery-sid-mono-screen.ppm" if MONO else
    "/tmp/slippery-sid-screen.ppm")
PREVIEW = ("preview-sg6.png" if SG6 else
           "preview-mono.png" if MONO else "preview.png")
PREVIEW_TITLE = ("preview-title-sg6.png" if SG6 else
                 "preview-title-mono.png" if MONO
                 else "preview-title.png")
EXPECT_PORT = 0x60 if SG6 else 0x9E if MONO else 0x98

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"([A-Za-z_]\w*)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_level", "_lives", "_score",
             "_hi_score", "_snake_len", "_dir", "_pending_dir",
             "_head_x", "_head_y", "_food_x", "_food_y",
             "_food_type", "_eaten", "_deaths", "_paused",
             "_step_period", "_grow_pending",
             "_snake_x", "_snake_y",
             "_control_joystick_mode",
             "_ticks", "__BSS_END_head"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

COL_CHARS = ["@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
             "XYZ[\\]^_", "01234567", "89:;,-./"]
KEY_POS = {}
for col, chars in enumerate(COL_CHARS):
    for row, ch in enumerate(chars):
        KEY_POS[ch] = (row, 1 << col)
KEY_POS[" "] = KEY_POS["\\"]
KEY_POS["\n"] = KEY_POS["["]
KEY_POS["\b"] = KEY_POS["]"]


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
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value


    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def poke_byte(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

    def var_byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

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
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


def set_snake(sim, positions, direction):
    sim.poke("_snake_len", len(positions))
    for i, (x, y) in enumerate(positions):
        sim.poke_byte("_snake_x", i, x)
        sim.poke_byte("_snake_y", i, y)
    sim.poke("_head_x", positions[0][0])
    sim.poke("_head_y", positions[0][1])
    sim.poke("_dir", direction)
    sim.poke("_pending_dir", direction)
    sim.poke("_grow_pending", 0)
    sim.poke("_paused", 0)
    sim.poke("_food_x", 2)
    sim.poke("_food_y", 2)
    sim.poke("_food_type", 0)
    sim.poke("_food_timer", 0)


CENTER = [(14, 10), (13, 10), (12, 10), (11, 10), (10, 10)]

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(0.5)
check("inicio teclado", sim.var("_game_state") == 2
      and sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_score") == 0 and sim.var("_snake_len") == 5
      and sim.var("_dir") == 2
      and sim.var("_control_joystick_mode") == 0,
      "head=%d,%d" % (sim.var("_head_x"), sim.var("_head_y")))
save_images(sim, PPM, PREVIEW)
# rumos em quadrado: Q cima, O esquerda, A baixo, P direita
set_snake(sim, CENTER, 2)
sim.press("Q", 0.3)
check("Q cima", sim.var("_dir") == 1
      and sim.var("_head_y") < 10,
      "head=%d,%d" % (sim.var("_head_x"), sim.var("_head_y")))
sim.press("O", 0.3)
check("O esquerda", sim.var("_dir") == 4)
sim.press("A", 0.3)
check("A baixo", sim.var("_dir") == 3)
sim.press("P", 0.3)
check("P direita", sim.var("_dir") == 2
      and sim.var("_game_state") == 2
      and sim.var("_lives") == 3)
# meia-volta recusada
set_snake(sim, CENTER, 2)
sim.press("O", 0.3)
check("meia-volta recusada", sim.var("_dir") == 2
      and sim.var("_head_x") > 14,
      "head_x=%d" % sim.var("_head_x"))
# maca comum: pontos e crescimento
set_snake(sim, CENTER, 2)
sim.poke("_food_x", 16); sim.poke("_food_y", 10)
sim.run(1.2)
check("maca comida e cresce", sim.var("_eaten") == 1
      and sim.var("_score") == 10
      and sim.var("_snake_len") >= 6,
      "len=%d score=%d" % (sim.var("_snake_len"),
                           sim.var("_score")))
# maca dourada: 50 pontos
set_snake(sim, CENTER, 2)
sim.poke("_eaten", 4)
sim.poke("_food_x", 16); sim.poke("_food_y", 10)
sim.poke("_food_type", 1); sim.poke("_food_timer", 360)
sim.run(1.2)
check("maca dourada vale 50", sim.var("_eaten") == 5
      and sim.var("_score") == 60,
      "score=%d" % sim.var("_score"))
# parede mata e relanca
set_snake(sim, [(25, 10), (24, 10), (23, 10), (22, 10),
                (21, 10)], 2)
sim.run(3.0)
check("parede mata e relanca", sim.var("_lives") == 2
      and sim.var("_deaths") == 1
      and sim.var("_snake_len") == 5
      and sim.var("_game_state") == 2)
# proprio corpo mata
set_snake(sim, [(14, 10), (13, 10), (12, 10), (12, 11),
                (13, 11), (14, 11), (15, 11), (15, 10),
                (15, 9)], 2)
sim.run(3.0)
check("corpo mata e relanca", sim.var("_lives") == 1
      and sim.var("_deaths") == 2
      and sim.var("_snake_len") == 5,
      "lives=%d deaths=%d len=%d head=%d,%d state=%d"
      % (sim.var("_lives"), sim.var("_deaths"),
         sim.var("_snake_len"), sim.var("_head_x"),
         sim.var("_head_y"), sim.var("_game_state")))
# oitava maca sobe de nivel e acelera
set_snake(sim, CENTER, 2)
sim.poke("_eaten", 7)
sim.poke("_food_x", 16); sim.poke("_food_y", 10)
sim.run(4.0)
check("nivel sobe e acelera", sim.var("_level") == 2
      and sim.var("_game_state") == 2
      and sim.var("_step_period") == 5,
      "level=%d period=%d" % (sim.var("_level"),
                              sim.var("_step_period")))
# bloco do nivel 2 mata
sim.poke("_lives", 3)
set_snake(sim, [(5, 5), (4, 5), (3, 5), (2, 5), (1, 5)], 2)
sim.run(3.0)
check("bloco do nivel mata", sim.var("_lives") == 2
      and sim.var("_deaths") == 3,
      "lives=%d deaths=%d head=%d,%d state=%d level=%d"
      % (sim.var("_lives"), sim.var("_deaths"),
         sim.var("_head_x"), sim.var("_head_y"),
         sim.var("_game_state"), sim.var("_level")))
# pausa e retomada
set_snake(sim, CENTER, 2)
sim.press("\n"); sim.run(0.5)
hx, hy = sim.var("_head_x"), sim.var("_head_y")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_game_state") == 2
      and sim.var("_head_x") == hx
      and sim.var("_head_y") == hy)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
sim.poke("_lives", 1)
set_snake(sim, [(25, 10), (24, 10), (23, 10), (22, 10),
                (21, 10)], 2)
sim.run(2.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == sim.var("_score")
      and sim.var("_score") > 0,
      "score=%d hi=%d" % (sim.var("_score"),
                          sim.var("_hi_score")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca e dirige
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(0.5)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_snake_len") == 5)
set_snake(sim2, CENTER, 2)
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_dir") == 1
      and sim2.var("_head_y") < 10)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_dir") == 4)
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_dir") == 3)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_dir") == 2
      and sim2.var("_game_state") == 2
      and sim2.var("_lives") == 3)
set_snake(sim2, CENTER, 2)
sim2.press("Y", 0.3)
check("joystick meia-volta recusada", sim2.var("_dir") == 2
      and sim2.var("_head_x") > 14)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
