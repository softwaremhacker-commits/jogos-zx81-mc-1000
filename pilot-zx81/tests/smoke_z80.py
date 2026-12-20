"""Smoke test do PILOT ZX81 (troca declarada: Sensible Soccer sem edicao ZX81 confirmada -- Amiga/ST/DOS e consoles; Star Soccer ja reservado na sequencia 52; Pilot da Hewson para ZX81 confirmado em descricoes publicas): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, comeco teclado, inclinacao, subida/descida, motor P/O, trem G, flap F, dano por flap rapido, estol, morros invisiveis, pouso seguro, pouso sem trem, pausa, X e joystick (comeco, inclinacao, fogo trem)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pilot-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pilot-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/pilot-zx81-mono-screen.ppm" if MONO else
    "/tmp/pilot-zx81-screen.ppm")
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
             "_start_skill", "_altitude", "_speed",
             "_heading", "_pos_x", "_pos_y", "_fuel",
             "_gear_down", "_flap_down", "_throttle",
             "_bank", "_pitch", "_landed", "_won",
             "_paused", "_frame_no", "_damage",
             "_distance", "_vspeed", "_joy_charge",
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


def hold_until(sim, ch, cond, tries=30):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.16 if SG6 else 0.14)
    return cond()


def reset_approach(sim):
    sim.poke("_pos_x", 900)
    sim.poke("_pos_y", 0)
    sim.poke("_altitude", 2000)
    sim.poke("_heading", 270)
    sim.poke("_speed", 95)
    sim.poke("_throttle", 5)
    sim.poke("_bank", 0)
    sim.poke("_pitch", 0)
    sim.poke("_fuel", 100)
    sim.poke("_damage", 0)
    sim.poke("_gear_down", 0)
    sim.poke("_flap_down", 0)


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
      sim.var("_start_skill") == 0)
tap(sim, "M")
check("teclado comeca aproximacao",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_altitude") > 1500
      and sim.var("_heading") == 270
      and sim.var("_fuel") > 50,
      "alt=%d rumo=%d x=%d" % (sim.var("_altitude"),
                               sim.var("_heading"),
                               sim.var("_pos_x")))
# aviao avanca p/ oeste sozinho
reset_approach(sim)
x0 = sim.var("_pos_x")
sim.run(1.5)
check("voo avanca p/ a pista",
      sim.var("_pos_x") < x0 and sim.var("_game_state") == 2,
      "x %d->%d" % (x0, sim.var("_pos_x")))
# inclinacao esquerda/direita muda o rumo
reset_approach(sim)
hold_until(sim, "5", lambda: sim.var("_heading") < 262)
check("5 inclina p/ esquerda",
      sim.var("_heading") < 262,
      "rumo=%d" % sim.var("_heading"))
reset_approach(sim)
hold_until(sim, "8", lambda: sim.var("_heading") > 278)
check("8 inclina p/ direita",
      sim.var("_heading") > 278,
      "rumo=%d" % sim.var("_heading"))
# 6 sobe, 7 desce
reset_approach(sim)
hold_until(sim, "6", lambda: sim.var("_altitude") > 2040)
check("6 sobe", sim.var("_altitude") > 2040,
      "alt=%d" % sim.var("_altitude"))
reset_approach(sim)
hold_until(sim, "7", lambda: sim.var("_altitude") < 1950)
check("7 desce", sim.var("_altitude") < 1950,
      "alt=%d" % sim.var("_altitude"))
# motor P/O
reset_approach(sim)
hold_until(sim, "P", lambda: sim.var("_throttle") > 6)
check("P acelera o motor", sim.var("_throttle") > 6,
      "motor=%d" % sim.var("_throttle"))
hold_until(sim, "O", lambda: sim.var("_throttle") < 5)
check("O reduz o motor", sim.var("_throttle") < 5,
      "motor=%d" % sim.var("_throttle"))
# trem G e flap F
reset_approach(sim)
tap(sim, "G")
check("G baixa o trem", sim.var("_gear_down") == 1)
tap(sim, "F")
check("F baixa o flap sem dano",
      sim.var("_flap_down") == 1 and sim.var("_damage") == 0,
      "dano=%d" % sim.var("_damage"))
# flap rapido demais danifica
reset_approach(sim)
sim.poke("_speed", 160)
tap(sim, "F")
check("flap rapido danifica",
      sim.var("_flap_down") == 1 and sim.var("_damage") >= 40,
      "dano=%d vel=%d" % (sim.var("_damage"),
                          sim.var("_speed")))
# estol: devagar demais, nariz cai e afunda
reset_approach(sim)
sim.poke("_speed", 50)
sim.poke("_throttle", 0)
sim.run(1.2)
check("estol derruba o nariz",
      sim.var("_pitch") == -2 and sim.var("_vspeed") < -400
      and sim.var("_altitude") < 2000,
      "pitch=%d razao=%d alt=%d" % (sim.var("_pitch"),
                                    sim.var("_vspeed"),
                                    sim.var("_altitude")))
# pausa com ENTER congela
reset_approach(sim)
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# morros invisiveis fora do vale
reset_approach(sim)
sim.poke("_pos_x", 380)
sim.poke("_pos_y", 220)
sim.poke("_altitude", 1600)
sim.run(1.5)
check("morros invisiveis derrubam",
      sim.var("_game_state") == 3 and sim.var("_won") == 0,
      "state=%d" % sim.var("_game_state"))
sim.run(2.0)
tap(sim, "M")
check("M recomeca apos bater",
      sim.var("_game_state") == 2
      and sim.var("_altitude") > 1500)
# pouso seguro na pista
reset_approach(sim)
sim.poke("_pos_x", 20)
sim.poke("_pos_y", 0)
sim.poke("_altitude", 80)
sim.poke("_speed", 80)
sim.poke("_throttle", 3)
sim.poke("_gear_down", 1)
sim.poke("_flap_down", 1)
keys_on(sim, "7")
for _ in range(80):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.1)
keys_off(sim, "7")
sim.run(0.5)
check("pouso seguro vence",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_landed") == 1 and sim.var("_score") > 0,
      "state=%d pts=%d alt=%d" % (sim.var("_game_state"),
                                  sim.var("_score"),
                                  sim.var("_altitude")))
sim.run(2.0)
tap(sim, "M")
check("M recomeca apos pousar", sim.var("_game_state") == 2)
# pouso sem trem quebra
reset_approach(sim)
sim.poke("_pos_x", 20)
sim.poke("_pos_y", 0)
sim.poke("_altitude", 80)
sim.poke("_speed", 80)
sim.poke("_throttle", 3)
sim.poke("_gear_down", 0)
sim.poke("_flap_down", 1)
keys_on(sim, "7")
for _ in range(80):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.1)
keys_off(sim, "7")
sim.run(0.5)
check("pouso sem trem quebra",
      sim.var("_game_state") == 3 and sim.var("_won") == 0
      and sim.var("_landed") == 0)
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, inclina, fogo curto baixa o trem
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
reset_approach(sim2)
hold_until(sim2, "1", lambda: sim2.var("_heading") > 278)
check("joystick direita inclina",
      sim2.var("_heading") > 278,
      "rumo=%d" % sim2.var("_heading"))
reset_approach(sim2)
hold_until(sim2, "Y", lambda: sim2.var("_heading") < 262)
check("joystick esquerda inclina",
      sim2.var("_heading") < 262,
      "rumo=%d" % sim2.var("_heading"))
reset_approach(sim2)
hold_until(sim2, "Q", lambda: sim2.var("_altitude") > 2040)
check("joystick baixo (Q) sobe",
      sim2.var("_altitude") > 2040,
      "alt=%d" % sim2.var("_altitude"))
reset_approach(sim2)
keys_on(sim2, "9")
for _ in range(40):
    if sim2.var("_joy_charge") >= 3:
        break
    sim2.run(0.05)
keys_off(sim2, "9")
sim2.run(0.8)
check("fogo curto do joystick baixa o trem",
      sim2.var("_gear_down") == 1,
      "trem=%d flap=%d state=%d" % (sim2.var("_gear_down"), sim2.var("_flap_down"), sim2.var("_game_state")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: final com luzes da pista
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
reset_approach(sim3)
sim3.poke("_pos_x", 330)
sim3.poke("_pos_y", 10)
sim3.poke("_altitude", 660)
sim3.poke("_speed", 85)
sim3.poke("_gear_down", 1)
sim3.poke("_flap_down", 1)
sim3.run(4.3)
check("partida natural esta voando",
      sim3.var("_game_state") == 2,
      "state=%d alt=%d x=%d" % (sim3.var("_game_state"),
                                sim3.var("_altitude"),
                                sim3.var("_pos_x")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
