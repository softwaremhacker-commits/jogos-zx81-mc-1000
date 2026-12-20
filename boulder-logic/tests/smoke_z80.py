#!/usr/bin/env python3
"""Smoke test do BOULDER LOGIC (ZX81, troca declarada do Boulder Dash Spectrum): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D mina inicial, inicio teclado, cavar, diamante, pegar com fogo+seta, empurrar rocha, rocha cai e rola, borboleta esmagada vira diamantes, cota abre saida, sair p/ mina 2 com bichos, pausa, morte esmagado, ar acabando, X, e joystick (fogo comeca, direcoes com Q descendo, pegar com fogo, toque duplo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "boulder-logic"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/boulder-logic-sg6-screen.ppm" if SG6 else
    "/tmp/boulder-logic-mono-screen.ppm" if MONO else
    "/tmp/boulder-logic-screen.ppm")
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
for name in ("_game_state", "_score", "_lives", "_level",
             "_cycle", "_start_level", "_diamonds", "_quota",
             "_time_left", "_exit_open", "_player_x",
             "_player_y", "_exit_x", "_exit_y", "_paused",
             "_frame_no", "_roamer_count", "_rocks_count",
             "_cave", "_control_joystick_mode",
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


def wait_until(sim, cond, timeout=12.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def hold_key(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = 0


def press_until(sim, ch, cond, tries=10):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


GW = GH = 24
EMPTY, DIRT, WALL, ROCK, GEM, EXIT = 0, 1, 2, 3, 4, 5


def cell(sim, x, y):
    return sim.var_idx("_cave", y * GW + x)


def set_cell(sim, x, y, v):
    sim.poke_idx("_cave", y * GW + x, v)


def pause(sim):
    key = "9" if sim.var("_control_joystick_mode") else "P"
    return press_until(sim, key, lambda: sim.var("_paused") == 1)


def resume(sim):
    key = "9" if sim.var("_control_joystick_mode") else "P"
    return press_until(sim, key, lambda: sim.var("_paused") == 0)


def clean_cave(sim, px=8, py=8):
    # preparo do roteiro: mina vazia conhecida, chao de terra
    pause(sim)
    for y in range(GH):
        for x in range(GW):
            v = WALL if x in (0, GW - 1) or y in (0, GH - 1) else EMPTY
            set_cell(sim, x, y, v)
    for x in range(5, 18):
        set_cell(sim, x, 9, DIRT)
    set_cell(sim, 22, 22, EXIT)
    sim.poke("_player_x", px)
    sim.poke("_player_y", py)
    sim.poke("_exit_x", 22)
    sim.poke("_exit_y", 22)
    sim.poke("_exit_open", 0)
    sim.poke("_time_left", 99)


def hold_until(sim, ch, cond, timeout=6.0):
    hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    release(sim, ch)
    sim.run(0.15)
    return ok


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
gems0 = sum(1 for y in range(GH) for x in range(GW)
            if cell(sim, x, y) == GEM)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com mina gerada",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_quota") >= 8
      and gems0 >= sim.var("_quota")
      and sim.var("_rocks_count") > 0
      and cell(sim, sim.var("_exit_x"), sim.var("_exit_y")) == EXIT
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "quota=%d gems=%d rocks=%d cores=%s" % (
          sim.var("_quota"), gems0, sim.var("_rocks_count"),
          sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda mina inicial", sim.var("_start_level") == 2)
press_until(sim, "D", lambda: sim.var("_start_level") == 1, tries=20)
check("D volta a mina 1", sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca o jogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_level") == 1
      and sim.var("_roamer_count") == 0)
sim.run(0.8)
save_images(sim, PPM, PREVIEW)

clean_cave(sim)
set_cell(sim, 9, 8, DIRT)
resume(sim)
check("cava a terra andando",
      hold_until(sim, "8", lambda: sim.var("_player_x") == 9)
      and cell(sim, 9, 8) == EMPTY,
      "player=%d,%d" % (sim.var("_player_x"), sim.var("_player_y")))
pause(sim)
set_cell(sim, 10, 8, GEM)
resume(sim)
check("diamante vale 10",
      hold_until(sim, "8", lambda: sim.var("_score") == 10)
      and sim.var("_diamonds") == 1
      and sim.var("_player_x") >= 9,
      "score=%d diam=%d player=%d" % (sim.var("_score"),
          sim.var("_diamonds"), sim.var("_player_x")))
pause(sim)
set_cell(sim, 11, 8, GEM)
resume(sim)
sim.press2(" ", "8", 0.5)
check("fogo+seta pega sem andar",
      sim.var("_score") == 20 and sim.var("_diamonds") == 2
      and sim.var("_player_x") == 10
      and cell(sim, 11, 8) == EMPTY,
      "score=%d player=%d" % (sim.var("_score"),
                              sim.var("_player_x")))
clean_cave(sim)
set_cell(sim, 9, 8, ROCK)
resume(sim)
check("empurra rocha para o lado",
      hold_until(sim, "8", lambda: sim.var("_player_x") == 9)
      and cell(sim, 10, 8) == ROCK,
      "player=%d rocha10=%d" % (sim.var("_player_x"),
                                cell(sim, 10, 8)))
clean_cave(sim)
set_cell(sim, 14, 4, ROCK)
resume(sim)
check("rocha cai ate o chao",
      wait_until(sim, lambda: cell(sim, 14, 8) == ROCK, 6.0)
      and cell(sim, 14, 4) == EMPTY)
clean_cave(sim)
set_cell(sim, 14, 8, ROCK)
set_cell(sim, 14, 7, ROCK)
resume(sim)
check("rocha rola da pilha",
      wait_until(sim, lambda: cell(sim, 13, 8) == ROCK, 6.0)
      and cell(sim, 14, 7) == EMPTY,
      "13,8=%d 14,7=%d" % (cell(sim, 13, 8), cell(sim, 14, 7)))
clean_cave(sim, px=5, py=8)
set_cell(sim, 12, 8, 10)          # borboleta cercada
for bx, by in ((11, 7), (13, 7), (11, 8), (13, 8)):
    set_cell(sim, bx, by, DIRT)
for bx in range(10, 15):
    set_cell(sim, bx, 10, WALL)
for by in (7, 8, 9):
    set_cell(sim, 10, by, WALL)
    set_cell(sim, 14, by, WALL)
set_cell(sim, 12, 5, ROCK)
resume(sim)
check("borboleta esmagada vira diamantes",
      wait_until(sim, lambda: cell(sim, 11, 7) == GEM
                 and cell(sim, 13, 8) == GEM, 8.0),
      "11,7=%d 13,8=%d" % (cell(sim, 11, 7), cell(sim, 13, 8)))
clean_cave(sim)
sim.poke("_diamonds", sim.var("_quota") - 1)
set_cell(sim, 9, 8, GEM)
resume(sim)
check("cota abre a saida",
      hold_until(sim, "8", lambda: sim.var("_exit_open") == 1)
      and sim.var("_diamonds") == sim.var("_quota"))
pause(sim)
sim.poke("_player_x", 21)
sim.poke("_player_y", 22)
resume(sim)
check("sair abre mina 2 com bichos",
      hold_until(sim, "8", lambda: sim.var("_level") == 2 and sim.var("_diamonds") == 0 and sim.var("_player_x") <= 2 and sim.var("_roamer_count") > 0, 8.0)
      and sim.var("_roamer_count") > 0
      and sim.var("_diamonds") == 0
      and sim.var("_player_x") <= 2,
      "level=%d bichos=%d" % (sim.var("_level"),
                              sim.var("_roamer_count")))
pause(sim)
fr = sim.var("_frame_no")
sim.run(1.2)
check("P pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == fr)
resume(sim)
check("P retoma", sim.var("_paused") == 0)
clean_cave(sim)
sim.poke("_lives", 3)
set_cell(sim, 8, 4, ROCK)
resume(sim)
check("rocha que cai esmaga e custa vida",
      wait_until(sim, lambda: sim.var("_lives") == 2 and sim.var("_player_x") == 1, 10.0)
      and sim.var("_level") == 2
      and sim.var("_player_x") <= 2,
      "lives=%d player=%d,%d" % (sim.var("_lives"),
                                 sim.var("_player_x"),
                                 sim.var("_player_y")))
sim.poke("_time_left", 1)
check("ar acabando custa vida",
      wait_until(sim, lambda: sim.var("_lives") == 1, 10.0),
      "lives=%d" % sim.var("_lives"))
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
clean_cave(sim2)
# clean_cave pausou com toque duplo do fogo
check("toque duplo do fogo pausa", sim2.var("_paused") == 1)
resume(sim2)
check("toque duplo retoma", sim2.var("_paused") == 0)
check("joystick desce (Q)",
      hold_until(sim2, "Q", lambda: sim2.var("_player_y") == 9))
check("joystick esquerda (Y)",
      hold_until(sim2, "Y", lambda: sim2.var("_player_x") == 7))
check("joystick sobe (I)",
      hold_until(sim2, "I", lambda: sim2.var("_player_y") == 8))
check("joystick direita (1)",
      hold_until(sim2, "1", lambda: sim2.var("_player_x") == 8))
pause(sim2)
set_cell(sim2, 9, 8, GEM)
resume(sim2)
score0 = sim2.var("_score")
sim2.press2("9", "1", 0.5)
check("joystick fogo+direcao pega sem andar",
      sim2.var("_score") == score0 + 10
      and sim2.var("_player_x") == 8,
      "score=%d player=%d" % (sim2.var("_score"),
                              sim2.var("_player_x")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
