"""Smoke CIVILIZATION (ZX81/TS1000 1K, ZXir QLive Alive! 1997): titulo, ajuda, D, teclado 4 sentidos, agua bloqueando, fundar cidade, B producao, guerreiro produzido, era por ciencia, batalha com barbaro, barbaro atacando cidade, pausa, captura da capital vencendo, X, joystick fundando."""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "civilization"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/civilization-sg6-screen.ppm" if SG6 else
    "/tmp/civilization-mono-screen.ppm" if MONO else
    "/tmp/civilization-screen.ppm")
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
             "_start_skill", "_turn_no", "_cities",
             "_pop_total", "_science", "_era", "_gold",
             "_units_active", "_active_unit", "_prod_kind",
             "_founded", "_captured", "_battles_won", "_won",
             "_barb_x", "_barb_y", "_barb_on",
             "_rival_on", "_rival_hp", "_rival_pop",
             "_paused", "_frame_no",
             "_control_joystick_mode",
             "_unit_x", "_unit_y", "_unit_type",
             "_unit_on", "_unit_moved", "_unit_hp",
             "_city_x", "_city_y", "_city_pop", "_city_on",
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


def keys_on(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def keys_off(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] &= ~mask


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def hold_until(sim, ch, cond, tries=40):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.16 if SG6 else 0.14)
    return cond()


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF




check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

def get_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo habilidade 1",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe habilidade p/ 2", sim.var("_start_skill") == 2)
for _ in range(4):
    tap(sim, "D")
check("D gira 1-5 de volta ao 1", sim.var("_start_skill") == 1)
tap(sim, "M")
check("teclado comeca com colono, rival e barbaro",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and get_arr(sim, "_unit_type", 0) == 0
      and get_arr(sim, "_unit_x", 0) == 2
      and get_arr(sim, "_unit_y", 0) == 6
      and sim.var("_cities") == 0
      and sim.var("_rival_on") == 1
      and sim.var("_barb_on") == 1
      and sim.var("_turn_no") == 1,
      "turno=%d" % sim.var("_turn_no"))
tap(sim, "8")
check("8 move colono p/ direita e fecha turno",
      get_arr(sim, "_unit_x", 0) == 3
      and sim.var("_turn_no") == 2)
tap(sim, "5")
check("5 move p/ esquerda", get_arr(sim, "_unit_x", 0) == 2)
tap(sim, "7")
check("7 move p/ cima", get_arr(sim, "_unit_y", 0) == 5)
tap(sim, "6")
check("6 move p/ baixo (Q do joystick)",
      get_arr(sim, "_unit_y", 0) == 6)
tap(sim, "5"); tap(sim, "5")
check("agua bloqueia o colono",
      get_arr(sim, "_unit_x", 0) == 1,
      "x=%d" % get_arr(sim, "_unit_x", 0))
tap(sim, "8")
t0 = sim.var("_turn_no")
tap(sim, "M")
check("M funda a primeira cidade e pontua",
      sim.var("_cities") == 1
      and sim.var("_founded") == 1
      and sim.var("_units_active") == 0
      and sim.var("_score") >= 100
      and sim.var("_science") >= 1
      and sim.var("_turn_no") > t0,
      "pts=%d ciencia=%d turno=%d" % (
          sim.var("_score"), sim.var("_science"),
          sim.var("_turn_no")))
pk = sim.var("_prod_kind")
tap(sim, "B")
check("B alterna a producao", sim.var("_prod_kind") == 1 - pk, "pk=%d agora=%d" % (pk, sim.var("_prod_kind")))
tap(sim, "B")
check("B volta a producao", sim.var("_prod_kind") == pk)
# producao: guerreiro sai da cidade em poucos turnos
for _ in range(6):
    if sim.var("_units_active") > 0:
        break
    tap(sim, "E")
check("cidade produz guerreiro",
      sim.var("_units_active") >= 1
      and any(get_arr(sim, "_unit_on", i) == 1
              and get_arr(sim, "_unit_type", i) == 1
              for i in range(8)),
      "unidades=%d turno=%d prod=%d tipos=%s" % (sim.var("_units_active"), sim.var("_turn_no"), sim.var("_prod_kind"), [get_arr(sim,"_unit_type",i) for i in range(8) if get_arr(sim,"_unit_on",i)]))
sim.poke("_science", 7)
tap(sim, "E")
check("ciencia avanca a era p/ Bronze",
      sim.var("_era") >= 1 and sim.var("_science") >= 8,
      "era=%d ciencia=%d" % (sim.var("_era"),
                             sim.var("_science")))
# batalha: guerreiro sobre o barbaro
for i in range(8):
    poke_arr(sim, "_unit_on", i, 0)
poke_arr(sim, "_unit_on", 0, 1)
poke_arr(sim, "_unit_type", 0, 1)
poke_arr(sim, "_unit_hp", 0, 3)
poke_arr(sim, "_unit_moved", 0, 0)
sim.poke("_barb_on", 1)
sim.poke("_barb_x", 8); sim.poke("_barb_y", 6)
poke_arr(sim, "_unit_x", 0, 7); poke_arr(sim, "_unit_y", 0, 6)
sim.poke("_active_unit", 0)
bw = sim.var("_battles_won")
tap(sim, "8")
check("guerreiro derrota o barbaro",
      sim.var("_barb_on") == 0
      and sim.var("_battles_won") == bw + 1
      and get_arr(sim, "_unit_x", 0) == 8)
# barbaro marcha e ataca a cidade
poke_arr(sim, "_city_pop", 0, 5)
sim.poke("_barb_on", 1)
sim.poke("_barb_x", get_arr(sim, "_city_x", 0) + 1)
sim.poke("_barb_y", get_arr(sim, "_city_y", 0))
tap(sim, "E")
check("barbaro ataca a cidade e tira populacao",
      sim.var("_barb_on") == 0
      and get_arr(sim, "_city_pop", 0) == 4,
      "pop=%d" % get_arr(sim, "_city_pop", 0))
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# captura da capital rival vence
for i in range(8):
    poke_arr(sim, "_unit_on", i, 0)
poke_arr(sim, "_unit_on", 0, 1)
poke_arr(sim, "_unit_type", 0, 1)
poke_arr(sim, "_unit_hp", 0, 3)
poke_arr(sim, "_unit_moved", 0, 0)
poke_arr(sim, "_unit_x", 0, 12); poke_arr(sim, "_unit_y", 0, 3)
sim.poke("_active_unit", 0)
sim.poke("_rival_on", 1); sim.poke("_rival_hp", 1)
tap(sim, "8")
check("capturar a capital rival vence",
      sim.var("_captured") == 1
      and sim.var("_won") == 1
      and sim.var("_game_state") == 3,
      "state=%d pts=%d" % (sim.var("_game_state"),
                           sim.var("_score")))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, move nos 4 sentidos e funda com fogo
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap(sim2, "1")
check("joystick direita move",
      get_arr(sim2, "_unit_x", 0) == 3)
tap(sim2, "Y")
check("joystick esquerda move",
      get_arr(sim2, "_unit_x", 0) == 2)
tap(sim2, "I")
check("joystick cima move", get_arr(sim2, "_unit_y", 0) == 5)
tap(sim2, "Q")
check("joystick baixo (Q) move",
      get_arr(sim2, "_unit_y", 0) == 6)
tap(sim2, "9")
check("fogo do joystick funda a cidade",
      sim2.var("_cities") == 1 and sim2.var("_founded") == 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural fundando e produzindo
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
tap(sim3, "8")
tap(sim3, "M")
tap(sim3, "E"); tap(sim3, "E")
check("partida natural com cidade fundada",
      sim3.var("_game_state") == 2
      and sim3.var("_cities") == 1
      and sim3.var("_turn_no") >= 4,
      "state=%d turno=%d cidades=%d pop=%d ciencia=%d" % (
          sim3.var("_game_state"), sim3.var("_turn_no"),
          sim3.var("_cities"), sim3.var("_pop_total"),
          sim3.var("_science")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
