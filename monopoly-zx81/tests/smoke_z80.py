#!/usr/bin/env python3
"""Smoke do MONOPOLY num emulador Z80.
Troca declarada: The Last of Us sem edicao ZX81;
substituto confirmado Monopoly (Work Force, ZX81,
1982). Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD),
AY e porta $80 simulados, IRQ 368 Hz, matriz
digitada de verdade, mesmo roteiro nas tres
versoes (CG6, RG6, SG6 pelo datasheet; EMU1000
nao renderiza SG6). Roteiro: titulo, ajuda,
dificuldade Z/X, inicio pelo teclado, rolar dados
e comprar so pela matriz (sem pokes no essencial)
ate o fim das 15 rodadas; joystick em maquina
fresca (fogo comeca/rola/compra, Q passa).
Requer z80 e Pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "monopoly-zx81"
MONO = "-mono" in BIN  # "monopoly" contem mono!
SG6 = "-sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/monopoly-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/monopoly-zx81-mono-screen.ppm" if MONO else
    "/tmp/monopoly-zx81-screen.ppm")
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
             "_games", "_difficulty", "_winner",
             "_end_reason", "_money", "_pos",
             "_owner", "_turn_player", "_phase",
             "_round_no", "_dice1", "_dice2",
             "_rolls", "_buys", "_rent_events",
             "_chances", "_taxes_paid",
             "_jail_visits", "_laps",
             "_frame_no", "_control_joystick_mode",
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


def tap(sim, ch, hold=1.5, wait=1.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(hold)
    sim.pressed[line] &= ~mask
    sim.run(wait)


def tap_panel(sim, ch):
    tap(sim, ch, hold=3.5, wait=3.5)


def short(sim, ch):
    tap(sim, ch, hold=0.8, wait=0.2)


def var_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def at(sim, name, idx):
    return var_at(sim, name, idx)


def play(sim, fire, down, max_iter=900, stop=None,
         pass_first=False):
    """Joga so digitando na matriz: fogo rola/compra
    (e paga a prisao), baixo passa na compra."""
    passed = False
    for _ in range(max_iter):
        if sim.var("_game_state") != 2:
            break
        if stop is not None and stop(sim):
            break
        phase = sim.var("_phase")
        if phase == 0:
            tap(sim, fire, hold=0.5, wait=0.3)
        elif phase == 2:
            if pass_first and not passed:
                tap(sim, down, hold=0.5, wait=0.3)
                passed = True
            else:
                tap(sim, fire, hold=0.5, wait=0.3)
        else:
            sim.run(0.3)
    return passed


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
save_images(sim, "/tmp/monopoly-title.ppm", PREVIEW_TITLE)
tap_panel(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_panel(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_panel(sim, "X")
check("X sobe dificuldade", sim.var("_difficulty") == 2)
tap_panel(sim, "Z")
check("Z volta dificuldade", sim.var("_difficulty") == 1)
tap(sim, "M", hold=0.6, wait=3.0)  # desenha o tabuleiro
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and at(sim, "_money", 0) == 1500
      and at(sim, "_money", 1) == 1500
      and sim.var("_round_no") == 1
      and sim.var("_phase") == 0,
      "state=%d money=%d/%d round=%d phase=%d" % (
          sim.var("_game_state"), at(sim, "_money", 0),
          at(sim, "_money", 1), sim.var("_round_no"),
          sim.var("_phase")))
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("cores do tabuleiro",
      sum(1 for c in cols if c > 0) >= 2, str(cols))
play(sim, "M", "A", max_iter=200,
     stop=lambda s: s.var("_buys") >= 1
     and s.var("_rolls") >= 4)
check("dados rolam e imovel e comprado",
      sim.var("_rolls") >= 4 and sim.var("_buys") >= 1
      and 1 <= sim.var("_dice1") <= 6
      and 1 <= sim.var("_dice2") <= 6,
      "rolls=%d buys=%d dados=%d,%d money=%d/%d" % (
          sim.var("_rolls"), sim.var("_buys"),
          sim.var("_dice1"), sim.var("_dice2"),
          at(sim, "_money", 0), at(sim, "_money", 1)))
owned = sum(1 for i in range(24)
            if at(sim, "_owner", i) >= 0)
check("dono registrado no tabuleiro", owned >= 1,
      "owned=%d" % owned)
play(sim, "M", "A", max_iter=1500)
check("partida termina com vencedor",
      sim.var("_game_state") == 3
      and sim.var("_winner") in (0, 1, 2)
      and sim.var("_rolls") >= 20,
      "state=%d winner=%d reason=%d rolls=%d "
      "buys=%d rent=%d chance=%d tax=%d jail=%d "
      "laps=%d money=%d/%d" % (
          sim.var("_game_state"), sim.var("_winner"),
          sim.var("_end_reason"), sim.var("_rolls"),
          sim.var("_buys"), sim.var("_rent_events"),
          sim.var("_chances"), sim.var("_taxes_paid"),
          sim.var("_jail_visits"), sim.var("_laps"),
          at(sim, "_money", 0), at(sim, "_money", 1)))
check("eventos do tabuleiro aconteceram",
      sim.var("_rent_events") + sim.var("_chances")
      + sim.var("_taxes_paid") + sim.var("_jail_visits")
      + sim.var("_laps") >= 1,
      "rent=%d chance=%d tax=%d jail=%d laps=%d" % (
          sim.var("_rent_events"), sim.var("_chances"),
          sim.var("_taxes_paid"), sim.var("_jail_visits"),
          sim.var("_laps")))
tap_panel(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca/rola/compra,
# Q (baixo do joystick 1) passa na primeira compra
sim = Sim()
sim.run(4.0)
tap(sim, "9", hold=0.6, wait=3.0)
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and at(sim, "_money", 0) == 1500)
passed = play(sim, "9", "Q", max_iter=300,
              stop=lambda s: s.var("_buys") >= 1
              and s.var("_rolls") >= 4,
              pass_first=True)
check("joystick rola, Q passa e fogo compra",
      passed and sim.var("_buys") >= 1
      and sim.var("_rolls") >= 4,
      "passed=%s buys=%d rolls=%d money=%d/%d" % (
          passed, sim.var("_buys"), sim.var("_rolls"),
          at(sim, "_money", 0), at(sim, "_money", 1)))
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
