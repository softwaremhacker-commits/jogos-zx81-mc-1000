#!/usr/bin/env python3
"""Smoke SPACE MISSION (substituto de PAINKILLER e de TERROR-DAKTIL 4D, ambos sem edicao ZX81; Space Mission ZX81 16K, Sinclair Programs ago/1983). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado IQOP e M freia, bot piloto coleta satelite, viagem completa no facil com combustivel extra pousando na plataforma, pausa, 3 pousos ruins ate o fim, e joystick 1 (Q=baixo, fogo freia)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "space-mission"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/space-mission-sg6-screen.ppm" if SG6 else
    "/tmp/space-mission-mono-screen.ppm" if MONO else
    "/tmp/space-mission-screen.ppm")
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
             "_ball_dx", "_ticks", "_treasure_x",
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
    hold(sim, ch, 0.8)
    sim.run(2.2)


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


def clamp(v, lo, hi):
    return lo if v < lo else hi if v > hi else v


def fly_until(sim, cond, seconds, joy=False):
    """Bot piloto sem pokes: PD sobre a posicao/
    velocidade expostas, mirando o alvo (satelite
    restante ou plataforma) ate a condicao."""
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            set_dirs(sim, joy, set())
            return True
        if sim.var("_game_state") != 2:
            set_dirs(sim, joy, set())
            return cond(sim)
        px, py = sim.var("_player_x"), sim.var("_player_y")
        vx, vy = sim.var("_ball_dx"), sim.var("_ball_dy")
        tx, ty = sim.var("_target_x"), sim.var("_target_y")
        # mira no centro do satelite/plataforma
        tx += 1
        des_vx = clamp((tx - px) // 2, -13, 13)
        des_vy = clamp((ty - py) // 2, -13, 13)
        if sim.var("_quota_no") >= 2 and py > 104:
            des_vy = clamp(des_vy, -8, 5)
            des_vx = clamp(des_vx, -7, 7)
        want = set()
        if vx < des_vx - 2:
            want.add("right")
        elif vx > des_vx + 2:
            want.add("left")
        if vy > des_vy + 2:
            want.add("up")
        elif vy < des_vy - 2:
            want.add("down")
        set_dirs(sim, joy, want)
        sim.run(0.1)
        waited += 0.1
    set_dirs(sim, joy, set())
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
save_images(sim, "/tmp/space-mission-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe combustivel extra", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ combustivel normal",
      sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (empuxo 3, comb 360, 1 meteoro)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_bullet_no") == 360
      and sim.var("_quota_no") == 0
      and sim.var("_enemy_no") == 1 and sim.var("_lives") == 3,
      "emp=%d comb=%d met=%d" % (sim.var("_lamp_left"),
                                 sim.var("_bullet_no"),
                                 sim.var("_enemy_no")))
hold(sim, "I", 0.8)
sim.run(0.3)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 50 and cols[1] > 20 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 200 and cols[1] > 50
          and cols[2] > 2000 and cols[3] > 50, str(cols))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: dirigir, frear, coletar ----------
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "M")
check("M comeca no teclado, nave na plataforma",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lamp_left") == 2
      and sim.var("_enemy_no") == 0
      and sim.var("_phase_no") == 1)
y0 = sim.var("_player_y")
hold(sim, "I", 0.5); sim.run(0.2)
check("I sobe (empuxo)", sim.var("_player_y") < y0 - 4,
      "y %d->%d" % (y0, sim.var("_player_y")))
x0 = sim.var("_player_x")
hold(sim, "P", 0.4); sim.run(0.2)
check("P vai p/ direita", sim.var("_player_x") > x0 + 3,
      "x %d->%d" % (x0, sim.var("_player_x")))
fuel0 = sim.var("_bullet_no")
tap(sim, "M")
check("M freia gastando combustivel",
      sim.var("_bullet_no") < fuel0,
      "comb %d->%d" % (fuel0, sim.var("_bullet_no")))
x1 = sim.var("_player_x")
hold(sim, "O", 0.8); sim.run(0.2)
check("O vai p/ esquerda", sim.var("_player_x") < x1 - 2,
      "x %d->%d" % (x1, sim.var("_player_x")))
hold(sim, "I", 0.5)
vy0 = sim.var("_ball_dy")
hold(sim, "Q", 0.4); sim.run(0.1)
check("Q empurra p/ baixo", sim.var("_ball_dy") > vy0,
      "vy %d->%d" % (vy0, sim.var("_ball_dy")))
ok = fly_until(sim, lambda s: s.var("_quota_no") >= 1, 90)
check("bot coleta o satelite alto (+100)", ok
      and sim.var("_score") >= 100
      and sim.var("_hits_no") >= 1,
      "pts=%d sat=%d comb=%d" % (sim.var("_score"),
                                 sim.var("_quota_no"),
                                 sim.var("_bullet_no")))
hold(sim, "\n", 0.3); sim.run(0.6)
check("ENTER pausa", sim.var("_game_state") == 3)
hold(sim, "\n", 0.3); sim.run(0.6)
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- facil + comb extra: viagem completa ----------
tap(sim, "T")
tap(sim, "M")
check("facil com comb extra comeca (comb 600, sem meteoro)",
      sim.var("_skill_mode") == 0
      and sim.var("_bullet_no") == 600
      and sim.var("_enemy_no") == 0,
      "comb=%d met=%d" % (sim.var("_bullet_no"),
                          sim.var("_enemy_no")))
ok = fly_until(sim, lambda s: s.var("_level_no") >= 2, 300)
check("coletar os 2 e pousar certo sobe de nivel", ok
      and sim.var("_kills_no") >= 1
      and sim.var("_hits_no") >= 2
      and sim.var("_score") >= 550,
      "nivel=%d pousos=%d sat=%d pts=%d vidas=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_hits_no"), sim.var("_score"),
         sim.var("_lives")))

# ---------- fim de jogo: 3 pousos ruins ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = True
for life in (2, 1, 0):
    hold(sim, "I", 0.9)
    hold(sim, "Q", 1.4)
    sim.run(1.0)
    if sim.var("_lives") > life and sim.var("_game_state") != 5:
        ok = False
        break
check("tres pousos ruins encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo freia ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "9")
check("fogo comeca no joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
y0 = sim.var("_player_y")
hold(sim, "I", 0.5); sim.run(0.2)
check("joystick sobe", sim.var("_player_y") < y0 - 4,
      "y %d->%d" % (y0, sim.var("_player_y")))
x0 = sim.var("_player_x")
hold(sim, "1", 0.7); sim.run(0.2)
check("joystick direita move",
      sim.var("_player_x") > x0 + 3)
tap(sim, "9")
x1 = sim.var("_player_x")
hold(sim, "Y", 0.9); sim.run(0.2)
check("joystick esquerda move",
      sim.var("_player_x") < x1 - 2)
tap(sim, "9")
hold(sim, "I", 0.9)
vy0 = sim.var("_ball_dy")
hold(sim, "Q", 0.4); sim.run(0.1)
check("Q=baixo do joystick 1", sim.var("_ball_dy") > vy0,
      "vy %d->%d" % (vy0, sim.var("_ball_dy")))
fuel0 = sim.var("_bullet_no")
tap(sim, "9")
check("fogo do joystick freia",
      sim.var("_bullet_no") < fuel0,
      "comb %d->%d" % (fuel0, sim.var("_bullet_no")))
ok = fly_until(sim, lambda s: s.var("_quota_no") >= 1, 90,
               joy=True)
check("joystick coleta satelite", ok
      and sim.var("_score") >= 100,
      "pts=%d" % sim.var("_score"))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
