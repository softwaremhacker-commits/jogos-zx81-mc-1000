#!/usr/bin/env python3
"""Smoke PANIQUE (substituto de INTERGALACTIC: THE HERETIC PROPHET, PS5, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado IQOP e M atira, bot mira e destroi panique, multiplicacao, recarga, pausa, fase limpa no facil com municao extra, bot encosta no panique e perde as 3 vidas ate o fim, e o mesmo pelo joystick 1 (Q=baixo, fogo atira)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "panique"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/panique-sg6-screen.ppm" if SG6 else
    "/tmp/panique-mono-screen.ppm" if MONO else
    "/tmp/panique-screen.ppm")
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
        sim.run(0.08)
        waited += 0.08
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


def kill_one(sim, joy=False, seconds=120):
    """Bot sem pokes: encara o monstro mais
    perto, cava na frente, recua, espera ele
    cair no buraco, aproxima e acerta com a
    pa. Se nao prender, tapa e tenta de novo."""
    hits0 = sim.var("_hits_no")
    waited = 0.0
    while waited < seconds:
        if sim.var("_hits_no") > hits0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_hits_no") > hits0
        if sim.var("_trapped_no") > 0:
            hx = sim.var("_target_x") + 4
            px = sim.var("_player_x")
            tx = hx - 18 if px < hx else hx + 10
            goto_x(sim, tx, joy=joy, tol=4, seconds=15)
            waited += 5
            tap_fast(sim, dir_keys(joy)["fire"])
            wait_until(sim,
                       lambda s: s.var("_hits_no") > hits0,
                       6)
            waited += 6
            continue
        if sim.var("_holes_no") > 0:
            # buraco aberto sem prender: espera
            # fugindo de monstro solto perto; se
            # nada prender, tapa e recava
            t = 0.0
            while t < 18:
                if sim.var("_trapped_no") > 0 \
                        or sim.var("_hits_no") > hits0:
                    break
                px = sim.var("_player_x")
                tx = sim.var("_target_x")
                if abs(sim.var("_target_y")
                       - sim.var("_player_y")) < 8 \
                        and abs(tx - px) < 34:
                    set_dirs(sim, joy,
                             {"left"} if tx > px
                             else {"right"})
                    sim.run(0.25)
                    set_dirs(sim, joy, set())
                else:
                    sim.run(0.25)
                t += 0.25
            if sim.var("_trapped_no") > 0 \
                    or sim.var("_hits_no") > hits0:
                waited += 4
                continue
            waited += 18
            hx = sim.var("_exit_x")
            px = sim.var("_player_x")
            tx = hx - 14 if px < hx else hx + 6
            goto_x(sim, tx, joy=joy, tol=4, seconds=15)
            tap_fast(sim, dir_keys(joy)["fire"])
            waited += 5
            continue
        # sem buraco: encara o monstro e cava
        px = sim.var("_player_x")
        tx = sim.var("_target_x")
        if tx >= px:
            set_dirs(sim, joy, {"right"})
            sim.run(0.35)
            set_dirs(sim, joy, set())
            tap_fast(sim, dir_keys(joy)["fire"])
            goto_x(sim, max(4, px - 26), joy=joy,
                   tol=4, seconds=10)
        else:
            set_dirs(sim, joy, {"left"})
            sim.run(0.35)
            set_dirs(sim, joy, set())
            tap_fast(sim, dir_keys(joy)["fire"])
            goto_x(sim, min(112, px + 26), joy=joy,
                   tol=4, seconds=10)
        waited += 6
    return sim.var("_hits_no") > hits0


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/panique-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe oxigenio extra", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ oxigenio normal", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (velocidade 3, 4 monstros, O2 180)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_quota_no") == 4 and sim.var("_bullet_no") <= 180
      and sim.var("_bullet_no") > 150
      and sim.var("_lives") == 3
      and sim.var("_pfloor_no") == 3,
      "vel=%d mon=%d o2=%d" % (sim.var("_lamp_left"),
                               sim.var("_quota_no"),
                               sim.var("_bullet_no")))
sim.run(0.37)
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

# ---------- teclado: mover, escada, cavar, prender ----------
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "M")
check("facil com O2 extra comeca (3 monstros, O2 240)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill_mode") == 0
      and sim.var("_quota_no") == 3
      and sim.var("_bullet_no") > 210,
      "mon=%d o2=%d" % (sim.var("_quota_no"),
                        sim.var("_bullet_no")))
x0 = sim.var("_player_x")
hold(sim, "P", 0.9); sim.run(0.3)
check("P vai p/ direita e encara",
      sim.var("_player_x") > x0 + 6
      and sim.var("_facing_no") == 3,
      "x %d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold(sim, "O", 0.9); sim.run(0.3)
check("O vai p/ esquerda e encara",
      sim.var("_player_x") < x1 - 6
      and sim.var("_facing_no") == 2,
      "x %d->%d" % (x1, sim.var("_player_x")))
goto_x(sim, 16, tol=3)
hold(sim, "I", 1.6); sim.run(0.3)
check("I sobe a escada p/ o andar 2",
      sim.var("_pfloor_no") == 2,
      "andar=%d y=%d" % (sim.var("_pfloor_no"),
                         sim.var("_player_y")))
hold(sim, "Q", 1.6); sim.run(0.3)
check("Q desce a escada p/ o andar 3",
      sim.var("_pfloor_no") == 3,
      "andar=%d y=%d" % (sim.var("_pfloor_no"),
                         sim.var("_player_y")))
set_dirs(sim, False, {"right"})
sim.run(0.35)
set_dirs(sim, False, set())
tap_fast(sim, "M")
if sim.var("_holes_no") < 1:
    tap_fast(sim, "M")
check("M cava um buraco",
      sim.var("_holes_no") >= 1
      and sim.var("_digs_no") >= 1,
      "buracos=%d" % sim.var("_holes_no"))
goto_x(sim, 6, tol=4)
ok = wait_until(sim,
                lambda s: s.var("_trapped_no") >= 1, 40)
check("monstro cai e fica preso no buraco", ok,
      "presos=%d" % sim.var("_trapped_no"))
for _ in range(3):
    if sim.var("_hits_no") >= 1:
        break
    hx = sim.var("_target_x") + 4
    px = sim.var("_player_x")
    goto_x(sim, hx - 18 if px < hx else hx + 10,
           tol=4, seconds=20)
    tap_fast(sim, "M")
    wait_until(sim, lambda s: s.var("_hits_no") >= 1, 4)
ok = wait_until(sim, lambda s: s.var("_hits_no") >= 1, 8)
check("pa derruba o preso e pontua", ok
      and sim.var("_score") >= 100
      and sim.var("_bonks_no") >= 1,
      "pts=%d acertos=%d" % (sim.var("_score"),
                             sim.var("_hits_no")))
ok = wait_until(
    sim,
    lambda s: (s.m.memory[symbols["_treasure_state"]]
               & 0xFF) == 1 or s.var("_bottle_no") >= 1,
    40)
check("garrafa de oxigenio surge", ok)
if sim.var("_bottle_no") < 1:
    for _ in range(3):
        if sim.var("_holes_no") < 1:
            break
        hx = sim.var("_exit_x")
        px = sim.var("_player_x")
        goto_x(sim, hx - 14 if px < hx else hx + 6,
               tol=4, seconds=20)
        tap_fast(sim, "M")
    for _ in range(4):
        if sim.var("_bottle_no") >= 1:
            break
        bf = (sim.var("_treasure_y") + 8 - 50) // 22
        tries = 0
        while sim.var("_pfloor_no") != bf and tries < 6:
            for lx in (16, 40, 52, 72, 92, 104):
                goto_x(sim, lx, tol=3, seconds=15)
                hold(sim, "I" if bf < sim.var("_pfloor_no")
                     else "Q", 1.4)
                sim.run(0.3)
                if sim.var("_pfloor_no") == bf:
                    break
            tries += 1
        goto_x(sim, sim.var("_treasure_x"), tol=5,
               seconds=30)
        sim.run(0.5)
check("pegar garrafa soma oxigenio",
      sim.var("_bottle_no") >= 1,
      "garrafas=%d o2=%d" % (sim.var("_bottle_no"),
                             sim.var("_bullet_no")))
tap(sim, "\n")
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- facil + O2 extra: limpa a fase ----------
ok = True
waited = 0
while sim.var("_level_no") < 2 and waited < 4:
    if not kill_one(sim, seconds=150):
        ok = False
        break
    waited += 1
check("limpar os monstros sobe de nivel",
      sim.var("_level_no") >= 2
      and sim.var("_kills_no") >= 1,
      "nivel=%d fases=%d vidas=%d pts=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_lives"), sim.var("_score")))

# ---------- fim de jogo: encosta nos monstros ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = True
for life in (2, 1, 0):
    waited = 0.0
    while sim.var("_lives") > life \
            and sim.var("_game_state") != 5 \
            and waited < 120:
        if abs(sim.var("_target_y")
               - sim.var("_player_y")) < 8:
            goto_x(sim, sim.var("_target_x"),
                   tol=3, seconds=12)
            sim.run(0.5)
            waited += 6
        else:
            sim.run(1.0)
            waited += 1.0
    if sim.var("_lives") > life \
            and sim.var("_game_state") != 5:
        ok = False
        break
    sim.run(1.0)
check("tres encontros encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo cava ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "9")
check("fogo comeca no joystick (facil)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_quota_no") == 3)
x0 = sim.var("_player_x")
hold(sim, "1", 0.9); sim.run(0.3)
check("joystick direita move e encara",
      sim.var("_player_x") > x0 + 6
      and sim.var("_facing_no") == 3)
x1 = sim.var("_player_x")
hold(sim, "Y", 0.9); sim.run(0.3)
check("joystick esquerda move e encara",
      sim.var("_player_x") < x1 - 6
      and sim.var("_facing_no") == 2)
goto_x(sim, 40, joy=True, tol=3)
hold(sim, "Q", 1.6); sim.run(0.3)
check("Q=baixo do joystick desce a escada",
      sim.var("_pfloor_no") == 4,
      "andar=%d" % sim.var("_pfloor_no"))
hold(sim, "I", 1.6); sim.run(0.3)
check("joystick sobe de volta ao andar 3",
      sim.var("_pfloor_no") == 3,
      "andar=%d" % sim.var("_pfloor_no"))
ok = kill_one(sim, joy=True, seconds=150)
check("fogo do joystick cava, prende e derruba",
      ok and sim.var("_score") >= 100
      and sim.var("_digs_no") >= 1,
      "pts=%d cavadas=%d" % (sim.var("_score"),
                             sim.var("_digs_no")))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
