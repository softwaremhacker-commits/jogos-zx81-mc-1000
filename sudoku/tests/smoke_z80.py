#!/usr/bin/env python3
"""Smoke test do SUDOKU (ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, S/D tamanho e nivel, inicio teclado, pausa, digitar certo/errado/apagar, pista fixa, dica, conferencia incompleta, vitoria completando a grade, novo jogo, X, e joystick (fogo comeca e gira digito, direcoes com Q descendo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sudoku"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sudoku-sg6-screen.ppm" if SG6 else
    "/tmp/sudoku-mono-screen.ppm" if MONO else
    "/tmp/sudoku-screen.ppm")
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
for name in ("_game_state", "_board_size", "_difficulty",
             "_cursor_x", "_cursor_y", "_entry_mode",
             "_paused", "_moves", "_errors", "_hints_used",
             "_wins", "_puzzle_no", "_frame_no",
             "_last_empty", "_last_conflicts",
             "_board", "_given", "_solution",
             "_control_joystick_mode",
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

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(1.6)


def board_of(sim, name="_board"):
    n = sim.var("_board_size")
    return [sim.var_idx(name, i) for i in range(n * n)]


def valid_solution(sim):
    n = sim.var("_board_size")
    sol = board_of(sim, "_solution")
    bh = 3 if n == 9 else 2
    want = set(range(1, n + 1))
    for r in range(n):
        if set(sol[r * n:(r + 1) * n]) != want:
            return False
        if set(sol[c * n + r] for c in range(n)) != want:
            return False
    for br in range(0, n, bh):
        for bc in range(0, n, 3):
            cells = [sol[(br + dr) * n + bc + dc]
                     for dr in range(bh) for dc in range(3)]
            if set(cells) != want:
                return False
    return True


def goto(sim, tx, ty):
    n = sim.var("_board_size")
    for _ in range(30):
        cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
        if cx == tx and cy == ty:
            return True
        if cx != tx:
            # caminho mais curto com volta nas pontas
            right = (tx - cx) % n
            hold(sim, "8" if right <= n // 2 else "5", 0.35)
        else:
            down = (ty - cy) % n
            hold(sim, "6" if down <= n // 2 else "7", 0.35)
    return sim.var("_cursor_x") == tx and sim.var("_cursor_y") == ty


def press_until(sim, ch, cond, tries=6):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.7); sim.run(0.7)
    return cond()


def type_digit(sim, d, idx=None):
    press_until(sim, "\n",
                lambda: sim.var("_entry_mode") == 1)
    if idx is None:
        sim.press(str(d), 0.9); sim.run(1.0)
    else:
        press_until(sim, str(d),
                    lambda: sim.var_idx("_board", idx) == d)
    press_until(sim, "\n",
                lambda: sim.var("_entry_mode") == 0
                or sim.var("_game_state") == 3)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo 9x9 medio com grade gerada",
      sim.var("_game_state") == 0
      and sim.var("_board_size") == 9
      and sim.var("_difficulty") == 1
      and sum(1 for v in board_of(sim) if v) == 34
      and valid_solution(sim)
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("S"); sim.run(1.5)
check("S muda p/ 6x6 (16 pistas no medio)",
      sim.var("_board_size") == 6
      and sum(1 for v in board_of(sim) if v) == 16
      and valid_solution(sim))
sim.press("D"); sim.run(1.5)
check("D muda p/ dificil 6x6 (13 pistas)",
      sim.var("_difficulty") == 2
      and sum(1 for v in board_of(sim) if v) == 13)
sim.press("S"); sim.run(1.5)
sim.press("D"); sim.run(1.5)
sim.press("D"); sim.run(1.5)
check("volta a 9x9 medio",
      sim.var("_board_size") == 9
      and sim.var("_difficulty") == 1
      and sum(1 for v in board_of(sim) if v) == 34
      and valid_solution(sim))
# pistas conferem com a solucao gerada
bd, gv, sol = board_of(sim), board_of(sim, "_given"), \
    board_of(sim, "_solution")
check("pistas sao subconjunto da solucao",
      all(bd[i] == sol[i] for i in range(81) if gv[i])
      and all(bd[i] == 0 for i in range(81) if not gv[i]))
sim.press("M"); sim.run(3.0)
check("teclado comeca o jogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
press_until(sim, " ", lambda: sim.var("_paused") == 1)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("espaco pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
press_until(sim, " ", lambda: sim.var("_paused") == 0)
check("espaco retoma", sim.var("_paused") == 0,
      "moves=%d" % sim.var("_moves"))
# primeira casa vazia: digita o certo
empty = [i for i in range(81) if not gv[i]]
e0 = empty[0]
check("cursor alcanca casa vazia", goto(sim, e0 % 9, e0 // 9),
      "moves=%d casa=%d" % (sim.var("_moves"), sim.var_idx("_board", e0)))
type_digit(sim, sol[e0], e0)
check("ENTER+digito preenche certo",
      sim.var_idx("_board", e0) == sol[e0]
      and sim.var("_entry_mode") == 0
      and sim.var("_moves") == 1,
      "casa=%d esperado=%d entry=%d moves=%d" % (
          sim.var_idx("_board", e0), sol[e0],
          sim.var("_entry_mode"), sim.var("_moves")))
# segunda vazia: digita errado, apaga com 0
e1 = empty[1]
goto(sim, e1 % 9, e1 // 9)
wrong = sol[e1] % 9 + 1
type_digit(sim, wrong, e1)
check("digito errado entra (conflito ou nao)",
      sim.var_idx("_board", e1) == wrong)
type_digit(sim, 0, e1)
check("0 apaga a casa", sim.var_idx("_board", e1) == 0)
# M gira o digito
hold(sim, "M", 0.3); sim.run(0.8)
check("M gira digito 0->1", sim.var_idx("_board", e1) == 1)
type_digit(sim, 0, e1)
# pista fixa nao muda
g0 = [i for i in range(81) if gv[i]][0]
goto(sim, g0 % 9, g0 // 9)
type_digit(sim, sol[g0] % 9 + 1)
check("pista fixa nao muda",
      sim.var_idx("_board", g0) == sol[g0])
# dica na casa vazia e1
goto(sim, e1 % 9, e1 // 9)
press_until(sim, "H", lambda: sim.var("_hints_used") == 1)
sim.run(1.0)
check("H da dica e trava a casa",
      sim.var_idx("_board", e1) == sol[e1]
      and sim.var_idx("_given", e1) == 2
      and sim.var("_hints_used") == 1)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
# conferencia incompleta
err0 = sim.var("_errors")
press_until(sim, "C", lambda: sim.var("_errors") > err0)
sim.run(1.0)
check("C confere e aponta faltas",
      sim.var("_game_state") == 2
      and sim.var("_errors") >= 1
      and sim.var("_last_empty") > 0
      and sim.var("_last_conflicts") == 0,
      "faltam=%d conflitos=%d" % (sim.var("_last_empty"),
                                  sim.var("_last_conflicts")))
# completa tudo menos uma casa (preparo do roteiro) e vence
last = empty[-1]
for i in range(81):
    if i != last:
        sim.poke_idx("_board", i, sol[i])
sim.poke_idx("_board", last, 0)
goto(sim, last % 9, last // 9)
type_digit(sim, sol[last], last)
sim.run(1.5)
check("grade completa sem conflito vence",
      sim.var("_game_state") == 3 and sim.var("_wins") == 1,
      "state=%d wins=%d" % (sim.var("_game_state"),
                             sim.var("_wins")))
sim.run(4.0)  # fanfarra + tela de vitoria
sim.press("M"); sim.run(2.0)
check("M comeca novo quebra-cabeca",
      sim.var("_game_state") == 2
      and sum(1 for v in board_of(sim) if v) == 34
      and valid_solution(sim),
      "state=%d pistas=%d" % (sim.var("_game_state"),
          sum(1 for v in board_of(sim) if v)))
sim.press("X"); sim.run(1.5)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
cx0, cy0 = sim2.var("_cursor_x"), sim2.var("_cursor_y")
hold(sim2, "1", 0.35)
check("joystick direita move cursor",
      sim2.var("_cursor_x") == (cx0 + 1) % 9
      and sim2.var("_cursor_y") == cy0)
hold(sim2, "Q", 0.35)
check("joystick baixo (Q) move cursor",
      sim2.var("_cursor_y") == (cy0 + 1) % 9)
hold(sim2, "Y", 0.35)
hold(sim2, "I", 0.35)
check("joystick esquerda/cima voltam",
      sim2.var("_cursor_x") == cx0
      and sim2.var("_cursor_y") == cy0)
# fogo gira o digito numa casa vazia
gv2 = board_of(sim2, "_given")
for _ in range(12):
    idx = sim2.var("_cursor_y") * 9 + sim2.var("_cursor_x")
    if not gv2[idx]:
        break
    hold(sim2, "1", 0.35)
idx = sim2.var("_cursor_y") * 9 + sim2.var("_cursor_x")
before = sim2.var_idx("_board", idx)
hold(sim2, "9", 0.3); sim2.run(0.8)
check("fogo gira o digito da casa",
      not gv2[idx]
      and sim2.var_idx("_board", idx) == (before + 1) % 10,
      "antes=%d depois=%d" % (before,
                              sim2.var_idx("_board", idx)))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
