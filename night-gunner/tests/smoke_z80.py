#!/usr/bin/env python3
"""Smoke test do binario do NIGHT GUNNER num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(night-gunner, porta 0x98), fiel monocromatica RG6/HGR
256x192 (night-gunner-mono, porta 0x9E) e blocos SG6 64x48
elementos (night-gunner-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro: titulo, ajuda, inicio por M, mira Q/A/O/P e 1-9, tiro de deflexao que erra e acerta caca/balao/bonus (100/50/200), caca que passa tirando casco, TT vencendo para o bombardeio, bomba em alvo terrestre (150) e perto (50), flak parado, missao cumprida com reparo, casco zero, recomeco e joystick (fogo, direcoes, fogo atira). Encontros exatos por poke.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "night-gunner"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/night-gunner-sg6-screen.ppm" if SG6 else
    "/tmp/night-gunner-mono-screen.ppm" if MONO else
    "/tmp/night-gunner-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score", "_hull",
             "_mission", "_phase", "_phase_timer", "_shots",
             "_kills", "_ammo", "_targets_hit", "_cross_x",
             "_cross_y", "_enemy_count", "_enemy_x", "_enemy_y",
             "_enemy_type", "_enemy_state", "_enemy_age",
             "_enemy_life", "_control_joystick_mode", "_ticks",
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


def place_enemy(sim, idx, typ, x, y, age=60, life=400):
    sim.poke_idx("_enemy_state", idx, 1)
    sim.poke_idx("_enemy_type", idx, typ)
    sim.poke_idx("_enemy_x", idx, x)
    sim.poke_idx("_enemy_y", idx, y)
    sim.poke_idx("_enemy_age", idx, age)
    sim.poke_idx("_enemy_life", idx, life)


def clear_enemies(sim):
    for i in range(4):
        sim.poke_idx("_enemy_state", i, 0)
    sim.poke("_enemy_count", 0)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H")
sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(2.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# inicio por M (teclado)
sim.press("M")
sim.run(2.0)
check("inicio por M defesa", sim.var("_game_state") == 1
      and sim.var("_phase") == 0 and sim.var("_mission") == 1
      and sim.var("_hull") == 100
      and sim.var("_control_joystick_mode") == 0)
sim.run(2.0)
check("inimigo surge", sim.var("_enemy_count") >= 1,
      "n=%d" % sim.var("_enemy_count"))

# mira Q/A/O/P e digitos
x0, y0 = sim.var("_cross_x"), sim.var("_cross_y")
hold(sim, "P", 0.4)
check("P mira a direita", sim.var("_cross_x") > x0 + 8)
hold(sim, "Q", 0.4)
check("Q mira para cima", sim.var("_cross_y") < y0 - 8)
hold(sim, "O", 0.7)
check("O mira a esquerda", sim.var("_cross_x") < x0 + 8)
hold(sim, "A", 0.4)
check("A mira para baixo", sim.var("_cross_y") > y0 - 8)
hold(sim, "5", 0.3)
check("5 recentra a mira", sim.var("_cross_x") == 64
      and sim.var("_cross_y") == 98)

# tiro que erra (deflexao: impacto apos atraso)
clear_enemies(sim)
shots0 = sim.var("_shots")
sim.press("M", sec=0.7)
sim.run(0.5)
check("tiro erra sem pontuar", sim.var("_shots") == shots0 + 1
      and sim.var("_score") == 0)
save_images(sim, PPM, PREVIEW)

# acertos caca/balao/bonus com valores diferentes
for typ, val in ((0, 100), (1, 50), (2, 200)):
    clear_enemies(sim)
    sim.poke("_enemy_count", 1)
    place_enemy(sim, 0, typ, sim.var("_cross_x"),
                sim.var("_cross_y"))
    sim.run(0.4)
    place_enemy(sim, 0, typ, sim.var("_cross_x"),
                sim.var("_cross_y"))
    score0 = sim.var("_score")
    sim.press("M", sec=0.7)
    sim.run(0.6)
    check("acerto tipo %d vale %d" % (typ, val),
          sim.var("_score") == score0 + val,
          "pontos=%d" % sim.var("_score"))
check("tres abates contados", sim.var("_kills") == 3)
check("placar espelhado", sim.m.memory[0x0123] == 35,
      str(sim.m.memory[0x0123]))

# caca completa o ataque e tira 25 do casco
clear_enemies(sim)
sim.poke("_enemy_count", 1)
sim.poke("_hull", 100)
place_enemy(sim, 0, 0, 40, 60, age=399, life=400)
sim.run(0.8)
check("caca que passa tira casco", sim.var("_hull") == 75,
      "casco=%d" % sim.var("_hull"))

# TT vence: pausa e fase de bombardeio com 6 bombas
clear_enemies(sim)
sim.poke("_phase_timer", 5)
sim.run(2.5)
check("alvo a vista pausa", sim.var("_game_state") == 4)
sim.run(6.0)
check("bombardeio com 6 bombas", sim.var("_game_state") == 1
      and sim.var("_phase") == 1 and sim.var("_ammo") == 6)
sim.run(4.0)
check("alvo terrestre surge", sim.var("_enemy_count") >= 1)

# bomba certeira em fabrica vale 150
clear_enemies(sim)
sim.poke("_enemy_count", 1)
place_enemy(sim, 0, 3, sim.var("_cross_x"), sim.var("_cross_y"))
sim.run(0.3)
place_enemy(sim, 0, 3, sim.var("_cross_x"), sim.var("_cross_y"))
score0 = sim.var("_score")
sim.press("M", sec=0.7)
sim.run(3.0)
check("bomba certeira vale 150",
      sim.var("_score") == score0 + 150
      and sim.var("_targets_hit") == 1
      and sim.var("_ammo") == 5,
      "pontos=%d bombas=%d" % (sim.var("_score"),
                               sim.var("_ammo")))

# bomba perto vale 50
clear_enemies(sim)
sim.poke("_enemy_count", 1)
place_enemy(sim, 0, 4, sim.var("_cross_x"),
            sim.var("_cross_y") + 18)
score0 = sim.var("_score")
sim.press("M", sec=0.7)
sim.run(3.0)
check("bomba perto vale 50", sim.var("_score") == score0 + 50,
      "pontos=%d" % sim.var("_score"))

# flak: mira parada atrai artilharia
clear_enemies(sim)
sim.poke("_hull", 80)
sim.run(10.0)
check("flak pune mira parada", sim.var("_hull") < 80,
      "casco=%d" % sim.var("_hull"))

# bombas acabam: missao cumprida, reparo e missao 2
clear_enemies(sim)
sim.poke("_ammo", 0)
sim.poke("_hull", 60)
score0 = sim.var("_score")
sim.run(2.5)
check("missao cumprida pausa", sim.var("_game_state") == 4
      and sim.var("_score") == score0 + 250
      and sim.var("_hull") == 85,
      "casco=%d" % sim.var("_hull"))
sim.run(6.0)
check("missao 2 defesa", sim.var("_game_state") == 1
      and sim.var("_phase") == 0 and sim.var("_mission") == 2)

# casco zero derruba
clear_enemies(sim)
sim.poke("_hull", 20)
sim.poke("_enemy_count", 1)
place_enemy(sim, 0, 0, 40, 60, age=399, life=400)
sim.run(2.5)
check("casco zero fim", sim.var("_game_state") == 3
      and sim.var("_hi_score") >= 800,
      "recorde=%d" % sim.var("_hi_score"))
sim.run(1.0)
sim.press("M", sec=0.7)
sim.run(2.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.run(1.0)
sim.press("M", sec=0.7)
sim.run(2.0)
check("recomeco limpo", sim.var("_game_state") == 1
      and sim.var("_score") == 0 and sim.var("_mission") == 1
      and sim.var("_hull") == 100)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, direcoes miram, fogo atira
sim = Sim()
sim.run(3.0)
sim.press("9")                          # fogo do joystick
sim.run(2.0)
check("inicio por fogo", sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1)
x0 = sim.var("_cross_x")
hold(sim, "Y", 0.4)                     # joystick esquerda
check("joystick mira a esquerda", sim.var("_cross_x") < x0 - 8,
      "x=%d" % sim.var("_cross_x"))
hold(sim, "I", 0.4)                     # joystick sobe
check("joystick mira para cima", sim.var("_cross_y") < 90,
      "y=%d" % sim.var("_cross_y"))
clear_enemies(sim)
sim.poke("_enemy_count", 1)
place_enemy(sim, 0, 0, sim.var("_cross_x"), sim.var("_cross_y"))
sim.run(0.4)
sim.press("9", sec=0.7)                 # fogo atira
sim.run(0.6)
check("fogo atira e acerta", sim.var("_shots") >= 1
      and sim.var("_score") == 100,
      "tiros=%d pontos=%d" % (sim.var("_shots"),
                              sim.var("_score")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
