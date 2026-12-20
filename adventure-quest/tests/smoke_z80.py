#!/usr/bin/env python3
"""Smoke do ADVENTURE QUEST num emulador Z80.
Troca declarada: The Legend of Zelda: Ocarina of Time
(1998, Nintendo 64) sem edicao ZX81; substituto
confirmado Adventure Quest (Level 9, 1982, ZX81).
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, dificuldade Z/X, inicio pelo teclado,
pegar pedra e medalhao, O/P/A, porta trancada sem as
4 pedras, feitico com fogo matando lobo, lobo tirando
vida, vitoria forcando itens, nivel 2, fim de jogo
forcando a ultima vida; joystick em maquina fresca
(fogo comeca e fulmina, Y/1 andam, Q e o baixo do
joystick 1 e desce, I sobe). Requer z80 e Pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "adventure-quest"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/adventure-quest-sg6-screen.ppm" if SG6 else
    "/tmp/adventure-quest-mono-screen.ppm" if MONO else
    "/tmp/adventure-quest-screen.ppm")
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
             "_games", "_difficulty", "_level_no",
             "_lives", "_stones", "_medallion",
             "_wolves_no", "_player_x", "_player_y",
             "_player_dir", "_steps", "_deaths",
             "_clears", "_spells", "_wall_grid",
             "_item_grid", "_wolf_x", "_wolf_y",
             "_wolf_alive",
             "_frame_no", "_control_joystick_mode",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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


def tap(sim, ch, hold=0.18, wait=0.7):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(hold)
    sim.pressed[line] &= ~mask
    sim.run(wait)


def tap_panel(sim, ch):
    tap(sim, ch, hold=3.5, wait=3.5)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def clear_cell(sim, x, y):
    idx = y * 16 + x
    sim.poke_byte("_wall_grid", idx, 0)
    sim.poke_byte("_item_grid", idx, 0)


def clear_area(sim, x0, y0, x1, y1):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            clear_cell(sim, x, y)


def freeze_wolves(sim):
    for i in range(6):
        poke_arr(sim, "_wolf_alive", i, 0)


def place_wolf(sim, x, y):
    sim.poke("_wolves_no", 1)
    poke_arr(sim, "_wolf_x", 0, x)
    poke_arr(sim, "_wolf_y", 0, y)
    poke_arr(sim, "_wolf_alive", 0, 1)


sim = Sim()
sim.run(4.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/adventure-quest-title.ppm", PREVIEW_TITLE)
tap_panel(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_panel(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_panel(sim, "X")
check("X sobe dificuldade", sim.var("_difficulty") == 2)
tap_panel(sim, "Z")
check("Z volta dificuldade", sim.var("_difficulty") == 1)
tap_panel(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_wolves_no") == 3
      and sim.var("_stones") == 0
      and sim.var("_player_x") == 8
      and sim.var("_player_y") == 10,
      "state=%d lives=%d wolves=%d px=%d py=%d" % (
          sim.var("_game_state"), sim.var("_lives"),
          sim.var("_wolves_no"), sim.var("_player_x"),
          sim.var("_player_y")))
f0 = sim.var("_frame_no")
while sim.var("_frame_no") == f0:
    sim.run(0.02)
save_images(sim, PPM, PREVIEW)
freeze_wolves(sim)
clear_area(sim, 6, 0, 10, 10)
# pegar uma Pedra do Elemento subindo
sim.poke_byte("_item_grid", 9 * 16 + 8, 1)
score0 = sim.var("_score")
tap(sim, "I")
check("sobe (I) e pega pedra",
      sim.var("_player_y") == 9
      and sim.var("_stones") == 1
      and sim.var("_score") >= score0 + 250,
      "py=%d stones=%d score=%d" % (
          sim.var("_player_y"), sim.var("_stones"),
          sim.var("_score")))
tap(sim, "O")
check("esquerda (O)", sim.var("_player_x") == 7,
      "px=%d" % sim.var("_player_x"))
tap(sim, "P")
check("direita (P)", sim.var("_player_x") == 8,
      "px=%d" % sim.var("_player_x"))
tap(sim, "A")
check("desce (A)", sim.var("_player_y") == 10,
      "py=%d" % sim.var("_player_y"))
# medalhao
sim.poke_byte("_item_grid", 9 * 16 + 8, 5)
tap(sim, "I")
check("pega medalhao",
      sim.var("_medallion") == 1
      and sim.var("_player_y") == 9,
      "med=%d score=%d" % (sim.var("_medallion"),
                           sim.var("_score")))
# porta trancada sem as 4 pedras
sim.poke("_player_x", 8)
sim.poke("_player_y", 1)
clear_cell(sim, 8, 1)
tap(sim, "I")
check("porta trancada sem 4 pedras",
      sim.var("_game_state") == 2
      and sim.var("_player_y") == 1,
      "state=%d py=%d" % (sim.var("_game_state"),
                          sim.var("_player_y")))
# feitico com fogo mata lobo a frente
sim.poke("_player_x", 8)
sim.poke("_player_y", 10)
sim.poke("_player_dir", 2)
clear_area(sim, 7, 7, 9, 10)
place_wolf(sim, 8, 8)
score0 = sim.var("_score")
tap(sim, "M")
check("fogo fulmina lobo",
      var_arr(sim, "_wolf_alive", 0) == 0
      and sim.var("_spells") >= 1
      and sim.var("_score") >= score0 + 100,
      "alive=%d spells=%d score=%d" % (
          var_arr(sim, "_wolf_alive", 0),
          sim.var("_spells"), sim.var("_score")))
# lobo tira uma vida e renasce
place_wolf(sim, 8, 9)
lives0 = sim.var("_lives")
tap(sim, "I", hold=0.18, wait=1.5)
check("lobo tira uma vida e renasce",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") >= 1
      and sim.var("_player_y") == 10
      and sim.var("_game_state") == 2,
      "lives=%d deaths=%d py=%d" % (sim.var("_lives"),
                                    sim.var("_deaths"),
                                    sim.var("_player_y")))
freeze_wolves(sim)
sim.run(2.0)
# vitoria: itens forcados e porta
sim.poke("_stones", 4)
sim.poke("_medallion", 1)
sim.poke("_player_x", 8)
sim.poke("_player_y", 1)
clear_cell(sim, 8, 1)
tap(sim, "I", hold=0.8, wait=4.0)
check("entra na torre e vence",
      sim.var("_game_state") == 3
      and sim.var("_clears") == 1,
      "state=%d clears=%d score=%d py=%d stones=%d med=%d" % (
          sim.var("_game_state"), sim.var("_clears"),
          sim.var("_score"), sim.var("_player_y"), sim.var("_stones"), sim.var("_medallion")))
tap_panel(sim, "M")
check("nivel 2 com mais lobos",
      sim.var("_game_state") == 2
      and sim.var("_level_no") == 2
      and sim.var("_wolves_no") == 4
      and sim.var("_stones") == 0,
      "state=%d level=%d wolves=%d" % (
          sim.var("_game_state"), sim.var("_level_no"),
          sim.var("_wolves_no")))
# fim de jogo: ultima vida forcada
freeze_wolves(sim)
clear_area(sim, 6, 8, 10, 10)
sim.poke("_lives", 1)
sim.poke("_player_x", 8)
sim.poke("_player_y", 10)
place_wolf(sim, 8, 9)
tap(sim, "I", hold=0.18, wait=1.5)
check("sem vidas, fim de jogo",
      sim.var("_game_state") == 4
      and sim.var("_lives") == 0,
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
check("recorde espelhado", sim.var("_hi_score") > 0)
tap_panel(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca
sim = Sim()
sim.run(4.0)
tap_panel(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
freeze_wolves(sim)
clear_area(sim, 6, 7, 10, 10)
tap(sim, "Y")   # esquerda
check("joystick esquerda anda",
      sim.var("_player_x") == 7,
      "px=%d" % sim.var("_player_x"))
tap(sim, "1")   # direita
check("joystick direita anda",
      sim.var("_player_x") == 8,
      "px=%d" % sim.var("_player_x"))
tap(sim, "I")   # cima
check("joystick cima sobe", sim.var("_player_y") == 9,
      "py=%d" % sim.var("_player_y"))
tap(sim, "Q")   # Q = baixo do joystick 1
check("joystick baixo (Q) desce",
      sim.var("_player_y") == 10,
      "py=%d" % sim.var("_player_y"))
sim.poke("_player_dir", 2)
place_wolf(sim, 8, 8)
tap(sim, "9")   # fogo = feitico
check("fogo do joystick fulmina lobo",
      var_arr(sim, "_wolf_alive", 0) == 0
      and sim.var("_spells") >= 1,
      "alive=%d spells=%d" % (
          var_arr(sim, "_wolf_alive", 0),
          sim.var("_spells")))
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
