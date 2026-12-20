#!/usr/bin/env python3
"""Smoke TOWER OF HANOI (ZX81 1983 16K; Towers of Hanoi Logical Computers ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado 1/2/3+O/P+M, pino vazio, maior sobre menor, cancelar, desfazer, solucao otima de 3 discos em 7 movimentos, vitoria, proxima torre de 4, pausa, reiniciar e joystick 1 (Q cancela, fogo levanta/solta) resolvendo tambem em 7."""

import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "tower-of-hanoi"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tower-of-hanoi-sg6-screen.ppm" if SG6 else
    "/tmp/tower-of-hanoi-mono-screen.ppm" if MONO else
    "/tmp/tower-of-hanoi-screen.ppm")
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
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_exit_x", "_exit_y", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ticks", "_ndisks", "_moves_no",
             "_min_moves", "_held_disk", "_held_from",
             "_cursor_peg", "_target_peg", "_peg_h",
             "_peg_disk", "_errors_no", "_undo_ok",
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
        self.ay_regs[7] = 0xFF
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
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
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask



def peg_h(sim, p):
    addr = symbols["_peg_h"] + 2 * p
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def peg_disk(sim, p, i):
    addr = symbols["_peg_disk"] + 2 * (p * 7 + i)
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def tap_m(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(1.2)


def move_key(sim, a, b):
    tap_m(sim, str(a))
    tap_m(sim, "M")
    tap_m(sim, str(b))
    tap_m(sim, "M")


def goto_peg_joy(sim, p):
    for _ in range(6):
        if sim.var("_cursor_peg") == p:
            break
        if sim.var("_cursor_peg") < p:
            hold(sim, "1", 0.3)
        else:
            hold(sim, "Y", 0.3)
        sim.run(0.3)


def move_joy(sim, a, b):
    # com realimentacao, como um jogador: na
    # SG6 o redesenho e mais lento e um toque
    # pode cair entre duas varreduras
    goto_peg_joy(sim, a - 1)
    for _ in range(4):
        if sim.var("_held_disk") != 0:
            break
        tap_m(sim, "9")
    goto_peg_joy(sim, b - 1)
    for _ in range(4):
        if sim.var("_held_disk") == 0:
            break
        tap_m(sim, "9")


def wait_drawn(sim, rows, thresh=60):
    # na SG6 o redesenho do painel e lento:
    # espera a faixa de texto estar desenhada
    # antes de salvar o preview
    if not SG6:
        return
    for _ in range(60):
        n = 0
        for ey in rows:
            for ex in range(64):
                if sim.pixel(ex, ey) != 4:
                    n += 1
        if n > thresh:
            return
        sim.run(0.2)


OPT3 = [(1, 3), (1, 2), (3, 2), (1, 3),
        (2, 1), (2, 3), (1, 3)]

sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
wait_drawn(sim, range(0, 7))
save_images(sim, "/tmp/tower-of-hanoi-title.ppm",
            PREVIEW_TITLE)

# opcoes: 5 -> 6 -> 7 -> 3 discos
tap_fast(sim, "A"); tap_fast(sim, "A"); tap_fast(sim, "A")
check("A 3 discos", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z meta volta ao pino 3", sim.var("_game_state") == 0)
tap_fast(sim, "2")
check("2 desfazer desligado", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 desfazer ligado", sim.var("_players_mode") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(2.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("torre de 3 no pino 1",
      sim.var("_ndisks") == 3
      and peg_h(sim, 0) == 3 and peg_h(sim, 1) == 0
      and peg_h(sim, 2) == 0
      and peg_disk(sim, 0, 0) == 3
      and peg_disk(sim, 0, 2) == 1)
check("minimo 7 meta pino 3",
      sim.var("_min_moves") == 7
      and sim.var("_target_peg") == 2
      and sim.var("_moves_no") == 0)
wait_drawn(sim, list(range(0, 3)) + list(range(44, 48)), 130)
save_images(sim, PPM, PREVIEW)

t0 = sim.var("_time_left")
sim.run(2.5)
check("timer andando", sim.var("_time_left") > t0,
      "t=%d->%d" % (t0, sim.var("_time_left")))

hold(sim, "P", 0.35)
check("P cursor direita", sim.var("_cursor_peg") == 1)
sim.run(0.8)
hold(sim, "O", 0.35)
check("O cursor esquerda", sim.var("_cursor_peg") == 0)

# pino vazio
tap_m(sim, "2"); tap_m(sim, "M")
check("pino vazio erra sem levantar",
      sim.var("_errors_no") == 1
      and sim.var("_held_disk") == 0
      and sim.var("_moves_no") == 0)
tap_m(sim, "1")

# maior sobre menor: disco1 -> pino2, disco2 tenta pino2
move_key(sim, 1, 2)
check("primeiro movimento", sim.var("_moves_no") == 1
      and peg_h(sim, 1) == 1 and peg_disk(sim, 1, 0) == 1)
tap_m(sim, "1"); tap_m(sim, "M")
check("levantou disco 2", sim.var("_held_disk") == 2
      and peg_h(sim, 0) == 1)
tap_m(sim, "2"); tap_m(sim, "M")
check("maior sobre menor recusado",
      sim.var("_errors_no") == 2
      and sim.var("_held_disk") == 2
      and sim.var("_moves_no") == 1
      and peg_h(sim, 1) == 1)
tap_m(sim, "Z")
check("Z cancela e devolve",
      sim.var("_held_disk") == 0 and peg_h(sim, 0) == 2
      and peg_disk(sim, 0, 1) == 2)
tap_m(sim, "U")
check("U desfaz o movimento",
      sim.var("_moves_no") == 0 and peg_h(sim, 0) == 3
      and peg_h(sim, 1) == 0 and sim.var("_undo_ok") == 0)

# solucao otima de 3 discos: 7 movimentos
for i, (a, b) in enumerate(OPT3):
    move_key(sim, a, b)
    if i < 6:
        check("movimento %d de 7" % (i + 1),
              sim.var("_moves_no") == i + 1
              and sim.var("_game_state") == 2)
check("vitoria em 7 movimentos",
      sim.var("_game_state") == 4
      and sim.var("_moves_no") == 7
      and peg_h(sim, 2) == 3
      and peg_disk(sim, 2, 0) == 3
      and peg_disk(sim, 2, 2) == 1,
      "mov=%d estado=%d" % (sim.var("_moves_no"),
                            sim.var("_game_state")))
check("pontos otimo 800", sim.var("_score") == 800,
      "pts=%d" % sim.var("_score"))
check("recorde guardado", sim.var("_hi_score") == 800)

sim.run(1.0); tap(sim, "M"); sim.run(2.0)
check("segue torre de 4 discos",
      sim.var("_game_state") == 2
      and sim.var("_ndisks") == 4
      and sim.var("_min_moves") == 15
      and peg_h(sim, 0) == 4,
      "discos=%d min=%d" % (sim.var("_ndisks"),
                            sim.var("_min_moves")))

for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)

move_key(sim, 1, 2)
tap_m(sim, "R")
check("R reinicia a torre",
      sim.var("_moves_no") == 0 and peg_h(sim, 0) == 4
      and peg_h(sim, 1) == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick 1: mesma solucao otima
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "A"); tap_fast(sim2, "A"); tap_fast(sim2, "A")
tap(sim2, "9"); sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_ndisks") == 3)
hold(sim2, "1", 0.35)
check("1 direita (joy)", sim2.var("_cursor_peg") == 1)
sim2.run(0.8)
hold(sim2, "Y", 0.35)
check("Y esquerda (joy)", sim2.var("_cursor_peg") == 0)
tap_m(sim2, "9")
check("fogo levanta (joy)", sim2.var("_held_disk") == 1)
tap_m(sim2, "Q")
check("Q cancela (joy)", sim2.var("_held_disk") == 0
      and peg_h(sim2, 0) == 3
      and sim2.var("_moves_no") == 0)
for a, b in OPT3:
    move_joy(sim2, a, b)
check("joystick resolve em 7",
      sim2.var("_game_state") == 4
      and sim2.var("_moves_no") == 7
      and peg_h(sim2, 2) == 3
      and sim2.var("_score") == 800,
      "mov=%d estado=%d pts=%d" % (
          sim2.var("_moves_no"), sim2.var("_game_state"),
          sim2.var("_score")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
