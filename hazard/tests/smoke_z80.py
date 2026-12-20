"""Smoke HAZARD (troca declarada: Euchre sem edicao ZX81; Hazard, Sinclair Programs mai/1983 p.9). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, main/aposta, Q inerte, pausa, dezenas de lances validados pelas regras (dados 1-6, soma, nick/out/chance, chance vence/main perde, saldo +-aposta), joystick 1 Q=baixo e fogo rola."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "hazard"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hazard-sg6-screen.ppm" if SG6 else
    "/tmp/hazard-mono-screen.ppm" if MONO else
    "/tmp/hazard-screen.ppm")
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
             "_main_no", "_chance_no", "_die1_no", "_die2_no",
             "_sum_no", "_bet_no", "_meta_no", "_rolls_no",
             "_streak_no", "_last_result", "_last_main",
             "_last_sum", "_last_chance", "_nick_no", "_out_no",
             "_chance_set_no", "_chance_win_no",
             "_chance_lose_no", "_diff_opt", "_vidas_opt", "__BSS_END_head"):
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def classify_first(mainv, s):
    if s == mainv: return 1
    if s in (2, 3): return 2
    if s == 11: return 1 if mainv == 7 else 2
    if s == 12: return 1 if mainv in (6, 8) else 2
    return 0

def expected_result(mainv, chance, s):
    if chance == 0:
        c = classify_first(mainv, s)
        return 1 if c == 1 else 2 if c == 2 else 3
    if s == chance: return 4
    if s == mainv: return 5
    return 6

def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)

def roll_once(sim, key="M"):
    """Rola e espera resolver; devolve dict ou None."""
    saldo0 = sim.var("_score"); bet = sim.var("_bet_no")
    mainv = sim.var("_main_no"); chance = sim.var("_chance_no")
    rolls0 = sim.var("_rolls_no")
    tap_slow(sim, key)
    for _ in range(80):
        if sim.var("_rolls_no") > rolls0:
            break
        sim.run(0.1)
    sim.run(0.3)
    if sim.var("_rolls_no") == rolls0:
        return None
    return dict(saldo0=saldo0, bet=bet, main=mainv,
                chance=chance, saldo=sim.var("_score"),
                result=sim.var("_last_result"),
                last_main=sim.var("_last_main"),
                last_sum=sim.var("_last_sum"),
                last_chance=sim.var("_last_chance"),
                d1=sim.var("_die1_no"), d2=sim.var("_die2_no"),
                sum=sim.var("_sum_no"),
                chance_after=sim.var("_chance_no"),
                phase=sim.var("_phase_no"),
                state=sim.var("_game_state"))

def consistent(r):
    if r is None: return False
    if not (1 <= r["d1"] <= 6 and 1 <= r["d2"] <= 6): return False
    if r["d1"] + r["d2"] != r["sum"]: return False
    if r["last_sum"] != r["sum"] or r["last_main"] != r["main"]: return False
    if r["last_chance"] != r["chance"]: return False
    if r["result"] != expected_result(r["main"], r["chance"], r["sum"]):
        return False
    if r["result"] in (1, 4):
        if r["saldo"] != r["saldo0"] + r["bet"]: return False
    elif r["result"] in (2, 5):
        if r["saldo"] != max(0, r["saldo0"] - r["bet"]): return False
    else:
        if r["saldo"] != r["saldo0"]: return False
    if r["result"] == 3 and r["chance_after"] != r["sum"]: return False
    if r["result"] == 6 and r["chance_after"] != r["chance"]: return False
    return True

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
save_images(sim, "/tmp/hazard-title.ppm", PREVIEW_TITLE)

# opcoes: A saldo 200->500->100->200, B aposta, 2 meta
tap_fast(sim, "A"); check("A saldo 500", sim.var("_diff_opt") == 2)
tap_fast(sim, "A"); check("A saldo 100", sim.var("_diff_opt") == 0)
tap_fast(sim, "A"); check("A saldo 200", sim.var("_diff_opt") == 1)
tap_fast(sim, "B"); check("B aposta 25", sim.var("_vidas_opt") == 2)
tap_fast(sim, "B"); check("B aposta 5", sim.var("_vidas_opt") == 0)
tap_fast(sim, "2"); check("2 meta 1000", sim.var("_speed_opt") == 2)
tap_fast(sim, "2"); check("2 meta 300", sim.var("_speed_opt") == 0)
tap_fast(sim, "2"); check("2 meta 500", sim.var("_speed_opt") == 1)
# saldo grande, aposta pequena, meta alta
tap_fast(sim, "A")   # 500
tap_fast(sim, "2")   # meta 1000

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("saldo 500 aposta 5 meta 1000 main 7",
      sim.var("_score") == 500 and sim.var("_bet_no") == 5
      and sim.var("_meta_no") == 1000
      and sim.var("_main_no") == 7
      and sim.var("_chance_no") == 0
      and sim.var("_phase_no") == 0,
      "saldo=%d aposta=%d" % (sim.var("_score"), sim.var("_bet_no")))

tap_slow(sim, "P")
check("P main 8", sim.var("_main_no") == 8)
tap_slow(sim, "P")
check("P main 9", sim.var("_main_no") == 9)
tap_slow(sim, "P")
check("P main volta 5", sim.var("_main_no") == 5)
tap_slow(sim, "O")
check("O main 9", sim.var("_main_no") == 9)
tap_slow(sim, "A")
check("A aposta sobe", sim.var("_bet_no") == 10)
tap_slow(sim, "Z")
check("Z aposta desce", sim.var("_bet_no") == 5)
tap_slow(sim, "Z")
check("Z aposta no piso", sim.var("_bet_no") == 5)

m0 = sim.var("_main_no")
tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_main_no") == m0 and sim.var("_rolls_no") == 0)

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

for _ in range(3):
    tap_slow(sim, "P")
check("main 7 para as rodadas", sim.var("_main_no") == 7)
# muitas rodadas validando cada lance pelas regras
cats = set(); bad = 0; rounds = 0; preview_done = False
for _ in range(600):
    if sim.var("_game_state") == 5:
        for _try in range(8):
            tap_slow(sim, "M"); sim.run(0.5)
            if sim.var("_game_state") == 2:
                break
        if sim.var("_game_state") != 2:
            break
    if sim.var("_phase_no") == 5:
        tap_slow(sim, "M")
        continue
    r = roll_once(sim)
    if r is None:
        bad += 1; break
    rounds += 1
    cats.add(r["result"])
    if not consistent(r):
        bad += 1
        print("  inconsistente:", r)
        break
    if r["result"] == 3 and not preview_done:
        sim.run(1.2)
        save_images(sim, PPM, PREVIEW)
        preview_done = True
    if len(cats) >= 6 and rounds >= 30:
        break
if not preview_done:
    save_images(sim, PPM, PREVIEW)
check("lances consistentes (dados/soma/regra/saldo)",
      bad == 0 and rounds >= 20,
      "lances=%d cats=%s" % (rounds, sorted(cats)))
check("chance foi marcada", 3 in cats, str(sorted(cats)))
check("nick e out no 1o lance", (1 in cats) and (2 in cats),
      str(sorted(cats)))
check("chance resolveu (vence ou main)",
      (4 in cats) or (5 in cats), str(sorted(cats)))
check("contadores batem",
      sim.var("_nick_no") + sim.var("_out_no")
      + sim.var("_chance_set_no") >= 1
      and sim.var("_hits_no") >= sim.var("_nick_no")
      and sim.var("_shots_no") >= sim.var("_out_no"),
      "nick=%d out=%d chance=%d cw=%d cl=%d" % (
          sim.var("_nick_no"), sim.var("_out_no"),
          sim.var("_chance_set_no"),
          sim.var("_chance_win_no"),
          sim.var("_chance_lose_no")))
check("saldo dentro da faixa",
      0 <= sim.var("_score") <= 2000, str(sim.var("_score")))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
m0 = sim2.var("_main_no")
tap_slow(sim2, "1")
check("joy dir main sobe", sim2.var("_main_no") != m0)
m0 = sim2.var("_main_no")
tap_slow(sim2, "Y")
check("joy esq main desce", sim2.var("_main_no") != m0)
b0 = sim2.var("_bet_no")
tap_slow(sim2, "I")
check("joy cima aposta sobe", sim2.var("_bet_no") > b0)
b0 = sim2.var("_bet_no")
tap_slow(sim2, "Q")
check("joy baixo (Q) aposta desce", sim2.var("_bet_no") < b0)
r = roll_once(sim2, "9")
check("fogo rola consistente (joy)", consistent(r), str(r))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
