#!/usr/bin/env python3
"""Smoke NAPOLEON AT AUSTERLITZ (troca declarada de RISK, sem edicao ZX81; Napoleon at Austerlitz, KW Software, ZX81 1982/83, perdido). Mesmo roteiro nas 3 versoes, sem pokes, so leitura: opcoes A/Z/2, ajuda, posicoes/forcas iniciais, selecao e movimentos ilegais recusados, pausa, bot joga a partida inteira conferindo conservacao de forca (inicial+reforcos-baixas), dados e perdas de cada combate, reforcos por objetivos, CPU, fim e vencedor; joystick 1 sem misturar teclado."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "napoleon-at-austerlitz"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/napoleon-sg6-screen.ppm" if SG6 else
    "/tmp/napoleon-mono-screen.ppm" if MONO else
    "/tmp/napoleon-screen.ppm")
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
             "_round_no", "_frame_no",
             "_skill_mode", "_time_left",
             "_control_joystick_mode",
             "_players_mode", "_phase_no",
             "_speed_no", "_turn_no",
             "_cursor_no", "_sel_no",
             "_unit_side", "_unit_x", "_unit_y",
             "_unit_str", "_unit_done",
             "_total_str", "_obj_held",
             "_losses_no", "_attacks_no",
             "_moves_no", "_cpu_plays",
             "_rejected_no", "_reinf_no",
             "_winner_no", "_dice_no",
             "_dice_atk_n", "_dice_def_n",
             "_last_loss_atk", "_last_loss_def",
             "_points_team", "_max_rounds",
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


def arr(sim, name, n):
    a = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[a + 2 * i] | (sim.m.memory[a + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


MAP = ["...HV...", ".~.HH...", ".~.HH.V.",
       ".~..H...", "..V..~..", ".V...~~."]


def units(sim):
    return (arr(sim, "_unit_side", 12),
            arr(sim, "_unit_x", 12),
            arr(sim, "_unit_y", 12),
            arr(sim, "_unit_str", 12),
            arr(sim, "_unit_done", 12))


def consistent(sim, initial_total):
    side, xs, ys, st, done = units(sim)
    cells = []
    for i in range(12):
        if st[i] < 0:
            return False
        if st[i] == 0:
            continue
        if not (0 <= xs[i] < 8 and 0 <= ys[i] < 6):
            return False
        if MAP[ys[i]][xs[i]] == "~":
            return False
        if (xs[i], ys[i]) in cells:
            return False
        cells.append((xs[i], ys[i]))
    total = sum(st)
    losses = sum(arr(sim, "_losses_no", 2))
    if initial_total + sim.var("_reinf_no") - losses != total:
        return False
    ts = arr(sim, "_total_str", 2)
    if ts[0] != sum(st[i] for i in range(12)
                    if side[i] == 0):
        return False
    if ts[1] != sum(st[i] for i in range(12)
                    if side[i] == 1):
        return False
    obj = [0, 0]
    for i in range(12):
        if st[i] > 0 and MAP[ys[i]][xs[i]] in "HV":
            obj[side[i]] += 1
    if arr(sim, "_obj_held", 2) != obj:
        return False
    pts = arr(sim, "_points_team", 2)
    if pts != [ts[0] + obj[0] * 5, ts[1] + obj[1] * 5]:
        return False
    return True


def move_cursor(sim, tx, ty):
    for _ in range(24):
        cur = sim.var("_cursor_no")
        cx, cy = cur % 8, cur // 8
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            tap_fast(sim, "P")
        elif cx > tx:
            tap_fast(sim, "O")
        elif cy < ty:
            tap_fast(sim, "Z")
        else:
            tap_fast(sim, "A")
    cur = sim.var("_cursor_no")
    return cur % 8 == tx and cur // 8 == ty


def passable(sim, x, y):
    if not (0 <= x < 8 and 0 <= y < 6):
        return False
    if MAP[y][x] == "~":
        return False
    side, xs, ys, st, done = units(sim)
    for i in range(12):
        if st[i] > 0 and xs[i] == x and ys[i] == y:
            return False
    return True


def can_move(sim, u, x, y):
    side, xs, ys, st, done = units(sim)
    if not passable(sim, x, y):
        return False
    d = abs(xs[u] - x) + abs(ys[u] - y)
    if d == 1:
        return True
    if d != 2:
        return False
    if passable(sim, x, ys[u]):
        return True
    if passable(sim, xs[u], y):
        return True
    return passable(sim, (xs[u] + x) // 2,
                    (ys[u] + y) // 2)


sim = Sim()
sim.run(2.0)
check("titulo", sim.var("_game_state") == 0,
      sim.var("_round_no"))
check("modo video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
cols = sim.colors()
check("titulo desenhado", max(cols) < sum(cols) * 0.98,
      cols)
check("sem violacao AY reg7",
      sim.direction_violations == 0)

tap(sim, "A")
tap(sim, "A")
tap(sim, "A")
check("cpu normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("rodadas 12", sim.var("_players_mode") == 1
      and sim.var("_max_rounds") == 12)
tap(sim, "Z")
tap(sim, "2")
tap(sim, "2")
check("rodadas8 vel4",
      sim.var("_players_mode") == 0
      and sim.var("_speed_no") == 4,
      (sim.var("_players_mode"), sim.var("_speed_no")))
tap(sim, "H")
check("tela ajuda", sim.var("_game_state") == 1, sim.var("_game_state"))
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
check("jogo teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
sim.run(1.0)
side, xs, ys, st, done = units(sim)
initial_total = sum(st)
check("12 corpos vivos", all(v > 0 for v in st), st)
check("lados 6x6", side == [0] * 6 + [1] * 6, side)
ok_init = False
for _ in range(40):
    if consistent(sim, initial_total):
        ok_init = True
        break
    sim.run(0.3)
check("consistencia inicial", ok_init,
      (initial_total, arr(sim, "_total_str", 2), xs, ys, arr(sim, "_obj_held", 2), arr(sim, "_points_team", 2), arr(sim, "_losses_no", 2), sim.var("_reinf_no")))
sim.run(3.0)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("campo desenhado", max(cols) < sum(cols) * 0.98,
      cols)
check("fundo dominante certo",
      (cols[1] > cols[0]) if MONO else True, cols)

# ilegais: selecionar inimigo; mover longe;
# atacar nao vizinho
rej0 = sim.var("_rejected_no")
move_cursor(sim, xs[6], ys[6])
tap(sim, "M")
check("selecionar inimigo recusado",
      sim.var("_rejected_no") == rej0 + 1
      and sim.var("_sel_no") == -1,
      (sim.var("_cursor_no"), sim.var("_rejected_no"), sim.var("_phase_no"), sim.var("_game_state"), sim.var("_sel_no")))
move_cursor(sim, xs[0], ys[0])
tap_fast(sim, "M")
check("seleciona corpo", sim.var("_sel_no") == 0)
rej0 = sim.var("_rejected_no")
move_cursor(sim, 7, 5)
tap_fast(sim, "M")
check("mover longe/atacar longe recusado",
      sim.var("_rejected_no") == rej0 + 1
      and sim.var("_sel_no") == 0)
# passar a vez do corpo 0 (selecionar de novo)
move_cursor(sim, xs[0], ys[0])
tap_fast(sim, "M")
check("passar a vez", sim.var("_sel_no") == -1
      and arr(sim, "_unit_done", 12)[0] == 1)

for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    tap(sim, "[")
check("pausa", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "[")
check("retoma", sim.var("_game_state") == 2)

# bot joga a partida inteira
cons_ok = True
dice_ok = True
reinf_ok = True
seen_attacks = 0
seen_round = sim.var("_round_no")
seen_reinf = sim.var("_reinf_no")
max_gain = 0
steps = 0
while steps < 6000:
    steps += 1
    if sim.var("_game_state") == 5:
        break
    if sim.var("_game_state") != 2:
        sim.run(0.3)
        continue
    if not consistent(sim, initial_total):
        okc = False
        for _ in range(40):
            sim.run(0.3)
            if consistent(sim, initial_total):
                okc = True
                break
        if not okc:
            cons_ok = False
            print("INCONSISTENTE", units(sim),
                  sim.var("_reinf_no"),
                  arr(sim, "_losses_no", 2))
            break
        continue
    if sim.var("_attacks_no") != seen_attacks:
        seen_attacks = sim.var("_attacks_no")
        dice = arr(sim, "_dice_no", 5)
        na = sim.var("_dice_atk_n")
        nd = sim.var("_dice_def_n")
        da = sorted(dice[:na], reverse=True)
        dd = sorted(dice[3:3 + nd], reverse=True)
        pairs = min(na, nd)
        la = sum(1 for i in range(pairs)
                 if da[i] <= dd[i])
        ld = pairs - la
        if not (1 <= na <= 3 and 1 <= nd <= 2
                and all(1 <= v <= 6 for v in da)
                and all(1 <= v <= 7 for v in dd)
                and la == sim.var("_last_loss_atk")
                and ld == sim.var("_last_loss_def")):
            dice_ok = False
            print("DADOS", dice, na, nd, la, ld)
    if sim.var("_round_no") != seen_round:
        seen_round = sim.var("_round_no")
        gain = sim.var("_reinf_no") - seen_reinf
        seen_reinf = sim.var("_reinf_no")
        if gain > max_gain:
            max_gain = gain
        if gain < 0 or gain > 6:
            reinf_ok = False
    if sim.var("_phase_no") == 1:
        sim.run(0.4)
        continue
    if sim.var("_phase_no") != 0:
        sim.run(0.3)
        continue
    side, xs, ys, st, done = units(sim)
    pending = [i for i in range(6)
               if st[i] > 0 and not done[i]]
    if not pending:
        tap_fast(sim, "N")
        continue
    u = pending[0]
    # atacar vizinho se houver
    target = None
    for i in range(6, 12):
        if st[i] > 0 and abs(xs[u] - xs[i]) \
                + abs(ys[u] - ys[i]) == 1:
            target = (xs[i], ys[i])
            break
    if target is None:
        best = None
        for y in range(6):
            for x in range(8):
                if not can_move(sim, u, x, y):
                    continue
                d = min(abs(x - xs[i]) + abs(y - ys[i])
                        for i in range(6, 12)
                        if st[i] > 0)
                v = -d * 10
                if MAP[y][x] in "HV":
                    v += 25
                if d == 1:
                    v += 15
                if best is None or v > best[0]:
                    best = (v, x, y)
        if best is not None:
            target = (best[1], best[2])
    move_cursor(sim, xs[u], ys[u])
    tap_fast(sim, "M")
    if sim.var("_sel_no") != u:
        sim.run(0.3)
        continue
    if target is None:
        tap_fast(sim, "M")  # passa
    else:
        move_cursor(sim, target[0], target[1])
        tap_fast(sim, "M")

check("bot completou a partida",
      sim.var("_game_state") == 5,
      (sim.var("_round_no"), sim.var("_phase_no"),
       steps))
check("consistencia/conservacao", cons_ok)
check("dados e perdas conferem", dice_ok
      and seen_attacks >= 1, seen_attacks)
check("reforcos por rodada <=6", reinf_ok,
      (sim.var("_reinf_no"), max_gain))
check("houve reforcos", sim.var("_reinf_no") >= 1,
      sim.var("_reinf_no"))
check("cpu jogou", sim.var("_cpu_plays") >= 6,
      sim.var("_cpu_plays"))
check("movimentos e combates",
      sim.var("_moves_no") >= 6
      and sim.var("_attacks_no") >= 1,
      (sim.var("_moves_no"), sim.var("_attacks_no")))
side, xs, ys, st, done = units(sim)
ts = arr(sim, "_total_str", 2)
pts = arr(sim, "_points_team", 2)
w = sim.var("_winner_no")
exp_w = (0 if ts[1] <= 0 else 1 if ts[0] <= 0
         else 0 if pts[0] > pts[1]
         else 1 if pts[1] > pts[0] else 2)
check("vencedor confere", w == exp_w, (w, ts, pts))
check("rodadas no limite",
      sim.var("_round_no") <= 8, sim.var("_round_no"))

for _ in range(6):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "M")
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "9")
check("jogo joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sim.run(1.0)
side, xs, ys, st, done = units(sim)
ok_joy = False
for _ in range(40):
    if all(v > 0 for v in st) \
            and consistent(sim, sum(st)):
        ok_joy = True
        break
    sim.run(0.3)
    side, xs, ys, st, done = units(sim)
check("partida limpa joystick", ok_joy, st)
tap(sim, "9")  # fogo seleciona (0,1)
sim.run(1.5)
check("fogo seleciona", sim.var("_sel_no") == 0,
      sim.var("_sel_no"))
cur0 = sim.var("_cursor_no")
tap_fast(sim, "O")
check("teclado nao mistura no joystick",
      sim.var("_cursor_no") == cur0
      and sim.var("_sel_no") == 0)
tap(sim, "1")  # direita
tap(sim, "Q")  # baixo do joystick 1
check("joystick dir+baixo (Q)",
      sim.var("_cursor_no") == cur0 + 1 + 8,
      sim.var("_cursor_no"))
tap(sim, "I")  # cima
check("joystick cima",
      sim.var("_cursor_no") == cur0 + 1)
tap(sim, "Y")  # esquerda, volta a (0,1)
tap(sim, "I")  # cima, (0,0) livre
mv0 = sim.var("_moves_no")
tap(sim, "9")  # fogo move p/ (0,0)
side, xs, ys, st, done = units(sim)
check("fogo move corpo",
      sim.var("_moves_no") == mv0 + 1
      and xs[0] == 0 and ys[0] == 0,
      (xs[0], ys[0], sim.var("_moves_no"), sim.var("_cursor_no"), sim.var("_sel_no"), sim.var("_phase_no"), sim.var("_rejected_no")))
check("sem violacao AY reg7 no fim",
      sim.direction_violations == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
