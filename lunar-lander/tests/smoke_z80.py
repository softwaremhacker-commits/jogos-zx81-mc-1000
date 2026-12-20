#!/usr/bin/env python3
"""Smoke test do binario do LUNAR LANDER num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (lunar-lander, porta 0x98), fiel monocromatica RG6/HGR
256x192 (lunar-lander-mono, porta 0x9E) e blocos SG6 64x48
(lunar-lander-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado,
gravidade, propulsor M/Q, laterais O/P, pausa, pouso
bem-sucedido na plataforma, nivel 2, acidente por toque
rapido, relancamento, tanque vazio, acidente fora da
base com a ultima vida, fim de jogo, abandono com T e,
em maquina fresca, joystick (fogo comeca e e propulsor,
esquerda/direita/cima e pouso).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "lunar-lander"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/lunar-lander-sg6-screen.ppm" if SG6 else
    "/tmp/lunar-lander-mono-screen.ppm" if MONO else
    "/tmp/lunar-lander-screen.ppm")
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
             "_hi_score", "_fuel", "_vx", "_vy", "_wind",
             "_thrust_on", "_ship_x", "_ship_y",
             "_ship_x32", "_ship_y32", "_pad_x", "_pad_w",
             "_pad_y", "_landed", "_crashed", "_landings",
             "_crashes", "_paused", "_frame_no",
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


def place(sim, x, y, vx, vy):
    sim.poke("_ship_x32", x * 32)
    sim.poke("_ship_y32", y * 32)
    sim.poke("_ship_x", x)
    sim.poke("_ship_y", y)
    sim.poke("_vx", vx)
    sim.poke("_vy", vy)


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
sim.press("M"); sim.run(1.0)
check("inicio teclado nivel1 combustivel900",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and 880 < sim.var("_fuel") <= 900 and sim.var("_pad_w") == 24
      and sim.var("_control_joystick_mode") == 0,
      "fuel=%d pad_x=%d pad_y=%d" % (sim.var("_fuel"),
                                     sim.var("_pad_x"),
                                     sim.var("_pad_y")))
for _ in range(40):
    if sim.var("_frame_no") & 7 == 3:
        break
    sim.run(0.05)
save_images(sim, PPM, PREVIEW)
# gravidade acelera a queda
place(sim, 58, 34, 0, 0)
sim.run(0.5)
check("gravidade aumenta vy", sim.var("_vy") > 3,
      "vy=%d" % sim.var("_vy"))
# propulsor principal freia e gasta combustivel
place(sim, 58, 60, 0, 40)
fuel0 = sim.var("_fuel")
line, mask = KEY_POS["M"]
sim.pressed[line] = mask
sim.run(0.5)
thrust_seen = sim.var("_thrust_on")
sim.pressed[line] = 0
check("M propulsor freia e gasta", thrust_seen == 1
      and sim.var("_vy") < 40 and sim.var("_fuel") < fuel0,
      "vy=%d fuel=%d" % (sim.var("_vy"), sim.var("_fuel")))
# laterais O e P
place(sim, 58, 40, 0, 0)
hold(sim, "O", 0.6)
check("O empurra para esquerda", sim.var("_vx") < -3,
      "vx=%d" % sim.var("_vx"))
place(sim, 58, 40, 0, 0)
hold(sim, "P", 0.6)
check("P empurra para direita", sim.var("_vx") >= 3,
      "vx=%d" % sim.var("_vx"))
# Q tambem e propulsor no teclado
place(sim, 58, 60, 0, 40)
hold(sim, "Q", 0.4)
check("Q propulsor no teclado", sim.var("_vy") < 40,
      "vy=%d" % sim.var("_vy"))
# pausa congela e retoma
sim.press("\n"); sim.run(0.5)
y0 = sim.var("_ship_y32")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_ship_y32") == y0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# pouso bem-sucedido sobre a plataforma, devagar
pad_x, pad_y = sim.var("_pad_x"), sim.var("_pad_y")
sim.poke("_fuel", 500)
place(sim, pad_x + 6, pad_y - 18, 0, 8)
sim.run(2.0)
check("pouso bem-sucedido pontua", sim.var("_landed") == 1
      and sim.var("_landings") == 1 and sim.var("_score") > 0
      and sim.var("_game_state") in (2, 4),
      "score=%d state=%d" % (sim.var("_score"),
                             sim.var("_game_state")))
sim.run(5.0)
check("nivel 2 plataforma menor", sim.var("_game_state") == 2
      and sim.var("_level") == 2 and sim.var("_pad_w") == 16
      and sim.var("_fuel") == 860 and sim.var("_lives") == 3,
      "fuel=%d" % sim.var("_fuel"))
# acidente: rapido demais sobre a plataforma
pad_x, pad_y = sim.var("_pad_x"), sim.var("_pad_y")
place(sim, pad_x + 2, pad_y - 30, 0, 85)
sim.run(2.0)
check("toque rapido e acidente", sim.var("_crashed") == 1
      and sim.var("_crashes") == 1 and sim.var("_lives") == 2,
      "lives=%d" % sim.var("_lives"))
sim.run(5.0)
check("relanca no mesmo nivel", sim.var("_game_state") == 2
      and sim.var("_level") == 2 and sim.var("_lives") == 2)
# sem combustivel o propulsor nao liga
place(sim, 58, 40, 0, 0)
sim.poke("_fuel", 0)
line, mask = KEY_POS["M"]
sim.pressed[line] = mask
sim.run(0.4)
thrust_empty = sim.var("_thrust_on")
sim.pressed[line] = 0
check("sem combustivel sem propulsor", thrust_empty == 0
      and sim.var("_fuel") == 0 and sim.var("_vy") > 0)
# acidente fora da plataforma com a ultima vida: fim de jogo
sim.poke("_lives", 1)
pad_x = sim.var("_pad_x")
off_x = 100 if pad_x < 64 else 8
place(sim, off_x, 130, 0, 85)
sim.run(2.0)
check("acidente fora da base perde vida",
      sim.var("_crashes") == 2 and sim.var("_lives") == 0)
sim.run(5.0)
check("fim de jogo com recorde", sim.var("_game_state") == 3
      and sim.var("_hi_score") == sim.var("_score")
      and sim.var("_score") > 0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca e pilota
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and 880 < sim2.var("_fuel") <= 900)
place(sim2, 58, 60, 0, 40)
fuel0 = sim2.var("_fuel")
line, mask = KEY_POS["9"]
sim2.pressed[line] = mask
sim2.run(0.5)
thrust_joy = sim2.var("_thrust_on")
sim2.pressed[line] = 0
check("fogo e propulsor", thrust_joy == 1
      and sim2.var("_vy") < 40 and sim2.var("_fuel") < fuel0)
place(sim2, 58, 40, 0, 0)
hold(sim2, "Y", 0.6)
check("joystick esquerda", sim2.var("_vx") < -3,
      "vx=%d" % sim2.var("_vx"))
place(sim2, 58, 40, 0, 0)
hold(sim2, "1", 0.6)
check("joystick direita", sim2.var("_vx") > 3,
      "vx=%d" % sim2.var("_vx"))
place(sim2, 58, 60, 0, 40)
hold(sim2, "I", 0.4)
check("joystick cima propulsor", sim2.var("_vy") < 40,
      "vy=%d" % sim2.var("_vy"))
# pouso pelo joystick tambem vale
pad_x, pad_y = sim2.var("_pad_x"), sim2.var("_pad_y")
place(sim2, pad_x + 6, pad_y - 18, 0, 8)
sim2.run(2.0)
check("pouso no modo joystick", sim2.var("_landed") == 1
      and sim2.var("_landings") == 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
