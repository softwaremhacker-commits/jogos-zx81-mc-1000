#!/usr/bin/env python3
"""Smoke test do 3D GRAND PRIX ZX81 (troca declarada: Underwurlde sem edicao ZX81 confirmada -- Spectrum e C64; 3D Grand Prix ZX81 16K da DK'Tronics confirmado em descricoes publicas da epoca): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, largada teclado com luz, acelerar, marcha, direcao, freio, ultrapassagem, curva (rodada e batida), boxes reabastecendo e limpando defeito, chuva, pausa, chegada apos 5 voltas, recomeco, X e joystick (largada, acelerar, marcha, direcao, freio)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "3d-grand-prix"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/3d-grand-prix-sg6-screen.ppm" if SG6 else
    "/tmp/3d-grand-prix-mono-screen.ppm" if MONO else
    "/tmp/3d-grand-prix-screen.ppm")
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
for name in ("_game_state", "_score", "_skill",
             "_start_skill", "_gear", "_speed", "_revs",
             "_fuel", "_lap", "_position", "_dist",
             "_car_x", "_light_timer", "_weather",
             "_fault", "_bend_active", "_bend_advice",
             "_bend_left", "_opp_active", "_opp_gap",
             "_opp_lane", "_opp_speed", "_warnings",
             "_won", "_paused", "_frame_no", "_pit_flag",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def var16(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF




HOLD = 1.1 if SG6 else 0.55


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def keys_on(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def keys_off(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] &= ~mask


def drive(sim, throttle, sec, shift=None):
    """Segura o acelerador e, se pedido, toca a marcha no meio."""
    keys_on(sim, throttle)
    sim.run(sec / 2)
    if shift:
        keys_on(sim, shift)
        sim.run(0.4 if SG6 else 0.25)
        keys_off(sim, shift)
    sim.run(sec / 2)
    keys_off(sim, throttle)
    sim.run(0.4)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 0",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 5", sim.var("_start_skill") == 5)
for _ in range(4):
    tap(sim, "D")
check("D gira de volta ao nivel 0",
      sim.var("_start_skill") == 0,
      "nivel=%d" % sim.var("_start_skill"))
tap(sim, "M")
check("teclado larga em 18o com luz vermelha",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_position") == 18
      and sim.var("_lap") == 1
      and sim.var("_fuel") == 500
      and sim.var("_gear") == 1,
      "state=%d pos=%d comb=%d" % (
          sim.var("_game_state"), sim.var("_position"),
          sim.var("_fuel")))
# acelerar na luz vermelha nao anda
drive(sim, "7", 1.0)
check("luz vermelha segura o carro",
      sim.var("_speed") == 0 or sim.var("_light_timer") == 0,
      "vel=%d luz=%d" % (sim.var("_speed"),
                         sim.var("_light_timer")))
sim.run(4.0 if SG6 else 2.5)
check("luz verde libera", sim.var("_light_timer") == 0)
drive(sim, "7", 4.5 if SG6 else 2.0)
check("acelerador sobe velocidade e giros",
      sim.var("_speed") >= 20 and sim.var("_revs") > 8000,
      "vel=%d giros=%d marcha=%d" % (
          sim.var("_speed"), sim.var("_revs"),
          sim.var("_gear")))
drive(sim, "7", 2.0, shift="M")
check("M sobe a marcha",
      sim.var("_gear") >= 2,
      "marcha=%d vel=%d" % (sim.var("_gear"),
                            sim.var("_speed")))
x0 = sim.var("_car_x")
hold(sim, "8", HOLD)
check("8 vira p/ direita", sim.var("_car_x") > x0,
      "x %d->%d" % (x0, sim.var("_car_x")))
x0 = sim.var("_car_x")
hold(sim, "5", HOLD)
check("5 vira p/ esquerda", sim.var("_car_x") < x0,
      "x %d->%d" % (x0, sim.var("_car_x")))
v0 = sim.var("_speed")
hold(sim, "6", HOLD)
check("6 freia", sim.var("_speed") < v0,
      "vel %d->%d" % (v0, sim.var("_speed")))
# ultrapassagem: adversario perto, faixa livre, mais rapido
sim.poke("_car_x", 40)
sim.poke("_opp_lane", 20)
sim.poke("_opp_gap", 6)
sim.poke("_opp_speed", 70)
sim.poke("_speed", 130)
sim.poke("_gear", 5)
pos0 = sim.var("_position")
s0 = sim.var("_score")
drive(sim, "7", 4.0 if SG6 else 1.5)
check("ultrapassagem sobe na classificacao",
      sim.var("_position") == pos0 - 1
      and sim.var("_score") >= s0 + 100,
      "pos %d->%d pts=%d" % (pos0, sim.var("_position"),
                             sim.var("_score")))
# curva rapida demais: rodada com aviso
sim.poke("_bend_active", 1)
sim.poke("_bend_advice", 60)
sim.poke("_bend_left", 50)
sim.poke("_speed", 105)
sim.poke("_gear", 5)
sim.run(1.5 if SG6 else 0.8)
check("curva acima da placa roda com aviso",
      sim.var("_warnings") >= 1
      and sim.var("_game_state") == 2,
      "avisos=%d state=%d" % (sim.var("_warnings"),
                              sim.var("_game_state")))
sim.run(4.0 if SG6 else 2.5)
check("apos rodar volta a corrida",
      sim.var("_game_state") == 2 and sim.var("_speed") <= 5,
      "vel=%d" % sim.var("_speed"))
# chuva + defeito + boxes: parar no xadrez reabastece e limpa
sim.poke("_weather", 2)
sim.poke("_fault", 1)
sim.poke("_fuel", 120)
sim.poke("_dist", 1100)
sim.poke("_speed", 0)
sim.poke("_gear", 1)
sim.run(2.0 if SG6 else 1.0)
check("boxes reabastece e limpa defeito",
      sim.var("_pit_flag") == 1
      and sim.var("_fuel") == 500
      and sim.var("_fault") == 0,
      "comb=%d defeito=%d" % (sim.var("_fuel"),
                              sim.var("_fault")))
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# chegada: ultima volta, cruzar a linha
sim.poke("_lap", 5)
sim.poke("_dist", 1180)
sim.poke("_speed", 150)
sim.poke("_gear", 6)
sim.poke("_opp_gap", 200)
drive(sim, "7", 3.0 if SG6 else 2.0)
check("5 voltas completam a corrida",
      sim.var("_game_state") == 3
      and sim.var("_won") == 1
      and sim.var("_score") > 0,
      "state=%d pos=%d pts=%d" % (
          sim.var("_game_state"), sim.var("_position"),
          sim.var("_score")))
sim.run(2.0)
tap(sim, "M")
check("M recomeca apos chegar",
      sim.var("_game_state") == 2
      and sim.var("_position") == 18
      and sim.var("_lap") == 1
      and sim.var("_fuel") == 500,
      "state=%d pos=%d" % (sim.var("_game_state"),
                           sim.var("_position")))
# batida na curva encerra (uma vida so)
sim.poke("_light_timer", 0)
sim.poke("_bend_active", 1)
sim.poke("_bend_advice", 60)
sim.poke("_bend_left", 100)
sim.poke("_speed", 170)
sim.poke("_gear", 6)
sim.run(1.5 if SG6 else 0.8)
check("curva muito acima da placa bate e encerra",
      sim.var("_game_state") == 3
      and sim.var("_won") == 0,
      "state=%d" % sim.var("_game_state"))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: larga, acelera, marcha, direcao, freio
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_position") == 18)
sim2.run(6.0 if SG6 else 4.0)
drive(sim2, "I", 4.0 if SG6 else 3.0)
check("joystick cima acelera",
      sim2.var("_speed") >= 20,
      "vel=%d" % sim2.var("_speed"))
drive(sim2, "I", 2.0, shift="9")
check("fogo do joystick sobe a marcha",
      sim2.var("_gear") >= 2,
      "marcha=%d" % sim2.var("_gear"))
x0 = sim2.var("_car_x")
hold(sim2, "1", HOLD)
check("joystick direita vira",
      sim2.var("_car_x") > x0,
      "x %d->%d" % (x0, sim2.var("_car_x")))
x0 = sim2.var("_car_x")
hold(sim2, "Y", HOLD)
check("joystick esquerda vira",
      sim2.var("_car_x") < x0,
      "x %d->%d" % (x0, sim2.var("_car_x")))
v0 = sim2.var("_speed")
hold(sim2, "Q", HOLD)
check("joystick baixo (Q) freia",
      sim2.var("_speed") < v0,
      "vel %d->%d" % (v0, sim2.var("_speed")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: largada natural acelerando
sim3 = Sim()
sim3.run(3.0)
tap(sim3, "M")
sim3.run(6.0 if SG6 else 4.0)
drive(sim3, "7", 4.0 if SG6 else 3.0, shift="M")
drive(sim3, "7", 3.0, shift="M")
check("partida natural esta correndo",
      sim3.var("_game_state") == 2
      and sim3.var("_speed") > 30
      and sim3.var("_dist") > 0,
      "state=%d vel=%d dist=%d marcha=%d" % (
          sim3.var("_game_state"), sim3.var("_speed"),
          sim3.var("_dist"), sim3.var("_gear")))
for _ in range(250):
    if SG6:
        vis = (sim3.pixel(28, 33) == 3
               and sim3.pixel(36, 33) == 3
               and sum(1 for ex in range(64)
                       if sim3.pixel(ex, 45) == 1) > 8)
    elif MONO:
        vis = (sim3.pixel(128, 130) == 1
               and sum(1 for ex in range(256)
                       if sim3.pixel(ex, 155) == 1) > 16
               and sum(1 for ex in range(256)
                       if sim3.pixel(ex, 185) == 1) > 16)
    else:
        vis = (sim3.pixel(64, 130) == 3
               and sum(1 for ex in range(128)
                       if sim3.pixel(ex, 155) == 1) > 8
               and sum(1 for ex in range(128)
                       if sim3.pixel(ex, 185) == 1) > 8)
    if vis or sim3.var("_game_state") != 2:
        break
    sim3.run(0.02)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
