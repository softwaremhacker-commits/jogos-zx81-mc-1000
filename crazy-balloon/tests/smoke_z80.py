#!/usr/bin/env python3
"""Smoke test do binario do CRAZY BALLOON num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (crazy-balloon, porta 0x98), fiel monocromatica RG6/HGR
256x192 (crazy-balloon-mono, porta 0x9E) e blocos SG6 64x48
(crazy-balloon-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, velocidade 1, inicio pelo
teclado parado na largada, rumos 5/8/7/6 persistentes,
pausa e retomada, resgate de 50 pontos, morte na mina,
mina intermitente acesa matando e apagada deixando passar,
pouso no nivel 9 somando o bonus e vida extra no nivel 10,
fim de jogo ao perder a ultima vida, abandono com T e, em
maquina fresca, inicio pelo fogo com rumos do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "crazy-balloon"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/crazy-balloon-sg6-screen.ppm" if SG6 else
    "/tmp/crazy-balloon-mono-screen.ppm" if MONO else
    "/tmp/crazy-balloon-screen.ppm")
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
             "_hi_score", "_bonus", "_bx", "_by", "_dir",
             "_rescued", "_deaths", "_completed", "_paused",
             "_speed_sel", "_flash_on", "_patrol_x",
             "_extra_given", "_frame_no",
             "_control_joystick_mode", "_ticks",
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


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo velocidade 2", sim.var("_game_state") == 0
      and sim.var("_speed_sel") == 2
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("1"); sim.run(0.5)
check("velocidade 1 escolhida", sim.var("_speed_sel") == 1)
sim.press("M"); sim.run(2.0)
check("inicio teclado parado na largada",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_dir") == 0 and sim.var("_bx") == 108
      and sim.var("_by") == 174
      and sim.var("_control_joystick_mode") == 0,
      "bx=%d by=%d bonus=%d" % (sim.var("_bx"), sim.var("_by"),
                                sim.var("_bonus")))
save_images(sim, PPM, PREVIEW)
x0 = sim.var("_bx")
sim.press("5", 0.3)
check("tecla 5 rumo esquerda persistente",
      sim.var("_dir") == 4 and sim.var("_bx") < x0,
      "bx %d->%d" % (x0, sim.var("_bx")))
x0 = sim.var("_bx")
sim.press("8", 0.3)
check("tecla 8 rumo direita",
      sim.var("_dir") == 2 and sim.var("_bx") > x0,
      "bx %d->%d" % (x0, sim.var("_bx")))
y0 = sim.var("_by")
sim.press("7", 0.3)
check("tecla 7 rumo cima",
      sim.var("_dir") == 1 and sim.var("_by") < y0,
      "by %d->%d" % (y0, sim.var("_by")))
y0 = sim.var("_by")
sim.press("6", 0.3)
check("tecla 6 rumo baixo",
      sim.var("_dir") == 3 and sim.var("_by") > y0,
      "by %d->%d" % (y0, sim.var("_by")))
sim.poke("_dir", 0)
sim.press("\n"); sim.run(0.5)
px, py = sim.var("_bx"), sim.var("_by")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_bx") == px and sim.var("_by") == py)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)

# resgate: ferido da celula (10,2) do labirinto 1
sim.poke("_bx", 84); sim.poke("_by", 42); sim.poke("_dir", 0)
sim.run(1.5)
check("resgate vale 50", sim.var("_rescued") == 1
      and sim.var("_score") == 50 and sim.var("_lives") == 3,
      "score=%d" % sim.var("_score"))
# morte na mina/cerca
sim.poke("_bx", 4); sim.poke("_by", 18); sim.poke("_dir", 0)
sim.run(2.5)
check("mina mata e relanca na largada",
      sim.var("_lives") == 2 and sim.var("_deaths") == 1
      and sim.var("_bx") == 108 and sim.var("_dir") == 0)
# mina intermitente acesa mata; apagada deixa passar
sim.poke("_bx", 68); sim.poke("_by", 114); sim.poke("_dir", 0)
sim.poke("_flash_on", 1); sim.poke("_frame_no", 1)
sim.run(2.5)
check("mina intermitente acesa mata",
      sim.var("_lives") == 1 and sim.var("_deaths") == 2)
sim.poke("_bx", 68); sim.poke("_by", 114); sim.poke("_dir", 0)
sim.poke("_flash_on", 0); sim.poke("_frame_no", 1)
sim.run(0.3)
check("mina intermitente apagada passa",
      sim.var("_lives") == 1 and sim.var("_game_state") == 2)
# pouso no nivel 9: bonus inteiro + vida extra no nivel 10
sim.poke("_level", 9); sim.poke("_bonus", 500)
sim.poke("_frame_no", 0)
sim.poke("_bx", 12); sim.poke("_by", 30); sim.poke("_dir", 0)
sim.run(2.5)
check("pouso soma bonus e vida extra no nivel 10",
      sim.var("_completed") == 1 and sim.var("_level") == 10
      and sim.var("_lives") == 2 and sim.var("_extra_given") == 1
      and sim.var("_score") == 550
      and sim.var("_game_state") in (2, 4),
      "score=%d lives=%d" % (sim.var("_score"), sim.var("_lives")))
sim.run(4.0)
check("nivel 10 comeca apos a mensagem",
      sim.var("_game_state") == 2 and sim.var("_level") == 10
      and sim.var("_dir") == 0 and sim.var("_bonus") > 900)
# ultima vida: fim de jogo
sim.poke("_lives", 1)
sim.poke("_bx", 4); sim.poke("_by", 18); sim.poke("_dir", 0)
sim.run(3.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == 550)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca e mira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_dir") == 0)
x0 = sim2.var("_bx")
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_dir") == 4
      and sim2.var("_bx") < x0,
      "bx %d->%d" % (x0, sim2.var("_bx")))
x0 = sim2.var("_bx")
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_dir") == 2
      and sim2.var("_bx") > x0,
      "bx %d->%d" % (x0, sim2.var("_bx")))
y0 = sim2.var("_by")
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_dir") == 1
      and sim2.var("_by") < y0,
      "by %d->%d" % (y0, sim2.var("_by")))
y0 = sim2.var("_by")
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_dir") == 3
      and sim2.var("_by") > y0,
      "by %d->%d" % (y0, sim2.var("_by")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
