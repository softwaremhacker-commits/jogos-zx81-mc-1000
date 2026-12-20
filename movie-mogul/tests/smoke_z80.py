#!/usr/bin/env python3
"""Smoke do MOVIE MOGUL num emulador Z80.
Troca declarada: Chrono Trigger (1995, Super Nintendo)
sem edicao ZX81; substituto confirmado Movie Mogul
(Carnell Software, ZX81, ZX Compendium 1983).
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, dificuldade Z/X, inicio pelo teclado,
cursor A/I/P/O, roteiro, genero da moda, diretor,
ator, atriz, gasto sem dinheiro recusado, 5 dias de
filmagem, estreia com lucro/prejuizo, fim de temporada
forcando o filme 5, falencia forcando caixa baixo;
joystick em maquina fresca (fogo comeca e confirma,
Y/1/Q/I movem o cursor). Requer z80 e Pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "movie-mogul"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/movie-mogul-sg6-screen.ppm" if SG6 else
    "/tmp/movie-mogul-mono-screen.ppm" if MONO else
    "/tmp/movie-mogul-screen.ppm")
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
             "_games", "_difficulty", "_film_no",
             "_phase", "_cursor", "_cash",
             "_start_cash", "_spent", "_quality",
             "_day_no", "_trend_genre", "_chosen_genre",
             "_revenue", "_profit", "_films_done",
             "_hits", "_flops", "_choices",
             "_end_reason",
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


def tap(sim, ch, hold=1.5, wait=0.7):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(hold)
    sim.pressed[line] &= ~mask
    sim.run(wait)


def tap_panel(sim, ch):
    tap(sim, ch, hold=3.5, wait=3.5)


def confirm(sim):
    tap(sim, "M", hold=0.6, wait=2.0)


def cheap_film(sim):
    # roteiro, genero, diretor, ator, atriz, 5 dias
    for _ in range(10):
        confirm(sim)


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
save_images(sim, "/tmp/movie-mogul-title.ppm", PREVIEW_TITLE)
tap_panel(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_panel(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_panel(sim, "X")
check("X sobe dificuldade", sim.var("_difficulty") == 2)
tap_panel(sim, "Z")
check("Z volta dificuldade", sim.var("_difficulty") == 1)
tap_panel(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_cash") == 200
      and sim.var("_film_no") == 1
      and sim.var("_phase") == 0
      and sim.var("_cursor") == 0,
      "state=%d cash=%d film=%d phase=%d" % (
          sim.var("_game_state"), sim.var("_cash"),
          sim.var("_film_no"), sim.var("_phase")))
f0 = sim.var("_frame_no")
while sim.var("_frame_no") == f0:
    sim.run(0.02)
save_images(sim, PPM, PREVIEW)
tap(sim, "A")
check("cursor desce (A)", sim.var("_cursor") == 1,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "I")
check("cursor sobe (I)", sim.var("_cursor") == 0,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "P")
check("cursor direita (P)", sim.var("_cursor") == 1,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "O")
check("cursor esquerda (O)", sim.var("_cursor") == 0,
      "cursor=%d" % sim.var("_cursor"))
# roteiro BOM (cursor 1, custo 30, qualidade 40)
tap(sim, "P")
confirm(sim)
check("compra roteiro",
      sim.var("_phase") == 1
      and sim.var("_cash") == 170
      and sim.var("_spent") == 30
      and sim.var("_quality") == 40,
      "phase=%d cash=%d spent=%d qual=%d" % (
          sim.var("_phase"), sim.var("_cash"),
          sim.var("_spent"), sim.var("_quality")))
# genero da moda
trend = sim.var("_trend_genre")
for _ in range(trend):
    tap(sim, "A")
confirm(sim)
check("genero da moda",
      sim.var("_phase") == 2
      and sim.var("_chosen_genre") == trend
      and sim.var("_quality") == 65,
      "phase=%d genre=%d trend=%d qual=%d" % (
          sim.var("_phase"), sim.var("_chosen_genre"),
          trend, sim.var("_quality")))
# diretor SEGURO (cursor 1, custo 30, qualidade 30)
tap(sim, "P")
confirm(sim)
check("contrata diretor",
      sim.var("_phase") == 3
      and sim.var("_cash") == 140
      and sim.var("_quality") == 95,
      "phase=%d cash=%d qual=%d" % (
          sim.var("_phase"), sim.var("_cash"),
          sim.var("_quality")))
# ator FAMOSO (cursor 1, custo 25, qualidade 25)
tap(sim, "P")
confirm(sim)
check("contrata ator",
      sim.var("_phase") == 4
      and sim.var("_cash") == 115
      and sim.var("_quality") == 120,
      "phase=%d cash=%d qual=%d" % (
          sim.var("_phase"), sim.var("_cash"),
          sim.var("_quality")))
# atriz NOVA (cursor 0, custo 5, qualidade 5)
confirm(sim)
check("contrata atriz e filma",
      sim.var("_phase") == 5
      and sim.var("_cash") == 110
      and sim.var("_quality") == 125
      and sim.var("_day_no") == 0,
      "phase=%d cash=%d qual=%d day=%d" % (
          sim.var("_phase"), sim.var("_cash"),
          sim.var("_quality"), sim.var("_day_no")))
# gasto sem dinheiro recusado: EFEITOS custa 60
sim.poke("_cash", 40)
for _ in range(3):
    tap(sim, "A")
confirm(sim)
check("sem dinheiro recusa",
      sim.var("_phase") == 5
      and sim.var("_day_no") == 0
      and sim.var("_cash") == 40,
      "phase=%d day=%d cash=%d cursor=%d" % (
          sim.var("_phase"), sim.var("_day_no"),
          sim.var("_cash"), sim.var("_cursor")))
sim.poke("_cash", 110)
tap(sim, "A")          # gira de EFEITOS para ECONOMIA
confirm(sim)
check("primeiro dia gravado",
      sim.var("_day_no") == 1
      and sim.var("_game_state") == 2,
      "day=%d state=%d" % (sim.var("_day_no"),
                           sim.var("_game_state")))
for _ in range(4):
    confirm(sim)
check("estreia apos 5 dias",
      sim.var("_game_state") == 3
      and sim.var("_films_done") == 1
      and sim.var("_revenue") > 0
      and sim.var("_profit")
          == sim.var("_revenue") - sim.var("_spent")
      and sim.var("_hits") + sim.var("_flops") == 1,
      "state=%d films=%d rev=%d profit=%d spent=%d" % (
          sim.var("_game_state"), sim.var("_films_done"),
          sim.var("_revenue"), sim.var("_profit"),
          sim.var("_spent")))
# fim de temporada forcando o filme 5
sim.poke("_film_no", 5)
tap_panel(sim, "M")
check("fim de temporada",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 2,
      "state=%d end=%d" % (sim.var("_game_state"),
                           sim.var("_end_reason")))
tap_panel(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
# falencia: filme barato, caixa forcado baixo na estreia
tap_panel(sim, "M")
check("nova temporada",
      sim.var("_game_state") == 2
      and sim.var("_cash") == 200
      and sim.var("_film_no") == 1)
cheap_film(sim)
check("segunda estreia",
      sim.var("_game_state") == 3
      and sim.var("_films_done") == 1,
      "state=%d films=%d" % (sim.var("_game_state"),
                             sim.var("_films_done")))
sim.poke("_cash", 5)
tap_panel(sim, "M")
check("falencia sem caixa",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1,
      "state=%d end=%d" % (sim.var("_game_state"),
                           sim.var("_end_reason")))
tap_panel(sim, "M")
check("falencia volta ao titulo",
      sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca
sim = Sim()
sim.run(4.0)
tap_panel(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cash") == 200)
tap(sim, "Y")   # esquerda: gira para a ultima opcao
check("joystick esquerda gira cursor",
      sim.var("_cursor") == 2,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "1")   # direita: volta a primeira
check("joystick direita gira cursor",
      sim.var("_cursor") == 0,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "Q")   # Q = baixo do joystick 1
check("joystick baixo (Q) desce cursor",
      sim.var("_cursor") == 1,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "I")   # cima
check("joystick cima sobe cursor",
      sim.var("_cursor") == 0,
      "cursor=%d" % sim.var("_cursor"))
tap(sim, "9", hold=0.6, wait=2.0)   # fogo confirma
check("fogo do joystick confirma roteiro",
      sim.var("_phase") == 1
      and sim.var("_cash") == 190
      and sim.var("_choices") == 1,
      "phase=%d cash=%d choices=%d" % (
          sim.var("_phase"), sim.var("_cash"),
          sim.var("_choices")))
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
