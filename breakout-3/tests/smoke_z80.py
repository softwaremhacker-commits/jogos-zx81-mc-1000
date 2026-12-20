#!/usr/bin/env python3
"""Smoke BREAKOUT 3 (substituto de CONTRABAND da Avalanche Studios, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado I/Q e M lanca, bot segue a bola (lendo posicoes, sem pokes) ate quebrar tijolo e rebater, modos progressivo/aceleracao e duas raquetes, pausa, bot foge da bola e perde as 3 vidas ate o fim, e o mesmo pelo joystick 1 (Q=baixo, fogo lanca)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "breakout-3"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/breakout-3-sg6-screen.ppm" if SG6 else
    "/tmp/breakout-3-mono-screen.ppm" if MONO else
    "/tmp/breakout-3-screen.ppm")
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
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "__BSS_END_head"):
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def steer(sim, seconds, avoid=False):
    """Bot sem pokes: le posicoes e segura I/Q."""
    steps = int(seconds / 0.08)
    locked = None
    for _ in range(steps):
        if sim.var("_game_state") != 2:
            break
        ball_y = sim.var("_target_y") + 2
        ball_x = sim.var("_target_x")
        bat_c = sim.var("_player_y") + 12
        if avoid:
            if ball_x < 60 and sim.var("_ball_dx") < 0:
                if locked is None:
                    locked = 130 if ball_y < 88 else 46
                want = locked
            else:
                locked = None
                want = 130 if ball_y < 88 else 46
        else:
            want = ball_y
        set_key(sim, "I", bat_c > want + 3)
        set_key(sim, "Q", bat_c < want - 3)
        sim.run(0.08)
    set_key(sim, "I", False)
    set_key(sim, "Q", False)


def until(sim, cond, seconds, avoid=False):
    """Segue/foge da bola ate cond(sim) ou timeout."""
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            return True
        steer(sim, 0.8, avoid=avoid)
        waited += 0.8
    return cond(sim)


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/breakout-3-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ progressivo", sim.var("_skill_mode") == 1)
tap(sim, "A")
check("A gira p/ aceleracao", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A volta p/ pratica", sim.var("_skill_mode") == 0)
tap(sim, "Z")
check("Z poe duas raquetes", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ uma raquete", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (vel raquete 4, saque, 40 tijolos)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 4
      and sim.var("_phase_no") == 1 and sim.var("_quota_no") == 40
      and sim.var("_enemy_no") == 1 and sim.var("_lives") == 3,
      "vel=%d tij=%d" % (sim.var("_lamp_left"),
                         sim.var("_quota_no")))
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 50 and cols[1] > 20 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 500 and cols[1] > 100
          and cols[2] > 500 and cols[3] > 100, str(cols))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: raquete, saque, tijolo, rebatida, pausa ----------
tap(sim, "M")
check("M comeca no teclado em saque",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_phase_no") == 1
      and sim.var("_lamp_left") == 3)
y0 = sim.var("_player_y")
hold(sim, "Q", 0.6)
sim.run(0.5)
check("Q desce a raquete no teclado",
      sim.var("_player_y") > y0 + 10,
      "y %d->%d" % (y0, sim.var("_player_y")))
y1 = sim.var("_player_y")
hold(sim, "I", 0.6)
sim.run(0.5)
check("I sobe a raquete no teclado",
      sim.var("_player_y") < y1 - 10,
      "y %d->%d" % (y1, sim.var("_player_y")))
tap(sim, "M")
check("M lanca a bola", sim.var("_phase_no") == 0)
ok = until(sim, lambda s: s.var("_score") > 0, 30)
sim.run(1.0)
check("bola quebra tijolo e pontua", ok
      and sim.var("_quota_no") < 40
      and sim.var("_hits_no") >= 1,
      "pts=%d tij=%d" % (sim.var("_score"),
                         sim.var("_quota_no")))
check("pratica nao acelera a bola",
      sim.var("_bullet_no") == 0)
ok = until(sim, lambda s: s.var("_shots_no") >= 1, 40)
check("bot rebate a bola na raquete", ok
      and sim.var("_lives") == 3,
      "rebatidas=%d" % sim.var("_shots_no"))
tap(sim, "\n")
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- progressivo acelera na rebatida ----------
tap(sim, "T")
tap(sim, "A")
tap(sim, "M")
check("progressivo comeca", sim.var("_skill_mode") == 1
      and sim.var("_phase_no") == 1)
tap(sim, "M")
ok = until(sim, lambda s: s.var("_shots_no") >= 1, 60)
check("progressivo acelera a cada rebatida", ok
      and sim.var("_bullet_no") >= 2,
      "bonus=%d rebatidas=%d" % (sim.var("_bullet_no"),
                                 sim.var("_shots_no")))

# ---------- aceleracao + duas raquetes ----------
tap(sim, "T")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "M")
check("aceleracao com duas raquetes",
      sim.var("_skill_mode") == 2
      and sim.var("_enemy_no") == 2
      and sim.var("_phase_no") == 1)
tap(sim, "M")
ok = until(sim, lambda s: s.var("_score") > 0, 30)
sim.run(1.0)
check("duas raquetes quebram tijolo sem acelerar cedo",
      ok and sim.var("_bullet_no") == 0
      and sim.var("_lives") == 3,
      "pts=%d bonus=%d" % (sim.var("_score"),
                           sim.var("_bullet_no")))
tap(sim, "T")
tap(sim, "A")
tap(sim, "Z")
check("opcoes de volta ao padrao",
      sim.var("_skill_mode") == 0
      and sim.var("_players_mode") == 0)

# ---------- fim de jogo: foge da bola e perde 3 vidas ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = True
for life in (2, 1, 0):
    if sim.var("_phase_no") == 1:
        tap(sim, "M")
    if not until(sim, lambda s: s.var("_lives") <= life,
                 90, avoid=True):
        ok = False
        break
    sim.run(2.0)
check("tres bolas perdidas encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo lanca, quebra tijolo ----------
sim = Sim()
sim.run(2.0)
tap(sim, "9")
check("fogo comeca no joystick em saque",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_phase_no") == 1)
y0 = sim.var("_player_y")
hold(sim, "Q", 0.6)
sim.run(0.5)
check("Q=baixo do joystick 1",
      sim.var("_player_y") > y0 + 10,
      "y %d->%d" % (y0, sim.var("_player_y")))
y1 = sim.var("_player_y")
hold(sim, "I", 0.6)
sim.run(0.5)
check("joystick cima sobe a raquete",
      sim.var("_player_y") < y1 - 10,
      "y %d->%d" % (y1, sim.var("_player_y")))
tap(sim, "9")
check("fogo lanca a bola", sim.var("_phase_no") == 0)
ok = until(sim, lambda s: s.var("_score") > 0, 30)
sim.run(1.0)
check("joystick quebra tijolo", ok
      and sim.var("_quota_no") < 40,
      "pts=%d" % sim.var("_score"))
ok = until(sim, lambda s: s.var("_shots_no") >= 1, 40)
check("joystick rebate a bola", ok
      and sim.var("_lives") == 3)
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
