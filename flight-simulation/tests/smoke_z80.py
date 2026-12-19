#!/usr/bin/env python3
"""Smoke test do FLIGHT SIMULATION MC-1000 em emulador Z80 generico.

Mesmo harness dos portes anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY-3-8910 com reg7 comecando errado de
proposito, porta 0x80, IRQ de 368 Hz, variaveis pelo .map.
Matriz: Y1 A=01 Q=04 Y=08 1=10 fogo=20; Y0 P=04; Y5 M=02;
Y7 O=02; Y2 B=01.
Uso: smoke_z80.py <binario> <ppm> <rg6|cg6>
Cenarios: titulo/decolagem/voo no teclado, pouso avaliado,
acidente, stall e decolagem no joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "flight-simulation-rg6"
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/flight-simulation-screen.ppm"
MODE = sys.argv[3] if len(sys.argv) > 3 else "rg6"  # rg6 | cg6
RG6 = MODE == "rg6"

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_flight_phase", "_mission",
             "_speed_kt", "_altitude_ft", "_heading_deg",
             "_vsi_fpm", "_throttle_pct", "_pitch_deg",
             "_bank_deg", "_fuel_pct", "_score", "_landings",
             "_crashes", "_takeoffs", "_stall_flag",
             "_pos_fx", "_pos_fy", "_alt_f", "_spd_f",
             "_head_f", "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038, bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
        self.m.pc = 0x0200
        self.m.sp = 0x3FFF
        self.ay_reg = 0
        self.ay_regs = [0] * 16
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
        self.keylatch = 0xFF
        self.video_mode = None
        self.pressed = {line: 0 for line in range(8)}
        self.reg7_writes = 0
        self.latches_seen = set()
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
            if reg == 7:
                self.reg7_writes += 1
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
                    self.latches_seen.add(value)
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

    def run(self, sec, sample=None):
        steps = int(sec * 368)
        for i in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()
            if sample is not None and i % 6 == 0:
                sample(self)

    def press(self, line, mask, sec=0.3):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.3)

    def hold(self, line, mask, sec):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def varu(self, name):
        addr = symbols[name]
        return self.m.memory[addr] | (self.m.memory[addr + 1] << 8)

    def poke(self, name, value):
        self.poke_at(name, 0, value)

    def poke_at(self, name, index, value):
        addr = symbols[name] + index * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_at(self, name, index):
        addr = symbols[name] + index * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke8_at(self, name, index, value):
        self.m.memory[symbols[name] + index] = value & 0xFF

    def colors(self):
        counts = [0, 0, 0, 0]
        for i in range(0x8000, 0x8000 + 6144):
            b = self.m.memory[i]
            for shift in (6, 4, 2, 0):
                counts[(b >> shift) & 3] += 1
        return counts

    def white_bits(self):
        return sum(bin(self.m.memory[i]).count("1")
                   for i in range(0x8000, 0x8000 + 6144))

    def pixel(self, x, y):
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png="preview.png"):
    if RG6:
        # pixel logico: 3 = branco, 0 = preto
        palette = [(0, 0, 0), (240, 240, 240), (240, 240, 240),
                   (240, 240, 240)]
    else:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220),
                   (220, 30, 30)]
    with open(ppm_path, "wb") as f:
        f.write(b"P6\n128 192\n255\n")
        for y in range(192):
            for x in range(128):
                f.write(bytes(palette[sim.pixel(x, y)]))
    try:
        from PIL import Image
    except ImportError:
        return False
    img = Image.new("RGB", (128, 192))
    img.putdata([palette[sim.pixel(x, y)]
                 for y in range(192) for x in range(128)])
    img = img.resize((512, 768), Image.NEAREST)
    img.save(png)
    return True





checks = []

def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)

def start_keyboard():
    sim = Sim()
    sim.run(4)
    sim.press(5, 0x02)
    sim.run(1)
    return sim

sim = Sim()
sim.run(4)
check("porta de video", sim.video_mode == (0x9E if RG6 else 0x98),
      hex(sim.video_mode or 0))
check("pagina do modo de jogo inicializada",
      sim.m.memory[0x0104] == 0x01 and sim.m.memory[0x0120] == 0xC9)
check("vetor IM1 proprio", sim.m.memory[0x0038] == 0xC3)
check("estado titulo", sim.var("_game_state") == 0)
if RG6:
    check("titulo desenhado (branco)", sim.white_bits() > 800,
          str(sim.white_bits()))
else:
    c = sim.colors()
    check("titulo desenhado (cores CG6)", c[0] > 500 and c[1] > 200,
          str(c))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            "preview-title-%s.png" % MODE)
sim.press(5, 0x02)
sim.run(1)
check("voo comecou no solo", sim.var("_game_state") == 1 and
      sim.var("_flight_phase") == 0)
check("modo teclado", sim.var("_control_joystick_mode") == 0)
sim.pressed[1] = 0x10 | 0x04
sim.run(7)
sim.pressed[1] = 0
check("potencia subiu", sim.var("_throttle_pct") >= 90,
      str(sim.var("_throttle_pct")))
check("decolou", sim.var("_flight_phase") == 1 and
      sim.var("_takeoffs") >= 1,
      "fase=%d vel=%d alt=%d" % (sim.var("_flight_phase"),
      sim.var("_speed_kt"), sim.var("_altitude_ft")))
check("subindo (altitude e variometro)",
      sim.var("_altitude_ft") > 20 and sim.var("_vsi_fpm") > 0,
      "alt=%d var=%d" % (sim.var("_altitude_ft"), sim.var("_vsi_fpm")))
check("missao avancou (subir a 500)", sim.var("_mission") >= 1)
sim.hold(1, 0x01, 1.5)                 # A nivela p/ a previa
save_images(sim, PPM, "preview-%s.png" % MODE)
h0 = sim.var("_heading_deg")
sim.hold(0, 0x04, 3)
sim.run(1)
check("P inclina e vira o rumo", sim.var("_heading_deg") != h0,
      "%d -> %d banco=%d" % (h0, sim.var("_heading_deg"),
      sim.var("_bank_deg")))
p0 = sim.var("_pitch_deg")
sim.hold(1, 0x01, 2)
check("A baixa o nariz", sim.var("_pitch_deg") < p0,
      "%d -> %d" % (p0, sim.var("_pitch_deg")))
t0 = sim.var("_throttle_pct")
sim.hold(1, 0x08, 2)
check("Y reduz potencia", sim.var("_throttle_pct") < t0,
      "%d -> %d" % (t0, sim.var("_throttle_pct")))

sim = start_keyboard()
sim.poke("_flight_phase", 1)
sim.poke("_mission", 3)
sim.poke("_alt_f", 30 * 16)
sim.poke("_spd_f", 62 * 16)
sim.poke("_head_f", 0)
sim.poke("_pos_fx", 0)
sim.poke("_pos_fy", 100 * 16)
sim.poke("_pitch_deg", -3)
sim.poke("_bank_deg", 0)
sim.poke("_throttle_pct", 25)
sim.run(15)
check("pouso na pista avaliado", sim.var("_flight_phase") == 2 and
      sim.var("_landings") >= 1,
      "fase=%d pontos=%d" % (sim.var("_flight_phase"),
      sim.varu("_score")))
check("pontos do circuito+pouso", sim.varu("_score") >= 700,
      str(sim.varu("_score")))
check("tela de avaliacao", sim.var("_game_state") == 2)
sim.press(5, 0x02)
sim.run(7)
check("volta ao titulo", sim.var("_game_state") == 0)

sim = start_keyboard()
sim.poke("_flight_phase", 1)
sim.poke("_alt_f", 20 * 16)
sim.poke("_spd_f", 110 * 16)
sim.poke("_pos_fx", 200 * 16)
sim.poke("_pos_fy", 100 * 16)
sim.poke("_pitch_deg", -12)
sim.poke("_throttle_pct", 0)
sim.run(6)
check("acidente no toque duro", sim.var("_flight_phase") == 3 and
      sim.var("_crashes") >= 1)

sim = start_keyboard()
sim.poke("_flight_phase", 1)
sim.poke("_alt_f", 800 * 16)
sim.poke("_spd_f", 35 * 16)
sim.poke("_pitch_deg", 10)
sim.poke("_throttle_pct", 0)
sim.run(3)
check("stall sinalizado e afundando", sim.var("_stall_flag") == 1 and
      sim.var("_vsi_fpm") < 0,
      "var=%d" % sim.var("_vsi_fpm"))

sim = Sim()
sim.run(4)
sim.press(1, 0x20)
sim.run(1)
check("modo joystick", sim.var("_control_joystick_mode") == 1)
sim.pressed[1] = 0x20 | 0x04
sim.run(7)
sim.pressed[1] = 0
check("joystick: potencia e decolagem",
      sim.var("_throttle_pct") >= 80 and
      sim.var("_flight_phase") == 1,
      "pot=%d fase=%d vel=%d" % (sim.var("_throttle_pct"),
      sim.var("_flight_phase"), sim.var("_speed_kt")))
t0 = sim.var("_throttle_pct")
sim.run(4)
check("joystick: soltar fogo reduz potencia",
      sim.var("_throttle_pct") < t0,
      "%d -> %d" % (t0, sim.var("_throttle_pct")))

print()
print("SMOKE %s: %d/%d verificacoes OK" %
      (MODE.upper(), sum(1 for c in checks if c), len(checks)))
sys.exit(0 if all(checks) else 1)
