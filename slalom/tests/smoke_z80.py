#!/usr/bin/env python3
"""Smoke test do SLALOM num emulador Z80.

Troca declarada da sequencia 50: Winter Games nao
tem edicao ZX81 confirmada (Epyx 1985; Spectrum
48K U.S. Gold 1986); entra Slalom, classico ZX81
de esqui por seis portas com teclas 7/6. Mesmo
harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
$80 simulados, IRQ 368 Hz, matriz digitada de
verdade, mesmo roteiro nas tres versoes (CG6,
RG6, SG6 pelo datasheet; EMU1000 nao renderiza
SG6). Roteiro: titulo, A gira a dificuldade,
ajuda, inicio pelo teclado, subir/descer (I/A e
7/6), posicao de corrida com fogo, piloto que so
observa variaveis e aperta teclas guiando o
esquiador pelas portas das 5 descidas ate vencer,
em maquina fresca bater nos postes ate perder as
3 vidas, volta ao titulo e joystick em maquina
fresca (Q = baixo do joystick 1; fogo corre e o
piloto passa uma porta com Q/I)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "slalom"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/slalom-sg6-screen.ppm" if SG6 else
    "/tmp/slalom-mono-screen.ppm" if MONO else
    "/tmp/slalom-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_run_no", "_lives", "_games", "_wins",
             "_gates_passed", "_gates_missed",
             "_crashes", "_next_gate", "_skier_x",
             "_skier_y", "_skill_mode",
             "_end_reason", "_time_sec",
             "_run_bonus", "_tuck_frames", "_medal",
             "_gate_y", "_frame_no",
             "_last_score_shown",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def gate_center(sim, i):
    addr = symbols["_gate_y"] + 2 * i
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def steer(sim, target, up="I", down="A", sec=0.15):
    """Um passo de piloto: aperta subir/descer rumo
    ao centro da porta (so observa variaveis)."""
    y = sim.var("_skier_y") + 5
    set_key(sim, up, y > target + 2)
    set_key(sim, down, y < target - 2)
    sim.run(sec)
    set_key(sim, up, False)
    set_key(sim, down, False)


def pilot(sim, up="I", down="A", fire="M",
          until=None, max_steps=900, shot=None):
    """Joga de verdade: posicao de corrida segurada,
    guia pelas portas, continua entre descidas."""
    set_key(sim, fire, True)
    for _ in range(max_steps):
        st = sim.var("_game_state")
        if until is not None and until(sim):
            break
        if st == 5:
            break
        if st == 3:
            set_key(sim, fire, False)
            sim.run(0.4)
            sim.press(fire, 0.5)
            set_key(sim, fire, True)
            continue
        if st == 4:
            sim.run(0.4)
            continue
        if st != 2:
            sim.run(0.3)
            continue
        ng = sim.var("_next_gate")
        target = gate_center(sim, ng) if ng < 6 else 104
        # posicao de corrida so alinhado com a porta;
        # desalinhado, solta o fogo para conseguir virar
        aligned = abs(sim.var("_skier_y") + 5 - target) < 9
        set_key(sim, fire, aligned)
        steer(sim, target, up, down, sec=0.1)
        if (shot is not None
                and sim.var("_gates_passed") >= 2
                and sim.var("_last_score_shown")
                == sim.var("_score")):
            save_images(sim, PPM, PREVIEW)
            shot = None
    set_key(sim, fire, False)
    set_key(sim, up, False)
    set_key(sim, down, False)
    sim.run(0.5)


check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sim.var("_skill_mode") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
sim.run(0.5)
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("A", 0.7); sim.run(0.5)
check("A muda a dificuldade 1-2",
      sim.var("_skill_mode") == 2
      and sim.var("_game_state") == 0,
      "dif=%d" % sim.var("_skill_mode"))
sim.press("A", 0.7); sim.run(0.5)
sim.press("A", 0.7); sim.run(0.5)
check("A gira a dificuldade de volta a 1",
      sim.var("_skill_mode") == 1,
      "dif=%d" % sim.var("_skill_mode"))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.4); sim.run(0.1)
check("inicio teclado: descida 1, 3 vidas, "
      "6 portas a passar",
      sim.var("_game_state") == 2
      and sim.var("_run_no") == 1
      and sim.var("_lives") == 3
      and sim.var("_next_gate") == 0
      and sim.var("_score") == 0
      and sim.var("_control_joystick_mode") == 0,
      "x=%d y=%d porta0=%d"
      % (sim.var("_skier_x"), sim.var("_skier_y"),
         gate_center(sim, 0)))
y0 = sim.var("_skier_y")
set_key(sim, "A", True); sim.run(0.35)
set_key(sim, "A", False)
check("A desce o esquiador",
      sim.var("_skier_y") > y0 + 4,
      "y %d->%d" % (y0, sim.var("_skier_y")))
y1 = sim.var("_skier_y")
set_key(sim, "7", True); sim.run(0.35)
set_key(sim, "7", False)
check("7 sobe o esquiador (tecla do original)",
      sim.var("_skier_y") < y1 - 4,
      "y %d->%d" % (y1, sim.var("_skier_y")))
y2 = sim.var("_skier_y")
set_key(sim, "6", True); sim.run(0.25)
set_key(sim, "6", False)
check("6 desce o esquiador (tecla do original)",
      sim.var("_skier_y") > y2 + 3,
      "y %d->%d" % (y2, sim.var("_skier_y")))
# volta ao centro da primeira porta antes de correr
for _ in range(20):
    if abs(sim.var("_skier_y") + 5
           - gate_center(sim, 0)) < 4:
        break
    steer(sim, gate_center(sim, 0), sec=0.1)
x0 = sim.var("_skier_x")
set_key(sim, "M", True); sim.run(0.8)
set_key(sim, "M", False)
check("fogo e posicao de corrida (avanca mais)",
      sim.var("_tuck_frames") >= 8
      and sim.var("_skier_x") > x0 + 4,
      "x %d->%d tuck=%d"
      % (x0, sim.var("_skier_x"),
         sim.var("_tuck_frames")))
# piloto completa as 5 descidas guiando pelas portas
pilot(sim, shot=True)
check("piloto completa as 5 descidas e vence",
      sim.var("_game_state") == 5
      and sim.var("_end_reason") == 1
      and sim.var("_wins") == 1
      and sim.var("_run_no") == 5,
      "estado=%d motivo=%d pt=%d"
      % (sim.var("_game_state"),
         sim.var("_end_reason"), sim.var("_score")))
check("portas passadas e placar do piloto",
      sim.var("_gates_passed") >= 20
      and sim.var("_score") >= 2000
      and sim.var("_medal") >= 1,
      "portas=%d/30 quedas=%d pt=%d medalha=%d"
      % (sim.var("_gates_passed"),
         sim.var("_crashes"), sim.var("_score"),
         sim.var("_medal")))
check("tela de jogo com cores (preview salvo)",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))

# maquina fresca: mirar longe das portas ate cair 3x
hard = Sim()
hard.run(3.0)
hard.press("M", 0.7); hard.run(0.3)
check("maquina fresca comeca a descida",
      hard.var("_game_state") == 2
      and hard.var("_lives") == 3)
for _ in range(600):
    st = hard.var("_game_state")
    if st == 5:
        break
    if st == 3:
        hard.press("M", 0.5)
        continue
    if st == 4:
        hard.run(0.4)
        continue
    if st != 2:
        hard.run(0.3)
        continue
    ng = hard.var("_next_gate")
    if ng < 6:
        # extremo oposto ao centro da porta
        target = 170 if gate_center(hard, ng) < 104 else 40
    else:
        target = 104
    steer(hard, target)
hard.run(0.5)
check("bater nos postes custa as 3 vidas",
      hard.var("_game_state") == 5
      and hard.var("_end_reason") == 2
      and hard.var("_lives") <= 0
      and hard.var("_crashes") >= 3,
      "estado=%d motivo=%d vidas=%d quedas=%d"
      % (hard.var("_game_state"),
         hard.var("_end_reason"), hard.var("_lives"),
         hard.var("_crashes")))
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

joy = Sim()
joy.run(3.0)
joy.press("9", 0.4); joy.run(0.1)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3)
y0 = joy.var("_skier_y")
set_key(joy, "Q", True); joy.run(0.35)
set_key(joy, "Q", False)
check("Q e o baixo do joystick 1 (desce)",
      joy.var("_skier_y") > y0 + 4,
      "y %d->%d" % (y0, joy.var("_skier_y")))
y1 = joy.var("_skier_y")
set_key(joy, "I", True); joy.run(0.35)
set_key(joy, "I", False)
check("joystick I sobe",
      joy.var("_skier_y") < y1 - 4,
      "y %d->%d" % (y1, joy.var("_skier_y")))
pilot(joy, up="I", down="Q", fire="9",
      until=lambda s: s.var("_gates_passed") >= 2,
      max_steps=200)
check("joystick passa portas em posicao de corrida",
      joy.var("_gates_passed") >= 2
      and joy.var("_tuck_frames") > 10
      and joy.var("_score") >= 200,
      "portas=%d pt=%d tuck=%d"
      % (joy.var("_gates_passed"), joy.var("_score"),
         joy.var("_tuck_frames")))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d/%d" % (sim.direction_violations,
                    hard.direction_violations,
                    joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
