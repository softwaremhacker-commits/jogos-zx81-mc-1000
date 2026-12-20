#!/usr/bin/env python3
"""Smoke DOG RACE (EZRA GROUP II, ZX81 1K; lista NVG/WoS). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado escolhendo cao e aposta, pausa, corrida ate o fim com pagamento conferido, campeonato de 8 corridas ate o fim do jogo e joystick 1 (Q=baixo, esquerda/direita aposta, fogo larga)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "dog-race"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dog-race-sg6-screen.ppm" if SG6 else
    "/tmp/dog-race-mono-screen.ppm" if MONO else
    "/tmp/dog-race-screen.ppm")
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
             "_chosen_no", "_winner_no", "_second_no",
             "_bet_no", "_odds_no", "_payout_no",
             "_money_no", "_dogs_no", "_leader_no",
             "_treasure_y", "_treasure_state", "__BSS_END_head"):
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



def wait_result(sim, limit=60):
    for _ in range(limit):
        if sim.var("_game_state") == 4:
            return True
        sim.run(1.0)
    return sim.var("_game_state") == 4


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/dog-race-title.ppm", PREVIEW_TITLE)

# opcoes: A normal->rapida, Z caes 6->4, 2 forma off->on
tap_fast(sim, "A")
check("A rapida", sim.var("_skill_mode") == 2)
tap_fast(sim, "Z")
check("Z caes opcao 4", sim.var("_players_mode") == 1)
tap_fast(sim, "2")
check("2 forma desligada", sim.var("_dica_opt") == 0)
tap_fast(sim, "2")
check("2 forma ligada", sim.var("_dica_opt") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(3.0)
check("teclado comeca aposta",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("4 caes pela opcao Z", sim.var("_dogs_no") == 4
      and sim.var("_quota_no") == 4)
check("saldo 200 corrida 1",
      sim.var("_money_no") == 200
      and sim.var("_level_no") == 1
      and sim.var("_score") == 200)

tap_fast(sim, "3"); sim.run(1.5)
check("tecla 3 escolhe cao 3",
      sim.var("_chosen_no") == 2
      and sim.var("_cell_x") == 2)
tap_fast(sim, "6")
check("cao 6 fora com 4 caes",
      sim.var("_chosen_no") == 2)
tap_fast(sim, "P")
check("P aposta 30", sim.var("_bet_no") == 30)
tap_fast(sim, "O")
check("O aposta 20", sim.var("_bet_no") == 20)
tap_fast(sim, "O")
check("O aposta 10", sim.var("_bet_no") == 10)

tap_fast(sim, "\n")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(2.0)
check("pausa volta aposta",
      sim.var("_game_state") == 2)

money_before = sim.var("_money_no")
bet = sim.var("_bet_no")
chosen = sim.var("_chosen_no")
tap_fast(sim, "M"); sim.run(1.0)
check("M larga corrida", sim.var("_game_state") == 6
      and sim.var("_phase_no") == 1)
check("aposta descontada",
      sim.var("_money_no") == money_before - bet)
odds = sim.var("_odds_no")
check("cotacao 2..6", 2 <= odds <= 6, str(odds))
sim.run(2.0)
check("caes andando", sim.var("_leader_no") > 5,
      str(sim.var("_leader_no")))
check("corrida termina", wait_result(sim))
save_images(sim, PPM, PREVIEW)
winner = sim.var("_winner_no")
second = sim.var("_second_no")
check("vencedor e segundo validos",
      0 <= winner < 4 and 0 <= second < 4
      and winner != second,
      "v=%d s=%d" % (winner, second))
check("chegada na linha", sim.var("_leader_no") >= 96)
if chosen == winner:
    expect_pay = bet * odds
elif chosen == second:
    expect_pay = bet // 2
else:
    expect_pay = 0
check("pagamento confere",
      sim.var("_payout_no") == expect_pay
      and sim.var("_money_no")
      == money_before - bet + expect_pay,
      "pay=%d saldo=%d" % (sim.var("_payout_no"),
                            sim.var("_money_no")))

# campeonato: corridas 2..8 ate o fim do jogo
for race in range(2, 9):
    tap(sim, "M"); sim.run(2.0)
    check("aposta corrida %d" % race,
          sim.var("_game_state") == 2
          and sim.var("_level_no") == race)
    tap_fast(sim, "M")
    if not wait_result(sim):
        check("corrida %d termina" % race, False)
        break
check("8 corridas disputadas",
      sim.var("_shots_no") == 8
      and sim.var("_game_state") == 4,
      "saldo=%d vit=%d" % (sim.var("_money_no"),
                            sim.var("_hits_no")))
check("vitorias+derrotas <= 8",
      sim.var("_hits_no") + sim.var("_deaths") <= 8)
tap(sim, "M"); sim.run(2.0)
check("fim do jogo", sim.var("_game_state") == 5)
check("recorde guardado",
      sim.var("_hi_score") >= sim.var("_money_no"))
sim.run(2.0); tap(sim, "M"); sim.run(2.0)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick 1: Q=baixo escolhe, dir/esq aposta, fogo larga
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(3.0)
check("joystick comeca aposta",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
check("6 caes padrao", sim2.var("_dogs_no") == 6)
tap_fast(sim2, "Q")
check("Q desce para cao 2",
      sim2.var("_chosen_no") == 1)
tap_fast(sim2, "I")
check("I sobe para cao 1",
      sim2.var("_chosen_no") == 0)
tap_fast(sim2, "1")
check("direita aposta 30", sim2.var("_bet_no") == 30)
tap_fast(sim2, "Y")
check("esquerda aposta 20", sim2.var("_bet_no") == 20)
tap_fast(sim2, "9")
check("fogo larga corrida",
      sim2.var("_game_state") == 6)
sim2.run(3.0)
check("caes andando joystick",
      sim2.var("_leader_no") > 0)
check("corrida joystick termina", wait_result(sim2, 90))
check("vencedor joystick valido",
      0 <= sim2.var("_winner_no") < 6)
tap(sim2, "9"); sim2.run(2.0)
check("fogo segue p/ corrida 2",
      sim2.var("_game_state") == 2
      and sim2.var("_level_no") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
