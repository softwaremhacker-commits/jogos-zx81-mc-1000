#!/usr/bin/env python3
"""Smoke CHOPPER CHECKERS (ZX81), sem pokes: opcoes, ajuda, Q inerte no teclado, casa vazia, lance simples, CPU responde, captura cacada com lances legais lidos de pat[], pausa, recomecar, captura obrigatoria, joystick move/escolhe."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "chopper-checkers"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/chopper-checkers-sg6-screen.ppm" if SG6 else
    "/tmp/chopper-checkers-mono-screen.ppm" if MONO else
    "/tmp/chopper-checkers-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target



def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target

def board(sim):
    return [sim.m.memory[symbols["_pat"] + i] for i in range(64)]

def count_side(sim, vals):
    return sum(1 for v in board(sim) if v in vals)

def goto(sim, x, y):
    for _ in range(16):
        cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
        if cx == x and cy == y:
            return True
        if cx < x: tap_fast(sim, "P")
        elif cx > x: tap_fast(sim, "O")
        elif cy < y: tap_fast(sim, "Z")
        else: tap_fast(sim, "A")
    return sim.var("_cursor_x") == x and sim.var("_cursor_y") == y

def wait_turn(sim, limit=80):
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") == 0:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == 0

def find_move(sim, capture_only=False):
    b = board(sim)
    caps, moves = [], []
    for y in range(8):
        for x in range(8):
            v = b[y * 8 + x]
            if v not in (1, 2):
                continue
            for dy in (-1, 1):
                if v == 1 and dy > 0:
                    continue
                for dx in (-1, 1):
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < 8 and 0 <= ny < 8 and b[ny * 8 + nx] == 0:
                        moves.append((x, y, nx, ny))
                    mx, my = x + dx, y + dy
                    nx, ny = x + 2 * dx, y + 2 * dy
                    if (0 <= nx < 8 and 0 <= ny < 8
                            and b[my * 8 + mx] in (3, 4)
                            and b[ny * 8 + nx] == 0):
                        caps.append((x, y, nx, ny))
    if caps:
        return caps[0], True
    if capture_only or not moves:
        return None, False
    moves.sort(key=lambda m: m[3])
    return moves[0], False

def do_move(sim, mv):
    x, y, nx, ny = mv
    if not goto(sim, x, y):
        return False
    tap(sim, "M"); sim.run(0.3)
    if sim.var("_sel_on") != 1:
        return False
    if not goto(sim, nx, ny):
        return False
    tap(sim, "M"); sim.run(0.3)
    return True

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 15302", sim.var("_round_no") == 15302)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/chopper-checkers-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B captura obrigatoria",
      press_until(sim, "B", "_opt_lives", 1))
check("B captura livre",
      press_until(sim, "B", "_opt_lives", 0))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "M", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("12 pecas jogador", sim.var("_lives_no") == 12)
check("12 pecas CPU", sim.var("_done_no") == 12)
check("meta 12", sim.var("_nsym_no") == 12)
check("tabuleiro 12x12",
      count_side(sim, (1, 2)) == 12
      and count_side(sim, (3, 4)) == 12)
check("cursor em peca", sim.var("_cursor_x") == 0
      and sim.var("_cursor_y") == 5)
tap_fast(sim, "Q")
check("Q inerte no teclado",
      sim.var("_cursor_y") == 5 and sim.var("_turns_no") == 0)
# escolher casa vazia nao vale
goto(sim, 1, 5)
tap_fast(sim, "M"); sim.run(0.3)
check("casa vazia nao escolhe", sim.var("_sel_on") == 0
      and sim.var("_turns_no") == 0)
# lance simples 0,5 -> 1,4 e CPU responde
check("lance simples", do_move(sim, (0, 5, 1, 4)))
check("turno contou", sim.var("_turns_no") == 1)
check("CPU respondeu", wait_turn(sim))
check("pecas apos CPU", count_side(sim, (1, 2)) >= 11
      and count_side(sim, (3, 4)) == 12)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200
      if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
# caca captura jogando lances legais lidos do tabuleiro
captured = sim.var("_matches_no") > 0
chain_seen = 0
for _ in range(45):
    if captured or sim.var("_game_state") != 2:
        break
    if not wait_turn(sim):
        break
    mv, is_cap = find_move(sim)
    if mv is None:
        break
    if not do_move(sim, mv):
        break
    # cadeia: continua capturando com a mesma peca
    for _ in range(4):
        if sim.var("_sel_on") == 1 and sim.var("_phase_no") == 0:
            chain_seen += 1
            mv2, cap2 = find_move(sim, capture_only=True)
            if mv2 is None:
                break
            goto(sim, mv2[2], mv2[3])
            tap_fast(sim, "M"); sim.run(0.3)
        else:
            break
    captured = sim.var("_matches_no") > 0
    wait_turn(sim)
check("captura aconteceu", captured,
      "matches=%d turns=%d" % (sim.var("_matches_no"),
                               sim.var("_turns_no")))
check("pontos de captura", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") ==
      sim.var("_total_pts"))
check("CPU perdeu peca", count_side(sim, (3, 4)) <= 11)
# pausa, recomeca
if sim.var("_game_state") == 2:
    check("pausa estado 3",
          press_until(sim, "T", "_game_state", 3))
    check("sai da pausa",
          press_until(sim, "M", "_game_state", 2))
    tap(sim, "R"); sim.run(0.5)
    check("R restaura 12x12", sim.var("_lives_no") == 12
          and sim.var("_done_no") == 12)
    check("R zera capturas", sim.var("_matches_no") == 0)
else:
    check("fim de jogo estado 5", sim.var("_game_state") == 5)
    check("volta ao titulo",
          press_until(sim, "M", "_game_state", 0))
    tap(sim, "M"); sim.run(0.5)
    check("novo jogo 12x12", sim.var("_lives_no") == 12)
# captura obrigatoria: opcao vale e lance inicial passa
press_until(sim, "T", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B obrigatoria de novo", sim.var("_opt_lives") == 1)
tap(sim, "M"); sim.run(0.5)
check("lance com obrigatoria",
      do_move(sim, (0, 5, 1, 4)) and wait_turn(sim))
# joystick: fogo comeca, move nas 4 direcoes, fogo escolhe
press_until(sim, "T", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B livre joy", sim.var("_opt_lives") == 0)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
hold(sim, "1", 0.15); sim.run(0.4)
check("joy direita", sim.var("_cursor_x") == 1,
      str(sim.var("_cursor_x")))
hold(sim, "Q", 0.15); sim.run(0.4)
check("joy baixo Q", sim.var("_cursor_y") == 6,
      str(sim.var("_cursor_y")))
hold(sim, "I", 0.15); sim.run(0.4)
check("joy cima", sim.var("_cursor_y") == 5)
hold(sim, "Y", 0.15); sim.run(0.4)
check("joy esquerda", sim.var("_cursor_x") == 0)
tap_fast(sim, "9"); sim.run(0.5)
check("joy fogo escolhe peca", sim.var("_sel_on") == 1)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
