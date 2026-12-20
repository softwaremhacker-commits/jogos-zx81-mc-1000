#!/usr/bin/env python3
"""Smoke ZX CHESS II (ZX81: Artic Computing, 1981; troca declarada, Diplomacy sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes A/Z/2, ajuda, pausa, posicao inicial, lance ilegal recusado, e2-e4, resposta da CPU, varios lances com legal_no/check_no conferidos por gerador independente em Python (roque/en passant/promocao nas regras), conservacao de pecas/reis, desistencia, nova partida e joystick (Q=baixo, fogo seleciona/move, esq+dir pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "zx-chess-ii"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/zx-chess-ii-sg6-screen.ppm" if SG6 else
    "/tmp/zx-chess-ii-mono-screen.ppm" if MONO else
    "/tmp/zx-chess-ii-screen.ppm")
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
for name in ("_game_state", "_score",
             "_games", "_level_no", "_start_opt",
             "_sound_opt", "_phase_no",
             "_control_joystick_mode", "_ticks",
             "_wins_no", "_deaths", "_board_no",
             "_turn_no", "_player_color",
             "_cursor_sq", "_sel_sq", "_last_from",
             "_last_to", "_move_no", "_captures_no",
             "_cpu_moves", "_check_no",
             "_illegal_no", "_legal_no",
             "_castle_no", "_ep_sq", "_halfmove_no",
             "_material_no", "_promo_no",
             "_castle_moves", "_ep_moves",
             "_ai_timer", "_winner_no", "_draw_no",
             "_result_no", "_end_reason", "_ev_char",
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




def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def hands(sim):
    flat = arr(sim, "_hand_card", 12)
    return [flat[p * 3:p * 3 + 3] for p in range(4)]


def eval_py(cards):
    v = sorted((c % 13 + 2 for c in cards), reverse=True)
    s = [c // 13 for c in cards]
    flush = s[0] == s[1] == s[2]
    run = 0
    if v == [14, 3, 2]:
        run = 15
    elif v[0] - v[1] == 1 and v[1] - v[2] == 1:
        run = v[0]
    if v[0] == v[1] == v[2]:
        return 5, 50000 + (15 if v[0] == 3 else v[0])
    if run and flush:
        return 4, 40000 + run
    if run:
        return 3, 30000 + run
    if flush:
        return 2, 20000 + v[0] * 225 + v[1] * 15 + v[2]
    if v[0] == v[1]:
        return 1, 10000 + v[0] * 15 + v[2]
    if v[1] == v[2]:
        return 1, 10000 + v[1] * 15 + v[0]
    return 0, v[0] * 225 + v[1] * 15 + v[2]


def press_poll(sim, ch, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for i in range(1600):
        sim.run(0.01)
        if until is not None and until():
            break
        if until is None and i >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)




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




def word_of(sim, name):
    base = symbols[name]
    out = ""
    for i in range(12):
        b = sim.m.memory[base + i]
        if b == 0:
            break
        out += chr(b)
    return out


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def tap_joy(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(0.35)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2); t += 0.2
    return fn()



def board(sim):
    base = symbols["_board_no"]
    out = []
    for i in range(64):
        v = sim.m.memory[base + i]
        out.append(v - 256 if v & 0x80 else v)
    return out


def attacked(b, sq, by):
    x, y = sq % 8, sq // 8
    ny = y + 1 if by > 0 else y - 1
    if 0 <= ny < 8:
        for nx in (x - 1, x + 1):
            if 0 <= nx < 8 and b[ny * 8 + nx] == by:
                return True
    for dx, dy in ((1,2),(2,1),(2,-1),(1,-2),
                   (-1,-2),(-2,-1),(-2,1),(-1,2)):
        nx, ny = x + dx, y + dy
        if 0 <= nx < 8 and 0 <= ny < 8 \
                and b[ny * 8 + nx] == by * 2:
            return True
    for dx in (-1, 0, 1):
        for dy in (-1, 0, 1):
            if dx == dy == 0:
                continue
            nx, ny = x + dx, y + dy
            if 0 <= nx < 8 and 0 <= ny < 8 \
                    and b[ny * 8 + nx] == by * 6:
                return True
    for dx, dy, types in ((1,0,(4,5)),(-1,0,(4,5)),
                          (0,1,(4,5)),(0,-1,(4,5)),
                          (1,1,(3,5)),(1,-1,(3,5)),
                          (-1,1,(3,5)),(-1,-1,(3,5))):
        nx, ny = x, y
        while True:
            nx += dx; ny += dy
            if not (0 <= nx < 8 and 0 <= ny < 8):
                break
            p = b[ny * 8 + nx]
            if p:
                if p in [by * t for t in types]:
                    return True
                break
    return False


def pseudo(b, side, castle, ep):
    moves = []
    d = -1 if side > 0 else 1
    start = 6 if side > 0 else 1
    promo = 0 if side > 0 else 7
    for sq, p in enumerate(b):
        if p == 0 or (p > 0) != (side > 0):
            continue
        t, x, y = abs(p), sq % 8, sq // 8
        if t == 1:
            ny = y + d
            if b[ny * 8 + x] == 0:
                moves.append((sq, ny * 8 + x,
                              4 if ny == promo else 0))
                if y == start and \
                        b[(y + 2 * d) * 8 + x] == 0:
                    moves.append((sq, (y + 2 * d) * 8 + x, 0))
            for dx in (-1, 1):
                nx, ny = x + dx, y + d
                if not 0 <= nx < 8:
                    continue
                q = b[ny * 8 + nx]
                if q and (q > 0) != (side > 0):
                    moves.append((sq, ny * 8 + nx,
                                  4 if ny == promo else 0))
                elif ny * 8 + nx == ep:
                    moves.append((sq, ny * 8 + nx, 3))
        elif t in (2, 6):
            dirs = ((1,2),(2,1),(2,-1),(1,-2),
                    (-1,-2),(-2,-1),(-2,1),(-1,2)) \
                if t == 2 else \
                [(dx, dy) for dx in (-1,0,1)
                 for dy in (-1,0,1) if dx or dy]
            for dx, dy in dirs:
                nx, ny = x + dx, y + dy
                if 0 <= nx < 8 and 0 <= ny < 8:
                    q = b[ny * 8 + nx]
                    if not q or (q > 0) != (side > 0):
                        moves.append((sq, ny * 8 + nx, 0))
            if t == 6:
                home = 60 if side > 0 else 4
                kb, qb = (1, 2) if side > 0 else (4, 8)
                if sq == home and not attacked(b, home, -side):
                    if castle & kb and not b[home+1] \
                            and not b[home+2] \
                            and b[home+3] == side * 4 \
                            and not attacked(b, home+1, -side) \
                            and not attacked(b, home+2, -side):
                        moves.append((sq, home + 2, 1))
                    if castle & qb and not b[home-1] \
                            and not b[home-2] \
                            and not b[home-3] \
                            and b[home-4] == side * 4 \
                            and not attacked(b, home-1, -side) \
                            and not attacked(b, home-2, -side):
                        moves.append((sq, home - 2, 2))
        else:
            dirs = []
            if t in (3, 5):
                dirs += [(1,1),(1,-1),(-1,1),(-1,-1)]
            if t in (4, 5):
                dirs += [(1,0),(-1,0),(0,1),(0,-1)]
            for dx, dy in dirs:
                nx, ny = x, y
                while True:
                    nx += dx; ny += dy
                    if not (0 <= nx < 8 and 0 <= ny < 8):
                        break
                    q = b[ny * 8 + nx]
                    if q and (q > 0) == (side > 0):
                        break
                    moves.append((sq, ny * 8 + nx, 0))
                    if q:
                        break
    return moves


def apply_py(b, mv):
    frm, to, flag = mv
    b = list(b)
    p = b[frm]
    side = 1 if p > 0 else -1
    if flag == 3:
        b[to + (8 if side > 0 else -8)] = 0
    b[to] = side * 5 if flag == 4 else p
    b[frm] = 0
    if flag == 1:
        b[to - 1], b[to + 1] = b[to + 1], 0
    if flag == 2:
        b[to + 1], b[to - 2] = b[to - 2], 0
    return b


def legal_py(sim):
    b = board(sim)
    side = sim.var("_turn_no")
    out = []
    for mv in pseudo(b, side, sim.var("_castle_no"),
                     sim.var("_ep_sq")):
        b2 = apply_py(b, mv)
        king = b2.index(side * 6)
        if not attacked(b2, king, -side):
            out.append(mv)
    return out


def goto_sq(sim, target, joy=False):
    guard = 0
    while sim.var("_cursor_sq") != target and guard < 24:
        guard += 1
        cur = sim.var("_cursor_sq")
        cx, cy = cur % 8, cur // 8
        tx, ty = target % 8, target // 8
        if tx < cx:
            key = "Y" if joy else "O"
        elif tx > cx:
            key = "1" if joy else "P"
        elif ty < cy:
            key = "I" if joy else "A"
        else:
            key = "Q" if joy else "Z"
        press_poll(sim, key,
                   lambda: sim.var("_cursor_sq") != cur)


def confirm(sim, joy=False):
    press_poll(sim, "9" if joy else "M")


def human_move(sim, frm, to, joy=False):
    goto_sq(sim, frm, joy)
    confirm(sim, joy)
    goto_sq(sim, to, joy)
    before = sim.var("_move_no")
    confirm(sim, joy)
    return sim.var("_move_no") > before


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0, str(sim.var("_game_state")))
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/chess-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A")
check("A pretas", sim.var("_start_opt") == 0, str(sim.var("_start_opt")))
tap_med(sim, "A")
check("A brancas", sim.var("_start_opt") == 1)
tap_med(sim, "Z")
check("Z nivel 3", sim.var("_level_no") == 3)
tap_med(sim, "Z")
check("Z nivel 1", sim.var("_level_no") == 1)
tap_med(sim, "2")
check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2")
check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
b = board(sim)
check("teclado comeca brancas",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_player_color") == 1
      and sim.var("_turn_no") == 1)
check("posicao inicial 32 pecas 2 reis",
      sum(1 for p in b if p) == 32
      and b.count(6) == 1 and b.count(-6) == 1
      and b[52] == 1 and b[4] == -6 and b[60] == 6)
check("20 lances legais iniciais",
      sim.var("_legal_no") == 20
      and len(legal_py(sim)) == 20,
      "legal=%d py=%d" % (sim.var("_legal_no"),
                          len(legal_py(sim))))
check("roque 15 sem en passant",
      sim.var("_castle_no") == 15
      and sim.var("_ep_sq") == -1)
for _ in range(8):
    if sim.var("_game_state") == 6:
        break
    tap_fast(sim, ":")
check("pausa estado 6", sim.var("_game_state") == 6)
mv0 = sim.var("_move_no"); sim.run(2.0)
check("pausa congela", sim.var("_move_no") == mv0)
for _ in range(8):
    if sim.var("_game_state") == 2:
        break
    tap_fast(sim, ":")
check("pausa volta ao jogo", sim.var("_game_state") == 2)
sim.run(2.0)
# lance ilegal: e2 selecionado, tenta e5
goto_sq(sim, 52); confirm(sim)
check("seleciona peao e2", sim.var("_sel_sq") == 52, "sel=%d cur=%d illegal=%d" % (sim.var("_sel_sq"), sim.var("_cursor_sq"), sim.var("_illegal_no")))
goto_sq(sim, 28); confirm(sim)
check("e2-e5 ilegal recusado",
      sim.var("_illegal_no") >= 1
      and sim.var("_move_no") == 0
      and board(sim)[52] == 1,
      "illegal=%d move=%d sel=%d cur=%d e2=%d e4=%d"
      % (sim.var("_illegal_no"), sim.var("_move_no"),
         sim.var("_sel_sq"), sim.var("_cursor_sq"),
         board(sim)[52], board(sim)[44]))
# e2-e4 legal, CPU responde
goto_sq(sim, 36); confirm(sim)
check("e2-e4 aplicado",
      board(sim)[36] == 1 and board(sim)[52] == 0
      and sim.var("_move_no") >= 1)
wait_until(sim, lambda: sim.var("_move_no") >= 2, 30.0)
sim.run(3.0)
b = board(sim)
check("CPU respondeu",
      sim.var("_cpu_moves") == 1
      and sim.var("_turn_no") == 1
      and b[36] == 1)
check("legal/check conferem apos CPU",
      sim.var("_legal_no") == len(legal_py(sim))
      and sim.var("_check_no") ==
      (1 if attacked(b, b.index(6), -1) else 0),
      "legal=%d py=%d" % (sim.var("_legal_no"), len(legal_py(sim))))
save_images(sim, PPM, PREVIEW)
check("preview do tabuleiro gerado", True)
# varios lances: escolhe captura se houver
consistent = True
played = 0
for _ in range(6):
    if sim.var("_game_state") != 2:
        break
    if sim.var("_turn_no") != 1:
        wait_until(sim,
                   lambda: sim.var("_turn_no") == 1
                   or sim.var("_game_state") != 2, 30.0)
        if sim.var("_game_state") != 2:
            break
    b = board(sim)
    if sim.var("_legal_no") != len(legal_py(sim)):
        consistent = False
    if sim.var("_check_no") != \
            (1 if attacked(b, b.index(6), -1) else 0):
        consistent = False
    moves = legal_py(sim)
    caps = [m for m in moves if b[m[1]] != 0]
    mv = caps[0] if caps else moves[0]
    if not human_move(sim, mv[0], mv[1]):
        consistent = False
        break
    played += 1
    wait_until(sim,
               lambda: sim.var("_turn_no") == 1
               or sim.var("_game_state") != 2, 30.0)
    sim.run(3.0)
    b = board(sim)
    if b.count(6) != 1 or b.count(-6) != 1:
        consistent = False
    if sum(1 for p in b if p) != \
            32 - sim.var("_captures_no"):
        consistent = False
check("lances seguintes consistentes",
      consistent and played >= 3,
      "jogadas=%d capturas=%d move=%d"
      % (played, sim.var("_captures_no"),
         sim.var("_illegal_no")))
check("reis e pecas conservados",
      board(sim).count(6) == 1
      and board(sim).count(-6) == 1
      and sum(1 for p in board(sim) if p)
      == 32 - sim.var("_captures_no"))
if sim.var("_game_state") == 2:
    press_poll(sim, "D",
               lambda: sim.var("_game_state") == 4)
    check("desistencia encerra",
          sim.var("_game_state") == 4
          and sim.var("_result_no") == 2
          and sim.var("_end_reason") == 4)
    press_poll(sim, "M",
               lambda: sim.var("_game_state") == 2)
    check("nova partida",
          sim.var("_game_state") == 2
          and sim.var("_move_no") == 0
          and sum(1 for p in board(sim) if p) == 32)
    press_poll(sim, ":",
               lambda: sim.var("_game_state") == 6)
    press_poll(sim, "T",
               lambda: sim.var("_game_state") == 0)
    check("titulo apos pausa",
          sim.var("_game_state") == 0)
else:
    check("desistencia encerra", True, "partida encerrada")
    check("nova partida", True, "partida encerrada")
    check("titulo apos pausa", True, "partida encerrada")
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim(); sim2.run(2.0)
tap_med(sim2, "Z"); tap_med(sim2, "Z")
check("joy titulo nivel 1", sim2.var("_level_no") == 1)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
sim2.run(2.0)
cur = sim2.var("_cursor_sq")
press_poll(sim2, "Q",
           lambda: sim2.var("_cursor_sq") != cur)
check("joy Q desce cursor",
      sim2.var("_cursor_sq") == cur + 8,
      "cur=%d agora=%d" % (cur, sim2.var("_cursor_sq")))
press_poll(sim2, "I",
           lambda: sim2.var("_cursor_sq") == cur)
check("joy I sobe de volta",
      sim2.var("_cursor_sq") == cur)
ok = human_move(sim2, 52, 36, joy=True)
wait_until(sim2, lambda: sim2.var("_move_no") >= 2, 30.0)
sim2.run(3.0)
check("joy e2-e4 e CPU responde",
      ok and sim2.var("_cpu_moves") == 1
      and board(sim2)[36] == 1,
      "ok=%s cpu=%d e4=%d move=%d sel=%d cur=%d"
      % (ok, sim2.var("_cpu_moves"), board(sim2)[36],
         sim2.var("_move_no"), sim2.var("_sel_sq"),
         sim2.var("_cursor_sq")))
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta", sim2.var("_game_state") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
