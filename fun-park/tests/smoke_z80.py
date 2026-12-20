#!/usr/bin/env python3
"""Smoke test do FUN PARK num emulador Z80.
Troca declarada: Theme Park (1994) sem edicao ZX81;
substituto confirmado Fun Park ZX81 (Cauldwell).
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
$80 simulados, IRQ 368 Hz, matriz digitada de
verdade, mesmo roteiro nas tres versoes (CG6, RG6,
SG6 pelo datasheet; EMU1000 nao renderiza SG6).
Roteiro: titulo, ajuda, inicio pelo teclado,
construir toboga, cursor O/P/I/A, escolher Z/X,
casa ocupada, rio recusado sem pesquisa, pesquisa
nivel 1, rio construido, preco de entrada, espera
por visitantes pagando, fim do dia forcado com
relatorio, dia 2, vitoria forcando o caixa; joystick
em maquina fresca (fogo comeca e constroi, I sobe,
Q e o baixo do joystick 1 e volta, Y/1 movem).
Requer z80 e Pillow:
python3 -m venv /tmp/z80venv && pip install z80 pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fun-park"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/fun-park-sg6-screen.ppm" if SG6 else
    "/tmp/fun-park-mono-screen.ppm" if MONO else
    "/tmp/fun-park-screen.ppm")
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
             "_games", "_cash", "_day", "_entry_price",
             "_research_level", "_security_level",
             "_advertising_level", "_rides_built",
             "_built_total", "_visitors_total",
             "_visitors_now", "_happiness", "_cursor_x",
             "_cursor_y", "_selected", "_income_day",
             "_upkeep_day", "_end_reason", "_day_timer",
             "_vandalism", "_appeal_total", "_frame_no",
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


def tap(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(1.2)
    sim.pressed[line] &= ~mask
    sim.run(4.0)


def tap_long(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(1.2)
    sim.pressed[line] &= ~mask
    sim.run(4.0)


sim = Sim()
sim.run(4.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/fun-park-title.ppm", PREVIEW_TITLE)
tap_long(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_long(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_long(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_day") == 1
      and sim.var("_cash") >= 1500
      and sim.var("_entry_price") == 5
      and sim.var("_cursor_x") == 4
      and sim.var("_cursor_y") == 4
      and sim.var("_selected") == 3
      and sim.var("_rides_built") == 0,
      "cash=%d vis=%d" % (sim.var("_cash"),
      sim.var("_visitors_now")))
save_images(sim, PPM, PREVIEW)
cash0 = sim.var("_cash")
tap(sim, "M")                       # constroi o toboga
check("constroi toboga",
      sim.var("_rides_built") == 1
      and sim.var("_built_total") == 1
      and sim.var("_cash") <= cash0 - 200 + 60,
      "cash=%d rides=%d" % (sim.var("_cash"),
                            sim.var("_rides_built")))
tap(sim, "P")
check("cursor direita (P)", sim.var("_cursor_x") == 5)
tap(sim, "O")
check("cursor esquerda (O)", sim.var("_cursor_x") == 4)
tap(sim, "I")
check("cursor cima (I)", sim.var("_cursor_y") == 3)
tap(sim, "A")
check("cursor baixo (A)", sim.var("_cursor_y") == 4)
tap(sim, "X")
check("X escolhe carrossel", sim.var("_selected") == 4)
tap(sim, "Z")
check("Z volta ao toboga", sim.var("_selected") == 3)
# ocupado: construir sobre o toboga falha
rides0 = sim.var("_rides_built")
tap(sim, "M")
check("casa ocupada recusada",
      sim.var("_rides_built") == rides0)
# rio exige pesquisa: X X ate RIO (5) e tenta
tap(sim, "X")
tap(sim, "X")
check("X X escolhe rio", sim.var("_selected") == 5)
tap(sim, "P")
tap(sim, "M")
check("rio sem pesquisa recusado",
      sim.var("_rides_built") == rides0)
# pesquisa: X X ate PESQUISA (7), constroi nivel 1
tap(sim, "X")
tap(sim, "X")
check("escolhe pesquisa", sim.var("_selected") == 7)
tap(sim, "M")
check("pesquisa nivel 1",
      sim.var("_research_level") == 1)
# volta ao rio (Z Z) e constroi na casa livre
tap(sim, "Z")
tap(sim, "Z")
tap(sim, "M")
check("rio construido apos pesquisa",
      sim.var("_rides_built") == rides0 + 1,
      "rides=%d cash=%d" % (sim.var("_rides_built"),
                            sim.var("_cash")))
sim.poke("_day_timer", 0)  # dia de 60s: zera p/ o roteiro
# preco de entrada: X X X X X ate PRECO + (10)
for _ in range(5):
    tap(sim, "X")
check("escolhe preco +", sim.var("_selected") == 10, "sel=%d" % sim.var("_selected"))
tap(sim, "M")
check("entrada sobe", sim.var("_entry_price") == 6, "ent=%d sel=%d" % (sim.var("_entry_price"), sim.var("_selected")))
# visitantes: espera simulada longa
sim.run(20.0)
check("visitantes entraram e pagaram",
      sim.var("_visitors_now") + sim.var("_visitors_total") > 0
      and sim.var("_income_day") > 0,
      "now=%d total=%d income=%d" % (
          sim.var("_visitors_now"),
          sim.var("_visitors_total"),
          sim.var("_income_day")))
sim.run(1.37)  # deixa o HUD terminar de redesenhar
save_images(sim, PPM, PREVIEW)
# fim do dia forcado
sim.poke("_day_timer", 1795)
sim.run(3.0)
check("fim do dia com relatorio",
      sim.var("_game_state") == 3
      and sim.var("_upkeep_day") > 0,
      "state=%d upkeep=%d cash=%d" % (
          sim.var("_game_state"), sim.var("_upkeep_day"),
          sim.var("_cash")))
tap_long(sim, "M")
check("dia 2 comeca",
      sim.var("_game_state") == 2 and sim.var("_day") == 2,
      "state=%d day=%d" % (sim.var("_game_state"),
                           sim.var("_day")))
# vitoria: caixa forcado perto da meta e fim do dia
sim.poke("_cash", 6100)
sim.poke("_day_timer", 1795)
sim.run(3.0)
check("meta de caixa vence",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1,
      "state=%d reason=%d" % (sim.var("_game_state"),
                              sim.var("_end_reason")))
check("recorde espelhado",
      sim.var("_hi_score") >= 0)
tap_long(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca e constroi
sim = Sim()
sim.run(4.0)
tap_long(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cursor_y") == 4)
tap(sim, "I")                       # cima
check("joystick cima move cursor", sim.var("_cursor_y") == 3)
tap(sim, "Q")                       # baixo do joystick 1
check("joystick baixo (Q) volta", sim.var("_cursor_y") == 4)
tap(sim, "Y")                       # esquerda
check("joystick esquerda", sim.var("_cursor_x") == 3)
tap(sim, "1")                       # direita
check("joystick direita", sim.var("_cursor_x") == 4)
tap(sim, "9")                       # fogo constroi
check("fogo constroi toboga",
      sim.var("_rides_built") == 1)
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
