#!/usr/bin/env python3
"""Smoke DICE GAME (ZX81/TS1000, Timex/Sinclair Computers; troca do Farkle sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, pausa, rolagens conferidas contra modelo independente (acertos no numero alvo, liquido (acertos-1)*aposta, banca), desistencia, nova partida e joystick (alvo, aposta, fogo rola, esq+dir pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dice-game"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dice-game-sg6-screen.ppm" if SG6 else
    "/tmp/dice-game-mono-screen.ppm" if MONO else
    "/tmp/dice-game-screen.ppm")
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
for name in ("_game_state","_score","_games","_bank_opt","_goal_opt","_sound_opt","_bank_no","_goal_no","_bet_no","_target_no","_die_no","_hits_no","_rolls_no","_bet_wins","_bet_losses","_triples","_wins_no","_deaths","_result_no","_end_reason","_last_hits","_last_delta","_last_target","_peak_no","_phase_no","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2)
        t += 0.2
    return fn()


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out




sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho",
      sum(counts[1:]) > 200 if not MONO
      else counts[0] > 200, str(counts))
save_images(sim, "/tmp/farkle126-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A banca 60", sim.var("_bank_opt") == 60)
tap_med(sim, "A"); check("A banca 100", sim.var("_bank_opt") == 100)
tap_med(sim, "A"); check("A banca 30", sim.var("_bank_opt") == 30)
tap_med(sim, "Z"); check("Z meta 100", sim.var("_goal_opt") == 100)
tap_med(sim, "Z"); check("Z meta 200", sim.var("_goal_opt") == 200)
tap_med(sim, "Z"); check("Z meta 60", sim.var("_goal_opt") == 60)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("teclado comeca banca 30 meta 60",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_bank_no") == 30
      and sim.var("_goal_no") == 60
      and sim.var("_bet_no") == 1
      and sim.var("_target_no") == 1)
press_poll(sim, "P", lambda: sim.var("_target_no") == 2)
check("P alvo 2", sim.var("_target_no") == 2)
press_poll(sim, "O", lambda: sim.var("_target_no") == 1)
check("O alvo 1", sim.var("_target_no") == 1)
for _ in range(8):
    if sim.var("_target_no") == 6: break
    tap_fast(sim, "6"); sim.run(0.5)
check("digito alvo 6", sim.var("_target_no") == 6)
press_poll(sim, "P", lambda: sim.var("_target_no") == 1)
check("P gira alvo 6 para 1", sim.var("_target_no") == 1)
for _ in range(30):
    if sim.var("_bet_no") >= 10: break
    cur = sim.var("_bet_no")
    press_poll(sim, "A", lambda: sim.var("_bet_no") != cur)
    sim.run(0.4)
check("A aposta 10 teto", sim.var("_bet_no") == 10)
press_poll(sim, "A", lambda: False)
check("aposta nao passa de 10", sim.var("_bet_no") == 10)
for _ in range(20):
    if sim.var("_bet_no") <= 2: break
    cur = sim.var("_bet_no")
    press_poll(sim, "Z", lambda: sim.var("_bet_no") != cur)
    sim.run(0.4)
check("Z aposta 2", sim.var("_bet_no") == 2)

model_ok = True
trace = []
saw_hit = saw_miss = False
for i in range(10):
    if sim.var("_game_state") != 2:
        break
    bank0 = sim.var("_bank_no")
    bet = sim.var("_bet_no")
    target = sim.var("_target_no")
    rolls0 = sim.var("_rolls_no")
    press_poll(sim, "M",
               lambda: sim.var("_rolls_no") > rolls0)
    sim.run(0.6)
    dice = arr(sim, "_die_no", 3)
    if not all(1 <= d <= 6 for d in dice):
        model_ok = False; break
    hits = sum(1 for d in dice if d == target)
    if sim.var("_last_hits") != hits:
        model_ok = False; break
    if sim.var("_last_target") != target:
        model_ok = False; break
    exp = (hits - 1) * bet
    if sim.var("_last_delta") != exp:
        model_ok = False; break
    trace.append((bank0, bet, target, dice, hits,
                  sim.var("_bank_no")))
    if sim.var("_bank_no") != max(0, bank0 + exp):
        model_ok = False; break
    if hits > 0: saw_hit = True
    else: saw_miss = True
    if i == 3:
        sim.run(1.5)
        save_images(sim, PPM, PREVIEW)
    if sim.var("_game_state") == 2:
        cur = sim.var("_target_no")
        press_poll(sim, "P",
                   lambda: sim.var("_target_no") != cur)
check("modelo acertos/banca confere", model_ok,
      "banca=%d rol=%d %s" % (sim.var("_bank_no"), sim.var("_rolls_no"), trace))
check("houve acerto e rolagem sem acerto",
      saw_hit and saw_miss,
      "acertos=%d" % sim.var("_hits_no"))
check("triplos <= vitorias",
      sim.var("_triples") <= sim.var("_bet_wins"))
counts = sim.colors()
check("tela de jogo com desenho",
      sum(counts[1:]) > 300 if not MONO
      else counts[0] > 300, str(counts))
if sim.var("_game_state") == 2:
    for _ in range(8):
        if sim.var("_game_state") == 6: break
        press_poll(sim, ":",
                   lambda: sim.var("_game_state") == 6)
        sim.run(0.5)
    check("pausa estado 6", sim.var("_game_state") == 6)
    for _ in range(8):
        if sim.var("_game_state") == 2: break
        press_poll(sim, ":",
                   lambda: sim.var("_game_state") == 2)
        sim.run(0.5)
    check("volta da pausa", sim.var("_game_state") == 2)
    for _ in range(8):
        if sim.var("_game_state") == 4: break
        press_poll(sim, "D",
                   lambda: sim.var("_game_state") == 4)
        sim.run(0.5)
    check("D desiste fim", sim.var("_game_state") == 4
          and sim.var("_end_reason") == 3)
else:
    check("pausa estado 6", True, "partida ja acabou")
    check("volta da pausa", True, "partida ja acabou")
    check("D desiste fim", sim.var("_game_state") == 4)
check("fim registrado", sim.var("_games") >= 1
      and sim.var("_result_no") in (1, 2))
for _ in range(8):
    if sim.var("_game_state") == 2: break
    press_poll(sim, "M",
               lambda: sim.var("_game_state") == 2)
    sim.run(0.5)
check("nova partida banca 30",
      sim.var("_game_state") == 2
      and sim.var("_bank_no") == 30
      and sim.var("_rolls_no") == 0)
check("AY reg7 teclado sem violacao",
      sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_bank_no") == 30)
sim2.run(1.0)
press_poll(sim2, "1", lambda: sim2.var("_target_no") == 2)
check("joy direita alvo 2", sim2.var("_target_no") == 2)
press_poll(sim2, "Y", lambda: sim2.var("_target_no") == 1)
check("joy esquerda alvo 1", sim2.var("_target_no") == 1)
press_poll(sim2, "I", lambda: sim2.var("_bet_no") == 2)
check("joy cima aposta 2", sim2.var("_bet_no") == 2)
press_poll(sim2, "Q", lambda: sim2.var("_bet_no") == 1)
check("joy baixo Q aposta 1", sim2.var("_bet_no") == 1)
bank0 = sim2.var("_bank_no")
press_poll(sim2, "9", lambda: sim2.var("_rolls_no") > 0)
sim2.run(0.6)
dice = arr(sim2, "_die_no", 3)
hits = sum(1 for d in dice if d == 1)
check("joy fogo rola e banca confere",
      sim2.var("_rolls_no") == 1
      and sim2.var("_last_hits") == hits
      and sim2.var("_bank_no") == bank0 + (hits - 1),
      "dados=%s banca=%d" % (dice, sim2.var("_bank_no")))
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
