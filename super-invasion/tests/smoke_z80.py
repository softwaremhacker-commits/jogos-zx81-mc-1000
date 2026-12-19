#!/usr/bin/env python3
"""Smoke test do binario do SUPER INVASION num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(super-invasion, porta 0x98), fiel monocromatica RG6/HGR
256x192 (super-invasion-mono, porta 0x9E) e blocos SG6 64x48
elementos (super-invasion-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro: titulo, nivel 2 pelas teclas, ajuda, inicio pelo M,
nave em O/P/5/8, tiro, abate valendo pontos da fileira,
marcha descendo na borda, laser inimigo atingindo a nave,
onda seguinte ao limpar, pouso encerrando, reinicio
automatico ao titulo e joystick (fogo, lados, fogo atira).
Encontros exatos por poke.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "super-invasion"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/super-invasion-sg6-screen.ppm" if SG6 else
    "/tmp/super-invasion-mono-screen.ppm" if MONO else
    "/tmp/super-invasion-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score", "_lives",
             "_level", "_wave", "_shots", "_kills",
             "_player_x", "_inv_alive", "_inv_x", "_inv_y",
             "_inv_dir", "_inv_timer", "_inv_state",
             "_bullet_active", "_fire_timer", "_eb_state", "_eb_x", "_eb_y",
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

    def press(self, ch, sec=0.20):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.15)


def hold_raw(sim, line, mask, sec):
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.15)


def only_invader(sim, idx):
    for i in range(20):
        sim.poke_idx("_inv_state", i, 1 if i == idx else 0)
    sim.poke("_inv_alive", 1)
    sim.poke("_inv_timer", 10000)
    sim.poke("_fire_timer", 10000)
    for i in range(3):
        sim.poke_idx("_eb_state", i, 0)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("2")
sim.run(1.0)
check("tecla 2 escolhe nivel 2", sim.var("_level") == 2
      and sim.var("_game_state") == 0)
sim.press("H")
sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(2.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# inicio pelo M (teclado), nivel 2 mantido
sim.press("M")
sim.run(2.0)
check("inicio pelo M", sim.var("_game_state") == 1
      and sim.var("_level") == 2 and sim.var("_wave") == 1
      and sim.var("_lives") == 3 and sim.var("_inv_alive") == 20
      and sim.var("_control_joystick_mode") == 0)
save_images(sim, PPM, PREVIEW)
sim.poke("_fire_timer", 10000)          # sem revide no roteiro
for i in range(3):
    sim.poke_idx("_eb_state", i, 0)

# nave em O/P e nas setas 5/8 do ZX81
x0 = sim.var("_player_x")
hold(sim, "O", 0.8)
check("O move a esquerda", sim.var("_player_x") < x0 - 10,
      "x=%d" % sim.var("_player_x"))
hold(sim, "P", 0.8)
check("P move a direita", sim.var("_player_x") > x0 - 12,
      "x=%d" % sim.var("_player_x"))
x1 = sim.var("_player_x")
hold(sim, "5", 0.8)
check("5 move a esquerda", sim.var("_player_x") < x1 - 8)
x2 = sim.var("_player_x")
hold(sim, "8", 0.8)
check("8 move a direita", sim.var("_player_x") > x2 + 8)

# tiro: um laser por vez, conta o disparo
shots0 = sim.var("_shots")
sim.press("M", sec=0.5)
check("M atira", sim.var("_shots") == shots0 + 1,
      "tiros=%d" % sim.var("_shots"))
sim.run(4.0)                            # retoma se foi atingido
sim.poke("_lives", 3)
sim.poke("_fire_timer", 10000)

# abate: so o invasor da fileira de cima (30 pts), alinhado
only_invader(sim, 2)                    # fileira 0, coluna 2
sim.poke("_inv_x", 18)
sim.poke("_inv_y", 40)
sim.poke("_player_x", 18 + 2 * 16 + 1)  # laser sob o invasor
sim.run(0.5)
score0 = sim.var("_score")
sim.press("M", sec=0.5)
sim.run(4.0)
check("abate fileira de cima vale 30",
      sim.var("_score") == score0 + 30
      and sim.var("_kills") >= 1,
      "pontos=%d" % sim.var("_score"))
check("placar espelhado", sim.m.memory[0x0123] == sim.var("_score") // 10,
      str(sim.m.memory[0x0123]))
# limpar a formacao traz a onda seguinte (pausa/mensagem)
sim.run(3.0)
check("onda 2 apos limpar", sim.var("_wave") == 2
      and sim.var("_game_state") == 1
      and sim.var("_inv_alive") == 20,
      "onda=%d vivos=%d" % (sim.var("_wave"),
                            sim.var("_inv_alive")))

# marcha: na borda direita, vira e desce
for i in range(20):
    sim.poke_idx("_inv_state", i, 1)
sim.poke("_inv_alive", 20)
sim.poke("_fire_timer", 10000)
sim.poke("_lives", 3)
for i in range(3):
    sim.poke_idx("_eb_state", i, 0)
sim.poke("_inv_x", 46)
sim.poke("_inv_dir", 1)
y0 = sim.var("_inv_y")
sim.poke("_inv_timer", 1)
sim.run(1.0)
check("borda vira e desce", sim.var("_inv_dir") == -1
      and sim.var("_inv_y") == y0 + 7,
      "y=%d dir=%d" % (sim.var("_inv_y"), sim.var("_inv_dir")))

# laser inimigo atinge a nave: perde vida e retoma
for i in range(3):
    sim.poke_idx("_eb_state", i, 0)
sim.poke_idx("_eb_state", 0, 1)
sim.poke_idx("_eb_x", 0, sim.var("_player_x") + 6)
sim.poke_idx("_eb_y", 0, 160)
sim.run(1.5)
check("laser inimigo tira vida", sim.var("_lives") == 2,
      "vidas=%d estado=%d" % (sim.var("_lives"),
                              sim.var("_game_state")))
sim.poke("_fire_timer", 10000)
for i in range(3):
    sim.poke_idx("_eb_state", i, 0)
sim.run(5.0)
check("retoma apos impacto", sim.var("_game_state") == 1)

# pouso da formacao encerra; reinicia sozinho ao titulo
sim.poke("_fire_timer", 10000)
for i in range(3):
    sim.poke_idx("_eb_state", i, 0)
sim.poke("_inv_y", 150)
sim.poke("_inv_timer", 1)
sim.run(1.5)
check("pouso encerra", sim.var("_game_state") == 3
      and sim.var("_hi_score") >= 30,
      "recorde=%d" % sim.var("_hi_score"))
sim.run(12.0)
check("reinicio automatico ao titulo",
      sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, lados movem, fogo atira e abate
sim = Sim()
sim.run(3.0)
sim.press("9")                          # fogo do joystick
sim.run(2.0)
check("inicio por fogo", sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_level") == 1)
x0 = sim.var("_player_x")
hold_raw(sim, 1, 0x08, 0.5)            # joystick esquerda
check("joystick move a esquerda", sim.var("_player_x") < x0 - 10,
      "x=%d" % sim.var("_player_x"))
x1 = sim.var("_player_x")
hold_raw(sim, 1, 0x10, 0.5)            # joystick direita
check("joystick move a direita", sim.var("_player_x") > x1 + 10,
      "x=%d" % sim.var("_player_x"))
only_invader(sim, 17)                   # fileira 3, coluna 2: 10
sim.poke("_inv_x", 18)
sim.poke("_inv_y", 40)
sim.poke("_player_x", 18 + 2 * 16 + 1)
sim.run(0.5)
sim.press("9", sec=0.5)                 # fogo atira
sim.run(4.0)
check("fogo atira e abate 10", sim.var("_shots") >= 1
      and sim.var("_score") == 10,
      "tiros=%d pontos=%d" % (sim.var("_shots"),
                              sim.var("_score")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
