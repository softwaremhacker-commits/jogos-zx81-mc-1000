"""Smoke test do BRICK-STOP ZX81 (troca declarada: Robocop sem edicao ZX81 confirmada -- Ocean 1988 ZX Spectrum; Brick-Stop da CDS Microsystems, ZX81 16K 1982, confirmado em descricoes publicas: parar com a raquete os tijolos que caem do ceu): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D habilidade 1-5, comeco teclado, mover nos 4 sentidos, salto com fogo, tijolos nascem e sao parados pontuando, tijolo no chao custa vida, bomba apanhada custa vida e evitada pontua, nivel seguinte, pausa, fim de jogo, X e joystick (mover e saltar)."""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "brick-stop"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/brick-stop-sg6-screen.ppm" if SG6 else
    "/tmp/brick-stop-mono-screen.ppm" if MONO else
    "/tmp/brick-stop-screen.ppm")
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
for name in ("_game_state", "_score", "_skill",
             "_start_skill", "_lives", "_level",
             "_caught", "_missed", "_deaths",
             "_bombs_caught", "_bombs_dodged",
             "_gold_caught", "_spawned",
             "_player_x", "_player_y",
             "_bricks_active", "_goal",
             "_paused", "_frame_no", "_invuln",
             "_control_joystick_mode",
             "_brick_x", "_brick_y", "_brick_vy",
             "_brick_type", "_brick_on",
             "_caught_level", "_spawn_timer",
             "_jump_timer", "_jump_cd",
             "_ticks", "__BSS_END_head"):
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
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4                    # preto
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
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def keys_on(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def keys_off(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] &= ~mask


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def hold_until(sim, ch, cond, tries=40):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.16 if SG6 else 0.14)
    return cond()


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def place_brick(sim, x, y, btype):
    """Um unico tijolo controlado; os outros somem."""
    for i in range(6):
        poke_arr(sim, "_brick_on", i, 0)
    poke_arr(sim, "_brick_on", 0, 1)
    poke_arr(sim, "_brick_x", 0, x)
    poke_arr(sim, "_brick_y", 0, y << 4)
    poke_arr(sim, "_brick_vy", 0, 16)
    poke_arr(sim, "_brick_type", 0, btype)
    sim.poke("_bricks_active", 1)
    sim.poke("_spawn_timer", 9999)


def run_until(sim, cond, tries=60):
    for _ in range(tries):
        if cond():
            return True
        sim.run(0.25)
    return cond()


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo habilidade 1",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe habilidade p/ 2", sim.var("_start_skill") == 2)
for _ in range(4):
    tap(sim, "D")
check("D gira 1-5 de volta ao 1",
      sim.var("_start_skill") == 1)
tap(sim, "M")
check("teclado comeca com raquete e 5 vidas",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 5
      and sim.var("_level") == 1
      and sim.var("_goal") == 12,
      "vidas=%d nivel=%d meta=%d" % (
          sim.var("_lives"), sim.var("_level"),
          sim.var("_goal")))
# mover nos quatro sentidos (teclado 5 8 7 6)
hold_until(sim, "8", lambda: sim.var("_player_x") > 92)
check("8 move p/ direita", sim.var("_player_x") > 92,
      "x=%d" % sim.var("_player_x"))
hold_until(sim, "5", lambda: sim.var("_player_x") < 40)
check("5 move p/ esquerda", sim.var("_player_x") < 40,
      "x=%d" % sim.var("_player_x"))
sim.poke("_player_x", 64)
keys_on(sim, "7"); sim.run(0.8)
y_up = sim.var("_player_y")
keys_off(sim, "7"); sim.run(0.8)
check("7 levanta a raquete", y_up < 165, "y=%d" % y_up)
keys_on(sim, "6"); sim.run(0.8)
y_down = sim.var("_player_y")
keys_off(sim, "6"); sim.run(0.8)
check("6 abaixa a raquete", y_down > 168, "y=%d" % y_down)
# salto com M (fogo do teclado)
sim.run(1.0)
keys_on(sim, "M")
y_jump = 999
for _ in range(40):
    sim.run(0.05)
    y_jump = min(y_jump, sim.var("_player_y"))
keys_off(sim, "M"); sim.run(1.2)
check("M salta a raquete", y_jump < 162,
      "y=%d jt=%d cd=%d" % (y_jump, sim.var("_jump_timer"),
                            sim.var("_jump_cd")))
# tijolos nascem do ceu
run_until(sim, lambda: sim.var("_spawned") > 0)
check("tijolos nascem e caem", sim.var("_spawned") > 0,
      "nascidos=%d ativos=%d" % (sim.var("_spawned"),
                                 sim.var("_bricks_active")))
# parar um tijolo com a raquete pontua
sim.poke("_player_x", 64); sim.poke("_player_y", 172)
sim.poke("_invuln", 9999)
c0 = sim.var("_caught"); s0 = sim.var("_score")
place_brick(sim, 64, 164, 0)
run_until(sim, lambda: sim.var("_caught") > c0)
check("raquete para o tijolo e pontua",
      sim.var("_caught") == c0 + 1
      and sim.var("_score") == s0 + 10,
      "parados=%d pts=%d" % (sim.var("_caught"),
                             sim.var("_score")))
# tijolo dourado vale cinco
s0 = sim.var("_score")
place_brick(sim, 64, 164, 1)
run_until(sim, lambda: sim.var("_gold_caught") > 0)
check("tijolo dourado vale 50",
      sim.var("_gold_caught") == 1
      and sim.var("_score") == s0 + 50,
      "ouro=%d pts=%d" % (sim.var("_gold_caught"),
                          sim.var("_score")))
# tijolo no chao custa vida
sim.poke("_invuln", 0)
v0 = sim.var("_lives"); m0 = sim.var("_missed")
place_brick(sim, 14, 176, 0)
run_until(sim, lambda: sim.var("_missed") > m0)
check("tijolo no chao custa vida",
      sim.var("_missed") == m0 + 1
      and sim.var("_lives") == v0 - 1
      and sim.var("_game_state") == 2,
      "chao=%d vidas=%d" % (sim.var("_missed"),
                            sim.var("_lives")))
sim.run(1.5)
# bomba apanhada custa vida
sim.poke("_player_x", 64); sim.poke("_player_y", 172)
v0 = sim.var("_lives")
place_brick(sim, 64, 164, 2)
run_until(sim, lambda: sim.var("_bombs_caught") > 0)
check("bomba apanhada custa vida",
      sim.var("_bombs_caught") == 1
      and sim.var("_lives") == v0 - 1,
      "bombas=%d vidas=%d" % (sim.var("_bombs_caught"),
                              sim.var("_lives")))
sim.run(1.5)
# bomba deixada cair e segura e pontua pouco
v0 = sim.var("_lives"); s0 = sim.var("_score")
place_brick(sim, 14, 176, 2)
run_until(sim, lambda: sim.var("_bombs_dodged") > 0)
check("bomba evitada pontua sem custar vida",
      sim.var("_bombs_dodged") == 1
      and sim.var("_lives") == v0
      and sim.var("_score") == s0 + 5,
      "evitadas=%d vidas=%d pts=%d" % (
          sim.var("_bombs_dodged"), sim.var("_lives"),
          sim.var("_score")))
# cumprir a meta sobe de nivel
sim.poke("_player_x", 64); sim.poke("_player_y", 172)
sim.poke("_caught_level", sim.var("_goal") - 1)
lv0 = sim.var("_level")
place_brick(sim, 64, 164, 0)
run_until(sim, lambda: sim.var("_level") > lv0
          and sim.var("_goal") == 10 + sim.var("_level") * 2)
check("meta cumprida sobe de nivel",
      sim.var("_level") == lv0 + 1
      and sim.var("_goal") == 10 + sim.var("_level") * 2,
      "nivel=%d meta=%d" % (sim.var("_level"),
                            sim.var("_goal")))
sim.run(1.5)
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima vida, tijolo no chao
sim.poke("_lives", 1)
sim.poke("_invuln", 0)
sim.poke("_player_x", 64)
place_brick(sim, 14, 176, 0)
run_until(sim, lambda: sim.var("_game_state") == 3)
check("ultima vida encerra o jogo",
      sim.var("_game_state") == 3,
      "state=%d mortes=%d" % (sim.var("_game_state"),
                              sim.var("_deaths")))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, move nos 4 sentidos e salta com fogo
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
hold_until(sim2, "1", lambda: sim2.var("_player_x") > 92)
check("joystick direita move", sim2.var("_player_x") > 92,
      "x=%d" % sim2.var("_player_x"))
hold_until(sim2, "Y", lambda: sim2.var("_player_x") < 40)
check("joystick esquerda move", sim2.var("_player_x") < 40,
      "x=%d" % sim2.var("_player_x"))
sim2.poke("_player_x", 64)
keys_on(sim2, "I"); sim2.run(0.8)
y_up = sim2.var("_player_y")
keys_off(sim2, "I"); sim2.run(0.8)
check("joystick cima levanta", y_up < 165, "y=%d" % y_up)
keys_on(sim2, "Q"); sim2.run(0.8)
y_down = sim2.var("_player_y")
keys_off(sim2, "Q"); sim2.run(0.8)
check("joystick baixo (Q) abaixa", y_down > 168,
      "y=%d" % y_down)
sim2.run(1.0)
keys_on(sim2, "9")
y_jump = 999
for _ in range(40):
    sim2.run(0.05)
    y_jump = min(y_jump, sim2.var("_player_y"))
keys_off(sim2, "9"); sim2.run(1.2)
check("fogo do joystick salta", y_jump < 162,
      "y=%d" % y_jump)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural com tijolos caindo
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
hold(sim3, "8", 0.4)
sim3.run(2.2)
check("partida natural com tijolos caindo",
      sim3.var("_game_state") == 2
      and sim3.var("_spawned") > 0,
      "state=%d nivel=%d x=%d nascidos=%d ativos=%d "
      "parados=%d chao=%d" % (
          sim3.var("_game_state"), sim3.var("_level"),
          sim3.var("_player_x"), sim3.var("_spawned"),
          sim3.var("_bricks_active"), sim3.var("_caught"),
          sim3.var("_missed")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
