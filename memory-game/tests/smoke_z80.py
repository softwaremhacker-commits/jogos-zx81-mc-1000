#!/usr/bin/env python3
"""Smoke MEMORY GAME (ZX81, lista NVG/WOS memory.p; INDEX TSLIB: MEMORY.P, a memory game, seems too fast). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, teclado O/P/A/Z movendo o cursor, sequencia exibida e repetida celula a celula lendo seq_cells, pausa, bonus, nivel 2 com sequencia maior, erros custando vidas ate o fim do jogo e joystick 1 (Q=baixo, fogo escolhe)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "memory-game"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/memory-game-sg6-screen.ppm" if SG6 else
    "/tmp/memory-game-mono-screen.ppm" if MONO else
    "/tmp/memory-game-screen.ppm")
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
             "_deaths", "_hits_no", "_quota_no",
             "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_errors_no", "_speed_opt",
             "_seq_cells", "_ticks", "__BSS_END_head"):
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




def seq_of(sim):
    out = []
    base = symbols["_seq_cells"]
    for i in range(sim.var("_quota_no")):
        v = sim.m.memory[base + 2 * i] | \
            (sim.m.memory[base + 2 * i + 1] << 8)
        out.append(v)
    return out


def wait_phase(sim, phase, tries=80):
    for _ in range(tries):
        if sim.var("_phase_no") == phase and \
                sim.var("_game_state") == 2:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == phase


def goto_cell(sim, idx, joy=False):
    tx, ty = idx % 3, idx // 3
    for _ in range(8):
        cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            tap_fast(sim, "1" if joy else "P")
        elif cx > tx:
            tap_fast(sim, "Y" if joy else "O")
        elif cy < ty:
            tap_fast(sim, "Q" if joy else "Z")
        else:
            tap_fast(sim, "I" if joy else "A")
    return sim.var("_cell_x") == tx and \
        sim.var("_cell_y") == ty


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/memory-game-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

tap_fast(sim, "A")
check("A dificil", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A facil", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z")
check("Z vidas 5", sim.var("_players_mode") == 1)
tap_fast(sim, "Z")
check("Z vidas 3", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 rapido ligado", sim.var("_speed_opt") == 1)
tap_fast(sim, "2")
check("2 rapido desligado", sim.var("_speed_opt") == 0)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("3 vidas nivel 1 seq 3", sim.var("_lives") == 3
      and sim.var("_level_no") == 1
      and sim.var("_quota_no") == 3,
      "seq=%s" % (seq_of(sim),))
check("fase observe", sim.var("_phase_no") == 0)
check("cursor no centro", sim.var("_cell_x") == 1
      and sim.var("_cell_y") == 1)
check("espera repetir", wait_phase(sim, 1),
      "fase=%d" % sim.var("_phase_no"))
save_images(sim, PPM, PREVIEW)

hold(sim, "O", 0.35); sim.run(0.3)
check("O esquerda", sim.var("_cell_x") == 0)
hold(sim, "P", 0.35); sim.run(0.3)
check("P direita", sim.var("_cell_x") == 1)
hold(sim, "A", 0.35); sim.run(0.3)
check("A sobe", sim.var("_cell_y") == 0)
hold(sim, "Z", 0.35); sim.run(0.3)
check("Z desce", sim.var("_cell_y") == 1)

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
check("pausa volta", sim.var("_game_state") == 2
      and sim.var("_phase_no") == 1)

seq = seq_of(sim)
solved = True
for pos in range(len(seq)):
    if not goto_cell(sim, seq[pos]):
        solved = False
        break
    tap_fast(sim, "M")
    sim.run(0.4)
    if pos < len(seq) - 1 and sim.var("_hits_no") != pos + 1:
        solved = False
        break
check("repetiu a sequencia", solved
      and sim.var("_hits_no") == len(seq),
      "seq=%s acertos=%d" % (seq, sim.var("_hits_no")))
for _ in range(20):
    if sim.var("_game_state") == 4:
        break
    sim.run(0.5)
check("sequencia fecha nivel", sim.var("_game_state") == 4,
      "estado=%d pts=%d" % (sim.var("_game_state"),
                            sim.var("_score")))
score1 = sim.var("_score")
check("bonus do nivel", score1 == 90, str(score1))

sim.run(1.0); tap(sim, "M"); sim.run(1.0)
check("segue nivel 2 seq 4", sim.var("_game_state") == 2
      and sim.var("_level_no") == 2
      and sim.var("_quota_no") == 4,
      "seq=%s" % (seq_of(sim),))
check("nivel 2 observe", wait_phase(sim, 1))

for attempt in range(3):
    exp = seq_of(sim)[0]
    wrong = (exp + 1) % 9
    goto_cell(sim, wrong)
    tap_fast(sim, "M")
    sim.run(1.0)
    if attempt < 2:
        check("erro custa vida %d" % (attempt + 1),
              sim.var("_lives") == 2 - attempt
              and sim.var("_errors_no") == attempt + 1,
              "vidas=%d erros=%d" % (sim.var("_lives"),
                                     sim.var("_errors_no")))
        check("mostra de novo %d" % (attempt + 1),
              wait_phase(sim, 0) and wait_phase(sim, 1),
              "fase=%d" % sim.var("_phase_no"))
for _ in range(30):
    if sim.var("_game_state") == 5:
        break
    sim.run(0.5)
check("fim do jogo", sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_errors_no") == 3,
      "erros=%d" % sim.var("_errors_no"))
check("recorde guardado", sim.var("_hi_score") >= score1)
sim.run(1.0); tap(sim, "M"); sim.run(2.0)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "A"); tap_fast(sim2, "A")
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
check("joystick observe", wait_phase(sim2, 1))
hold(sim2, "Q", 0.35); sim2.run(0.3)
check("Q desce (joy)", sim2.var("_cell_y") == 2)
hold(sim2, "I", 0.35); sim2.run(0.3)
check("I sobe (joy)", sim2.var("_cell_y") == 1)
hold(sim2, "Y", 0.35); sim2.run(0.3)
check("Y esquerda (joy)", sim2.var("_cell_x") == 0)
hold(sim2, "1", 0.35); sim2.run(0.3)
check("1 direita (joy)", sim2.var("_cell_x") == 1)
tap_fast(sim2, "9"); sim2.run(0.6)
check("fogo escolhe (joy)",
      sim2.var("_hits_no") + sim2.var("_errors_no") == 1,
      "acertos=%d erros=%d" % (sim2.var("_hits_no"),
                               sim2.var("_errors_no")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
