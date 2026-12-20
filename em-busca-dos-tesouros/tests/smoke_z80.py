#!/usr/bin/env python3
"""Smoke EM BUSCA DOS TESOUROS (substituto declarado: ASSASSIN'S CREED HEXE e GOLD RUSH sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado OP corre e I pula, bot coleta tesouro, troca de tela, pausa, busca completa no facil com vidas extra, tres mortes ate o fim e o mesmo pelo joystick 1 (Q=baixo, fogo pula)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "em-busca-dos-tesouros"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/em-busca-dos-tesouros-sg6-screen.ppm" if SG6 else
    "/tmp/em-busca-dos-tesouros-mono-screen.ppm" if MONO else
    "/tmp/em-busca-dos-tesouros-screen.ppm")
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
             "_treasure_y", "_treasure_state", "_screen_no",
             "_treasure_got", "_on_ground_no", "_vy_no",
             "_facing_no", "_guard_x", "_guard_y",
             "_guard_state", "__BSS_END_head"):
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
    # tap longo: redesenho completo de tela pode
    # passar de 0,45s de simulacao sem poll
    hold(sim, ch, 0.9)
    sim.run(1.4)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def var_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def byte_at(sim, name, idx):
    return sim.m.memory[symbols[name] + idx] & 0xFF


def dir_keys(joy):
    return {"left": "Y" if joy else "O",
            "right": "1" if joy else "P",
            "jump": "9" if joy else "I",
            "down": "Q"}


def set_dirs(sim, joy, want):
    k = dir_keys(joy)
    for name, ch in k.items():
        set_key(sim, ch, name in want)


def bot_traverse(sim, cond, seconds, joy=False):
    """Bot sem pokes: corre p/ direita pulando
    fosso e inimigo de chao; se passar do
    tesouro da tela, volta p/ esquerda."""
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            set_dirs(sim, joy, set())
            return True
        if sim.var("_game_state") != 2:
            set_dirs(sim, joy, set())
            return cond(sim)
        px = sim.var("_player_x")
        on_ground = sim.var("_on_ground_no") == 1
        direction = "right"
        if byte_at(sim, "_treasure_state", 0) == 1:
            tx = var_at(sim, "_treasure_x", 0)
            if px > tx + 6:
                direction = "left"
        need_jump = False
        if on_ground:
            pitx = sim.var("_exit_x")
            pitw = sim.var("_exit_y")
            if pitw > 0:
                if direction == "right" and -4 <= pitx - (px + 8) <= 6:
                    need_jump = True
                if direction == "left" and -4 <= px - (pitx + pitw) <= 6:
                    need_jump = True
            for i in range(3):
                if not byte_at(sim, "_guard_state", i):
                    continue
                gx = var_at(sim, "_guard_x", i)
                gy = var_at(sim, "_guard_y", i)
                if gy <= 110:
                    continue
                if direction == "right" and -2 <= gx - (px + 8) <= 14:
                    need_jump = True
                if direction == "left" and -2 <= px - (gx + 10) <= 14:
                    need_jump = True
        want = {direction}
        if need_jump:
            want.add("jump")
        set_dirs(sim, joy, want)
        sim.run(0.05)
        waited += 0.05
        if need_jump:
            set_dirs(sim, joy, {direction})
    set_dirs(sim, joy, set())
    return cond(sim)


def bot_suicide(sim, cond, seconds):
    """Bot sem pokes: procura o inimigo de chao
    e espera encostar, ate perder a vida."""
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            set_dirs(sim, False, set())
            return True
        if sim.var("_game_state") != 2:
            set_dirs(sim, False, set())
            return cond(sim)
        px = sim.var("_player_x")
        gx = var_at(sim, "_guard_x", 0)
        if gx < px - 14:
            set_dirs(sim, False, {"left"})
        elif gx > px + 14:
            set_dirs(sim, False, {"right"})
        else:
            set_dirs(sim, False, set())
        sim.run(0.1)
        waited += 0.1
    set_dirs(sim, False, set())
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
save_images(sim, "/tmp/tesouros-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe vidas extra", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ vidas normal", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (velocidade 3, tela 1, 3 vidas, tempo 120)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_screen_no") == 0 and sim.var("_lives") == 3
      and sim.var("_quota_no") == 8
      and 115 <= sim.var("_time_left") <= 120
      and sim.var("_enemy_no") == 2,
      "vel=%d tela=%d tempo=%d inim=%d"
      % (sim.var("_lamp_left"), sim.var("_screen_no"),
         sim.var("_time_left"), sim.var("_enemy_no")))
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 50 and cols[1] > 10 and cols[3] > 5, str(cols))
else:
    check("CG6 colorida", cols[0] > 200 and cols[1] > 50
          and cols[2] > 2000 and cols[3] > 20, str(cols))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: correr, pular, tesouro, tela ----------
tap(sim, "M")
check("M comeca no teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lamp_left") == 2
      and sim.var("_screen_no") == 0)
t0 = sim.var("_time_left")
sim.run(2.2)
check("tempo corre", sim.var("_time_left") < t0,
      "tempo %d->%d" % (t0, sim.var("_time_left")))
x0 = sim.var("_player_x")
hold(sim, "P", 0.4); sim.run(0.3)
check("P corre p/ direita e encara",
      sim.var("_player_x") > x0 + 2
      and sim.var("_facing_no") == 3,
      "x %d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold(sim, "O", 0.25); sim.run(0.3)
check("O corre p/ esquerda e encara",
      sim.var("_player_x") < x1 - 2
      and sim.var("_facing_no") == 2,
      "x %d->%d" % (x1, sim.var("_player_x")))
hold(sim, "I", 0.25)
check("I pula", sim.var("_shots_no") >= 1
      and sim.var("_player_y") < 112,
      "y=%d pulos=%d" % (sim.var("_player_y"),
                         sim.var("_shots_no")))
sim.run(1.5)
check("pousa apos o pulo", sim.var("_on_ground_no") == 1)
ok = bot_traverse(sim, lambda s: s.var("_treasure_got") >= 1, 60)
sim.run(1.0)
check("bot coleta o primeiro tesouro", ok
      and sim.var("_score") >= 200
      and sim.var("_quota_no") == 7,
      "pts=%d tes=%d tela=%d" % (sim.var("_score"),
                                 sim.var("_treasure_got"),
                                 sim.var("_screen_no")))
ok = bot_traverse(sim, lambda s: s.var("_screen_no") >= 1, 60)
sim.run(2.0)
check("bot troca de tela p/ direita", ok,
      "tela=%d" % sim.var("_screen_no"))
check("gema de bonus na tela impar",
      byte_at(sim, "_treasure_state", 0) == 2,
      "estado=%d tela=%d x=%d"
      % (byte_at(sim, "_treasure_state", 0),
         sim.var("_screen_no"), sim.var("_player_x")))
tap(sim, "\n")
check("ENTER pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- facil + vidas extra: busca completa ----------
tap(sim, "T")
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "M")
check("facil com vidas extra comeca (5 vidas, 1 inimigo, tempo 150)",
      sim.var("_skill_mode") == 0
      and sim.var("_lives") == 5
      and sim.var("_enemy_no") == 1
      and 145 <= sim.var("_time_left") <= 150,
      "vidas=%d inim=%d tempo=%d"
      % (sim.var("_lives"), sim.var("_enemy_no"),
         sim.var("_time_left")))
ok = bot_traverse(sim, lambda s: s.var("_level_no") >= 2, 300)
check("coletar 8 tesouros abre nova busca", ok
      and sim.var("_kills_no") >= 1
      and sim.var("_lives") >= 1
      and sim.var("_score") >= 1600,
      "nivel=%d buscas=%d vidas=%d pts=%d mortes=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_lives"), sim.var("_score"),
         sim.var("_deaths")))

# ---------- fim de jogo: encosta no inimigo 3 vezes ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = True
for life in (2, 1, 0):
    if not bot_suicide(sim,
                       lambda s: s.var("_lives") <= life
                       or s.var("_game_state") == 5, 120):
        ok = False
        break
    sim.run(1.0)
check("tres mortes encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo pula ----------
sim = Sim()
sim.run(2.0)
tap(sim, "9")
check("fogo comeca no joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
x0 = sim.var("_player_x")
hold(sim, "1", 0.4); sim.run(0.3)
check("joystick direita corre e encara",
      sim.var("_player_x") > x0 + 6
      and sim.var("_facing_no") == 3)
x1 = sim.var("_player_x")
hold(sim, "Y", 0.25); sim.run(0.3)
check("joystick esquerda corre e encara",
      sim.var("_player_x") < x1 - 2
      and sim.var("_facing_no") == 2,
      "x %d->%d tela=%d" % (x1, sim.var("_player_x"),
                            sim.var("_screen_no")))
hold(sim, "9", 0.25)
check("fogo do joystick pula", sim.var("_shots_no") >= 1
      and sim.var("_player_y") < 112,
      "y=%d pulos=%d" % (sim.var("_player_y"),
                         sim.var("_shots_no")))
max_vy = -99
for _ in range(12):
    hold(sim, "Q", 0.05)
    if sim.var("_vy_no") > max_vy:
        max_vy = sim.var("_vy_no")
    if max_vy >= 3:
        break
check("Q=baixo do joystick cai rapido",
      max_vy >= 3,
      "vy_max=%d" % max_vy)
sim.run(1.5)
ok = bot_traverse(sim, lambda s: s.var("_treasure_got") >= 1, 60,
                  joy=True)
check("joystick coleta tesouro", ok
      and sim.var("_score") >= 200,
      "pts=%d tes=%d" % (sim.var("_score"),
                         sim.var("_treasure_got")))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
