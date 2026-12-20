#!/usr/bin/env python3
"""Smoke test do BATTLE OF BRITAIN num emulador Z80.

Troca declarada da sequencia 52: Emlyn Hughes
International Soccer nao tem edicao ZX81 confirmada
(Audiogenic 1988; C64/CPC/Spectrum/ST/Amiga) e o
primeiro substituto, Star Soccer, ja estava sendo
convertido por outro agente da sequencia; entra
Battle of Britain (Microgame Simulations, 1981,
ZX81): mapa, dificuldade variavel, 9 esquadrões de
defesa, alvos e rotas de bombardeiros aleatorios.
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
$80 simulados, IRQ 368 Hz, matriz digitada de
verdade, mesmo roteiro nas tres versoes (CG6, RG6,
SG6 pelo datasheet; EMU1000 nao renderiza SG6).
Roteiro: titulo, A gira a dificuldade, ajuda,
inicio pelo teclado, piloto que so observa
variaveis e aperta teclas interceptando com os
esquadrões ate resistir aos 10 dias, em maquina
fresca so esperar (Londres cai ou dano alto),
volta ao titulo e joystick em maquina fresca
(Q = baixo do joystick 1 repara; cursor e
interceptacao pelo joystick)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "battle-of-britain"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/battle-of-britain-sg6-screen.ppm" if SG6 else
    "/tmp/battle-of-britain-mono-screen.ppm" if MONO else
    "/tmp/battle-of-britain-screen.ppm")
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
             "_day", "_games", "_wins",
             "_skill_mode", "_bombers_down",
             "_damage", "_london_hp",
             "_squadron_cursor", "_active_bombers",
             "_intercepts", "_targets_hit",
             "_end_reason", "_repairs", "_frame_no",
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


def goto_squadron(sim, target, right="P", left="O"):
    for _ in range(12):
        cur = sim.var("_squadron_cursor")
        if cur == target:
            return
        if (target - cur) % 9 <= 4:
            sim.press(right, 0.16)
        else:
            sim.press(left, 0.16)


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
sim.press("M", 0.4); sim.run(2.6)
check("inicio teclado: dia 1, Londres 100, incursao ativa",
      sim.var("_game_state") == 2
      and sim.var("_day") == 1
      and sim.var("_london_hp") == 100
      and sim.var("_active_bombers") >= 2
      and sim.var("_control_joystick_mode") == 0,
      "grupos=%d" % sim.var("_active_bombers"))
save_images(sim, PPM, PREVIEW)
# cursor pelo teclado
goto_squadron(sim, 4)
check("P move o cursor ate o esquadrão 5",
      sim.var("_squadron_cursor") == 4)
goto_squadron(sim, 0)
check("O move o cursor de volta ao esquadrão 1",
      sim.var("_squadron_cursor") == 0)
# espera/reabastece e repara pelo teclado
sim.press("I", 0.4); sim.run(2.2)
check("I espera e os bombardeiros avancam",
      sim.var("_game_state") == 2)
sim.press("A", 0.4); sim.run(1.2)
check("A repara o alvo mais danificado",
      sim.var("_repairs") == 1,
      "reparos=%d" % sim.var("_repairs"))

# piloto: intercepta rodando os esquadrões, so com teclas
shot_day = sim.var("_day")
for turn in range(280):
    if sim.var("_game_state") == 4:
        break
    if sim.var("_game_state") != 2:
        sim.run(0.4)
        continue
    if sim.var("_day") != shot_day:
        print("  dia %d: abatidos=%d dano=%d Londres=%d"
              % (sim.var("_day"),
                 sim.var("_bombers_down"),
                 sim.var("_damage"),
                 sim.var("_london_hp")))
        shot_day = sim.var("_day")
    # esquadrão da vez em rodizio; se sem combustivel,
    # o jogo avisa e o piloto espera um turno
    goto_squadron(sim, turn % 9)
    before = sim.var("_intercepts")
    sim.press("M", 0.3); sim.run(1.1)
    if sim.var("_game_state") == 4:
        break
    if sim.var("_intercepts") == before:
        sim.press("I", 0.3); sim.run(1.1)
check("piloto resiste aos 10 dias",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1
      and sim.var("_wins") == 1,
      "estado=%d motivo=%d dia=%d abatidos=%d "
      "dano=%d Londres=%d"
      % (sim.var("_game_state"),
         sim.var("_end_reason"), sim.var("_day"),
         sim.var("_bombers_down"),
         sim.var("_damage"), sim.var("_london_hp")))
check("piloto abate bombardeiros interceptando",
      sim.var("_bombers_down") >= 20
      and sim.var("_intercepts") >= 15,
      "abatidos=%d interceptacoes=%d"
      % (sim.var("_bombers_down"),
         sim.var("_intercepts")))
sim.run(1.5)
check("tela de jogo com cores (preview salvo)",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
sim.run(1.2)
sim.press("M", 0.6); sim.run(0.8)
check("fim de jogo volta ao titulo",
      sim.var("_game_state") == 0)

# maquina fresca: so esperar deixa bombardear
hard = Sim()
hard.run(3.0)
hard.press("M", 0.4); hard.run(1.2)
check("maquina fresca comeca o dia 1",
      hard.var("_game_state") == 2
      and hard.var("_london_hp") == 100)
for _ in range(160):
    if hard.var("_game_state") == 4:
        break
    hard.press("I", 0.25); hard.run(0.9)
print("  passivo: dia=%d dano=%d Londres=%d alvos=%d"
      % (hard.var("_day"), hard.var("_damage"),
         hard.var("_london_hp"),
         hard.var("_targets_hit")))
check("so esperar perde ou sofre dano pesado",
      hard.var("_game_state") == 4
      and hard.var("_end_reason") in (2, 3)
      or hard.var("_damage") >= 150,
      "estado=%d motivo=%d dano=%d Londres=%d"
      % (hard.var("_game_state"),
         hard.var("_end_reason"),
         hard.var("_damage"),
         hard.var("_london_hp")))

# joystick em maquina fresca: 1/Y escolhe, Q repara,
# fogo intercepta
joy = Sim()
joy.run(3.0)
joy.press("9", 0.4); joy.run(3.6)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_day") == 1)
joy.press("1", 0.4); joy.run(0.6)
check("joystick direita escolhe o esquadrão 2",
      joy.var("_squadron_cursor") == 1,
      "cursor=%d" % joy.var("_squadron_cursor"))
joy.press("Y", 0.4); joy.run(0.6)
check("joystick esquerda volta ao esquadrão 1",
      joy.var("_squadron_cursor") == 0)
joy.press("Q", 0.4); joy.run(1.2)
check("Q e o baixo do joystick 1 (repara)",
      joy.var("_repairs") == 1,
      "reparos=%d" % joy.var("_repairs"))
for turn in range(14):
    if joy.var("_intercepts") >= 3:
        break
    goto_squadron(joy, turn % 9, right="1", left="Y")
    joy.press("9", 0.3); joy.run(1.1)
check("joystick intercepta bombardeiros",
      joy.var("_intercepts") >= 3,
      "interceptacoes=%d abatidos=%d"
      % (joy.var("_intercepts"),
         joy.var("_bombers_down")))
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
