#!/usr/bin/env python3
"""Smoke test do MONSTER MINE ZX81 (troca declarada: Gyruss sem edicao ZX81 confirmada; Monster Mine Richard Shepherd 1982 ZX81 16K confirmado): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, inicio teclado, andar, pepita +100, rocha bloqueia, dinamite abre, monstro pega e tira vida, escada sem ouro nao sai, escada com ouro sobe nivel, pausa, tempo esgotado, fim, recomeco, X, e joystick (fogo comeca, anda nas direcoes, fogo dinamite)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "monster-mine-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/monster-mine-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/monster-mine-zx81-mono-screen.ppm" if MONO else
    "/tmp/monster-mine-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_level",
             "_start_level", "_paused", "_frame_no",
             "_player_x", "_player_y", "_lives",
             "_nuggets_left", "_monsters", "_dynamite",
             "_monster_x", "_monster_y",
             "_time_left", "_grid",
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
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def var16(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF



check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 1",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.5); sim.run(0.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.5); sim.run(0.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("D", 0.5); sim.run(0.5)
check("D sobe nivel inicial p/ 2", sim.var("_start_level") == 2)
for _ in range(7):
    sim.press("D", 0.4); sim.run(0.3)
check("D gira de volta ao nivel 1", sim.var("_start_level") == 1,
      "nivel=%d" % sim.var("_start_level"))
sim.press("M", 0.5); sim.run(0.5)
check("teclado comeca na mina com ouro e monstros",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_nuggets_left") >= 6
      and sim.var("_monsters") == 2
      and sim.var("_dynamite") == 3
      and sim.var("_player_x") == 1
      and sim.var("_player_y") == 30
      and sim.var("_time_left") > 2000,
      "ouro=%d monstros=%d tempo=%d" % (
          sim.var("_nuggets_left"), sim.var("_monsters"),
          sim.var("_time_left")))

def park(sim, x, y):
    sim.poke("_player_x", x); sim.poke("_player_y", y)
    sim.poke("_time_left", 2400)
    for i in range(sim.var("_monsters")):
        # dentro da rocha da borda: nao sai nem alcanca
        poke16(sim, "_monster_x", i, 0 if i % 2 == 0 else 27)
        poke16(sim, "_monster_y", i, 0)

# andar p/ direita com 8
park(sim, 1, 30)
hold(sim, "8", 1.0)
check("8 anda p/ direita na galeria",
      sim.var("_player_x") > 1 and sim.var("_game_state") == 2,
      "pos=(%d,%d)" % (sim.var("_player_x"), sim.var("_player_y")))
# pepita a frente vale 100
park(sim, 2, 29)
sim.poke_idx("_grid", 29 * 28 + 3, 2)
sim.poke("_nuggets_left", 5)
score0 = sim.var("_score")
hold(sim, "8", 0.8)
check("pepita coletada vale 100 e conta o ouro",
      sim.var("_score") == score0 + 100
      and sim.var("_nuggets_left") == 4,
      "pts=%d ouro=%d pos=(%d,%d)" % (
          sim.var("_score"), sim.var("_nuggets_left"),
          sim.var("_player_x"), sim.var("_player_y")))
# rocha bloqueia; dinamite (M) abre
park(sim, 2, 29)
sim.poke_idx("_grid", 29 * 28 + 3, 1)
hold(sim, "8", 0.8)
check("rocha bloqueia o mineiro",
      sim.var("_player_x") == 2,
      "pos=(%d,%d)" % (sim.var("_player_x"), sim.var("_player_y")))
dyn0 = sim.var("_dynamite")
sim.press("M", 0.4); sim.run(0.4)
check("M dinamite abre a rocha da frente",
      sim.var_idx("_grid", 29 * 28 + 3) == 0
      and sim.var("_dynamite") == dyn0 - 1,
      "din=%d celula=%d" % (sim.var("_dynamite"),
                            sim.var_idx("_grid", 29 * 28 + 3)))
# monstro ronda e pega: perde vida e volta a partida
park(sim, 5, 29)
poke16(sim, "_monster_x", 0, 8)
poke16(sim, "_monster_y", 0, 29)
lives0 = sim.var("_lives")
for _ in range(16):
    sim.run(0.5)
    if sim.var("_lives") < lives0:
        break
sim.run(2.0)   # espera o som de morte e a volta a partida
check("monstro pega, tira vida e volta a partida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_player_x") == 1
      and sim.var("_player_y") == 30
      and sim.var("_game_state") == 2,
      "vidas=%d pos=(%d,%d)" % (sim.var("_lives"),
                                sim.var("_player_x"),
                                sim.var("_player_y")))
# escada sem todo o ouro nao sai
park(sim, 25, 1)
sim.poke("_nuggets_left", 1)
lvl0 = sim.var("_level")
hold(sim, "8", 0.8)
check("escada sem todo o ouro nao escapa",
      sim.var("_level") == lvl0
      and sim.var("_player_x") == 26
      and sim.var("_game_state") == 2,
      "nivel=%d pos=(%d,%d)" % (sim.var("_level"),
                                sim.var("_player_x"),
                                sim.var("_player_y")))
# escada com o ouro todo sobe de nivel
park(sim, 25, 1)
sim.poke("_nuggets_left", 0)
score0 = sim.var("_score")
hold(sim, "8", 0.8)
for _ in range(14):
    if sim.var("_level") == lvl0 + 1 and sim.var("_nuggets_left") >= 6:
        break
    sim.run(0.5)
check("escada com o ouro escapa e sobe de nivel",
      sim.var("_level") == lvl0 + 1
      and sim.var("_score") > score0
      and sim.var("_nuggets_left") >= 6
      and sim.var("_player_x") == 1,
      "nivel=%d pts=%d ouro=%d" % (sim.var("_level"),
                                   sim.var("_score"),
                                   sim.var("_nuggets_left")))
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no"); t0 = sim.var("_time_left")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0
      and sim.var("_time_left") == t0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# tempo esgotado tira vida
park(sim, 1, 30)
lives0 = sim.var("_lives")
sim.poke("_time_left", 5)
for _ in range(8):
    sim.run(0.5)
    if sim.var("_lives") < lives0:
        break
sim.run(2.0)
check("tempo esgotado tira vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 2,
      "vidas=%d" % sim.var("_lives"))
# ultima vida + tempo = fim de jogo; M recomeca
sim.poke("_lives", 1)
sim.poke("_time_left", 5)
for _ in range(8):
    sim.run(0.5)
    if sim.var("_game_state") == 3:
        break
sim.run(1.0)
check("sem vidas encerra o jogo", sim.var("_game_state") == 3)
press_until(sim, "M", lambda: sim.var("_game_state") == 2, tries=12)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_score") == 0,
      "state=%d vidas=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9", 0.4); sim2.run(0.6)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
park(sim2, 1, 30)
hold(sim2, "1", 1.0)           # joystick direita
check("joystick direita anda",
      sim2.var("_player_x") > 1,
      "pos=(%d,%d)" % (sim2.var("_player_x"),
                       sim2.var("_player_y")))
park(sim2, 2, 29)
hold(sim2, "I", 0.8)           # joystick cima
y_up = sim2.var("_player_y")
hold(sim2, "Q", 0.8)           # joystick baixo (Q)
check("joystick cima e baixo (Q) anda",
      y_up < 29 and sim2.var("_player_y") > y_up,
      "y cima=%d depois=%d" % (y_up, sim2.var("_player_y")))
park(sim2, 2, 29)
sim2.poke_idx("_grid", 29 * 28 + 3, 1)
hold(sim2, "1", 0.5)           # encara a rocha
dyn0 = sim2.var("_dynamite")
sim2.press("9", 0.4); sim2.run(0.4)   # fogo = dinamite
check("fogo do joystick usa dinamite",
      sim2.var_idx("_grid", 29 * 28 + 3) == 0
      and sim2.var("_dynamite") == dyn0 - 1,
      "din=%d" % sim2.var("_dynamite"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo de partida natural, sem pokes
sim3 = Sim()
sim3.run(3.0)
sim3.press("M", 0.5); sim3.run(0.6)
hold(sim3, "8", 1.4)
hold(sim3, "7", 1.0)
hold(sim3, "8", 1.0)
check("partida natural p/ previa",
      sim3.var("_game_state") == 2
      and sim3.var("_player_x") > 1,
      "pos=(%d,%d) ouro=%d" % (sim3.var("_player_x"),
                               sim3.var("_player_y"),
                               sim3.var("_nuggets_left")))
sim3.run(0.7)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
