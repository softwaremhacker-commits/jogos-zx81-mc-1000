#!/usr/bin/env python3
"""Smoke test do FARMER num emulador Z80.
Troca declarada da sequencia 58: Prince of Persia
nao tem edicao ZX81 confirmada (Apple II/DOS/
consoles; Sinclair so Spectrum 128K nao oficial e
SAM Coupe) e entra Farmer (CCS, 1983, ZX81;
Spectrum: Corn Cropper): fazenda de trigo, 50 mil
e 30 acres para 250 mil em ativos, 3 decisoes por
mes. Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD),
AY e porta $80 simulados, IRQ 368 Hz, matriz
digitada de verdade, mesmo roteiro nas tres
versoes (CG6, RG6, SG6 pelo datasheet; EMU1000
nao renderiza SG6). Roteiro: titulo, ajuda, inicio
pelo teclado, cursor, plantar/adubar/pulverizar,
sem acoes, passar mes (lavoura cresce), irrigar,
amadurecer, colher, vender, comprar terra, vitoria
pela meta; joystick em maquina fresca (fogo comeca,
Q e o baixo do joystick 1 e desce o cursor, I sobe,
1/Y direita/esquerda, fogo confirma).
Requer z80 e Pillow:
python3 -m venv /tmp/z80venv && pip install z80 pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "farmer"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/farmer-sg6-screen.ppm" if SG6 else
    "/tmp/farmer-mono-screen.ppm" if MONO else
    "/tmp/farmer-screen.ppm")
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
             "_games", "_month", "_cash", "_land",
             "_wheat_stock", "_tractors", "_workers",
             "_crop_stage", "_crop_acres",
             "_actions_left", "_cursor",
             "_fertilised", "_sprayed", "_water",
             "_wheat_price", "_land_price",
             "_assets", "_decisions_done",
             "_harvests_total", "_months_done",
             "_end_reason", "_frame_no",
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
    sim.run(0.8)
    sim.pressed[line] &= ~mask
    sim.run(2.2)


def goto(sim, target):
    # cursor anda com P (proximo) / O (anterior)
    for _ in range(12):
        cur = sim.var("_cursor")
        if cur == target:
            return
        tap(sim, "P" if (target - cur) % 10 <= 5 else "O")


sim = Sim()
sim.run(3.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/farmer-title.ppm", PREVIEW_TITLE)
tap(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_cash") == 500
      and sim.var("_land") == 30
      and sim.var("_month") == 1
      and sim.var("_actions_left") == 3
      and sim.var("_crop_stage") == 0
      and sim.var("_assets") == 880,
      "cash=%d assets=%d" % (sim.var("_cash"),
                             sim.var("_assets")))
tap(sim, "P")
check("P desce o cursor", sim.var("_cursor") == 1)
tap(sim, "O")
check("O sobe o cursor", sim.var("_cursor") == 0)
tap(sim, "M")                       # plantar
check("plantar 30 acres",
      sim.var("_crop_stage") == 1
      and sim.var("_crop_acres") == 30
      and sim.var("_cash") == 470
      and sim.var("_actions_left") == 2,
      "cash=%d" % sim.var("_cash"))
goto(sim, 2)
tap(sim, "M")                       # adubar
check("adubar", sim.var("_fertilised") == 1
      and sim.var("_cash") == 450
      and sim.var("_actions_left") == 1)
goto(sim, 3)
tap(sim, "M")                       # pulverizar
check("pulverizar", sim.var("_sprayed") == 1
      and sim.var("_cash") == 430
      and sim.var("_actions_left") == 0)
goto(sim, 1)
cash0 = sim.var("_cash")
tap(sim, "M")                       # irrigar sem acoes
check("4a decisao recusada (3/mes)",
      sim.var("_actions_left") == 0
      and sim.var("_cash") == cash0
      and sim.var("_water") == 0)
goto(sim, 9)
tap(sim, "M")                       # passar o mes
check("passar mes: lavoura cresce",
      sim.var("_month") == 2
      and sim.var("_crop_stage") == 2
      and sim.var("_actions_left") == 3
      and sim.var("_months_done") == 1,
      "month=%d cash=%d" % (sim.var("_month"),
                            sim.var("_cash")))
save_images(sim, PPM, PREVIEW)
goto(sim, 1)
tap(sim, "M")                       # irrigar
check("irrigar", sim.var("_water") >= 2,
      "water=%d" % sim.var("_water"))
goto(sim, 9)
tap(sim, "M")
check("lavoura madura",
      sim.var("_month") == 3
      and sim.var("_crop_stage") == 3,
      "stage=%d" % sim.var("_crop_stage"))
goto(sim, 4)
tap(sim, "M")                       # colher
check("colher enche o estoque",
      sim.var("_harvests_total") == 1
      and sim.var("_crop_stage") == 0
      and sim.var("_wheat_stock") >= 30,
      "stock=%d" % sim.var("_wheat_stock"))
goto(sim, 5)
cash0 = sim.var("_cash")
tap(sim, "M")                       # vender
check("vender trigo",
      sim.var("_wheat_stock") == 0
      and sim.var("_cash") > cash0,
      "cash %d->%d" % (cash0, sim.var("_cash")))
goto(sim, 6)
tap(sim, "M")                       # comprar terra
check("comprar terra +5",
      sim.var("_land") == 35,
      "land=%d cash=%d" % (sim.var("_land"),
                           sim.var("_cash")))
# vitoria: caixa alto + uma decisao fecha a meta
sim.poke("_cash", 3000)
sim.poke("_actions_left", 3)
goto(sim, 8)
tap(sim, "M")                       # contratar
check("meta de 250 mil vence",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1
      and sim.var("_assets") >= 2500,
      "assets=%d" % sim.var("_assets"))
check("recorde espelhado",
      sim.var("_hi_score") >= sim.var("_score"))
tap(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca e confirma
sim = Sim()
sim.run(3.0)
tap(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_crop_stage") == 0)
tap(sim, "Q")                       # baixo do joystick 1
check("joystick baixo (Q) desce cursor",
      sim.var("_cursor") == 1)
tap(sim, "I")                       # cima
check("joystick cima sobe cursor",
      sim.var("_cursor") == 0)
tap(sim, "1")                       # direita
check("joystick direita desce cursor",
      sim.var("_cursor") == 1)
tap(sim, "Y")                       # esquerda
check("joystick esquerda sobe cursor",
      sim.var("_cursor") == 0)
tap(sim, "9")                       # fogo confirma plantar
check("fogo confirma plantar",
      sim.var("_crop_stage") == 1
      and sim.var("_cash") == 470)
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
