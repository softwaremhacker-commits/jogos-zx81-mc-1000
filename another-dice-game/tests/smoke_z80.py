#!/usr/bin/env python3
"""Smoke ANOTHER DICE GAME (ZX81/TS1000, Timex/Sinclair Computers; troca de Mille Bornes sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, aposta/escolha, pausa, 80 rodadas validadas (dados 1-6, soma, menor/7/maior, pago 1:1 e 4:1, conservacao, historico, contadores) e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "another-dice-game"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/another-dice-game-sg6-screen.ppm" if SG6 else
    "/tmp/another-dice-game-mono-screen.ppm" if MONO else
    "/tmp/another-dice-game-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_bankroll","_bet_amt","_chip_no","_bankroll_before","_maxbet_no","_meta_no","_start_no","_die1","_die2","_sum_no","_pick_no","_rounds_no","_wins_no","_losses_no","_sevens_no","_under_no","_over_no","_streak_no","_best_streak","_last_result","_payout_no","_delta_no","_hist_n","_hist","_diff_opt","_vidas_opt","_speed_opt","_ev_char","_ticks","__BSS_END_head"):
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




def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)


def wait_betting(sim, tries=600):
    for _ in range(tries):
        if sim.var("_game_state") == 5:
            return False
        if sim.var("_phase_no") == 2:
            return True
        sim.run(0.2)
    return sim.var("_phase_no") == 2


def hist_at(sim, i):
    return sim.m.memory[symbols["_hist"] + i]


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/another-title.ppm", PREVIEW_TITLE)

tap_slow(sim, "A"); check("A saldo 100", sim.var("_diff_opt") == 1)
tap_slow(sim, "A"); check("A saldo 200", sim.var("_diff_opt") == 2)
tap_slow(sim, "A"); check("A saldo 50", sim.var("_diff_opt") == 0)
tap_fast(sim, "B"); check("B max 12", sim.var("_vidas_opt") == 1)
tap_fast(sim, "B"); check("B max 25", sim.var("_vidas_opt") == 2)
tap_fast(sim, "B"); check("B max 6", sim.var("_vidas_opt") == 0)
tap_fast(sim, "2"); check("2 meta 1000", sim.var("_speed_opt") == 2)
tap_fast(sim, "2"); check("2 meta 200", sim.var("_speed_opt") == 0)
tap_fast(sim, "2"); check("2 meta 500", sim.var("_speed_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("saldo 50 meta 500 max 6 aposta 1",
      sim.var("_bankroll") == 50
      and sim.var("_meta_no") == 500
      and sim.var("_maxbet_no") == 6
      and sim.var("_bet_amt") == 1
      and sim.var("_pick_no") == 0)
check("fase de aposta", wait_betting(sim))

tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_phase_no") == 2
      and sim.var("_bet_amt") == 1
      and sim.var("_pick_no") == 0
      and sim.var("_rounds_no") == 0)
tap_slow(sim, "P"); check("P aposta 2", sim.var("_bet_amt") == 2)
tap_slow(sim, "P"); check("P aposta 3", sim.var("_bet_amt") == 3)
tap_slow(sim, "O"); check("O aposta 2", sim.var("_bet_amt") == 2)
for _ in range(8):
    tap_fast(sim, "P")
check("aposta trava no max 6", sim.var("_bet_amt") == 6)
for _ in range(8):
    tap_fast(sim, "O")
check("aposta trava no min 1", sim.var("_bet_amt") == 1)
tap_slow(sim, "A"); check("A escolha 7 exato", sim.var("_pick_no") == 1)
tap_slow(sim, "A"); check("A escolha maior", sim.var("_pick_no") == 2)
tap_slow(sim, "Z"); check("Z escolha 7", sim.var("_pick_no") == 1)
tap_slow(sim, "Z"); check("Z escolha menor", sim.var("_pick_no") == 0)

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2
      and wait_betting(sim))

bad = 0
preview_done = False
seven_wins = 0
for rnd in range(80):
    if sim.var("_game_state") == 5:
        break
    if not wait_betting(sim):
        break
    if not preview_done and rnd >= 3:
        sim.run(0.5)
        save_images(sim, PPM, PREVIEW)
        preview_done = True
    want = rnd % 3
    while sim.var("_pick_no") != want:
        tap_fast(sim, "A")
    while sim.var("_bet_amt") < 2 and sim.var("_bet_amt") < sim.var("_bankroll"):
        tap_fast(sim, "P")
    bet = sim.var("_bet_amt")
    pick = sim.var("_pick_no")
    before = sim.var("_bankroll")
    rounds0 = sim.var("_rounds_no")
    if bet < 1 or bet > 6 or bet > before:
        bad += 1; print("  aposta fora", bet, before); break
    sim.run(0.3)
    tap_slow(sim, "M")
    for _ in range(600):
        if sim.var("_rounds_no") > rounds0:
            break
        sim.run(0.1)
    if sim.var("_rounds_no") <= rounds0:
        bad += 1; print("  sem resultado fase", sim.var("_phase_no")); break
    sim.run(0.3)
    d1, d2, s = sim.var("_die1"), sim.var("_die2"), sim.var("_sum_no")
    if not (1 <= d1 <= 6 and 1 <= d2 <= 6 and s == d1 + d2):
        bad += 1; print("  dados", d1, d2, s); break
    won = (pick == 0 and s < 7) or (pick == 1 and s == 7) or (pick == 2 and s > 7)
    if won and pick == 1:
        exp_pay = bet * 5
        seven_wins += 1
    elif won:
        exp_pay = bet * 2
    else:
        exp_pay = 0
    if sim.var("_last_result") != (1 if won else 2):
        bad += 1; print("  resultado", pick, s); break
    if sim.var("_payout_no") != exp_pay:
        bad += 1; print("  pagamento", pick, s, sim.var("_payout_no"), exp_pay); break
    if sim.var("_bankroll") != before - bet + exp_pay:
        bad += 1; print("  conservacao", before, bet, exp_pay, sim.var("_bankroll")); break
    if sim.var("_delta_no") != exp_pay - bet:
        bad += 1; print("  delta"); break
    hn = sim.var("_hist_n")
    if hn < 1 or hist_at(sim, hn - 1) != s:
        bad += 1; print("  historico", hn, s); break
if not preview_done:
    save_images(sim, PPM, PREVIEW)
check("rodadas consistentes (dados/soma/pago/conservacao/hist)",
      bad == 0,
      "rodadas=%d v=%d d=%d setes=%d sete_ganhos=%d saldo=%d"
      % (sim.var("_rounds_no"), sim.var("_wins_no"),
         sim.var("_losses_no"), sim.var("_sevens_no"),
         seven_wins, sim.var("_bankroll")))
check("contadores fecham",
      sim.var("_wins_no") + sim.var("_losses_no") == sim.var("_rounds_no")
      and sim.var("_under_no") + sim.var("_sevens_no")
      + sim.var("_over_no") == sim.var("_rounds_no"))
check("saldo dentro do limite",
      0 <= sim.var("_bankroll") <= 9999,
      "saldo=%d" % sim.var("_bankroll"))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
check("joy fase de aposta", wait_betting(sim2))
tap_slow(sim2, "1")
check("joy dir aposta 2", sim2.var("_bet_amt") == 2)
tap_slow(sim2, "Y")
check("joy esq aposta 1", sim2.var("_bet_amt") == 1)
tap_slow(sim2, "I")
check("joy cima escolha 7", sim2.var("_pick_no") == 1)
tap_slow(sim2, "Q")
check("joy baixo (Q) escolha menor", sim2.var("_pick_no") == 0)
before = sim2.var("_bankroll")
bet = sim2.var("_bet_amt")
tap_slow(sim2, "9")
for _ in range(600):
    if sim2.var("_rounds_no") >= 1:
        break
    sim2.run(0.1)
check("fogo rola e resolve",
      sim2.var("_rounds_no") == 1
      and sim2.var("_bankroll")
      == before - bet + sim2.var("_payout_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
