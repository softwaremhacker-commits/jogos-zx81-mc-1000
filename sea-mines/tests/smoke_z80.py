#!/usr/bin/env python3
"""Smoke SEA MINES (substituto de MAD MINE, sem editora/ano/mecanica nas descricoes publicas; Sea Mines: Your Computer, set/1983, Grant Passmore, ZX81 16K). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado OP/IQ, torpedo destroi mina, bot segue as passagens, capsula, pausa, travessia sobe de nivel, tres minas encerram o jogo e o mesmo pelo joystick 1 (Q=baixo, fogo dispara)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "sea-mines"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sea-mines-sg6-screen.ppm" if SG6 else
    "/tmp/sea-mines-mono-screen.ppm" if MONO else
    "/tmp/sea-mines-screen.ppm")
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


def dir_keys(joy):
    return {"up": "I", "down": "Q",
            "left": "Y" if joy else "O",
            "right": "1" if joy else "P",
            "fire": "9" if joy else "M"}


def set_dirs(sim, joy, want):
    k = dir_keys(joy)
    for name, ch in k.items():
        set_key(sim, ch, name in want)


def goto_x(sim, tx, joy=False, tol=4, seconds=25):
    waited = 0.0
    while waited < seconds:
        if sim.var("_game_state") != 2:
            return False
        px = sim.var("_player_x")
        if abs(px - tx) <= tol:
            set_dirs(sim, joy, set())
            return True
        set_dirs(sim, joy,
                 {"right"} if tx > px else {"left"})
        sim.run(0.02)
        waited += 0.02
    set_dirs(sim, joy, set())
    return abs(sim.var("_player_x") - tx) <= tol + 4


def wait_until(sim, cond, seconds):
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            return True
        if sim.var("_game_state") != 2:
            return cond(sim)
        sim.run(0.25)
        waited += 0.25
    return cond(sim)


def steer(sim, tx, ty, joy=False, tol=2):
    want = set()
    px = sim.var("_player_x")
    py = sim.var("_player_y")
    if tx > px + tol:
        want.add("right")
    elif tx < px - tol:
        want.add("left")
    if ty > py + tol:
        want.add("down")
    elif ty < py - tol:
        want.add("up")
    set_dirs(sim, joy, want)
    return not want


def follow(sim, joy=False, seconds=180, cond=None):
    """Bot sem pokes: segue os pontos de
    passagem das colunas (target_x/y)
    ate a condicao ou o fim do estado."""
    waited = 0.0
    while waited < seconds:
        if cond is not None and cond(sim):
            set_dirs(sim, joy, set())
            return True
        if sim.var("_game_state") != 2:
            set_dirs(sim, joy, set())
            return cond(sim) if cond else False
        # primeiro alinha na vertical (corredor
        # entre colunas), depois cruza na
        # horizontal pela passagem livre
        tx = sim.var("_target_x")
        ty = sim.var("_target_y")
        if abs(sim.var("_player_y") - ty) > 2:
            steer(sim, sim.var("_player_x"), ty, joy)
        else:
            steer(sim, tx, sim.var("_player_y"), joy)
        sim.run(0.005)
        waited += 0.005
    set_dirs(sim, joy, set())
    return cond(sim) if cond else True


def align_y(sim, ty, joy=False, seconds=30):
    waited = 0.0
    while waited < seconds:
        if abs(sim.var("_player_y") - ty) <= 1:
            set_dirs(sim, joy, set())
            return True
        steer(sim, sim.var("_player_x"), ty, joy, tol=1)
        sim.run(0.005)
        waited += 0.005
    set_dirs(sim, joy, set())
    return abs(sim.var("_player_y") - ty) <= 2


def shoot_mine(sim, joy=False):
    """Alinha com a primeira mina viva e
    dispara o torpedo nela."""
    gy = sim.var("_guard_y")
    if not align_y(sim, gy, joy):
        return False
    before = sim.var("_hits_no")
    tap_fast(sim, dir_keys(joy)["fire"])
    waited = 0.0
    while waited < 20:
        if sim.var("_hits_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return False
        sim.run(0.1)
        waited += 0.1
    return sim.var("_hits_no") > before


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/sea-mines-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe 6 torpedos", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ 3 torpedos", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (velocidade 3, minas, 3 torpedos, O2)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_quota_no") > 10
      and sim.var("_bullet_no") == 3
      and sim.var("_lives") == 3
      and sim.var("_time_left") >= 65,
      "vel=%d minas=%d tor=%d o2=%d" % (sim.var("_lamp_left"),
                                        sim.var("_quota_no"),
                                        sim.var("_bullet_no"),
                                        sim.var("_time_left")))
sim.run(0.37)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 20 and cols[1] > 20 and cols[3] > 20, str(cols))
else:
    check("CG6 colorida", cols[0] > 200 and cols[1] > 200
          and cols[2] > 2000 and cols[3] > 200, str(cols))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: mover nos 4 sentidos ----------
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "2")
tap(sim, "M")
check("facil com 6 torpedos comeca (menos minas, mais O2)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill_mode") == 0
      and sim.var("_bullet_no") == 6
      and sim.var("_holes_no") == 6
      and sim.var("_time_left") >= 85,
      "minas=%d tor=%d o2=%d" % (sim.var("_quota_no"),
                                 sim.var("_bullet_no"),
                                 sim.var("_time_left")))
x0 = sim.var("_player_x")
y0 = sim.var("_player_y")
hold(sim, "P", 0.5); sim.run(0.3)
check("P vai p/ direita", sim.var("_player_x") > x0 + 4,
      "x %d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold(sim, "O", 0.5); sim.run(0.3)
check("O vai p/ esquerda", sim.var("_player_x") < x1 - 4,
      "x %d->%d" % (x1, sim.var("_player_x")))
hold(sim, "I", 0.5); sim.run(0.3)
check("I sobe o submarino", sim.var("_player_y") < y0 - 4,
      "y %d->%d" % (y0, sim.var("_player_y")))
y1 = sim.var("_player_y")
hold(sim, "Q", 0.5); sim.run(0.3)
check("Q desce o submarino", sim.var("_player_y") > y1 + 4,
      "y %d->%d" % (y1, sim.var("_player_y")))

# ---------- torpedo, capsula, travessia ----------
ok = shoot_mine(sim)
check("torpedo destroi mina e pontua", ok
      and sim.var("_score") >= 50
      and sim.var("_shots_no") >= 1,
      "pts=%d destruidas=%d tor=%d" % (sim.var("_score"),
                                       sim.var("_hits_no"),
                                       sim.var("_bullet_no")))
ok = follow(sim, seconds=240,
            cond=lambda s: s.var("_bottle_no") >= 1)
check("bot pega a capsula de resgate", ok
      and sim.var("_score") >= 150,
      "capsulas=%d pts=%d vidas=%d" % (sim.var("_bottle_no"),
                                       sim.var("_score"),
                                       sim.var("_lives")))
hold(sim, "\n", 1.2); sim.run(1.0)
check("ENTER pausa", sim.var("_game_state") == 3)
hold(sim, "\n", 1.2); sim.run(1.0)
check("ENTER retoma", sim.var("_game_state") == 2)
ok = follow(sim, seconds=300,
            cond=lambda s: s.var("_level_no") >= 2)
check("cruzar o campo sobe de nivel", ok
      and sim.var("_kills_no") >= 1,
      "nivel=%d cruzou=%d vidas=%d pts=%d minas=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_lives"), sim.var("_score"),
         sim.var("_quota_no")))

# ---------- fim de jogo: bate nas minas ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = True
for life in (2, 1, 0):
    waited = 0.0
    while sim.var("_lives") > life \
            and sim.var("_game_state") != 5 \
            and waited < 240:
        steer(sim, sim.var("_guard_x"),
              sim.var("_guard_y"))
        sim.run(0.05)
        waited += 0.05
    set_dirs(sim, False, set())
    if sim.var("_lives") > life \
            and sim.var("_game_state") != 5:
        ok = False
        break
    sim.run(1.0)
check("tres minas encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo dispara ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "2")
tap(sim, "9")
check("fogo comeca no joystick (facil)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_quota_no") > 5)
x0 = sim.var("_player_x")
hold(sim, "1", 0.5); sim.run(0.3)
check("joystick direita move",
      sim.var("_player_x") > x0 + 4)
x1 = sim.var("_player_x")
hold(sim, "Y", 0.5); sim.run(0.3)
check("joystick esquerda move",
      sim.var("_player_x") < x1 - 4)
# volta p/ a esquerda antes de descer,
# p/ nao bater na coluna de minas
waited = 0.0
while sim.var("_player_x") > 8 and waited < 30:
    steer(sim, 6, sim.var("_player_y"), joy=True)
    sim.run(0.05)
    waited += 0.05
set_dirs(sim, True, set())
y0 = sim.var("_player_y")
hold(sim, "Q", 0.9); sim.run(0.3)
check("Q=baixo do joystick desce o submarino",
      sim.var("_player_y") > y0 + 4,
      "y %d->%d" % (y0, sim.var("_player_y")))
y1 = sim.var("_player_y")
hold(sim, "I", 0.5); sim.run(0.3)
check("joystick sobe o submarino de volta",
      sim.var("_player_y") < y1 - 4,
      "y %d->%d" % (y1, sim.var("_player_y")))
ok = shoot_mine(sim, joy=True)
check("fogo do joystick dispara e destroi mina",
      ok and sim.var("_score") >= 50
      and sim.var("_shots_no") >= 1,
      "pts=%d destruidas=%d" % (sim.var("_score"),
                                sim.var("_hits_no")))
ok = follow(sim, joy=True, seconds=900,
            cond=lambda s: s.var("_level_no") >= 2)
check("joystick cruza o campo e sobe de nivel", ok
      and sim.var("_kills_no") >= 1,
      "nivel=%d vidas=%d pts=%d" % (sim.var("_level_no"),
                                    sim.var("_lives"),
                                    sim.var("_score")))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
