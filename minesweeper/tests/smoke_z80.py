#!/usr/bin/env python3
"""Smoke test do MINESWEEPER num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro: titulo,
nivel 1-3, ajuda, inicio pelo teclado, movimento do
cursor, primeira abertura segura com cascata, numeros
conferidos contra as minas sorteadas, bandeira que
protege, desmarcar e remarcar, abertura dos vizinhos
pelo numero (chording), vitoria, explosao numa mina
conhecida, abandono e joystick (Q = baixo, fogo abre,
cima+fogo marca). As posicoes das minas sao lidas da
memoria para jogar certo; poke so encurta a vitoria
(deixa uma casa segura fechada), as decisoes sao
jogadas de verdade na matriz.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "minesweeper"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/minesweeper-sg6-screen.ppm" if SG6 else
    "/tmp/minesweeper-mono-screen.ppm" if MONO else
    "/tmp/minesweeper-screen.ppm")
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
             "_skill", "_games", "_board_w", "_board_h",
             "_mines_total", "_flags_used",
             "_revealed_count", "_cursor_x", "_cursor_y",
             "_started", "_won", "_show_mines",
             "_elapsed_sec", "_msg_id", "_frame_no",
             "_control_joystick_mode", "_cell_mine",
             "_cell_state", "_cell_num",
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


def board(sim):
    w, h = sim.var("_board_w"), sim.var("_board_h")
    mines = [(i % w, i // w) for i in range(w * h)
             if sim.byte("_cell_mine", i)]
    return w, h, mines


def move_to(sim, tx, ty, joy=False):
    left, right = ("Y", "1") if joy else ("O", "P")
    up, down = ("I", "Q") if joy else ("I", "A")
    guard = 0
    while sim.var("_cursor_x") < tx and guard < 20:
        sim.press(right, 0.3); guard += 1
    while sim.var("_cursor_x") > tx and guard < 40:
        sim.press(left, 0.3); guard += 1
    while sim.var("_cursor_y") < ty and guard < 60:
        sim.press(down, 0.3); guard += 1
    while sim.var("_cursor_y") > ty and guard < 80:
        sim.press(up, 0.3); guard += 1
    sim.run(0.5)
    return (sim.var("_cursor_x"), sim.var("_cursor_y")) == (tx, ty)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("2", 0.6); sim.run(0.6)
n2 = (sim.var("_skill"), sim.var("_board_w"),
      sim.var("_mines_total"))
sim.press("3", 0.6); sim.run(0.6)
n3 = (sim.var("_skill"), sim.var("_board_w"),
      sim.var("_mines_total"))
sim.press("1", 0.6); sim.run(0.6)
check("nivel 1/2/3: 8x8/10, 10x10/18, 12x12/28",
      n2 == (2, 10, 18) and n3 == (3, 12, 28)
      and sim.var("_skill") == 1
      and sim.var("_board_w") == 8
      and sim.var("_mines_total") == 10,
      "%s %s" % (n2, n3))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("inicio teclado: 8x8, cursor no centro, nada aberto",
      sim.var("_game_state") == 2
      and sim.var("_board_w") == 8
      and sim.var("_cursor_x") == 4
      and sim.var("_cursor_y") == 4
      and sim.var("_started") == 0
      and sim.var("_revealed_count") == 0
      and sim.var("_flags_used") == 0
      and sim.var("_control_joystick_mode") == 0,
      "cursor=%d,%d" % (sim.var("_cursor_x"),
                        sim.var("_cursor_y")))
# movimento do cursor nos quatro sentidos
sim.press("O", 0.3); sim.run(0.3)
x1 = sim.var("_cursor_x")
sim.press("P", 0.3); sim.run(0.3)
sim.press("I", 0.3); sim.run(0.3)
y1 = sim.var("_cursor_y")
sim.press("A", 0.3); sim.run(0.3)
check("cursor O/P/I/A volta ao centro",
      x1 == 3 and y1 == 3
      and sim.var("_cursor_x") == 4
      and sim.var("_cursor_y") == 4,
      "x1=%d y1=%d cursor=%d,%d" % (
          x1, y1, sim.var("_cursor_x"), sim.var("_cursor_y")))
# primeira abertura: segura, com cascata, numeros certos
sim.press("M", 0.6); sim.run(1.0)
w, h, mines = board(sim)
near_mine = [m for m in mines
             if abs(m[0] - 4) <= 1 and abs(m[1] - 4) <= 1]
nums_ok = True
for yy in range(h):
    for xx in range(w):
        want = sum(1 for (mx, my) in mines
                   if abs(mx - xx) <= 1 and abs(my - yy) <= 1
                   and (mx, my) != (xx, yy))
        if sim.byte("_cell_num", yy * w + xx) != want:
            nums_ok = False
check("1a casa segura, 10 minas fora da vizinhanca",
      sim.var("_started") == 1 and len(mines) == 10
      and not near_mine and sim.var("_game_state") == 2,
      "minas=%d perto=%s" % (len(mines), near_mine))
check("cascata abre area e pontua",
      sim.var("_revealed_count") >= 9
      and sim.var("_score") == sim.var("_revealed_count") * 10,
      "abertas=%d pontos=%d" % (sim.var("_revealed_count"),
                                sim.var("_score")))
check("numeros contam as 8 vizinhas", nums_ok)
# bandeira numa mina conhecida protege da abertura
mx, my = mines[0]
ok_move = move_to(sim, mx, my)
sim.press("F", 0.5); sim.run(0.8)
rev0 = sim.var("_revealed_count")
check("F marca bandeira na mina",
      ok_move and sim.var("_flags_used") == 1
      and sim.byte("_cell_state", my * w + mx) == 2)
sim.press("M", 0.6); sim.run(0.8)
check("casa com bandeira nao abre nem explode",
      sim.var("_game_state") == 2
      and sim.var("_revealed_count") == rev0)
sim.press("F", 0.5); sim.run(0.8)
check("F desmarca", sim.var("_flags_used") == 0
      and sim.byte("_cell_state", my * w + mx) == 0)
sim.press("F", 0.5); sim.run(0.8)
check("F remarca", sim.var("_flags_used") == 1)
# espera o cabecalho do cronometro terminar de desenhar
t0 = sim.var("_elapsed_sec")
for _ in range(30):
    if sim.var("_elapsed_sec") != t0:
        break
    sim.run(0.1)
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# chording: numero aberto com bandeiras = numero abre vizinhos
chord = None
for yy in range(h):
    for xx in range(w):
        idx = yy * w + xx
        if sim.byte("_cell_state", idx) != 1:
            continue
        if sim.byte("_cell_num", idx) == 0:
            continue
        adj_mines = [(nx, ny)
                     for ny in range(yy - 1, yy + 2)
                     for nx in range(xx - 1, xx + 2)
                     if 0 <= nx < w and 0 <= ny < h
                     and sim.byte("_cell_mine", ny * w + nx)]
        adj_closed_safe = [(nx, ny)
                           for ny in range(yy - 1, yy + 2)
                           for nx in range(xx - 1, xx + 2)
                           if 0 <= nx < w and 0 <= ny < h
                           and sim.byte("_cell_state",
                                        ny * w + nx) == 0
                           and not sim.byte("_cell_mine",
                                            ny * w + nx)]
        if adj_mines and adj_closed_safe:
            chord = (xx, yy, adj_mines)
            break
    if chord:
        break
check("ha numero para testar abertura dos vizinhos",
      chord is not None, str(chord))
if chord:
    cx, cy, adj_mines = chord
    for (fx, fy) in adj_mines:
        if sim.byte("_cell_state", fy * w + fx) == 0:
            move_to(sim, fx, fy)
            sim.press("F", 0.5); sim.run(0.6)
    rev1 = sim.var("_revealed_count")
    move_to(sim, cx, cy)
    sim.press("M", 0.6); sim.run(1.0)
    check("M no numero com bandeiras certas abre vizinhos",
          sim.var("_game_state") == 2
          and sim.var("_revealed_count") > rev1
          and sim.var("_msg_id") == 14,
          "abertas %d->%d" % (rev1, sim.var("_revealed_count")))
# vitoria: poke deixa uma casa segura fechada; abertura jogada
safe_closed = [(i % w, i // w) for i in range(w * h)
               if not sim.byte("_cell_mine", i)
               and sim.byte("_cell_state", i) == 0]
last = safe_closed[0]
for (sx, sy) in safe_closed[1:]:
    sim.poke_byte("_cell_state", sy * w + sx, 1)
sim.poke("_revealed_count", w * h - sim.var("_mines_total") - 1)
move_to(sim, last[0], last[1])
sim.press("M", 0.6); sim.run(1.2)
check("abrir a ultima casa segura vence com bonus",
      sim.var("_game_state") == 5 and sim.var("_won") == 1
      and sim.var("_score")
      == (w * h - sim.var("_mines_total")) * 10 + 500
      and sim.var("_hi_score") >= sim.var("_score")
      and sim.var("_flags_used") == sim.var("_mines_total"),
      "pontos=%d recorde=%d bandeiras=%d" % (
          sim.var("_score"), sim.var("_hi_score"),
          sim.var("_flags_used")))
sim.run(4.0)
sim.press("M", 0.7); sim.run(0.8)
check("fim volta ao titulo", sim.var("_game_state") == 0, "estado=%d" % sim.var("_game_state"))
# explosao: nova partida, abre o centro e pisa numa mina
sim.press("M", 0.7); sim.run(1.0)
sim.press("M", 0.6); sim.run(1.0)
w, h, mines = board(sim)
mx, my = mines[0]
move_to(sim, mx, my)
sim.press("M", 0.6); sim.run(1.2)
check("pisar em mina encerra e mostra as minas",
      sim.var("_game_state") == 5 and sim.var("_won") == 0
      and sim.var("_show_mines") == 1
      and sim.var("_msg_id") == 90)
sim.press("M", 0.7); sim.run(0.8)
sim.press("M", 0.7); sim.run(1.0)
check("nova partida apos explosao",
      sim.var("_game_state") == 2
      and sim.var("_revealed_count") == 0)
sim.press("T", 0.7); sim.run(0.8)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.2)
check("inicio pelo fogo do joystick sem abrir casa",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_started") == 0
      and joy.var("_revealed_count") == 0)
joy.press("Q", 0.3); joy.run(0.3)
qy = joy.var("_cursor_y")
joy.press("I", 0.3); joy.run(0.3)
joy.press("Y", 0.3); joy.run(0.3)
jx = joy.var("_cursor_x")
joy.press("1", 0.3); joy.run(0.3)
check("joystick Q/I/Y/1 move e volta ao centro",
      qy == 5 and jx == 3
      and joy.var("_cursor_x") == 4
      and joy.var("_cursor_y") == 4,
      "qy=%d jx=%d cursor=%d,%d" % (
          qy, jx, joy.var("_cursor_x"), joy.var("_cursor_y")))
joy.press("9", 0.6); joy.run(1.0)
w, h, mines = board(joy)
check("fogo do joystick abre a 1a casa segura",
      joy.var("_started") == 1
      and joy.var("_revealed_count") >= 9
      and joy.var("_game_state") == 2,
      "abertas=%d" % joy.var("_revealed_count"))
mx, my = mines[0]
move_to(joy, mx, my, joy=True)
cur = (joy.var("_cursor_x"), joy.var("_cursor_y"))
joy.press2("I", "9", 0.6); joy.run(0.8)
check("cima+fogo marca bandeira sem mover o cursor",
      joy.var("_flags_used") == 1
      and (joy.var("_cursor_x"), joy.var("_cursor_y")) == cur
      and joy.byte("_cell_state", my * w + mx) == 2,
      "cursor=%s" % (cur,))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
