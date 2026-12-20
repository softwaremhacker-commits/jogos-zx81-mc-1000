#!/usr/bin/env python3
"""Smoke test do GALACTIC TROOPER num emulador Z80 (mesmo harness
das sequencias anteriores: binario em 0x0100, entrada 0x0200,
AY simulado com direcao do reg7 imposta, interrupt 368 Hz,
VRAM 0x8000; CG6 $98, mono RG6 $9E, SG6 $60 decodificado
aqui pois o EMU1000 nao renderiza SG6).

Roteiro na matriz, mesmo nas tres versoes: titulo, nivel
O/P, ajuda e volta, inicio pelo teclado onda 1 com 18
drones em formacao e 3 bases, O/P move, tiro destroi
drone da formacao por 20 e drone descendo por 40,
nave-mae por 500, disco pelo misterio, nave extra aos
10000, disco tocando o solo perde base e retoma, bomba
na base perde outra, pausa/retoma, onda limpa abre a
onda 2, fim de jogo sem bases, volta ao titulo, abandono
com T e, em maquina fresca, joystick: fogo comeca,
rumos e fogo atira.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "galactic-trooper"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/galactic-trooper-sg6-screen.ppm" if SG6 else
    "/tmp/galactic-trooper-mono-screen.ppm" if MONO else
    "/tmp/galactic-trooper-screen.ppm")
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
for name in ("_game_state", "_level", "_score", "_hi_score",
             "_px", "_lives", "_difficulty", "_drones_alive",
             "_kills", "_moth_kills", "_saucer_kills",
             "_bases_lost", "_shots_fired", "_extra_given",
             "_paused", "_frame_no", "_grace_timer",
             "_drop_timer", "_bomb_timer", "_moth_timer",
             "_saucer_timer", "_moth_x", "_moth_alive",
             "_saucer_x", "_saucer_y", "_saucer_alive",
             "_saucer_value", "_last_mystery",
             "_missile_alive", "_dx_", "_dy_", "_dstate",
             "_bx", "_by", "_balive",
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


def poke_arr_int(sim, name, idx, value):
    addr = symbols[name] + 2 * idx
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def calm(sim):
    """congela spawns e limpa o campo, mantendo a formacao"""
    for i in range(18):
        if sim.var_idx("_dstate", i) == 2:
            sim.poke_idx("_dstate", i, 1)
    for i in range(3):
        sim.poke_idx("_balive", i, 0)
    sim.poke("_saucer_alive", 0)
    sim.poke("_moth_alive", 0)
    sim.poke("_missile_alive", 0)
    sim.poke("_drop_timer", 30000)
    sim.poke("_bomb_timer", 30000)
    sim.poke("_moth_timer", 30000)
    sim.poke("_saucer_timer", 30000)
    sim.poke("_grace_timer", 999)


def drones_up(sim):
    # soma do dstate: amostrar _drones_alive pode cair no
    # meio do laco de contagem e ler valor parcial
    return sum(1 for i in range(18)
               if sim.var_idx("_dstate", i))


def wait_state(sim, state):
    for _ in range(80):
        if sim.var("_game_state") == state:
            return True
        sim.run(0.5)
    return sim.var("_game_state") == state


def shoot(sim):
    sim.press("M", 0.3)
    sim.run(1.6)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 1",
      sim.var("_game_state") == 0
      and sim.var("_difficulty") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("P"); sim.run(0.5)
d1 = sim.var("_difficulty")
sim.press("P"); sim.run(0.5)
d2 = sim.var("_difficulty")
sim.press("O"); sim.run(0.5)
check("O/P escolhe o nivel",
      d1 == 1 and d2 == 2 and sim.var("_difficulty") == 1,
      "niveis %d %d %d" % (d1, d2, sim.var("_difficulty")))
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
check("inicio teclado onda 1 formacao 18 bases 3",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_score") == 0 and sim.var("_lives") == 3
      and drones_up(sim) == 18
      and sim.var("_difficulty") == 1
      and sim.var("_control_joystick_mode") == 0,
      "drones=%d" % drones_up(sim))
# previa encenada: formacao, drone descendo, mae, disco
calm(sim)
sim.poke("_px", 64)
sim.poke_idx("_dstate", 0, 2)
poke_arr_int(sim, "_dx_", 0, 36)
poke_arr_int(sim, "_dy_", 0, 104)
sim.poke("_moth_alive", 1)
sim.poke("_moth_x", 88)
sim.poke("_saucer_alive", 1)
sim.poke("_saucer_x", 100)
sim.poke("_saucer_y", 128)
sim.poke("_saucer_value", 200)
sim.run(0.4)
save_images(sim, PPM, PREVIEW)
calm(sim)
sim.poke("_px", 64)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 64, "px=%d" % sim.var("_px"))
sim.poke("_px", 64)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 64, "px=%d" % sim.var("_px"))
# drone da formacao: coluna 2 (x=54), fileira de baixo morre
calm(sim)
sim.poke("_px", 54)
shoot(sim)
check("drone da formacao vale 20",
      sim.var("_score") == 20 and sim.var("_kills") == 1
      and drones_up(sim) == 17
      and sim.var("_shots_fired") >= 1,
      "score=%d drones=%d" % (sim.var("_score"),
                              drones_up(sim)))
# drone descendo vale 40
calm(sim)
sim.poke("_px", 64)
sim.poke_idx("_dstate", 5, 2)
poke_arr_int(sim, "_dx_", 5, 64)
poke_arr_int(sim, "_dy_", 5, 110)
shoot(sim)
check("drone no ar vale 40",
      sim.var("_score") == 60 and sim.var("_kills") == 2
      and sim.var_idx("_dstate", 5) == 0,
      "score=%d" % sim.var("_score"))
# nave-mae vale 500 (missil atravessa a formacao: coluna
# vazia em x=54 nas tres fileiras para nao interceptar)
calm(sim)
for i in (2, 8, 14):
    sim.poke_idx("_dstate", i, 0)
sim.poke("_px", 54)
sim.poke("_moth_alive", 1)
sim.poke("_moth_x", 54)
shoot(sim)
check("nave-mae vale 500",
      sim.var("_score") == 560 and sim.var("_moth_kills") == 1
      and sim.var("_moth_alive") == 0,
      "score=%d" % sim.var("_score"))
# disco pelo misterio
calm(sim)
sim.poke("_px", 64)
sim.poke("_saucer_alive", 1)
sim.poke("_saucer_x", 64)
sim.poke("_saucer_y", 120)
sim.poke("_saucer_value", 250)
shoot(sim)
check("disco vale o misterio",
      sim.var("_score") == 810 and sim.var("_saucer_kills") == 1
      and sim.var("_last_mystery") == 250
      and sim.var("_saucer_alive") == 0,
      "score=%d" % sim.var("_score"))
# nave extra aos 10000
calm(sim)
sim.poke("_score", 9980)
sim.poke("_px", 72)          # coluna 3, fileira de baixo viva
lives0 = sim.var("_lives")
shoot(sim)
check("nave extra aos 10000",
      sim.var("_score") == 10000
      and sim.var("_lives") == lives0 + 1
      and sim.var("_extra_given") == 1,
      "score=%d vidas=%d" % (sim.var("_score"),
                             sim.var("_lives")))
# disco tocando o solo perde a base e retoma
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_saucer_alive", 1)
sim.poke("_saucer_x", 30)
sim.poke("_saucer_y", 168)
lives0 = sim.var("_lives")
sim.run(2.0)
check("disco no solo perde a base",
      sim.var("_game_state") == 4
      and sim.var("_lives") == lives0 - 1
      and sim.var("_bases_lost") == 1,
      "vidas=%d state=%d" % (sim.var("_lives"),
                             sim.var("_game_state")))
check("retoma na mesma onda",
      wait_state(sim, 2) and sim.var("_level") == 1,
      "onda=%d" % sim.var("_level"))
# bomba na base perde outra
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_px", 64)
sim.poke_idx("_balive", 0, 1)
poke_arr_int(sim, "_bx", 0, 64)
poke_arr_int(sim, "_by", 0, 156)
lives0 = sim.var("_lives")
sim.run(2.0)
check("bomba na base perde outra",
      sim.var("_game_state") == 4
      and sim.var("_lives") == lives0 - 1
      and sim.var("_bases_lost") == 2,
      "vidas=%d" % sim.var("_lives"))
check("retoma de novo", wait_state(sim, 2))
# pausa
calm(sim)
sim.press("\n"); sim.run(1.0)
px0 = sim.var("_px"); frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_px") == px0
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(1.0)
check("ENTER retoma", sim.var("_paused") == 0)
# onda limpa abre a onda 2 com formacao nova
calm(sim)
for i in range(18):
    sim.poke_idx("_dstate", i, 0)
sim.run(1.5)
check("onda limpa anuncia",
      sim.var("_game_state") == 4,
      "state=%d" % sim.var("_game_state"))
check("onda 2 abre com formacao nova",
      wait_state(sim, 2) and sim.var("_level") == 2
      and drones_up(sim) == 18,
      "onda=%d drones=%d" % (sim.var("_level"),
                             drones_up(sim)))
# sem bases: fim de jogo
calm(sim)
sim.poke("_lives", 1)
sim.poke("_grace_timer", 0)
sim.poke("_saucer_alive", 1)
sim.poke("_saucer_x", 30)
sim.poke("_saucer_y", 168)
sim.run(2.0)
check("ultima base perdida encerra",
      sim.var("_game_state") == 4 and sim.var("_lives") == 0,
      "vidas=%d" % sim.var("_lives"))
check("fim de jogo com recorde",
      wait_state(sim, 3)
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d score=%d" % (sim.var("_game_state"),
                             sim.var("_score")))
sim.run(2.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level") == 1
      and drones_up(sim2) == 18)
calm(sim2)
sim2.poke("_px", 64)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 64,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 64)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 64,
      "px=%d" % sim2.var("_px"))
calm(sim2)
sim2.poke("_px", 54)
sim2.press("9", 0.3); sim2.run(1.6)
check("fogo do joystick atira e mata por 20",
      sim2.var("_kills") == 1 and sim2.var("_score") == 20,
      "score=%d" % sim2.var("_score"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
