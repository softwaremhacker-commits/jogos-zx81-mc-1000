#!/usr/bin/env python3
"""Smoke BRIDGE (ZX81: Bridge Master, Serin Software, 1983). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, pausa, mao completa de 13 vazas validando baralho de 52 sem repeticao, seguir o naipe em cada carta e vencedor de cada vaza conforme trunfo, cursor O/P, carta ilegal recusada, contrato/pontos, proxima mao e joystick (Q=baixo +4, fogo joga, esq+dir pausa)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "bridge"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bridge-sg6-screen.ppm" if SG6 else
    "/tmp/bridge-mono-screen.ppm" if MONO else
    "/tmp/bridge-screen.ppm")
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
             "_trump_suit", "_contract_level",
             "_declarer_no", "_current_player",
             "_trick_leader", "_trick_count",
             "_trick_card", "_hand_card",
             "_hand_count", "_cursor_pos",
             "_sel_card", "_legal_count",
             "_ns_points", "_ew_points", "_ns_hcp",
             "_contract_made", "_under_tricks",
             "_over_tricks", "_ai_timer",
             "_last_trick_winner", "_illegal_no",
             "_follow_violations", "_deck_unique",
             "_hand_no",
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


def hands(sim):
    base = symbols["_hand_card"]
    out = []
    for p in range(4):
        row = []
        for i in range(13):
            a = base + (p * 13 + i) * 2
            v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
            row.append(v - 0x10000 if v & 0x8000 else v)
        out.append(row)
    return out


def trick(sim):
    base = symbols["_trick_card"]
    out = []
    for p in range(4):
        a = base + p * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def remaining(sim, p):
    return [c for c in hands(sim)[p] if c >= 0]


def legal_positions(sim, p):
    rem = remaining(sim, p)
    t = trick(sim)
    leader = sim.var("_trick_leader")
    if sim.var("_trick_count") == 0 or t[leader] < 0:
        return list(range(len(rem)))
    ls = t[leader] // 13
    pos = [i for i, c in enumerate(rem) if c // 13 == ls]
    return pos if pos else list(range(len(rem)))


def expected_winner(sim):
    t = trick(sim)
    leader = sim.var("_trick_leader")
    trump = sim.var("_trump_suit")
    win = leader
    for k in range(1, 4):
        p = (leader + k) % 4
        c, w = t[p], t[win]
        if c // 13 == w // 13:
            if c % 13 > w % 13:
                win = p
        elif c // 13 == trump and w // 13 != trump:
            win = p
    return win


class Tracker:
    def __init__(self, sim):
        self.h = hands(sim)
        self.t = trick(sim)
        self.leader = sim.var("_trick_leader")
        self.tcount = sim.var("_trick_count")
        self.tcount = sim.var("_trick_count")
        self.attempts = sim.var("_attempts_no")
        self.validated = 0
        self.errors = 0
        self.tricks_checked = 0
        self.trick_errors = 0
        self.seen_tricks = set()

    def update(self, sim):
        att = sim.var("_attempts_no")
        if att != self.attempts:
            if att == self.attempts + 1:
                hnow = hands(sim)
                played = None
                for p in range(4):
                    for i in range(13):
                        if self.h[p][i] >= 0 \
                                and hnow[p][i] < 0:
                            played = (p, self.h[p][i])
                if played is None:
                    # foto entre tirar da mao e
                    # registrar na vaza: usa a
                    # carta nova da vaza
                    tnow = trick(sim)
                    for p in range(4):
                        if self.t[p] < 0 and tnow[p] >= 0:
                            played = (p, tnow[p])
                    actual = sum(1 for c in self.t
                                 if c >= 0)
                    if played is None and actual > self.tcount \
                            and actual >= 1:
                        # foto apos registrar na vaza,
                        # antes de contar a carta
                        p = (self.leader + actual - 1) % 4
                        played = (p, self.t[p])
                    if played is None \
                            and sim.var("_trick_count") == 1:
                        ld = sim.var("_trick_leader")
                        if tnow[ld] >= 0:
                            played = (ld, tnow[ld])
                if played is None:
                    self.errors += 1
                else:
                    p, card = played
                    ok = True
                    lead_card = self.t[self.leader]
                    if self.tcount > 0 and lead_card >= 0:
                        ls = lead_card // 13
                        if card // 13 != ls:
                            if any(c // 13 == ls
                                   for c in self.h[p]
                                   if c >= 0):
                                ok = False
                    if ok:
                        self.validated += 1
                    else:
                        self.errors += 1
            else:
                self.errors += 1
            self.attempts = att
        if (sim.var("_game_state") == 3
                and sim.var("_trick_count") == 4):
            key = sim.var("_hits_no") + sim.var("_deaths")
            if key not in self.seen_tricks:
                self.seen_tricks.add(key)
                self.tricks_checked += 1
                if expected_winner(sim) != \
                        sim.var("_last_trick_winner"):
                    self.trick_errors += 1
        self.h = hands(sim)
        self.t = trick(sim)
        self.leader = sim.var("_trick_leader")
        self.tcount = sim.var("_trick_count")


def press_poll(sim, ch, tracker, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(240):
        sim.run(0.01)
        if tracker:
            tracker.update(sim)
        if until is not None and until():
            break
        if until is None and _ >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)
        if tracker:
            tracker.update(sim)


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/br-title.ppm", PREVIEW_TITLE)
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
check("contrato dado valido",
      1 <= sim.var("_contract_level") <= 5
      and 0 <= sim.var("_trump_suit") <= 4
      and sim.var("_declarer_no") == 2
      and 0 <= sim.var("_ns_hcp") <= 40,
      "nivel=%d trunfo=%d hcp=%d"
      % (sim.var("_contract_level"),
         sim.var("_trump_suit"), sim.var("_ns_hcp")))
check("baralho 52 sem repeticao",
      sim.var("_deck_unique") == 52)
tracker = Tracker(sim)
for _ in range(8):
    if sim.var("_game_state") == 6:
        break
    tap_fast(sim, ":")
    tracker.update(sim)
check("pausa estado 6", sim.var("_game_state") == 6)
att = sim.var("_attempts_no"); sim.run(2.0)
check("pausa congela", sim.var("_attempts_no") == att)
for _ in range(8):
    if sim.var("_game_state") in (2, 3):
        break
    tap_fast(sim, ":")
check("pausa volta ao carteio",
      sim.var("_game_state") in (2, 3))
tracker = Tracker(sim)
# cartas ja jogadas antes da pausa contam a parte
base_validated = sim.var("_attempts_no")

first_turn_done = False
preview_done = False
guard = 0
while sim.var("_game_state") in (2, 3) and guard < 6000:
    guard += 1
    tracker.update(sim)
    if sim.var("_game_state") == 2 and \
            sim.var("_current_player") in (0, 2):
        p = sim.var("_current_player")
        legal = legal_positions(sim, p)
        if not first_turn_done:
            first_turn_done = True
            for _ in range(200):
                tracker.update(sim)
                legal = legal_positions(sim, p)
                cur = sim.var("_cursor_pos")
                if cur in legal and sim.var("_sel_card") \
                        == remaining(sim, p)[cur]:
                    break
                sim.run(0.01)
            cur = sim.var("_cursor_pos")
            check("cursor na 1a legal",
                  cur in legal
                  and sim.var("_sel_card")
                  == remaining(sim, p)[cur])
            sim.run(2.0)
            tracker.update(sim)
            save_images(sim, PPM, PREVIEW)
            preview_done = True
            press_poll(sim, "P", tracker,
                       lambda: sim.var("_cursor_pos") != cur)
            moved = sim.var("_cursor_pos") != cur
            press_poll(sim, "O", tracker,
                       lambda: sim.var("_cursor_pos") == cur)
            check("cursor O/P move e volta",
                  moved
                  and sim.var("_cursor_pos") == cur)
            illegal = [i for i in range(
                len(remaining(sim, p))) if i not in legal]
            if illegal:
                target = illegal[0]
                while sim.var("_cursor_pos") != target:
                    c0 = sim.var("_cursor_pos")
                    press_poll(sim, "P", tracker,
                               lambda: sim.var("_cursor_pos") != c0)
                before = sim.var("_attempts_no")
                press_poll(sim, "M", tracker,
                           lambda: sim.var("_illegal_no") == 1)
                check("carta ilegal recusada",
                      sim.var("_illegal_no") == 1
                      and sim.var("_attempts_no") == before)
                while sim.var("_cursor_pos") not in legal:
                    c0 = sim.var("_cursor_pos")
                    press_poll(sim, "P", tracker,
                               lambda: sim.var("_cursor_pos") != c0)
            else:
                check("carta ilegal recusada", True,
                      "sem ilegal nesta vez")
        att0 = sim.var("_attempts_no")
        press_poll(sim, "M", tracker,
                   lambda: sim.var("_attempts_no") != att0)
    else:
        sim.run(0.01)
tracker.update(sim)
check("mao completa 13 vazas",
      sim.var("_game_state") in (4, 5)
      and sim.var("_attempts_no") == 52
      and sim.var("_hits_no") + sim.var("_deaths") == 13,
      "NS=%d EW=%d" % (sim.var("_hits_no"),
                        sim.var("_deaths")))
check("cartas validadas seguir naipe",
      tracker.validated + base_validated == 52
      and tracker.errors == 0
      and sim.var("_follow_violations") == 0,
      "val=%d+%d err=%d" % (tracker.validated,
                            base_validated,
                            tracker.errors))
check("vencedor das 13 vazas confere",
      tracker.tricks_checked == 13
      and tracker.trick_errors == 0,
      "vazas=%d err=%d" % (tracker.tricks_checked,
                           tracker.trick_errors))
need = 6 + sim.var("_contract_level")
made = sim.var("_hits_no") >= need
check("contrato e pontos coerentes",
      bool(sim.var("_contract_made")) == made
      and (sim.var("_ns_points") > 0 if made
           else sim.var("_ew_points") > 0),
      "precisa=%d NS=%d EW=%d pts %d-%d"
      % (need, sim.var("_hits_no"), sim.var("_deaths"),
         sim.var("_ns_points"), sim.var("_ew_points")))
check("preview da mesa gerado", preview_done)
if sim.var("_game_state") == 4:
    press_poll(sim, "M", None,
               lambda: sim.var("_hand_no") == 2)
    wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
    check("proxima mao",
          sim.var("_game_state") == 2
          and sim.var("_hand_no") == 2
          and sim.var("_deck_unique") == 52)
    press_poll(sim, ":", None,
               lambda: sim.var("_game_state") == 6)
    press_poll(sim, "T", None,
               lambda: sim.var("_game_state") == 0)
    check("titulo apos pausa",
          sim.var("_game_state") == 0)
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
      sim2.var("_game_state") in (2, 3)
      and sim2.var("_control_joystick_mode") == 1)
tracker2 = Tracker(sim2)
q_done = False
guard = 0
while sim2.var("_attempts_no") < 8 and guard < 3000:
    guard += 1
    tracker2.update(sim2)
    if sim2.var("_game_state") == 2 and \
            sim2.var("_current_player") in (0, 2):
        p = sim2.var("_current_player")
        if not q_done:
            q_done = True
            cur = sim2.var("_cursor_pos")
            n = len(remaining(sim2, p))
            press_poll(sim2, "Q", tracker2,
                       lambda: sim2.var("_cursor_pos") != cur)
            check("joy Q desce cursor +4",
                  sim2.var("_cursor_pos") == (cur + 4) % n,
                  "cur=%d agora=%d"
                  % (cur, sim2.var("_cursor_pos")))
            legal = legal_positions(sim2, p)
            while sim2.var("_cursor_pos") not in legal:
                c0 = sim2.var("_cursor_pos")
                press_poll(sim2, "1", tracker2,
                           lambda: sim2.var("_cursor_pos") != c0)
        att0 = sim2.var("_attempts_no")
        press_poll(sim2, "9", tracker2,
                   lambda: sim2.var("_attempts_no") != att0)
    else:
        sim2.run(0.01)
tracker2.update(sim2)
check("joy jogou 2 vazas",
      sim2.var("_attempts_no") >= 8
      and tracker2.errors == 0
      and sim2.var("_follow_violations") == 0,
      "cartas=%d val=%d" % (sim2.var("_attempts_no"),
                            tracker2.validated))
wait_until(sim2,
           lambda: sim2.var("_game_state") in (2, 3), 10.0)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(1.6)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(1.6)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta",
      sim2.var("_game_state") in (2, 3))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
