#!/usr/bin/env python3
"""Smoke WHIST (troca declarada de PATIENCE, sem edicao ZX81 distinta; Whist Bug-Byte ZX81). Mesmo roteiro nas 3 versoes, sem pokes, so leitura: opcoes A/Z/2, ajuda, mao de 52 cartas sem repeticao, bot segue o naipe e joga a mao inteira conferindo vencedor de cada vaza e pontos, jogada ilegal recusada, pausa, e joystick 1 sem misturar teclado."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "whist"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/whist-sg6-screen.ppm" if SG6 else
    "/tmp/whist-mono-screen.ppm" if MONO else
    "/tmp/whist-screen.ppm")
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
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_end_reason",
             "_control_joystick_mode",
             "_players_mode", "_phase_no",
             "_speed_no", "_hand_card", "_hand_n",
             "_trick_card", "_tricks_team",
             "_points_team", "_trump_suit",
             "_trump_card", "_dealer_no",
             "_leader_no", "_turn_no", "_led_suit",
             "_trick_n", "_winner_no", "_deal_no",
             "_cursor_no", "_rejected_no",
             "_played_no", "_cpu_plays",
             "_legal_no", "_tricks_played",
             "_match_winner", "_ticks",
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
    a = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[a + 2 * i] | (sim.m.memory[a + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out




def hands(sim):
    hc = arr(sim, "_hand_card", 52)
    hn = arr(sim, "_hand_n", 4)
    return [hc[p * 13:p * 13 + hn[p]] for p in range(4)], hn


def consistent(sim):
    hs, hn = hands(sim)
    trick = arr(sim, "_trick_card", 4)
    cards = []
    for h in hs:
        cards += h
    played_tricks = sim.var("_tricks_played")
    # cartas em maos + vaza atual + vazas
    # ja recolhidas = 52
    in_trick = [c for c in trick if c >= 0]
    if len(in_trick) != sim.var("_trick_n"):
        return False
    total = len(cards) + len(in_trick)
    done = played_tricks * 4
    if sim.var("_trick_n") == 4:
        done -= 4
    if total + done != 52:
        return False
    if len(set(cards + in_trick)) != total:
        return False
    if any(c < 0 or c > 51 for c in cards + in_trick):
        return False
    tt = arr(sim, "_tricks_team", 2)
    if tt[0] + tt[1] != played_tricks:
        return False
    return True


def legal_idx(sim):
    hs, hn = hands(sim)
    trick_n = sim.var("_trick_n")
    led = sim.var("_led_suit")
    out = []
    for i, c in enumerate(hs[0]):
        if trick_n == 0 or c // 13 == led:
            out.append(i)
        elif not any(x // 13 == led for x in hs[0]):
            out.append(i)
    return out


def expected_winner(sim):
    trick = arr(sim, "_trick_card", 4)
    leader = sim.var("_leader_no")
    trump = sim.var("_trump_suit")
    led = trick[leader] // 13
    best = leader
    for k in range(1, 4):
        p = (leader + k) % 4
        c, b = trick[p], trick[best]
        if c // 13 == trump and b // 13 != trump:
            best = p
        elif c // 13 == b // 13 and c % 13 > b % 13:
            best = p
        elif b // 13 != trump and c // 13 == led \
                and b // 13 != led:
            best = p
    return best


def move_cursor(sim, target, joy=False):
    for _ in range(20):
        cur = sim.var("_cursor_no")
        if cur == target:
            return True
        if cur < target:
            tap_fast(sim, "1" if joy else "P")
        else:
            tap_fast(sim, "Y" if joy else "O")
    return sim.var("_cursor_no") == target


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

# opcoes: A x2 facil, Z meta7, Z meta5,
# 2 x2 velocidade 4 (CPU rapida p/ bot)
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
check("meta 7", sim.var("_players_mode") == 1)
tap(sim, "Z")
tap(sim, "2")
tap(sim, "2")
check("facil meta5 vel4",
      sim.var("_skill_mode") == 0
      and sim.var("_players_mode") == 0
      and sim.var("_speed_no") == 4,
      (sim.var("_skill_mode"),
       sim.var("_players_mode"),
       sim.var("_speed_no")))
tap(sim, "H")
check("tela ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
check("jogo teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
hs, hn = hands(sim)
allc = [c for h in hs for c in h]
check("52 cartas sem repeticao",
      hn == [13, 13, 13, 13]
      and sorted(allc) == list(range(52))
      and consistent(sim), hn)
check("trunfo valido",
      0 <= sim.var("_trump_suit") <= 3
      and sim.var("_trump_card") // 13
      == sim.var("_trump_suit"))
# espera sua vez p/ preview
for _ in range(60):
    if sim.var("_turn_no") == 0 \
            and sim.var("_trick_n") < 4:
        break
    sim.run(0.5)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("campo desenhado", max(cols) < sum(cols) * 0.98,
      cols)
check("fundo dominante certo",
      (cols[1] > cols[0]) if MONO else True, cols)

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

# bot joga a mao inteira seguindo o naipe
recorded = 0
winners_ok = True
cons_ok = True
illegal_tried = False
illegal_ok = False
final_tt = None
final_pt = None
steps = 0
while steps < 3000:
    steps += 1
    if sim.var("_game_state") == 5:
        break
    if sim.var("_deal_no") > 1:
        break
    if not consistent(sim):
        # leitura pode cair no meio de uma
        # jogada da CPU; so falha se persistir
        okc = False
        for _ in range(6):
            sim.run(0.3)
            if consistent(sim):
                okc = True
                break
        if not okc:
            cons_ok = False
            break
        continue
    if sim.var("_trick_n") == 4 \
            and sim.var("_tricks_played") > recorded:
        recorded = sim.var("_tricks_played")
        if expected_winner(sim) != sim.var("_winner_no"):
            winners_ok = False
        if recorded == 13:
            # espera pontuar (deal_done)
            for _ in range(40):
                sim.run(0.2)
                if sim.var("_deal_no") > 1 \
                        or sim.var("_game_state") == 5:
                    break
                final_tt = arr(sim, "_tricks_team", 2)
                final_pt = arr(sim, "_points_team", 2)
            break
    if sim.var("_turn_no") == 0 \
            and sim.var("_trick_n") < 4 \
            and sim.var("_game_state") == 2:
        hs, hn = hands(sim)
        leg = legal_idx(sim)
        if not leg:
            break
        if not illegal_tried:
            ill = [i for i in range(hn[0])
                   if i not in leg]
            if ill:
                illegal_tried = True
                rej0 = sim.var("_rejected_no")
                move_cursor(sim, ill[0])
                tap_fast(sim, "M")
                illegal_ok = (
                    sim.var("_rejected_no") == rej0 + 1
                    and arr(sim, "_hand_n", 4)[0] == hn[0]
                    and sim.var("_turn_no") == 0)
        # menor carta legal
        target = min(leg,
                     key=lambda i: hs[0][i] % 13)
        move_cursor(sim, target)
        tap_fast(sim, "M")
    else:
        sim.run(0.15)
check("bot completou 13 vazas", recorded == 13,
      (recorded, sim.var("_tricks_played"),
       sim.var("_deal_no"), sim.var("_game_state")))
check("vencedor de cada vaza confere", winners_ok)
check("consistencia 52 cartas na mao", cons_ok)
check("jogada ilegal recusada",
      illegal_tried and illegal_ok,
      (illegal_tried, sim.var("_rejected_no")))
if final_tt is None:
    final_tt = arr(sim, "_tricks_team", 2)
    final_pt = arr(sim, "_points_team", 2)
exp_pt = [max(0, final_tt[0] - 6),
          max(0, final_tt[1] - 6)]
# se ja virou a mao, pontos seguem os da 1a
check("pontos = vazas alem de 6",
      final_pt == exp_pt
      or arr(sim, "_points_team", 2) == exp_pt,
      (final_tt, final_pt, exp_pt))
check("cpu jogou", sim.var("_cpu_plays") >= 39,
      sim.var("_cpu_plays"))
check("voce jogou 13", sim.var("_shots_no") >= 13,
      sim.var("_shots_no"))

for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "T" if sim.var("_game_state") == 2
        else "M")
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "9")
check("jogo joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
hs, hn = hands(sim)
check("mao limpa joystick",
      hn == [13, 13, 13, 13] and consistent(sim), hn)
for _ in range(80):
    if sim.var("_turn_no") == 0 \
            and sim.var("_trick_n") < 4:
        break
    sim.run(0.3)
leg = legal_idx(sim)
move_cursor(sim, leg[0], joy=True)
cur0 = sim.var("_cursor_no")
tap_fast(sim, "O")
check("teclado nao mistura no joystick",
      sim.var("_cursor_no") == cur0)
tap_fast(sim, "Q")
check("Q baixo sem efeito no cursor",
      sim.var("_cursor_no") == cur0)
shots0 = sim.var("_shots_no")
tap(sim, "9")
check("fogo joga carta legal",
      sim.var("_shots_no") == shots0 + 1
      and consistent(sim),
      (sim.var("_shots_no"), shots0))
check("sem violacao AY reg7 no fim",
      sim.direction_violations == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
