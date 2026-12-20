#!/usr/bin/env python3
"""Smoke test do ROBOTS (substituto declarado de Robot): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, dificuldades, ajuda, inicio teclado, movimento e bloqueio, espera, robo na parede X, colisao vira sucata, sucata mata, teleporte aleatorio e seguro, captura perde vida, arena limpa sobe nivel, pausa, X abandona, fim de jogo e joystick (fogo comeca/espera, direcoes com Q descendo, fogo+direcao teleporta, ENTER pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "robots"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/robots-sg6-screen.ppm" if SG6 else
    "/tmp/robots-mono-screen.ppm" if MONO else
    "/tmp/robots-screen.ppm")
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
for name in ("_game_state", "_difficulty", "_level",
             "_score", "_hi_score", "_lives", "_robots_left",
             "_teleports", "_moves", "_kills", "_ending",
             "_paused", "_frame_no", "_player_x", "_player_y",
             "_grid", "_robot_x", "_robot_y", "_robot_alive",
             "_control_joystick_mode",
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
    sim.run(1.6)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def clear_arena(sim, px=8, py=5):
    for i in range(16 * 11):
        sim.poke_idx("_grid", i, 0)
    for i in range(14):
        sim.poke_idx("_robot_alive", i, 0)
    sim.poke("_player_x", px)
    sim.poke("_player_y", py)
    sim.poke("_robots_left", 0)


def put_robot(sim, i, x, y):
    addr = symbols["_robot_x"] + i * 2
    sim.m.memory[addr] = x & 0xFF
    sim.m.memory[addr + 1] = 0
    addr = symbols["_robot_y"] + i * 2
    sim.m.memory[addr] = y & 0xFF
    sim.m.memory[addr + 1] = 0
    sim.poke_idx("_robot_alive", i, 1)


def robot_pos(sim, i):
    ax = symbols["_robot_x"] + i * 2
    ay = symbols["_robot_y"] + i * 2
    return (sim.m.memory[ax], sim.m.memory[ay])


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("F"); sim.run(1.0)
check("F escolhe facil", sim.var("_difficulty") == 0)
sim.press("D"); sim.run(1.0)
check("D escolhe dificil", sim.var("_difficulty") == 2)
sim.press("N"); sim.run(1.0)
check("N escolhe normal", sim.var("_difficulty") == 1)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca: nivel 1, 3 vidas, 8 robos, 3 teleportes",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_robots_left") == 8
      and sim.var("_teleports") == 3
      and sim.var("_player_x") == 8
      and sim.var("_player_y") == 5,
      "robos=%d vidas=%d" % (sim.var("_robots_left"),
                             sim.var("_lives")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
clear_arena(sim)
put_robot(sim, 0, 0, 0)
sim.poke("_robots_left", 1)
moves0 = sim.var("_moves")
hold(sim, "8", 0.35)
check("8 move para a direita e robo persegue",
      sim.var("_player_x") == 9
      and robot_pos(sim, 0)[0] == 1
      and sim.var("_moves") == moves0 + 1,
      "jogador=%d robo=%s" % (sim.var("_player_x"),
                              robot_pos(sim, 0)))
hold(sim, "5", 0.35)
check("5 move para a esquerda", sim.var("_player_x") == 8, "x=%d y=%d moves=%d" % (sim.var("_player_x"),sim.var("_player_y"),sim.var("_moves")))
hold(sim, "7", 0.35)
check("7 move para cima", sim.var("_player_y") == 4)
hold(sim, "6", 0.35)
check("6 move para baixo", sim.var("_player_y") == 5)
clear_arena(sim)
put_robot(sim, 0, 0, 0)
sim.poke("_robots_left", 1)
sim.poke_idx("_grid", 5 * 16 + 9, 1)
moves0 = sim.var("_moves")
hold(sim, "8", 0.4)
check("parede bloqueia sem gastar turno",
      sim.var("_player_x") == 8
      and sim.var("_moves") == moves0)
hold(sim, "M", 0.3)
check("M espera um turno",
      sim.var("_moves") == moves0 + 1
      and robot_pos(sim, 0) == (1, 1),
      "robo=%s" % (robot_pos(sim, 0),))
clear_arena(sim)
sim.poke_idx("_grid", 5 * 16 + 6, 1)
put_robot(sim, 0, 5, 5)
put_robot(sim, 1, 0, 0)
sim.poke("_robots_left", 2)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
hold(sim, "M", 0.3)
check("robo na parede X e destruido",
      sim.var_idx("_robot_alive", 0) == 0
      and sim.var("_robots_left") == 1
      and sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 10,
      "alive=%d left=%d kills=%d score=%d player=%d,%d robo=%s" % (sim.var_idx("_robot_alive",0),sim.var("_robots_left"),sim.var("_kills"),sim.var("_score"),sim.var("_player_x"),sim.var("_player_y"),robot_pos(sim,0)))
clear_arena(sim)
put_robot(sim, 0, 6, 4)
put_robot(sim, 1, 6, 6)
put_robot(sim, 2, 0, 0)
sim.poke("_robots_left", 3)
hold(sim, "M", 0.3)
check("colisao de robos vira sucata",
      sim.var_idx("_robot_alive", 0) == 0
      and sim.var_idx("_robot_alive", 1) == 0
      and sim.var_idx("_grid", 5 * 16 + 7) == 2
      and sim.var("_robots_left") == 1,
      "sucata=%d" % sim.var_idx("_grid", 5 * 16 + 7))
clear_arena(sim)
sim.poke_idx("_grid", 5 * 16 + 6, 2)
put_robot(sim, 0, 5, 5)
put_robot(sim, 1, 0, 0)
sim.poke("_robots_left", 2)
hold(sim, "M", 0.3)
check("sucata destroi robo",
      sim.var_idx("_robot_alive", 0) == 0
      and sim.var("_robots_left") == 1)
clear_arena(sim)
put_robot(sim, 0, 0, 0)
sim.poke("_robots_left", 1)
sim.press("T"); sim.run(1.0)
check("T teleporta (aleatorio)",
      sim.var("_game_state") == 2
      and (sim.var("_player_x"), sim.var("_player_y")) != (8, 5),
      "jogador=%d,%d" % (sim.var("_player_x"),
                         sim.var("_player_y")))
clear_arena(sim)
put_robot(sim, 0, 0, 0)
sim.poke("_robots_left", 1)
sim.poke("_teleports", 2)
sim.press("S"); sim.run(1.0)
check("S teleporte seguro gasta um",
      sim.var("_teleports") == 1
      and sim.var("_game_state") == 2
      and sim.var("_lives") == 3)
sim.poke("_teleports", 0)
px0, py0 = sim.var("_player_x"), sim.var("_player_y")
moves0 = sim.var("_moves")
sim.press("S"); sim.run(1.0)
check("sem teleporte seguro nao usa",
      sim.var("_teleports") == 0
      and (sim.var("_player_x"), sim.var("_player_y")) == (px0, py0)
      and sim.var("_moves") == moves0)
clear_arena(sim)
put_robot(sim, 0, 7, 5)
put_robot(sim, 1, 0, 0)
sim.poke("_robots_left", 2)
lives0 = sim.var("_lives")
hold(sim, "M", 0.5)
check("robo pega: perde vida e renasce",
      sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 2
      and sim.var("_player_x") == 8
      and sim.var("_player_y") == 5)
sim.run(3.0)
clear_arena(sim)
sim.poke_idx("_grid", 5 * 16 + 6, 1)
put_robot(sim, 0, 5, 5)
sim.poke("_robots_left", 1)
level0 = sim.var("_level")
hold(sim, "M", 0.5)
check("arena limpa anuncia proximo nivel",
      sim.var("_game_state") == 4
      and sim.var("_robots_left") == 0,
      "state=%d left=%d alive=%d player=%d,%d robo=%s moves=%d" % (sim.var("_game_state"),sim.var("_robots_left"),sim.var_idx("_robot_alive",0),sim.var("_player_x"),sim.var("_player_y"),robot_pos(sim,0),sim.var("_moves")))
sim.run(5.0); wait_game(sim)
check("proximo nivel com mais robos",
      sim.var("_game_state") == 2
      and sim.var("_level") == level0 + 1
      and sim.var("_robots_left") == 10
      and sim.var("_teleports") == 3,
      "nivel=%d robos=%d" % (sim.var("_level"),
                             sim.var("_robots_left")))
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
clear_arena(sim)
put_robot(sim, 0, 7, 5)
sim.poke("_robots_left", 1)
sim.poke("_lives", 1)
hold(sim, "M", 0.8)
check("ultima vida: fim de jogo",
      sim.var("_game_state") == 3
      and sim.var("_lives") == 0)
sim.run(1.5)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0, "state=%d" % sim.var("_game_state"))
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.press("X"); sim.run(1.0)
check("X abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_robots_left") == 8)
clear_arena(sim2)
put_robot(sim2, 0, 0, 0)
sim2.poke("_robots_left", 1)
hold(sim2, "Y", 0.35)
check("joystick esquerda", sim2.var("_player_x") == 7)
hold(sim2, "1", 0.35)
check("joystick direita", sim2.var("_player_x") == 8)
hold(sim2, "I", 0.35)
check("joystick sobe", sim2.var("_player_y") == 4)
hold(sim2, "Q", 0.35)
check("joystick desce (Q)", sim2.var("_player_y") == 5)
moves0 = sim2.var("_moves")
hold(sim2, "9", 0.3)
check("fogo espera um turno",
      sim2.var("_moves") == moves0 + 1
      and sim2.var("_player_x") == 8)
sim2.run(2.5)
clear_arena(sim2)
sim2.poke("_robots_left", 1)  # robo fantasma: teleporte sem captura
px0, py0 = sim2.var("_player_x"), sim2.var("_player_y")
sim2.press2("1", "9", 0.9); sim2.run(2.0)
check("fogo+direcao teleporta no joystick",
      sim2.var("_game_state") == 2
      and (sim2.var("_player_x"), sim2.var("_player_y")) != (px0, py0),
      "jogador=%d,%d moves=%d state=%d" % (sim2.var("_player_x"),
                         sim2.var("_player_y"), sim2.var("_moves"), sim2.var("_game_state")))
sim2.press("\n", 1.4); sim2.run(1.0)
check("ENTER pausa tambem no joystick",
      sim2.var("_paused") == 1)
sim2.press("\n", 1.4); sim2.run(1.0)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
