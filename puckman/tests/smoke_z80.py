#!/usr/bin/env python3
"""Smoke test do binario do PUCKMAN num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (puckman, porta 0x98), fiel monocromatica RG6/HGR
256x192 (puckman-mono, porta 0x9E) e blocos SG6 64x48
(puckman-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado no
labirinto 1, movimentos O/P/I/Q comendo comida, parede que
bloqueia sem gastar energia, andar gastando energia, comida
repondo, morango que faz brilhar, comer guardiao brilhante
por 200 e 400 em cadeia, renascimento no centro, brilho que
acaba, guardiao cacando, contato que mata, energia zerada
que mata, ultima comida que limpa o labirinto e avanca para
o labirinto 2, pausa, fim de jogo, abandono com T e, em
maquina fresca, inicio pelo fogo com os quatro rumos do
joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "puckman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/puckman-sg6-screen.ppm" if SG6 else
    "/tmp/puckman-mono-screen.ppm" if MONO else
    "/tmp/puckman-screen.ppm")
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
for name in ("_game_state", "_level", "_lives",
             "_score", "_hi_score", "_px", "_py", "_pdir",
             "_want_dir", "_pprevx", "_pprevy",
             "_energy", "_food_left", "_fright_timer",
             "_chain", "_eaten_food", "_strawberries",
             "_eaten_guardians", "_deaths", "_completed",
             "_paused", "_last_death_cause", "_grace_timer",
             "_frame_no", "_maze_no", "_gx", "_gy",
             "_gdir", "_gstate", "_gprevx", "_gprevy",
             "_gtimer", "_cell",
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

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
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
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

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


def hold(sim, chars, sec):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] = 0


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def freeze(sim):
    """Para o humano (o rumo persiste, como no classico)."""
    sim.poke("_pdir", -1)
    sim.poke("_want_dir", -1)


def place(sim, x, y):
    sim.poke("_px", x)
    sim.poke("_py", y)
    sim.poke("_pprevx", x)
    sim.poke("_pprevy", y)
    freeze(sim)


def set_guardian(sim, i, x, y, state=0):
    sim.poke_idx("_gx", i, x)
    sim.poke_idx("_gy", i, y)
    sim.poke_idx("_gprevx", i, x)
    sim.poke_idx("_gprevy", i, y)
    sim.poke_idx("_gdir", i, 255)
    sim.poke_idx("_gstate", i, state)
    addr = symbols["_gtimer"] + i * 2
    sim.m.memory[addr] = 0xFF
    sim.m.memory[addr + 1] = 0xFF


def calm(sim):
    """Guardioes congelados pela tregua, energia cheia."""
    sim.poke("_grace_timer", 9999)
    sim.poke("_fright_timer", 0)
    sim.poke("_energy", 350)


def set_cell(sim, x, y, v):
    sim.poke_idx("_cell", y * 15 + x, v)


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
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado nivel 1 labirinto 1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_maze_no") == 0 and sim.var("_lives") == 3
      and sim.var("_score") == 0 and sim.var("_px") == 7
      and sim.var("_py") == 19 and sim.var("_food_left") == 159
      and sim.var("_energy") == 350
      and sim.var("_control_joystick_mode") == 0
      and all(sim.var_idx("_gstate", i) == 0 for i in range(4)),
      "food=%d" % sim.var("_food_left"))
sim.poke("_grace_timer", 9999)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
# movimentos nos quatro rumos, comendo comida
calm(sim); place(sim, 7, 19)
sim.press("P", 0.2); freeze(sim)
check("P direita come comida",
      sim.var("_px") > 7 and sim.var("_eaten_food") >= 1
      and sim.var("_score") >= 10,
      "px=%d score=%d" % (sim.var("_px"), sim.var("_score")))
calm(sim); place(sim, 7, 19)
sim.press("O", 0.2); freeze(sim)
check("O esquerda", sim.var("_px") < 7,
      "px=%d" % sim.var("_px"))
calm(sim); place(sim, 1, 18)
sim.press("I", 0.2); freeze(sim)
check("I sobe", sim.var("_py") < 18,
      "py=%d" % sim.var("_py"))
calm(sim); place(sim, 1, 17)
sim.press("Q", 0.2); freeze(sim)
check("Q desce", sim.var("_py") > 17,
      "py=%d" % sim.var("_py"))
# parede bloqueia e nao gasta energia
calm(sim); place(sim, 7, 19)
sim.press("I", 0.2); freeze(sim)
check("parede bloqueia sem gastar energia",
      sim.var("_py") == 19 and sim.var("_energy") == 350,
      "py=%d en=%d" % (sim.var("_py"), sim.var("_energy")))
# andar em casa vazia gasta energia
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 0); set_cell(sim, 9, 19, 0)
set_cell(sim, 10, 19, 0); set_cell(sim, 11, 19, 0)
sim.poke("_energy", 100)
score0 = sim.var("_score")
sim.press("P", 0.2); freeze(sim)
check("andar gasta energia",
      sim.var("_px") > 7 and sim.var("_energy") < 100
      and sim.var("_score") == score0,
      "en=%d" % sim.var("_energy"))
# comida repoe energia e vale 10
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 2); set_cell(sim, 9, 19, 0)
set_cell(sim, 10, 19, 0); set_cell(sim, 11, 19, 0)
sim.poke("_food_left", 50)
sim.poke("_energy", 100)
score0 = sim.var("_score"); eaten0 = sim.var("_eaten_food")
sim.press("P", 0.3); freeze(sim)
check("comida repoe energia e pontua",
      sim.var("_eaten_food") >= eaten0 + 1
      and sim.var("_score") >= score0 + 10
      and sim.var("_energy") >= 100,
      "en=%d score=%d" % (sim.var("_energy"), sim.var("_score")))
# morango magico: brilho, pontos e energia
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 3); set_cell(sim, 9, 19, 0)
set_cell(sim, 10, 19, 0); set_cell(sim, 11, 19, 0)
sim.poke("_energy", 100)
score0 = sim.var("_score"); straw0 = sim.var("_strawberries")
sim.press("P", 0.3); freeze(sim)
check("morango faz guardioes brilhar",
      sim.var("_strawberries") == straw0 + 1
      and sim.var("_fright_timer") > 0
      and sim.var("_score") >= score0 + 50
      and sim.var("_energy") > 100,
      "fright=%d" % sim.var("_fright_timer"))
# comer guardiao brilhante: 200, depois 400 em cadeia
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 0); set_cell(sim, 9, 19, 0)
set_cell(sim, 10, 19, 0)
set_guardian(sim, 0, 8, 19)
sim.poke("_fright_timer", 500)
sim.poke("_chain", 0)
score0 = sim.var("_score"); eg0 = sim.var("_eaten_guardians")
sim.press("P", 0.3); freeze(sim)
check("come guardiao brilhante por 200",
      sim.var("_eaten_guardians") == eg0 + 1
      and sim.var("_score") >= score0 + 200
      and sim.var_idx("_gstate", 0) == 1
      and sim.var("_chain") == 1,
      "score=%d" % sim.var("_score"))
place(sim, 7, 19)
set_cell(sim, 9, 19, 0); set_cell(sim, 10, 19, 0)
set_guardian(sim, 1, 8, 19)
sim.poke("_fright_timer", 500)
score0 = sim.var("_score")
sim.press("P", 0.3); freeze(sim)
check("segundo em cadeia vale 400",
      sim.var("_score") >= score0 + 400
      and sim.var("_chain") == 2,
      "score=%d" % sim.var("_score"))
# guardiao comido renasce no centro
addr = symbols["_gtimer"]
sim.m.memory[addr] = 2
sim.m.memory[addr + 1] = 0
sim.run(1.0)
check("guardiao renasce no centro",
      sim.var_idx("_gstate", 0) == 0
      and sim.var_idx("_gx", 0) == 7
      and sim.var_idx("_gy", 0) == 9,
      "g=(%d,%d)" % (sim.var_idx("_gx", 0),
                     sim.var_idx("_gy", 0)))
# brilho acaba e a cadeia zera
sim.poke("_fright_timer", 3)
sim.run(1.0)
check("brilho acaba", sim.var("_fright_timer") == 0
      and sim.var("_chain") == 0)
# guardiao caca (se move sem tregua)
calm(sim); place(sim, 7, 19)
set_guardian(sim, 0, 7, 11)
for i in range(1, 4):
    set_guardian(sim, i, 1, 1, state=1)
sim.poke("_grace_timer", 0)
addr = symbols["_gtimer"]
sim.m.memory[addr] = 1
sim.m.memory[addr + 1] = 0
sim.run(1.0)
check("guardiao se move cacando",
      (sim.var_idx("_gx", 0), sim.var_idx("_gy", 0)) != (7, 11),
      "g=(%d,%d)" % (sim.var_idx("_gx", 0),
                     sim.var_idx("_gy", 0)))
# contato com guardiao comum mata e reposiciona
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 0); set_cell(sim, 9, 19, 0)
set_cell(sim, 10, 19, 0)
set_guardian(sim, 0, 8, 19)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.press("P", 0.3); sim.run(3.0); wait_game(sim); freeze(sim)
check("contato mata e reposiciona",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_last_death_cause") == 1
      and sim.var("_py") == 19
      and sim.var("_energy") > 300,
      "lives=%d" % sim.var("_lives"))
# energia zerada andando mata
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 0); set_cell(sim, 9, 19, 0)
sim.poke("_energy", 1)
lives0 = sim.var("_lives")
sim.press("P", 0.3); sim.run(3.0); wait_game(sim); freeze(sim)
check("sem energia morre",
      sim.var("_lives") == lives0 - 1
      and sim.var("_last_death_cause") == 2
      and sim.var("_energy") > 300,
      "lives=%d en=%d cause=%d px=%d" % (sim.var("_lives"), sim.var("_energy"), sim.var("_last_death_cause"), sim.var("_px")))
# comer a ultima comida limpa o labirinto
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 2)
sim.poke("_food_left", 1)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.press("P", 0.3); freeze(sim); sim.run(0.5)
check("labirinto limpo anuncia",
      sim.var("_game_state") == 4
      and sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1,
      "state=%d level=%d" % (sim.var("_game_state"),
                             sim.var("_level")))
sim.run(3.0); wait_game(sim)
check("nivel 2 no labirinto 2",
      sim.var("_game_state") == 2 and sim.var("_level") == 2
      and sim.var("_maze_no") == 1
      and sim.var("_food_left") == 154,
      "food=%d" % sim.var("_food_left"))
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim); place(sim, 7, 19)
set_cell(sim, 8, 19, 0); set_cell(sim, 9, 19, 0)
sim.poke("_lives", 1)
sim.poke("_energy", 1)
sim.press("P", 0.3); sim.run(2.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca e dirige
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_food_left") == 159)
calm(sim2); place(sim2, 7, 19)
sim2.press("Y", 0.2); freeze(sim2)
check("joystick esquerda", sim2.var("_px") < 7,
      "px=%d" % sim2.var("_px"))
place(sim2, 7, 19)
sim2.press("1", 0.2); freeze(sim2)
check("joystick direita", sim2.var("_px") > 7,
      "px=%d" % sim2.var("_px"))
place(sim2, 1, 18)
sim2.press("I", 0.2); freeze(sim2)
check("joystick cima", sim2.var("_py") < 18,
      "py=%d" % sim2.var("_py"))
place(sim2, 1, 17)
sim2.press("Q", 0.2); freeze(sim2)
check("joystick baixo", sim2.var("_py") > 17,
      "py=%d" % sim2.var("_py"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
