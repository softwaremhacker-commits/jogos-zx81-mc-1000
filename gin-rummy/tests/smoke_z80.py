#!/usr/bin/env python3
"""Smoke GIN RUMMY (troca declarada de UNO, sem edicao ZX81; Gin-Rummy Biocal Software p/ ZX/TS, Syntax mai/1984). Mesmo roteiro nas 3 versoes, sem pokes, so leitura: opcoes A/Z/2, ajuda, 52 cartas sem repeticao, bot otimo joga a mao inteira conferindo sobras, gin/undercut e pontos, bate ilegal e descartar a que pegou recusados, pausa, e joystick 1 sem misturar teclado."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "gin-rummy"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gin-rummy-sg6-screen.ppm" if SG6 else
    "/tmp/gin-rummy-mono-screen.ppm" if MONO else
    "/tmp/gin-rummy-screen.ppm")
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
             "_speed_no", "_hand_card", "_hand_n",
             "_stock_card", "_stock_n",
             "_disc_card", "_disc_n",
             "_points_team", "_dealer_no",
             "_turn_no", "_cursor_no", "_dw_no",
             "_knocker_no", "_gin_flag",
             "_undercut_flag", "_last_gain",
             "_deal_no", "_match_winner",
             "_rejected_no", "_played_no",
             "_cpu_plays", "_draws_stock",
             "_draws_disc", "_reshuffles_no",
             "_took_disc_card", "_ticks",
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


def arr(sim, name, n):
    a = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[a + 2 * i] | (sim.m.memory[a + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def state(sim):
    hn = arr(sim, "_hand_n", 2)
    hc = arr(sim, "_hand_card", 22)
    hands = [hc[0:hn[0]], hc[11:11 + hn[1]]]
    stock = arr(sim, "_stock_card", 52)[:sim.var("_stock_n")]
    disc = arr(sim, "_disc_card", 52)[:sim.var("_disc_n")]
    return hands, hn, stock, disc


def consistent(sim):
    hands, hn, stock, disc = state(sim)
    cards = hands[0] + hands[1] + stock + disc
    if sorted(cards) != list(range(52)):
        return False
    if hn[0] not in (10, 11) or hn[1] not in (10, 11):
        return False
    return True


def cval(c):
    return min(c % 13 + 1, 10)


def deadwood(cards):
    cards = sorted(cards)
    n = len(cards)

    def rec(mask):
        if mask == 0:
            return 0
        i = 0
        while not mask & (1 << i):
            i += 1
        c = cards[i]
        best = cval(c) + rec(mask & ~(1 << i))
        mates = [j for j in range(i + 1, n)
                 if mask & (1 << j) and cards[j] % 13 == c % 13]
        if len(mates) >= 2:
            for a in range(len(mates)):
                for b in range(a + 1, len(mates)):
                    sub = mask & ~(1 << i) & ~(1 << mates[a]) \
                        & ~(1 << mates[b])
                    best = min(best, rec(sub))
            if len(mates) == 3:
                sub = mask & ~(1 << i)
                for j in mates:
                    sub &= ~(1 << j)
                best = min(best, rec(sub))
        if c % 13 <= 10:
            sub = mask & ~(1 << i)
            for k in range(1, 13 - c % 13):
                if i + k >= n or cards[i + k] != c + k \
                        or not mask & (1 << (i + k)):
                    break
                sub &= ~(1 << (i + k))
                if k >= 2:
                    best = min(best, rec(sub))
        return best

    return rec((1 << n) - 1)


def greedy_melds(cards):
    cards = sorted(cards)
    used = [False] * len(cards)
    melds = []
    for i in range(len(cards)):
        if used[i]:
            continue
        ln = 1
        while i + ln < len(cards) and not used[i + ln] \
                and cards[i + ln] == cards[i] + ln \
                and cards[i + ln] % 13 > ln - 1:
            ln += 1
        if ln >= 3:
            melds.append(cards[i:i + ln])
            for j in range(ln):
                used[i + j] = True
            continue
        same = [j for j in range(i, len(cards))
                if not used[j] and cards[j] % 13 == cards[i] % 13]
        if len(same) >= 3:
            melds.append([cards[j] for j in same])
            for j in same:
                used[j] = True
    return melds


def defender_dw(knocker_cards, defender_cards):
    melds = greedy_melds(knocker_cards)

    def layoff_ok(c):
        for meld in melds:
            mn = meld[0] % 13
            mx = meld[-1] % 13
            if mn == mx:
                if c % 13 == mn:
                    return True
            elif c // 13 == meld[0] // 13:
                if c % 13 == mn - 1 or c % 13 == mx + 1:
                    return True
        return False

    cards = list(defender_cards)
    best = deadwood(cards)
    i = 0
    while i < len(cards):
        if not layoff_ok(cards[i]):
            i += 1
            continue
        tmp = cards[:i] + cards[i + 1:]
        dw = deadwood(tmp)
        if dw < best:
            best = dw
            cards = tmp
            i = 0
        else:
            i += 1
    return best


def best_discard(cards, forbid_card):
    best = None
    for i, c in enumerate(cards):
        if c == forbid_card:
            continue
        dw = deadwood(cards[:i] + cards[i + 1:])
        if best is None or dw < best[0]:
            best = (dw, i)
    return best


def move_cursor(sim, target, joy=False):
    for _ in range(30):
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

# opcoes: A x3 volta normal, Z meta100, Z meta50,
# 2 x2 velocidade 4 (CPU rapida p/ bot)
tap(sim, "A")
tap(sim, "A")
tap(sim, "A")
check("cpu normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("meta 100", sim.var("_players_mode") == 1)
tap(sim, "Z")
tap(sim, "2")
tap(sim, "2")
check("meta50 vel4",
      sim.var("_players_mode") == 0
      and sim.var("_speed_no") == 4,
      (sim.var("_players_mode"), sim.var("_speed_no")))
tap(sim, "H")
check("tela ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
check("jogo teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
for _ in range(20):
    if consistent(sim):
        break
    sim.run(0.2)
hands, hn, stock, disc = state(sim)
check("52 cartas sem repeticao",
      hn[0] == 10 and hn[1] in (10, 11)
      and consistent(sim),
      (hn, len(stock), len(disc)))
# espera sua vez p/ preview
for _ in range(80):
    if sim.var("_turn_no") == 0:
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

# bot otimo joga a mao inteira
cons_ok = True
illegal_knock_tried = False
illegal_knock_ok = False
illegal_took_tried = False
illegal_took_ok = False
end_info = None
transitions = []
deal_baseline = [0, 0]
seen_deal = 1
steps = 0
while steps < 4000:
    steps += 1
    if sim.var("_game_state") == 5:
        break
    tr = (sim.var("_deal_no"), sim.var("_phase_no"),
          sim.var("_knocker_no"))
    if not transitions or transitions[-1] != tr:
        transitions.append(tr)
    if sim.var("_deal_no") != seen_deal:
        seen_deal = sim.var("_deal_no")
        deal_baseline = arr(sim, "_points_team", 2)
    if sim.var("_deal_no") > 1 and end_info is not None:
        break
    if sim.var("_deal_no") > 2:
        break
    if sim.var("_phase_no") == 2 and end_info is None:
        hands, hn, stock, disc = state(sim)
        end_info = {
            "knocker": sim.var("_knocker_no"),
            "gin": sim.var("_gin_flag"),
            "undercut": sim.var("_undercut_flag"),
            "gain": sim.var("_last_gain"),
            "points": arr(sim, "_points_team", 2),
            "hands": [list(h) for h in hands],
            "dw": arr(sim, "_dw_no", 2),
            "baseline": list(deal_baseline),
        }
        break
    if not consistent(sim):
        okc = False
        for _ in range(60):
            sim.run(0.3)
            if consistent(sim):
                okc = True
                break
        if not okc:
            cons_ok = False
            print("INCONSISTENTE", state(sim),
                  sim.var("_turn_no"), sim.var("_phase_no"),
                  sim.var("_deal_no"))
            break
        continue
    if sim.var("_turn_no") == 0 and sim.var("_game_state") == 2:
        hands, hn, stock, disc = state(sim)
        if sim.var("_phase_no") == 0:
            cur = deadwood(hands[0])
            dw, _ = best_discard(hands[0] + [disc[-1]],
                                 disc[-1])
            move_cursor(sim, 1 if dw < cur
                        or not illegal_took_tried else 0)
            tap_fast(sim, "M")
        elif sim.var("_phase_no") == 1:
            took = sim.var("_took_disc_card")
            if not illegal_took_tried and took >= 0 \
                    and took in hands[0]:
                illegal_took_tried = True
                rej0 = sim.var("_rejected_no")
                move_cursor(sim, hands[0].index(took))
                tap_fast(sim, "M")
                illegal_took_ok = (
                    sim.var("_rejected_no") == rej0 + 1
                    and sim.var("_phase_no") == 1)
                hands, hn, stock, disc = state(sim)
            dw, idx = best_discard(hands[0], took)
            if not illegal_knock_tried and dw > 10:
                illegal_knock_tried = True
                rej0 = sim.var("_rejected_no")
                move_cursor(sim, idx)
                tap_fast(sim, "N")
                illegal_knock_ok = (
                    sim.var("_rejected_no") == rej0 + 1
                    and sim.var("_phase_no") == 1)
            move_cursor(sim, idx)
            tap_fast(sim, "N" if dw <= 10 else "M")
        else:
            sim.run(0.3)
    else:
        sim.run(0.15)

check("bot completou a mao", end_info is not None,
      (sim.var("_deal_no"), sim.var("_game_state"),
       sim.var("_phase_no"), transitions))
check("consistencia 52 cartas", cons_ok)
check("bate ilegal recusado",
      illegal_knock_tried and illegal_knock_ok,
      (illegal_knock_tried, sim.var("_rejected_no")))
check("descartar a que pegou recusado",
      illegal_took_tried and illegal_took_ok,
      illegal_took_tried)
if end_info is not None:
    k = end_info["knocker"]
    d = 1 - k
    dk = deadwood(end_info["hands"][k])
    dd_raw = deadwood(end_info["hands"][d])
    dd_adj = dd_raw if dk == 0 else defender_dw(
        end_info["hands"][k], end_info["hands"][d])
    check("sobras conferem",
          end_info["dw"][k] == dk
          and end_info["dw"][d] in (dd_raw, dd_adj),
          (end_info["dw"], dk, dd_raw, dd_adj))
    check("quem bateu sobra ate 10", dk <= 10, dk)
    check("gin confere", end_info["gin"] == (1 if dk == 0 else 0),
          (end_info["gin"], dk))
    if dk == 0:
        exp_gain = dd_raw + 25
        exp_points = list(end_info["baseline"])
        exp_points[k] += exp_gain
        exp_under = 0
    else:
        dd = defender_dw(end_info["hands"][k],
                         end_info["hands"][d])
        if dd <= dk:
            exp_gain = dk - dd + 25
            exp_points = list(end_info["baseline"])
            exp_points[d] += exp_gain
            exp_under = 1
        else:
            exp_gain = dd - dk
            exp_points = list(end_info["baseline"])
            exp_points[k] += exp_gain
            exp_under = 0
    check("pontos da mao conferem",
          end_info["gain"] == exp_gain
          and end_info["points"] == exp_points
          and end_info["undercut"] == exp_under,
          (end_info, exp_gain, exp_points, exp_under))
check("cpu jogou", sim.var("_cpu_plays") >= 1,
      sim.var("_cpu_plays"))
check("compras registradas",
      sim.var("_draws_stock") + sim.var("_draws_disc") >= 2,
      (sim.var("_draws_stock"), sim.var("_draws_disc")))

for _ in range(6):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "T" if sim.var("_game_state") == 2 else "M")
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "9")
check("jogo joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
for _ in range(20):
    if consistent(sim):
        break
    sim.run(0.2)
hands, hn, stock, disc = state(sim)
check("mao limpa joystick", hn[0] == 10
      and hn[1] in (10, 11) and consistent(sim), hn)
for _ in range(120):
    if sim.var("_turn_no") == 0 \
            and sim.var("_phase_no") == 0:
        break
    sim.run(0.3)
move_cursor(sim, 1, joy=True)
cur0 = sim.var("_cursor_no")
tap_fast(sim, "O")
check("teclado nao mistura no joystick",
      sim.var("_cursor_no") == cur0)
tap_fast(sim, "Q")
check("Q baixo sem efeito no cursor",
      sim.var("_cursor_no") == cur0)
tap(sim, "9")
check("fogo compra",
      sim.var("_phase_no") == 1
      and arr(sim, "_hand_n", 2)[0] == 11
      and arr(sim, "_hand_n", 2)[1] in (9, 10)
      and consistent(sim),
      (sim.var("_phase_no"), arr(sim, "_hand_n", 2)))
check("sem violacao AY reg7 no fim",
      sim.direction_violations == 0)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
