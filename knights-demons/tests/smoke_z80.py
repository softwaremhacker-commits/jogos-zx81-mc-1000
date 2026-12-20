#!/usr/bin/env python3
"""Smoke test do KNIGHTS + DEMONS num emulador Z80 (mesmo
harness do conjunto): binario em 0x0100, entrada 0x0200, AY
e porta 0x80 simulados, interrupt 368 Hz, VRAM conferida.
CG6 (0x98), mono RG6 (0x9E) e SG6 (0x60; EMU1000 nao
renderiza SG6, decodificado aqui). Roteiro na matriz,
mesmo nas tres versoes: titulo, dificuldades F/N/D, ajuda,
inicio pelo teclado (lancas/tempo do nivel normal), cursor
7/6/5/8 e trava na borda, toque inverte a cruz, lanca L
inverte uma peca so e sem lancas nao usa, fechar em
cavaleiros e em demonios move o medidor e avanca de quadro
sem repor lancas, tempo esgotado encerra, pausa, T, final
do bem e, em maquina fresca, joystick (fogo comeca, quatro
direcoes com Q descendo, fogo toca, baixo+fogo usa lanca,
ENTER pausa, final do mal).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "knights-demons"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/knights-demons-sg6-screen.ppm" if SG6 else
    "/tmp/knights-demons-mono-screen.ppm" if MONO else
    "/tmp/knights-demons-screen.ppm")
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
for name in ("_game_state", "_difficulty", "_board_no",
             "_score", "_hi_score", "_pikes", "_time_left",
             "_moves", "_balance", "_completed", "_ending",
             "_paused", "_frame_no", "_cursor_x", "_cursor_y",
             "_last_result", "_pike_uses", "_scramble_n",
             "_tiles", "_control_joystick_mode",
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
    sim.run(0.2)


def tile(sim, x, y):
    return sim.var_idx("_tiles", y * 5 + x)


def set_tiles(sim, val, cx=-1, cy=-1, cval=0):
    for i in range(25):
        sim.poke_idx("_tiles", i, val)
    if cx >= 0:
        sim.poke_idx("_tiles", cy * 5 + cx, cval)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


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
check("teclado comeca: normal 5 lancas, tempo, quadro 1",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_pikes") == 5
      and sim.var("_board_no") == 1
      and sim.var("_balance") == 0
      and sim.var("_cursor_x") == 2
      and sim.var("_cursor_y") == 2
      and 150 < sim.var("_time_left") <= 180,
      "tempo=%d lancas=%d" % (sim.var("_time_left"),
                              sim.var("_pikes")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
for ch, axis, nome, cond in (
        ("8", "_cursor_x", "8 cursor direita", lambda v: v > 2),
        ("5", "_cursor_x", "5 cursor esquerda", lambda v: v < 2),
        ("7", "_cursor_y", "7 cursor sobe", lambda v: v < 2),
        ("6", "_cursor_y", "6 cursor desce", lambda v: v > 2)):
    sim.poke("_cursor_x", 2); sim.poke("_cursor_y", 2)
    hold(sim, ch, 0.4)
    check(nome, cond(sim.var(axis)),
          "%s=%d" % (axis, sim.var(axis)))
sim.poke("_cursor_x", 0); sim.poke("_cursor_y", 0)
hold(sim, "5", 0.5)
hold(sim, "7", 0.5)
check("cursor trava na borda",
      sim.var("_cursor_x") == 0 and sim.var("_cursor_y") == 0)
# toque inverte a cruz (peca + vizinhas ortogonais)
set_tiles(sim, 1)
sim.poke("_cursor_x", 2); sim.poke("_cursor_y", 2)
moves0 = sim.var("_moves")
hold(sim, "M", 0.3)
check("toque inverte a cruz",
      tile(sim, 2, 2) == 0 and tile(sim, 1, 2) == 0
      and tile(sim, 3, 2) == 0 and tile(sim, 2, 1) == 0
      and tile(sim, 2, 3) == 0 and tile(sim, 1, 1) == 1
      and tile(sim, 0, 0) == 1
      and sim.var("_moves") == moves0 + 1)
# lanca L inverte uma peca so e gasta uma
pikes0 = sim.var("_pikes")
sim.press("L"); sim.run(1.0)
check("lanca inverte uma peca so",
      tile(sim, 2, 2) == 1 and tile(sim, 1, 2) == 0
      and sim.var("_pikes") == pikes0 - 1
      and sim.var("_pike_uses") >= 1)
# sem lancas nao usa
sim.poke("_pikes", 0)
sim.press("L"); sim.run(1.0)
check("sem lancas nao usa",
      tile(sim, 2, 2) == 1 and sim.var("_pikes") == 0)
# fechar em cavaleiros: medidor +1, avanca, lanca nao repoe
set_tiles(sim, 1, 2, 2, 0)
sim.poke("_cursor_x", 2); sim.poke("_cursor_y", 2)
sim.poke("_pikes", 3)
sim.poke("_balance", 0)
score0 = sim.var("_score"); board0 = sim.var("_board_no")
sim.press("L"); sim.run(1.0)
check("fechar em cavaleiros move a serpente",
      sim.var("_balance") == 1
      and sim.var("_last_result") == 1
      and sim.var("_score") > score0 + 100
      and sim.var("_game_state") == 4,
      "balance=%d score=%d" % (sim.var("_balance"),
                               sim.var("_score")))
sim.run(4.0); wait_game(sim)
check("proximo quadro sem repor lancas",
      sim.var("_game_state") == 2
      and sim.var("_board_no") == board0 + 1
      and sim.var("_pikes") == 2
      and sim.var("_time_left") > 150,
      "quadro=%d lancas=%d tempo=%d"
      % (sim.var("_board_no"), sim.var("_pikes"),
         sim.var("_time_left")))
# fechar em demonios: medidor -1
set_tiles(sim, 0, 2, 2, 1)
sim.poke("_cursor_x", 2); sim.poke("_cursor_y", 2)
sim.press("L"); sim.run(1.0)
check("fechar em demonios move a serpente",
      sim.var("_balance") == 0
      and sim.var("_last_result") == -1
      and sim.var("_game_state") == 4)
sim.run(4.0); wait_game(sim)
# tempo esgotado encerra
sim.poke("_time_left", 1)
sim.run(3.0)
check("tempo esgotado encerra",
      sim.var("_game_state") == 3
      and sim.var("_ending") == 0
      and sim.var("_time_left") == 0)
sim.run(2.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# nova partida: pausa, abandono
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# final do bem: medidor na ponta dos cavaleiros
set_tiles(sim, 1, 2, 2, 0)
sim.poke("_cursor_x", 2); sim.poke("_cursor_y", 2)
sim.poke("_balance", 4)
sim.poke("_pikes", 2)
sim.press("L"); sim.run(2.0)
check("ponta dos cavaleiros: o bem vence",
      sim.var("_game_state") == 3
      and sim.var("_ending") == 1
      and sim.var("_balance") == 5)
sim.press("M"); sim.run(1.0)
check("final volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_pikes") == 5)
for ch, axis, nome, cond in (
        ("Y", "_cursor_x", "joystick esquerda", lambda v: v < 2),
        ("1", "_cursor_x", "joystick direita", lambda v: v > 2),
        ("I", "_cursor_y", "joystick sobe", lambda v: v < 2),
        ("Q", "_cursor_y", "joystick desce (Q)", lambda v: v > 2)):
    sim2.poke("_cursor_x", 2); sim2.poke("_cursor_y", 2)
    hold(sim2, ch, 0.4)
    check(nome, cond(sim2.var(axis)),
          "%s=%d" % (axis, sim2.var(axis)))
set_tiles(sim2, 1)
sim2.poke("_cursor_x", 2); sim2.poke("_cursor_y", 2)
hold(sim2, "9", 0.3)
check("fogo do joystick toca a cruz",
      tile(sim2, 2, 2) == 0 and tile(sim2, 1, 2) == 0
      and tile(sim2, 0, 0) == 1)
# baixo+fogo = lanca, sem mover o cursor
pikes0 = sim2.var("_pikes")
sim2.run(1.5)
sim2.press2("Q", "9", 0.5); sim2.run(1.0)
check("baixo+fogo usa lanca no joystick",
      tile(sim2, 2, 2) == 1 and tile(sim2, 1, 2) == 0
      and sim2.var("_pikes") == pikes0 - 1
      and sim2.var("_cursor_y") == 2,
      "cursor=%d,%d lancas=%d" % (sim2.var("_cursor_x"),
                                  sim2.var("_cursor_y"),
                                  sim2.var("_pikes")))
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick",
      sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
# final do mal: medidor na ponta dos demonios
set_tiles(sim2, 0, 2, 2, 1)
sim2.poke("_cursor_x", 2); sim2.poke("_cursor_y", 2)
sim2.poke("_balance", -4)
sim2.poke("_pikes", 2)
sim2.run(1.5)
sim2.press2("Q", "9", 0.5); sim2.run(2.0)
check("ponta dos demonios: o mal vence",
      sim2.var("_game_state") == 3
      and sim2.var("_ending") == 2
      and sim2.var("_balance") == -5,
      "state=%d ending=%d balance=%d"
      % (sim2.var("_game_state"), sim2.var("_ending"),
         sim2.var("_balance")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
