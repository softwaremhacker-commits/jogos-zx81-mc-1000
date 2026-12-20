#!/usr/bin/env python3
"""Smoke DOT GRID (ZX81, lista NVG/WoS dotgame.p, plot grid of dots; pontos e caixas). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado O/P/A/Z+M, partida completa contra CPU ate o fim, pausa, e joystick 1 a 2 jogadores fechando caixa (Q=baixo, fogo liga)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "dot-grid"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dot-grid-sg6-screen.ppm" if SG6 else
    "/tmp/dot-grid-mono-screen.ppm" if MONO else
    "/tmp/dot-grid-screen.ppm")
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
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x", "_guard_x",
             "_treasure_y", "_treasure_state", "_grid_opt",
             "_boxes_p1", "_boxes_p2", "_edges_left", "_ev_char",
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


def tap_q(sim, ch):
    hold(sim, ch, 0.06)
    sim.run(0.10)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def goto_cursor(sim, tx, ty, keys):
    left, right, up, down = keys
    for _ in range(24):
        cx = sim.var("_target_x")
        cy = sim.var("_target_y")
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            tap_q(sim, right)
        elif cx > tx:
            tap_q(sim, left)
        elif cy < ty:
            tap_q(sim, down)
        else:
            tap_q(sim, up)
    return sim.var("_target_x") == tx and sim.var("_target_y") == ty


KB = ("O", "P", "A", "Z")
JOY = ("Y", "1", "I", "Q")

sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/dot-grid-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A dificil", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A facil", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z")
check("Z 2 jogadores", sim.var("_players_mode") == 1)
tap_fast(sim, "Z")
check("Z contra CPU", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 grade 5x5", sim.var("_grid_opt") == 1)
tap_fast(sim, "2")
check("2 grade 4x4", sim.var("_grid_opt") == 0)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(2.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("grade 4x4 vazia", sim.var("_quota_no") == 16
      and sim.var("_edges_left") == 40
      and sim.var("_boxes_p1") == 0
      and sim.var("_boxes_p2") == 0)
check("cursor no 1o segmento",
      sim.var("_target_x") == 1 and sim.var("_target_y") == 0,
      "cx=%d cy=%d" % (sim.var("_target_x"),
                       sim.var("_target_y")))
check("sua vez", sim.var("_phase_no") == 0)

tap_q(sim, "P")
check("P direita", sim.var("_target_x") == 2)
tap_q(sim, "O")
check("O esquerda", sim.var("_target_x") == 1)
tap_q(sim, "Z")
check("Z desce", sim.var("_target_y") == 1)
tap_q(sim, "A")
check("A sobe", sim.var("_target_y") == 0)

# cursor num ponto: M nao liga
tap_q(sim, "O")
shots0 = sim.var("_shots_no")
tap_q(sim, "M"); sim.run(0.5)
check("ponto nao liga", sim.var("_shots_no") == shots0
      and sim.var("_errors_no") >= 1)
tap_q(sim, "P")

tap_fast(sim, "\n")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)

# partida completa contra a CPU (facil):
# tenta cada segmento da rede ate ligar um,
# espera a CPU, repete ate o fim
candidates = [(cx, cy) for cy in range(9) for cx in range(9)
              if (cx & 1) != (cy & 1)]
placed_human = 0
preview_saved = False
for _round in range(300):
    if sim.var("_game_state") == 5:
        break
    for _wait in range(40):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_phase_no") == 0:
            break
        sim.run(0.5)
    if sim.var("_game_state") == 5:
        break
    moved = False
    for (tx, ty) in candidates:
        if sim.var("_game_state") == 5:
            break
        if sim.var("_phase_no") != 0:
            break
        goto_cursor(sim, tx, ty, KB)
        before = sim.var("_shots_no")
        tap_q(sim, "M")
        sim.run(0.3)
        if sim.var("_shots_no") > before:
            placed_human += 1
            moved = True
            if not preview_saved and placed_human >= 3:
                sim.run(1.0)
                save_images(sim, PPM, PREVIEW)
                preview_saved = True
            break
    if not moved and sim.var("_game_state") != 5:
        sim.run(1.0)

check("humano ligou segmentos", placed_human >= 5,
      "n=%d" % placed_human)
check("fim do jogo", sim.var("_game_state") == 5,
      "estado=%d j1=%d cpu=%d seg=%d" % (
          sim.var("_game_state"), sim.var("_boxes_p1"),
          sim.var("_boxes_p2"), sim.var("_shots_no")))
check("16 caixas repartidas",
      sim.var("_boxes_p1") + sim.var("_boxes_p2") == 16
      and sim.var("_edges_left") == 0,
      "j1=%d cpu=%d" % (sim.var("_boxes_p1"),
                        sim.var("_boxes_p2")))
check("pontos = caixas x10",
      sim.var("_score") == sim.var("_boxes_p1") * 10)
if not preview_saved:
    save_images(sim, PPM, PREVIEW)
sim.run(3.0); tap(sim, "\n"); sim.run(2.0)
check("titulo apos fim", sim.var("_game_state") == 0,
      "estado=%d jogos=%d" % (sim.var("_game_state"), sim.var("_games")))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick 1, 2 jogadores: fechar a caixa
# do canto alternando os jogadores
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "Z")
check("joy: 2 jogadores", sim2.var("_players_mode") == 1)
tap(sim2, "9"); sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_q(sim2, "Q")
check("Q desce (joy)", sim2.var("_target_y") == 1)
tap_q(sim2, "I")
check("I sobe (joy)", sim2.var("_target_y") == 0)
tap_q(sim2, "Y")
check("Y esquerda (joy)", sim2.var("_target_x") == 0)
tap_q(sim2, "1")
check("1 direita (joy)", sim2.var("_target_x") == 1)

# topo (J1), esquerda (J2), base (J1),
# direita (J2 fecha e joga de novo)
for (tx, ty) in [(1, 0), (0, 1), (1, 2), (2, 1)]:
    goto_cursor(sim2, tx, ty, JOY)
    tap_q(sim2, "9")
    sim2.run(0.4)
check("caixa fechada J2", sim2.var("_boxes_p2") == 1
      and sim2.var("_boxes_p1") == 0,
      "j1=%d j2=%d" % (sim2.var("_boxes_p1"),
                       sim2.var("_boxes_p2")))
check("quem fecha joga de novo",
      sim2.var("_phase_no") == 1)
check("4 segmentos ligados", sim2.var("_shots_no") == 4
      and sim2.var("_edges_left") == 36)
# segmento ocupado nao liga de novo
before = sim2.var("_shots_no")
tap_q(sim2, "9"); sim2.run(0.4)
check("ocupado nao religa",
      sim2.var("_shots_no") == before)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
