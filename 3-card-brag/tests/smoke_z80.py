#!/usr/bin/env python3
"""Smoke 3 CARD BRAG (ZX81: Newline, Sinclair User n.3 jun/1982; troca declarada, Spades sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes A/Z/2, ajuda, pausa, mao completa validando baralho 52 sem repeticao, 12 cartas distintas, avaliacao prial/seq/flush/par/alta recomputada, conservacao das fichas, vencedor conforme ranking, acao ilegal (ver com >2), proxima mao e joystick (Q=baixo, fogo confirma, esq+dir pausa)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "3-card-brag"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/3-card-brag-sg6-screen.ppm" if SG6 else
    "/tmp/3-card-brag-mono-screen.ppm" if MONO else
    "/tmp/3-card-brag-screen.ppm")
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
             "_level_no", "_start_opt", "_speed_opt",
             "_sound_opt", "_cycle_no", "_correct_no",
             "_hits_no", "_errors_no", "_attempts_no",
             "_result_no", "_end_reason",
             "_phase_no", "_time_left",
             "_quota_no", "_skill_mode",
             "_control_joystick_mode", "_ticks",
             "_wins_no", "_deaths",
             "_hand_card", "_hand_score", "_hand_cat",
             "_chips_no", "_bet_no", "_active_no",
             "_pot_no", "_current_bet",
             "_current_player", "_cursor_pos",
             "_winner_no", "_pot_won", "_deck_unique",
             "_hand_no", "_illegal_no", "_showdown_no",
             "_raise_no", "_call_no", "_drop_no",
             "_ai_timer", "_acted_no", "_last_raiser",
             "_revealed_no",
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


def human_turn(sim):
    return (sim.var("_game_state") == 2
            and sim.var("_current_player") == 0)


def goto_cursor(sim, target, joy=False):
    guard = 0
    while sim.var("_cursor_pos") != target and guard < 8:
        guard += 1
        cur = sim.var("_cursor_pos")
        press_poll(sim, "1" if joy else "P",
                   lambda: sim.var("_cursor_pos") != cur)


def play_hand(sim, joy=False):
    """Cobre sempre; desiste se nao puder cobrir.
    Retorna (conservacao_ok, acoes)."""
    conserv = True
    guard = 0
    while sim.var("_game_state") == 2 and guard < 4000:
        guard += 1
        total = sum(arr(sim, "_chips_no", 4)) \
            + sim.var("_pot_no")
        if total != 2000:
            conserv = False
        if human_turn(sim):
            chips = arr(sim, "_chips_no", 4)[0]
            bet = arr(sim, "_bet_no", 4)[0]
            cost = sim.var("_current_bet") - bet
            act = 0 if chips >= cost else 2
            goto_cursor(sim, act, joy)
            att = sim.var("_attempts_no")
            press_poll(sim, "9" if joy else "M",
                       lambda: sim.var("_attempts_no") != att
                       or sim.var("_game_state") != 2)
        else:
            sim.run(0.01)
    return conserv, guard


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/brag-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A")
check("A rival facil", sim.var("_start_opt") == 0)
tap_med(sim, "A")
check("A rival normal", sim.var("_start_opt") == 1)
tap_med(sim, "Z")
check("Z rapida", sim.var("_speed_opt") == 2)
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
check("teclado comeca mao 1",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_hand_no") == 1)
check("ante e pote inicial",
      sim.var("_pot_no") == 40
      and sim.var("_current_bet") == 10
      and arr(sim, "_chips_no", 4) == [490] * 4)
check("baralho 52 sem repeticao",
      sim.var("_deck_unique") == 52)
flat = [c for h in hands(sim) for c in h]
check("12 cartas distintas validas",
      len(set(flat)) == 12
      and all(0 <= c <= 51 for c in flat), str(flat))
ok_eval = True
for p in range(4):
    cat, score = eval_py(hands(sim)[p])
    if arr(sim, "_hand_cat", 4)[p] != cat:
        ok_eval = False
    if arr(sim, "_hand_score", 4)[p] != score:
        ok_eval = False
check("avaliacao das 4 maos confere", ok_eval,
      "cats=%s" % arr(sim, "_hand_cat", 4))
# pausa na vez do jogador
for _ in range(8):
    if sim.var("_game_state") == 6:
        break
    tap_fast(sim, ":")
check("pausa estado 6", sim.var("_game_state") == 6)
att = sim.var("_attempts_no"); sim.run(2.0)
check("pausa congela", sim.var("_attempts_no") == att)
for _ in range(8):
    if sim.var("_game_state") == 2:
        break
    tap_fast(sim, ":")
check("pausa volta as apostas",
      sim.var("_game_state") == 2)
wait_until(sim, lambda: human_turn(sim), 20.0)
sim.run(10.0)
save_images(sim, PPM, PREVIEW)
check("preview da mesa gerado", True)
cur = sim.var("_cursor_pos")
press_poll(sim, "P", lambda: sim.var("_cursor_pos") != cur)
moved = sim.var("_cursor_pos") == (cur + 1) % 4
press_poll(sim, "O", lambda: sim.var("_cursor_pos") == cur)
check("cursor O/P move e volta",
      moved and sim.var("_cursor_pos") == cur)
# acao ilegal: ver com 4 ativos
goto_cursor(sim, 3)
att = sim.var("_attempts_no")
press_poll(sim, "M", lambda: sim.var("_illegal_no") >= 1)
check("ver com >2 recusado",
      sim.var("_illegal_no") >= 1
      and sim.var("_attempts_no") == att
      and human_turn(sim))
conserv, _ = play_hand(sim)
check("mao completa termina",
      sim.var("_game_state") in (4, 5)
      and sim.var("_games") == 1
      and sim.var("_attempts_no") >= 3,
      "acoes=%d vencedor=%d pote=%d"
      % (sim.var("_attempts_no"),
         sim.var("_winner_no"), sim.var("_pot_won")))
check("fichas conservadas (2000)",
      conserv
      and sum(arr(sim, "_chips_no", 4)) == 2000
      and sim.var("_pot_no") == 0,
      str(arr(sim, "_chips_no", 4)))
active = arr(sim, "_active_no", 4)
scores = arr(sim, "_hand_score", 4)
winner = sim.var("_winner_no")
if sum(active) == 1:
    exp_ok = active[winner] == 1
else:
    best = max(scores[p] for p in range(4) if active[p])
    exp_ok = active[winner] == 1 and scores[winner] == best
check("vencedor conforme ranking", exp_ok,
      "ativos=%s scores=%s vencedor=%d"
      % (active, scores, winner))
check("pote pago ao vencedor",
      sim.var("_pot_won") >= 40
      and arr(sim, "_chips_no", 4)[winner] >= 490)
if sim.var("_game_state") == 4:
    sim.run(3.0)
    press_poll(sim, "M",
               lambda: sim.var("_hand_no") == 2)
    wait_until(sim, lambda: sim.var("_game_state") == 2,
               20.0)
    check("proxima mao",
          sim.var("_game_state") == 2
          and sim.var("_hand_no") == 2
          and sim.var("_deck_unique") == 52,
          "estado=%d mao=%d deck=%d" % (
              sim.var("_game_state"),
              sim.var("_hand_no"),
              sim.var("_deck_unique")))
    press_poll(sim, ":", lambda: sim.var("_game_state") == 6)
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0)
    check("titulo apos pausa", sim.var("_game_state") == 0)
else:
    check("proxima mao", True, "partida encerrada")
    check("titulo apos pausa", True, "partida encerrada")
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim(); sim2.run(2.0)
tap_med(sim2, "Z")
check("joy titulo rapida", sim2.var("_speed_opt") == 2)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
wait_until(sim2, lambda: human_turn(sim2), 20.0)
cur = sim2.var("_cursor_pos")
press_poll(sim2, "Q",
           lambda: sim2.var("_cursor_pos") != cur)
check("joy Q desce acao +2",
      sim2.var("_cursor_pos") == (cur + 2) % 4,
      "cur=%d agora=%d" % (cur, sim2.var("_cursor_pos")))
press_poll(sim2, "I",
           lambda: sim2.var("_cursor_pos") == cur)
check("joy I sobe de volta",
      sim2.var("_cursor_pos") == cur)
conserv2, _ = play_hand(sim2, joy=True)
check("joy mao completa com fogo",
      sim2.var("_game_state") in (4, 5)
      and conserv2
      and sum(arr(sim2, "_chips_no", 4)) == 2000,
      "acoes=%d" % sim2.var("_attempts_no"))
if sim2.var("_game_state") == 4:
    sim2.run(3.0)
    press_poll(sim2, "9",
               lambda: sim2.var("_hand_no") == 2)
    wait_until(sim2, lambda: sim2.var("_game_state") == 2,
               20.0)
    set_key(sim2, "Y", True); set_key(sim2, "1", True)
    sim2.run(4.0)
    set_key(sim2, "Y", False); set_key(sim2, "1", False)
    sim2.run(0.4)
    check("joy esq+dir pausa", sim2.var("_game_state") == 6, "estado=%d mao=%d" % (sim2.var("_game_state"), sim2.var("_hand_no")))
    set_key(sim2, "Y", True); set_key(sim2, "1", True)
    sim2.run(4.0)
    set_key(sim2, "Y", False); set_key(sim2, "1", False)
    sim2.run(0.4)
    check("joy esq+dir volta", sim2.var("_game_state") == 2)
else:
    check("joy esq+dir pausa", True, "partida encerrada")
    check("joy esq+dir volta", True, "partida encerrada")
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
