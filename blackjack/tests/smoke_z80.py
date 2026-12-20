#!/usr/bin/env python3
"""Smoke BLACKJACK (ZX81, Black Jack 1982 e Blackjack com seguro/dobrar nas descricoes Timex/Sinclair). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, aposta O/P, pausa, maos parando/pedindo/dobrando com totais e fichas conferidos em Python a partir das cartas lidas, seguro recusado quando oferecido e joystick 1 (direcoes ajustam aposta e menu, fogo confirma)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "blackjack"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/blackjack-sg6-screen.ppm" if SG6 else
    "/tmp/blackjack-mono-screen.ppm" if MONO else
    "/tmp/blackjack-screen.ppm")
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
             "_deaths", "_hits_no", "_quota_no",
             "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_errors_no", "_speed_opt",
             "_bet_no", "_result_no", "_insurance_no",
             "_doubled_no", "_player_n", "_dealer_n",
             "_wins_no", "_player_cards",
             "_dealer_cards", "_ticks",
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




def cards_of(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[base + 2 * i] | \
            (sim.m.memory[base + 2 * i + 1] << 8)
        out.append(v)
    return out


def total_of(cards):
    total = 0
    aces = 0
    for card in cards:
        rank = card % 13 + 1
        if rank == 1:
            aces += 1
            total += 11
        elif rank > 10:
            total += 10
        else:
            total += rank
    while total > 21 and aces:
        total -= 10
        aces -= 1
    return total


def wait_result(sim, tries=60):
    for _ in range(tries):
        if sim.var("_game_state") == 4:
            return True
        sim.run(0.5)
    return sim.var("_game_state") == 4


def tap_med(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(0.8)


def confirm(sim, joy=False):
    tap_fast(sim, "9" if joy else "M")
    sim.run(0.4)


def choose_menu(sim, idx, joy=False):
    for _ in range(6):
        if sim.var("_cell_x") == idx:
            return True
        if sim.var("_cell_x") < idx:
            tap_med(sim, "1" if joy else "P")
        else:
            tap_med(sim, "Y" if joy else "O")
    return sim.var("_cell_x") == idx


def expected_score(before, sim):
    bet = sim.var("_bet_no")
    result = sim.var("_result_no")
    if result in (1, 7):
        back = bet * 2
    elif result in (4, 5):
        back = bet * 3
    elif result == 3:
        back = bet
    else:
        back = 0
    if sim.var("_insurance_no") and result == 8:
        back += sim.var("_insurance_no") * 3
    spent = bet + sim.var("_insurance_no")
    return before - spent + back


def play_hand(sim, strategy, joy=False, save=None):
    """Joga uma mao da aposta ao resultado.
    Devolve (ok, info) sem registrar checks."""
    before = sim.var("_score")
    confirm(sim, joy)          # confirma a aposta
    sim.run(0.6)
    if save:
        save()
    doubled = False
    for _ in range(40):
        state = sim.var("_game_state")
        phase = sim.var("_phase_no")
        if state == 4:
            break
        if phase == 1:         # seguro: recusa
            choose_menu(sim, 1, joy)
            confirm(sim, joy)
        elif phase == 2:
            if strategy == "stand":
                choose_menu(sim, 1, joy)
                confirm(sim, joy)
            elif strategy == "double" and not doubled:
                choose_menu(sim, 2, joy)
                confirm(sim, joy)
                doubled = True
            else:              # hit
                choose_menu(sim, 0, joy)
                confirm(sim, joy)
        else:
            sim.run(0.5)
    ok = wait_result(sim)
    info = {
        "before": before,
        "score": sim.var("_score"),
        "expected": expected_score(before, sim),
        "result": sim.var("_result_no"),
        "player_n": sim.var("_player_n"),
        "dealer_n": sim.var("_dealer_n"),
        "doubled": sim.var("_doubled_no"),
        "pt": total_of(cards_of(
            sim, "_player_cards", sim.var("_player_n"))),
        "dt": total_of(cards_of(
            sim, "_dealer_cards", sim.var("_dealer_n"))),
        "hits": sim.var("_hits_no"),
        "quota": sim.var("_quota_no"),
    }
    return ok, info


def check_hand(name, ok, info):
    check(name + " resultado", ok and info["result"] != 0,
          str(info))
    check(name + " totais conferem",
          info["pt"] == info["hits"]
          and info["dt"] == info["quota"], str(info))
    check(name + " fichas conferem",
          info["score"] == info["expected"], str(info))


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/blackjack-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

tap_fast(sim, "A")
check("A dificil", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A facil", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z")
check("Z fichas 500", sim.var("_players_mode") == 1)
tap_fast(sim, "2")
check("2 rapido ligado", sim.var("_speed_opt") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("500 fichas mao 1 aposta 20",
      sim.var("_score") == 500
      and sim.var("_level_no") == 1
      and sim.var("_bet_no") == 20
      and sim.var("_phase_no") == 0)
tap_med(sim, "P")
check("P aposta 30", sim.var("_bet_no") == 30)
tap_med(sim, "O")
check("O aposta 20", sim.var("_bet_no") == 20)
tap_med(sim, "P")
check("P aposta 30 de novo", sim.var("_bet_no") == 30)

for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2
      and sim.var("_phase_no") == 0)


def save_preview():
    save_images(sim, PPM, PREVIEW)


ok, info = play_hand(sim, "stand", save=save_preview)
check_hand("mao 1 para", ok, info)
check("mao 1 cartas", info["player_n"] >= 2
      and info["dealer_n"] >= 2, str(info))

# pede cartas ate comprar de fato (blackjack
# inicial encerra a mao sem pedir)
hit_done = False
for hand in range(6):
    sim.run(0.6); tap(sim, "M"); sim.run(0.8)
    if sim.var("_game_state") != 2:
        break
    ok, info = play_hand(sim, "hit")
    check_hand("mao pede %d" % (hand + 1), ok, info)
    if info["player_n"] >= 3:
        hit_done = True
        break
check("pediu carta", hit_done)

# dobra ate dobrar de fato
double_done = False
for hand in range(6):
    sim.run(0.6); tap(sim, "M"); sim.run(0.8)
    if sim.var("_game_state") != 2:
        break
    ok, info = play_hand(sim, "double")
    check_hand("mao dobra %d" % (hand + 1), ok, info)
    if info["doubled"] == 1:
        double_done = True
        break
check("dobrou a aposta", double_done)
check("vitorias e derrotas contam",
      sim.var("_wins_no") + sim.var("_errors_no") >= 1,
      "v=%d d=%d" % (sim.var("_wins_no"),
                     sim.var("_errors_no")))

sim.run(0.6); tap(sim, "T"); sim.run(1.5)
check("titulo apos maos", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
bet0 = sim2.var("_bet_no")
tap_med(sim2, "1")
check("joy direita aposta +10",
      sim2.var("_bet_no") == bet0 + 10)
tap_med(sim2, "Y")
check("joy esquerda aposta -10",
      sim2.var("_bet_no") == bet0)
ok, info = play_hand(sim2, "stand", joy=True)
check_hand("mao joystick", ok, info)
sim2.run(0.6); tap(sim2, "9"); sim2.run(0.8)
check("fogo proxima mao",
      sim2.var("_game_state") == 2
      and sim2.var("_level_no") == 2
      and sim2.var("_phase_no") == 0)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
