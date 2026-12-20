"""Smoke ACEY DEUCEY (SyncMaster TS1000/ZX81; SYNC jan/fev 1981). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, postes, Q inerte, ajuste de aposta/ficha, pausa, passe com aposta 0, rodadas com consistencia de sapato (sem repeticao), postes/spread, terceira conforme o sapato, resultado entre/fora/poste, penalidade do poste em dobro e conservacao das fichas; joystick ajusta e aposta."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "acey-deucey"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/acey-deucey-sg6-screen.ppm" if SG6 else
    "/tmp/acey-deucey-mono-screen.ppm" if MONO else
    "/tmp/acey-deucey-screen.ppm")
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
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x", "_guard_x",
             "_treasure_y", "_treasure_state", "_guard_y",
             "_guard_state", "_cell_state", "_grid_cells", "_speed_opt", "_cross_no", "_reveal_no", "_landed_no",
             "_bankroll","_bet_amt","_chip_no","_bankroll_before","_decks_no","_meta_no","_start_no","_post1","_post2","_third_no","_rank1","_rank2","_rank3","_lo_no","_hi_no","_spread_no","_ace_low","_redeals_no","_rounds_no","_wins_no","_losses_no","_posts_no","_passes_no","_last_result","_payout_no","_delta_no","_shoe_pos","_shoe_n","_reshuffles_no","_shoe","_diff_opt","_vidas_opt","_ev_char","__BSS_END_head"):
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


def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def wait_phase(sim, phases, tries=400):
    for _ in range(tries):
        if sim.var("_phase_no") in phases:
            return True
        if sim.var("_game_state") == 5:
            return True
        sim.run(0.1)
    return sim.var("_phase_no") in phases


def card_value(cid):
    r = cid % 13 + 1
    return 0 if r > 9 else r


def banker_draws(total_b2, third_p):
    if third_p < 0:
        return total_b2 <= 5
    v = card_value(third_p)
    if total_b2 <= 2:
        return True
    if total_b2 == 3:
        return v != 8
    if total_b2 == 4:
        return 2 <= v <= 7
    if total_b2 == 5:
        return 4 <= v <= 7
    if total_b2 == 6:
        return v in (6, 7)
    return False



def rank_val(cid):
    r = cid % 13
    return 14 if r == 0 else r + 1


def wait_betting(sim, joy=False, tries=600):
    """espera fase 2; resolve as (alto) e redistribuicoes."""
    for _ in range(tries):
        if sim.var("_game_state") == 5:
            return False
        ph = sim.var("_phase_no")
        if ph == 2:
            return True
        if ph == 1:
            tap_fast(sim, "1" if joy else "P")
        else:
            sim.run(0.2)
    return sim.var("_phase_no") == 2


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
save_images(sim, "/tmp/acey-title.ppm", PREVIEW_TITLE)

tap_slow(sim, "A"); check("A fichas 1000", sim.var("_diff_opt") == 2)
tap_slow(sim, "A"); check("A fichas 100", sim.var("_diff_opt") == 0)
tap_slow(sim, "A"); check("A fichas 500", sim.var("_diff_opt") == 1)
tap_fast(sim, "B"); check("B 4 baralhos", sim.var("_vidas_opt") == 2)
tap_fast(sim, "B"); check("B 1 baralho", sim.var("_vidas_opt") == 0)
tap_fast(sim, "B"); check("B 2 baralhos", sim.var("_vidas_opt") == 1)
tap_fast(sim, "2"); check("2 meta 5000", sim.var("_speed_opt") == 2)
tap_fast(sim, "2"); check("2 meta 500", sim.var("_speed_opt") == 0)
tap_fast(sim, "2"); check("2 meta 2000", sim.var("_speed_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("500 fichas meta 2000 2 baralhos",
      sim.var("_bankroll") == 500
      and sim.var("_meta_no") == 2000
      and sim.var("_decks_no") == 2
      and sim.var("_shoe_n") == 104)
addr = symbols["_shoe"]
shoe = [sim.m.memory[addr + i] for i in range(104)]
check("sapato sem repeticao", sorted(shoe) == list(range(104)))
check("postes distribuidos", wait_betting(sim)
      and sim.var("_post1") >= 0 and sim.var("_post2") >= 0
      and sim.var("_spread_no") >= 1)

bet0 = sim.var("_bet_amt")
tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_phase_no") == 2
      and sim.var("_bet_amt") == bet0
      and sim.var("_rounds_no") == 0)
tap_slow(sim, "P"); check("P aposta +ficha",
      sim.var("_bet_amt") == bet0 + 50)
tap_slow(sim, "O"); check("O aposta -ficha",
      sim.var("_bet_amt") == bet0)
tap_slow(sim, "A"); check("A ficha 100", sim.var("_chip_no") == 3)
tap_slow(sim, "Z"); check("Z ficha 50", sim.var("_chip_no") == 2)
tap_slow(sim, "Z"); check("Z ficha 25", sim.var("_chip_no") == 1)
tap_slow(sim, "Z"); check("Z ficha 10", sim.var("_chip_no") == 0)

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2
      and wait_betting(sim))

# rodada de passe: aposta 0
while sim.var("_bet_amt") > 0:
    tap_fast(sim, "O")
check("aposta zerada p/ passar", sim.var("_bet_amt") == 0)
before = sim.var("_bankroll")
rounds0 = sim.var("_rounds_no")
tap_slow(sim, "M")
for _ in range(300):
    if sim.var("_rounds_no") > rounds0:
        break
    sim.run(0.1)
check("passe sem mexer no saldo",
      sim.var("_rounds_no") == rounds0 + 1
      and sim.var("_last_result") == 0
      and sim.var("_bankroll") == before
      and sim.var("_passes_no") == 1)
check("nova rodada apos passe", wait_betting(sim))
tap_slow(sim, "P")   # aposta 10 (ficha 10)

bad = 0
preview_done = False
bank0 = sim.var("_bankroll")
for rnd in range(60):
    if sim.var("_game_state") == 5:
        break
    if not wait_betting(sim):
        break
    if sim.var("_bet_amt") <= 0:
        tap_fast(sim, "P")
    if sim.var("_bet_amt") > sim.var("_bankroll"):
        bad += 1; print("  aposta > saldo"); break
    bet = sim.var("_bet_amt")
    before = sim.var("_bankroll")
    p1, p2 = sim.var("_post1"), sim.var("_post2")
    lo, hi = sim.var("_lo_no"), sim.var("_hi_no")
    ace_low = sim.var("_ace_low")
    pos0 = sim.var("_shoe_pos")
    rounds0 = sim.var("_rounds_no")
    v1 = 1 if ace_low else rank_val(p1)
    v2 = rank_val(p2)
    if (min(v1, v2), max(v1, v2)) != (lo, hi):
        bad += 1; print("  postes", p1, p2, lo, hi); break
    if sim.var("_spread_no") != hi - lo - 1 or hi - lo <= 1:
        bad += 1; print("  spread", lo, hi); break
    shoe_now = [sim.m.memory[addr + i]
                for i in range(sim.var("_shoe_n"))]
    if len(set(shoe_now)) != len(shoe_now):
        bad += 1; print("  repeticao no sapato"); break
    if shoe_now[pos0 - 2] != p1 or shoe_now[pos0 - 1] != p2:
        bad += 1; print("  ordem postes sapato"); break
    exp_third = shoe_now[pos0]
    sim.run(0.5)
    tap_slow(sim, "M")
    for _ in range(600):
        if sim.var("_rounds_no") > rounds0:
            break
        sim.run(0.1)
    if sim.var("_rounds_no") <= rounds0:
        bad += 1; print("  sem resultado fase",
                        sim.var("_phase_no")); break
    sim.run(0.5)
    third = sim.var("_third_no")
    if third != exp_third:
        bad += 1; print("  terceira fora do sapato",
                        third, exp_third); break
    if third in (p1, p2):
        bad += 1; print("  terceira repetida"); break
    r3 = rank_val(third)
    if sim.var("_rank3") != r3:
        bad += 1; print("  rank3"); break
    if lo < r3 < hi:
        exp_res, exp_pay = 1, bet * 2
    elif r3 == lo or r3 == hi:
        exp_res = 3
        exp_pay = -min(bet, before - bet)
    else:
        exp_res, exp_pay = 2, 0
    if sim.var("_last_result") != exp_res:
        bad += 1; print("  resultado", lo, r3, hi,
                        sim.var("_last_result"), exp_res)
        break
    if sim.var("_payout_no") != exp_pay:
        bad += 1; print("  pagamento", exp_res,
                        sim.var("_payout_no"), exp_pay)
        break
    if sim.var("_bankroll") != before - bet + exp_pay:
        bad += 1; print("  conservacao", before, bet,
                        exp_pay, sim.var("_bankroll"))
        break
    if sim.var("_delta_no") != exp_pay - bet:
        bad += 1; print("  delta"); break
    if not preview_done:
        save_images(sim, PPM, PREVIEW)
        preview_done = True
if not preview_done:
    save_images(sim, PPM, PREVIEW)
check("rodadas consistentes (sapato/postes/terceira/pago/poste)",
      bad == 0, "rodadas=%d v=%d d=%d postes=%d passes=%d "
      "redist=%d" % (sim.var("_rounds_no"), sim.var("_wins_no"),
                     sim.var("_losses_no"), sim.var("_posts_no"),
                     sim.var("_passes_no"), sim.var("_redeals_no")))
check("contadores fecham",
      sim.var("_wins_no") + sim.var("_losses_no")
      + sim.var("_passes_no") == sim.var("_rounds_no")
      and sim.var("_posts_no") <= sim.var("_losses_no"))
check("fichas dentro do limite",
      0 <= sim.var("_bankroll") <= 9999,
      "fichas=%d inicio=%d" % (sim.var("_bankroll"), bank0))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
check("joy postes", wait_betting(sim2, joy=True))
bet0 = sim2.var("_bet_amt")
tap_slow(sim2, "1")
check("joy dir aposta +ficha", sim2.var("_bet_amt") == bet0 + 50)
tap_slow(sim2, "Y")
check("joy esq aposta -ficha", sim2.var("_bet_amt") == bet0)
tap_slow(sim2, "I")
check("joy cima ficha 100", sim2.var("_chip_no") == 3)
tap_slow(sim2, "Q")
check("joy baixo (Q) ficha 50", sim2.var("_chip_no") == 2)
before = sim2.var("_bankroll")
bet = sim2.var("_bet_amt")
tap_slow(sim2, "9")
for _ in range(600):
    if sim2.var("_rounds_no") >= 1:
        break
    sim2.run(0.1)
check("fogo aposta e resolve",
      sim2.var("_rounds_no") == 1
      and sim2.var("_bankroll")
      == before - bet + sim2.var("_payout_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
