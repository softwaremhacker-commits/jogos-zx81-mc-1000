#!/usr/bin/env python3
"""Smoke test do binario do GREEDY GULCH num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (porta 0x98), fiel monocromatica RG6/HGR 256x192
(-mono, porta 0x9E) e blocos SG6 64x48 (-sg6, porta 0x60;
renderizado aqui pelo datasheet do MC6847, pois o EMU1000
nao renderiza SG6). Variaveis lidas pelos enderecos do .map.
A simulacao do AY impoe a direcao do registrador 7 (comeca
errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, inicio pelo teclado, parede,
salto do barranco sem mapa/agua, os 10 objetos da cidade
(lamparina acende com oleo+fosforos), bomba tres vezes
enche a garrafa, salto, deserto, fonte, porta da mina
com chapeu e luz, cascavel atirada, teto escorado com
varas+machado, pepita, volta a rua principal com 100
pontos, sede no deserto sem agua, morte pela cascavel
sem revolver, pausa, abandono e, em maquina fresca,
inicio e movimento nas quatro direcoes pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "greedy-gulch"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/greedy-gulch-sg6-screen.ppm" if SG6 else
    "/tmp/greedy-gulch-mono-screen.ppm" if MONO else
    "/tmp/greedy-gulch-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score", "_hp",
             "_pos_x", "_pos_y", "_items_found", "_pump_count",
             "_has_axe", "_has_map", "_has_bottle",
             "_has_nugget", "_has_lamp", "_lamp_lit",
             "_bottle_full", "_snake_dead", "_roof_propped",
             "_thirst", "_won", "_deaths", "_completed",
             "_paused", "_frame_no", "_moves", "_map_tiles",
             "_item_taken", "_control_joystick_mode", "_ticks",
             "__BSS_END_head"):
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

    def press(self, ch, sec=1.2):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=1.2):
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


def place(sim, x, y):
    sim.poke("_pos_x", x)
    sim.poke("_pos_y", y)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.9)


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
sim.press("H"); sim.run(0.9)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(0.9)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado na rua principal",
      sim.var("_game_state") == 2 and sim.var("_hp") == 100
      and sim.var("_pos_x") == 1 and sim.var("_pos_y") == 5
      and sim.var("_control_joystick_mode") == 0)
sim.run(0.9)
save_images(sim, PPM, PREVIEW)
# parede bloqueia a oeste da rua principal
sim.press("O", 1.0); sim.run(0.9)
check("parede bloqueia", sim.var("_pos_x") == 1)
# salto do barranco sem mapa/agua: da bomba (7,5) para leste
place(sim, 7, 5)
sim.press("P", 1.0); sim.run(0.9)
check("salto sem mapa e agua bloqueado", sim.var("_pos_x") == 7)
# recolhe os 10 objetos andando sobre cada um (teleporte de
# teste para a casa vizinha e passo real na matriz)
objetos = [((1, 2), "I"), ((6, 2), "I"), ((4, 3), "I"),
           ((5, 3), "I"), ((1, 7), "Q"), ((2, 7), "Q"),
           ((5, 6), "Q"), ((6, 6), "Q"), ((6, 7), "Q"),
           ((2, 8), "Q")]
for (x, y), key in objetos:
    place(sim, x, y)
    sim.press(key, 1.0); sim.run(0.9)
check("dez objetos recolhidos",
      sim.var("_items_found") == 10 and sim.var("_score") == 50
      and sim.var("_has_map") == 1 and sim.var("_has_bottle") == 1
      and sim.var("_has_axe") == 1, "pts=%d" % sim.var("_score"))
check("lamparina acesa com oleo e fosforos",
      sim.var("_lamp_lit") == 1)
# bomba: entra na casa (1a vez) e bombeia com M mais duas
place(sim, 6, 5)
sim.press("P", 1.0); sim.run(0.9)
check("bomba primeira vez", sim.var("_pump_count") == 1
      and sim.var("_bottle_full") == 0)
sim.press("M", 1.0); sim.run(0.9)
sim.press("M", 1.0); sim.run(0.9)
check("bomba tres vezes enche a garrafa",
      sim.var("_bottle_full") == 1)
# salto, deserto, fonte e porta da mina andando de verdade
for _ in range(6):
    sim.press("P", 1.0); sim.run(0.9)
check("atravessa barranco e deserto ate a mina",
      sim.var("_pos_x") == 13 and sim.var("_pos_y") == 5,
      "x=%d" % sim.var("_pos_x"))
sim.press("P", 1.0); sim.run(0.9)
check("entra na mina de chapeu e luz", sim.var("_pos_x") == 14)
# cascavel atirada, teto escorado, pepita
place(sim, 14, 4)
sim.press("I", 1.0); sim.run(0.9)
check("cascavel atirada", sim.var("_snake_dead") == 1
      and sim.var("_hp") == 100)
sim.press("I", 1.0); sim.run(0.9)
check("teto escorado com varas e machado",
      sim.var("_roof_propped") == 1 and sim.var("_pos_y") == 2)
sim.press("I", 1.0); sim.run(0.9)
check("pega a pepita", sim.var("_has_nugget") == 1
      and sim.var("_score") == 80)
# volta andando: mina, fonte, deserto, salto, rua principal
for _ in range(4):
    sim.press("Q", 1.0); sim.run(0.9)
comp0 = sim.var("_completed")
for _ in range(13):
    if sim.var("_game_state") != 2:
        break
    sim.press("O", 1.0); sim.run(0.9)
check("volta com a pepita vence com 100",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_score") == 100
      and sim.var("_completed") == comp0 + 1,
      "pts=%d x=%d" % (sim.var("_score"), sim.var("_pos_x")))
sim.press("M"); sim.run(0.9)
check("volta ao titulo", sim.var("_game_state") == 0)
# sede no deserto sem agua e morte pela cascavel sem revolver
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.poke("_thirst", 5)
place(sim, 8, 5)
sim.press("P", 1.0); sim.run(0.9)
check("sede no deserto sem agua fere -20",
      sim.var("_hp") == 80, "vida=%d" % sim.var("_hp"))
sim.poke("_hp", 20)
place(sim, 14, 4)
deaths0 = sim.var("_deaths")
sim.press("I", 1.0); sim.run(1.2)
check("cascavel mata sem revolver", sim.var("_game_state") == 3
      and sim.var("_won") == 0
      and sim.var("_deaths") == deaths0 + 1)
sim.press("M"); sim.run(0.9)
# pausa e abandono
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(0.9)
check("abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca e move nas 4 direcoes
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_pos_x") == 1)
place(sim2, 2, 5)
sim2.press("1", 0.5); sim2.run(1.0)
check("joystick direita", sim2.var("_pos_x") == 3,
      "x=%d" % sim2.var("_pos_x"))
sim2.press("Y", 0.5); sim2.run(1.0)
check("joystick esquerda", sim2.var("_pos_x") == 2)
sim2.press("I", 0.5); sim2.run(1.0)
check("joystick norte", sim2.var("_pos_y") == 4,
      "y=%d" % sim2.var("_pos_y"))
sim2.press("Q", 0.5); sim2.run(1.0)
check("joystick sul", sim2.var("_pos_y") == 5)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
