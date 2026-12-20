#!/usr/bin/env python3
"""Smoke test do GALACTIC ABDUCTOR ZX81 (troca declarada: Gravitar sem edicao ZX81 confirmada; Galactic Abductor ZX81 16K confirmado em descricao publica da epoca): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, inicio teclado, mover/mirar/atirar, falcao ferido e derrubado (2 tiros), libertar raptado, ovo choca sonda e sonda destruida, tiro inimigo custa vida, todos raptados custa vida, cota sobe nivel, pausa, fim, recomeco, X e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "galactic-abductor"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/galactic-abductor-sg6-screen.ppm" if SG6 else
    "/tmp/galactic-abductor-mono-screen.ppm" if MONO else
    "/tmp/galactic-abductor-screen.ppm")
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
             "_player_x", "_lives", "_aim", "_facing",
             "_humanoids", "_kills", "_quota",
             "_ready_timer", "_spawn_timer", "_hawk_x", "_hawk_y",
             "_hawk_hp", "_hawk_state", "_hawk_t", "_bolt_x",
             "_bolt_y", "_bolt_active", "_egg_x",
             "_egg_y", "_egg_state", "_ebolt_x",
             "_ebolt_y", "_ebolt_active",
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



HOLD = 1.1 if SG6 else 0.55

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))


def arr(sim, name):
    return [var16(sim, name, i) for i in range(4)]


def clear_all(sim):
    for i in range(4):
        poke16(sim, "_hawk_state", i, 0)
    for i in range(3):
        poke16(sim, "_bolt_active", i, 0)
        poke16(sim, "_ebolt_active", i, 0)
        poke16(sim, "_egg_state", i, 0)
    sim.poke("_ready_timer", 0)
    sim.poke("_spawn_timer", 9999)


def set_hawk(sim, i, x, y, hp, state):
    poke16(sim, "_hawk_x", i, x)
    poke16(sim, "_hawk_y", i, y)
    poke16(sim, "_hawk_hp", i, hp)
    poke16(sim, "_hawk_state", i, state)
    poke16(sim, "_hawk_t", i, 9999)


def wait_until(sim, cond, tries=24):
    for _ in range(tries):
        if cond():
            return True
        sim.run(0.5)
    return cond()


def set_bolt(sim, x, y):
    poke16(sim, "_bolt_x", 0, x)
    poke16(sim, "_bolt_y", 0, y)
    poke16(sim, "_bolt_active", 0, 1)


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
sim.press("M", 0.5); sim.run(1.5)
sim.poke("_ready_timer", 0)
check("teclado comeca com satelite e falcoes",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_humanoids") == 5
      and sim.var("_quota") == 8
      and sum(1 for s in arr(sim, "_hawk_state") if s) >= 1,
      "hum=%d cota=%d falcoes=%s" % (
          sim.var("_humanoids"), sim.var("_quota"),
          arr(sim, "_hawk_state")))
x0 = sim.var("_player_x")
hold(sim, "8", HOLD)
check("8 move tanque p/ direita", sim.var("_player_x") > x0,
      "x %d->%d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
hold(sim, "5", HOLD)
check("5 move tanque p/ esquerda", sim.var("_player_x") < x0,
      "x %d->%d" % (x0, sim.var("_player_x")))
sim.press("6", 0.4); sim.run(0.4)
check("6 mira diagonal p/ lado virado",
      sim.var("_aim") == -1, "mira=%d" % sim.var("_aim"))
sim.press("7", 0.4); sim.run(0.4)
check("7 mira reto", sim.var("_aim") == 0,
      "mira=%d" % sim.var("_aim"))
clear_all(sim)
sim.press("M", 0.3); sim.run(0.2)
check("M atira laser",
      any(var16(sim, "_bolt_active", i) for i in range(3)))
sim.run(1.5)
# falcao: primeiro tiro fere, segundo derruba
clear_all(sim)
set_hawk(sim, 0, 60, 60, 2, 1)
k0 = sim.var("_kills"); s0 = sim.var("_score")
set_bolt(sim, 66, 68)
wait_until(sim, lambda: var16(sim, "_hawk_hp", 0) == 1)
sim.run(1.0)
check("primeiro tiro so fere o falcao",
      var16(sim, "_hawk_hp", 0) == 1
      and var16(sim, "_hawk_state", 0) == 1
      and sim.var("_kills") == k0)
set_hawk(sim, 0, 60, 60, 1, 1)
set_bolt(sim, 66, 68)
wait_until(sim, lambda: sim.var("_kills") == k0 + 1)
check("segundo tiro derruba o falcao",
      var16(sim, "_hawk_state", 0) == 0
      and sim.var("_kills") == k0 + 1
      and sim.var("_score") == s0 + 100,
      "fal=%d pts=%d hawk=(%d,%d,hp%d,st%d) bolt=(%d,%d,act%d) ready=%d" % (
          sim.var("_kills"), sim.var("_score"),
          var16(sim, "_hawk_x", 0), var16(sim, "_hawk_y", 0),
          var16(sim, "_hawk_hp", 0), var16(sim, "_hawk_state", 0),
          var16(sim, "_bolt_x", 0), var16(sim, "_bolt_y", 0),
          var16(sim, "_bolt_active", 0), sim.var("_ready_timer")))
# tiro no humanoide raptado liberta
clear_all(sim)
sim.poke("_humanoids", 4)
set_hawk(sim, 0, 40, 40, 2, 3)
s0 = sim.var("_score")
set_bolt(sim, 46, 56)
wait_until(sim, lambda: sim.var("_humanoids") == 5)
check("tiro no raptado liberta humanoide",
      sim.var("_humanoids") == 5
      and var16(sim, "_hawk_state", 0) == 4
      and sim.var("_score") == s0 + 50,
      "hum=%d pts=%d" % (sim.var("_humanoids"), sim.var("_score")))
# ovo choca sonda que persegue; tiro destroi a sonda
clear_all(sim)
poke16(sim, "_egg_x", 0, 20)
poke16(sim, "_egg_y", 0, 166)
poke16(sim, "_egg_state", 0, 1)
sim.run(0.6)
check("ovo choca sonda no solo",
      var16(sim, "_egg_state", 0) == 2)
ex0 = var16(sim, "_egg_x", 0)
sim.run(1.0)
check("sonda persegue o tanque",
      var16(sim, "_egg_x", 0) > ex0,
      "sonda x %d->%d tanque=%d" % (ex0, var16(sim, "_egg_x", 0),
                                    sim.var("_player_x")))
s0 = sim.var("_score")
set_bolt(sim, var16(sim, "_egg_x", 0) + 3,
         var16(sim, "_egg_y", 0) + 4)
wait_until(sim, lambda: var16(sim, "_egg_state", 0) == 0)
check("tiro destroi a sonda",
      var16(sim, "_egg_state", 0) == 0
      and sim.var("_score") == s0 + 75,
      "pts=%d" % sim.var("_score"))
# tiro inimigo atinge o tanque: perde vida, satelite reposto
clear_all(sim)
sim.poke("_humanoids", 3)
l0 = sim.var("_lives")
poke16(sim, "_ebolt_x", 0, sim.var("_player_x") + 6)
poke16(sim, "_ebolt_y", 0, 156)
poke16(sim, "_ebolt_active", 0, 1)
sim.run(2.5)
check("tiro inimigo custa vida e repoe satelite",
      sim.var("_lives") == l0 - 1
      and sim.var("_humanoids") == 5
      and sim.var("_game_state") == 2,
      "vidas=%d hum=%d" % (sim.var("_lives"),
                           sim.var("_humanoids")))
sim.run(3.0)
# todos raptados: ultimo levado custa vida
clear_all(sim)
sim.poke("_humanoids", 0)
l0 = sim.var("_lives")
set_hawk(sim, 0, 40, 20, 2, 3)
sim.run(2.5)
check("todos raptados custa vida",
      sim.var("_lives") == l0 - 1
      and sim.var("_humanoids") == 5
      and sim.var("_game_state") == 2,
      "vidas=%d hum=%d" % (sim.var("_lives"),
                           sim.var("_humanoids")))
sim.run(3.0)
# cota de falcoes sobe o nivel com bonus
clear_all(sim)
sim.poke("_kills", sim.var("_quota") - 1)
lvl0 = sim.var("_level"); s0 = sim.var("_score")
set_hawk(sim, 0, 60, 60, 1, 1)
set_bolt(sim, 66, 68)
sim.run(2.5)
check("cota derrubada sobe o nivel",
      sim.var("_level") == lvl0 + 1
      and sim.var("_kills") == 0
      and sim.var("_humanoids") == 5
      and sim.var("_score") >= s0 + 100 + 500,
      "nivel=%d pts=%d kills=%d quota=%d hawk=(%d,%d,hp%d,st%d) bolt=(%d,%d,act%d) ready=%d state=%d" % (
          sim.var("_level"), sim.var("_score"), sim.var("_kills"),
          sim.var("_quota"), var16(sim, "_hawk_x", 0),
          var16(sim, "_hawk_y", 0), var16(sim, "_hawk_hp", 0),
          var16(sim, "_hawk_state", 0), var16(sim, "_bolt_x", 0),
          var16(sim, "_bolt_y", 0), var16(sim, "_bolt_active", 0),
          sim.var("_ready_timer"), sim.var("_game_state")))
sim.poke("_ready_timer", 0)
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no"); x0 = sim.var("_player_x")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0
      and sim.var("_player_x") == x0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# ultima vida + tiro inimigo = fim; M recomeca
clear_all(sim)
sim.poke("_lives", 1)
poke16(sim, "_ebolt_x", 0, sim.var("_player_x") + 6)
poke16(sim, "_ebolt_y", 0, 156)
poke16(sim, "_ebolt_active", 0, 1)
for _ in range(12):
    sim.run(0.5)
    if sim.var("_game_state") == 3:
        break
sim.run(1.0)
check("sem vidas encerra o jogo", sim.var("_game_state") == 3)
press_until(sim, "M", lambda: sim.var("_game_state") == 2, tries=12)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_score") == 0
      and sim.var("_humanoids") == 5,
      "state=%d vidas=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9", 0.4); sim2.run(1.5)
sim2.poke("_ready_timer", 0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
x0 = sim2.var("_player_x")
hold(sim2, "1", HOLD)           # joystick direita
check("joystick direita move tanque",
      sim2.var("_player_x") > x0,
      "x %d->%d" % (x0, sim2.var("_player_x")))
x0 = sim2.var("_player_x")
hold(sim2, "Y", HOLD)           # joystick esquerda
check("joystick esquerda move tanque",
      sim2.var("_player_x") < x0,
      "x %d->%d" % (x0, sim2.var("_player_x")))
sim2.press("Q", 0.4); sim2.run(0.4)   # joystick baixo (Q)
check("joystick baixo (Q) mira diagonal",
      sim2.var("_aim") == -1, "mira=%d" % sim2.var("_aim"))
sim2.press("I", 0.4); sim2.run(0.4)   # joystick cima
check("joystick cima mira reto", sim2.var("_aim") == 0,
      "mira=%d" % sim2.var("_aim"))
clear_all(sim2)
sim2.press("9", 0.3); sim2.run(0.2)
check("fogo do joystick atira",
      any(var16(sim2, "_bolt_active", i) for i in range(3)))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo de partida natural, sem pokes
sim3 = Sim()
sim3.run(3.0)
sim3.press("M", 0.5); sim3.run(1.5)
hold(sim3, "8", 0.7)
sim3.press("M", 0.3); sim3.run(0.5)
check("partida natural p/ previa",
      sim3.var("_game_state") == 2
      and sim3.var("_lives") == 3
      and sim3.var("_humanoids") == 5,
      "x=%d hum=%d falcoes=%s" % (
          sim3.var("_player_x"), sim3.var("_humanoids"),
          arr(sim3, "_hawk_state")))
# captura fora do meio do quadro (apagar/redesenhar)
for _ in range(60):
    px = sim3.var("_player_x") + 7
    if SG6:
        vis = sim3.pixel(px // 2, 170 // 4) != 4
    elif MONO:
        vis = sim3.pixel(px * 2, 170) == 0
    else:
        vis = sim3.pixel(px, 170) == 1
    if vis:
        break
    sim3.run(0.05)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
