#!/usr/bin/env python3
"""Smoke test do 3D3D ZX81 (troca declarada: Black
Widow nao tem edicao ZX81 confirmada, e fliperama
da Atari; 3D 3D! 1981 DK'Tronics ZX81, labirinto
em primeira pessoa num cubo, coordenadas e mapa,
pocos entre niveis, saida no decimo nivel). Mesmo
harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
0x80 simulados, interrupt de 368 Hz, VRAM
conferida. Tres variantes: CG6 (0x98), RG6/HGR
mono (0x9E) e SG6 (0x60, renderizado aqui pois o
EMU1000 nao renderiza SG6). Roteiro digitado de
verdade na matriz, mesmo nas tres versoes: titulo,
opcao V de labirinto, ajuda, partida pelo teclado,
virar, avancar e voltar seguindo as passagens reais
lidas da RAM, bater na parede, poco sobe/desce
(posicao ajustada por poke so para encurtar),
pausa, saida pelo vizinho real da celula final,
recomeco, abandono A e, em maquina fresca,
joystick (fogo comeca e sobe o poco, Y/1 viram,
I avanca, Q volta, fogo+Q desce, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "3d3d-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/3d3d-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/3d3d-zx81-mono-screen.ppm" if MONO else
    "/tmp/3d3d-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_paused",
             "_frame_no", "_maze_no", "_pos_x", "_pos_y",
             "_pos_z", "_dir", "_steps", "_turns",
             "_bumps", "_seconds", "_final_score",
             "_hi_score", "_control_joystick_mode",
             "_walls", "_ticks", "__BSS_END_head"):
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0


def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] = 0
    sim.pressed[l2] = 0


def wait_game(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def tap(sim, ch):
    # segura mais que nas sequencias de acao: a vista
    # 3D redesenha a cada passo e a tecla precisa
    # continuar apertada ate a proxima varredura (a
    # SG6 desenha mais devagar, segura um pouco mais)
    hold(sim, ch, 1.0 if SG6 else 0.8)
    sim.run(0.5)



# direcoes: 0=N 1=L 2=S 3=O; bits de passagem N=8 L=1 S=4 O=2
DIR_BIT = [8, 1, 4, 2]
DIR_DX = [0, 1, 0, -1]
DIR_DY = [-1, 0, 1, 0]


def walls_at(sim, x, y, z):
    return sim.var_idx("_walls", z * 64 + y * 8 + x)


def cur_walls(sim):
    return walls_at(sim, sim.var("_pos_x"), sim.var("_pos_y"),
                    sim.var("_pos_z"))


def face(sim, target, right_key):
    for _ in range(4):
        if sim.var("_dir") == target:
            return True
        tap(sim, right_key)
    return sim.var("_dir") == target


def open_horiz(sim):
    w = cur_walls(sim)
    return [d for d in range(4) if w & DIR_BIT[d]]


def ensure_horiz(sim, up_key, down_tap):
    """Se a celula so liga por poco, sobe/desce ate achar
    passagem horizontal (seguindo o labirinto real)."""
    for _ in range(12):
        dirs = open_horiz(sim)
        if dirs:
            return dirs[0]
        w = cur_walls(sim)
        if w & 16:
            tap(sim, up_key)
        elif w & 32:
            down_tap(sim)
        else:
            break
    return None


def find_shaft_up(sim, z):
    for y in range(8):
        for x in range(8):
            if walls_at(sim, x, y, z) & 16:
                return x, y
    return None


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

tap(sim, "V")
check("opcao labirinto 2", sim.var("_maze_no") == 2)
for _ in range(8):
    tap(sim, "V")
check("opcao labirinto 1", sim.var("_maze_no") == 1)

tap(sim, "H")
sim.run(1.5)
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
sim.run(1.5)
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
wait_game(sim)
sim.run(1.0)
check("partida teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_pos_x") == 0 and sim.var("_pos_y") == 0
      and sim.var("_pos_z") == 0 and sim.var("_steps") == 0,
      "pos=%d,%d,%d" % (sim.var("_pos_x"), sim.var("_pos_y"),
                         sim.var("_pos_z")))

d0 = sim.var("_dir")
tap(sim, "5")
check("vira esquerda", sim.var("_dir") == (d0 + 3) % 4)
tap(sim, "8")
check("vira direita", sim.var("_dir") == d0)

# bater na parede: norte da celula inicial e sempre parede
face(sim, 0, "8")
pos0 = (sim.var("_pos_x"), sim.var("_pos_y"), sim.var("_pos_z"))
bumps0 = sim.var("_bumps")
tap(sim, "7")
check("parede barra", (sim.var("_pos_x"), sim.var("_pos_y"),
                       sim.var("_pos_z")) == pos0
      and sim.var("_bumps") > bumps0)

# avancar por uma passagem real e voltar
target = ensure_horiz(sim, "M", lambda s: tap(s, "N"))
check("passagem horizontal existe", target is not None)
face(sim, target, "8")
pos0 = (sim.var("_pos_x"), sim.var("_pos_y"), sim.var("_pos_z"))
steps0 = sim.var("_steps")
tap(sim, "7")
check("avanca", sim.var("_pos_x") == pos0[0] + DIR_DX[target]
      and sim.var("_pos_y") == pos0[1] + DIR_DY[target]
      and sim.var("_steps") > steps0,
      "pos=%d,%d,%d" % (sim.var("_pos_x"), sim.var("_pos_y"),
                         sim.var("_pos_z")))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
tap(sim, "6")
check("volta de costas",
      (sim.var("_pos_x"), sim.var("_pos_y"),
       sim.var("_pos_z")) == pos0)

# poco: poke so para encurtar ate uma celula com poco
cell = find_shaft_up(sim, 0)
check("ha poco no nivel 1", cell is not None, str(cell))
sim.poke("_pos_x", cell[0])
sim.poke("_pos_y", cell[1])
sim.poke("_pos_z", 0)
sim.run(0.6)
tap(sim, "M")
check("poco sobe M", sim.var("_pos_z") == 1,
      "nivel=%d" % (sim.var("_pos_z") + 1))
tap(sim, "N")
check("poco desce N", sim.var("_pos_z") == 0)

tap(sim, "\n")
frozen = sim.var("_frame_no")
sim.run(1.0)
check("pausa congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frozen)
tap(sim, "\n")
sim.run(0.5)
check("retoma", sim.var("_paused") == 0
      and sim.var("_frame_no") > frozen)

# saida: poke ao vizinho real da celula final (7,7,9)
won = False
if walls_at(sim, 6, 7, 9) & 1:
    sim.poke("_pos_x", 6); sim.poke("_pos_y", 7)
    sim.poke("_pos_z", 9)
    sim.run(0.6)
    face(sim, 1, "8")
    tap(sim, "7")
    won = True
elif walls_at(sim, 7, 6, 9) & 4:
    sim.poke("_pos_x", 7); sim.poke("_pos_y", 6)
    sim.poke("_pos_z", 9)
    sim.run(0.6)
    face(sim, 2, "8")
    tap(sim, "7")
    won = True
elif walls_at(sim, 7, 7, 8) & 16:
    sim.poke("_pos_x", 7); sim.poke("_pos_y", 7)
    sim.poke("_pos_z", 8)
    sim.run(0.6)
    tap(sim, "M")
    won = True
sim.run(1.0)
check("saiu do cubo", won and sim.var("_game_state") == 3
      and sim.var("_final_score") > 0
      and sim.var("_hi_score") == sim.var("_final_score"),
      "pontos=%d" % sim.var("_final_score"))

tap(sim, "M")
sim.run(1.5)
check("volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M")
wait_game(sim)
sim.run(1.0)
check("recomeco limpo", sim.var("_game_state") == 2
      and sim.var("_steps") == 0 and sim.var("_pos_z") == 0
      and sim.var("_bumps") == 0)
tap(sim, "A")
sim.run(1.5)
check("abandona com A", sim.var("_game_state") == 0)
check("reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
wait_game(sim2)
sim2.run(1.0)
check("partida joystick", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_pos_z") == 0)
d0 = sim2.var("_dir")
tap(sim2, "Y")
check("joy vira esquerda", sim2.var("_dir") == (d0 + 3) % 4)
tap(sim2, "1")
check("joy vira direita", sim2.var("_dir") == d0)
target = ensure_horiz(sim2, "9",
                      lambda s: (hold2(s, "9", "Q", 1.0 if SG6 else 0.8),
                                 s.run(0.5)))
check("joy passagem existe", target is not None)
face(sim2, target, "1")
pos0 = (sim2.var("_pos_x"), sim2.var("_pos_y"),
        sim2.var("_pos_z"))
tap(sim2, "I")
check("joy avanca I",
      sim2.var("_pos_x") == pos0[0] + DIR_DX[target]
      and sim2.var("_pos_y") == pos0[1] + DIR_DY[target])
tap(sim2, "Q")
check("joy volta Q",
      (sim2.var("_pos_x"), sim2.var("_pos_y"),
       sim2.var("_pos_z")) == pos0)
cell = find_shaft_up(sim2, 0)
sim2.poke("_pos_x", cell[0])
sim2.poke("_pos_y", cell[1])
sim2.poke("_pos_z", 0)
sim2.run(0.6)
tap(sim2, "9")
check("joy fogo sobe poco", sim2.var("_pos_z") == 1)
hold2(sim2, "9", "Q", 1.0 if SG6 else 0.8)
sim2.run(0.5)
check("joy fogo+Q desce poco", sim2.var("_pos_z") == 0)
tap(sim2, "\n")
check("joy pausa", sim2.var("_paused") == 1)
tap(sim2, "\n")
check("joy retoma", sim2.var("_paused") == 0)
tap(sim2, "A")
check("joy abandona", sim2.var("_game_state") == 0)
check("joy reg7 sem violacao",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

ok = sum(checks)
print("SMOKE TEST: %d/%d verificacoes" % (ok, len(checks)))
sys.exit(0 if ok == len(checks) else 1)
