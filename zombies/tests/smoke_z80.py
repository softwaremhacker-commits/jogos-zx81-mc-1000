"""Smoke test do ZOMBIES ZX81 (troca declarada: Target Renegade sem edicao ZX81 confirmada -- Spectrum/C64/CPC/NES; Zombies da Artic, ZX81 16K 1981, confirmado em descricoes publicas, regra dos pocos): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, comeco teclado, mover nos 4 sentidos, cavar poco, zumbi no poco, jogador no poco, zumbi alcanca, onda limpa, pausa, fim de jogo, X e joystick (mover e cavar)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "zombies"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/zombies-sg6-screen.ppm" if SG6 else
    "/tmp/zombies-mono-screen.ppm" if MONO else
    "/tmp/zombies-screen.ppm")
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
             "_start_skill", "_lives", "_wave",
             "_zombies_left", "_kills", "_deaths",
             "_digs_left", "_digs_used",
             "_waves_cleared", "_player_x",
             "_player_y", "_facing_x", "_facing_y",
             "_paused", "_frame_no", "_invuln",
             "_pit_count", "_pit0_x", "_pit0_y",
             "_grid", "_zombie_x", "_zombie_y",
             "_zombie_alive",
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


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def pit_center(sim):
    return (sim.var("_pit0_x") * 8 + 4,
            16 + sim.var("_pit0_y") * 8 + 4)


def clear_cross(sim):
    """limpa a linha/coluna do spawn p/ mover sem poco/lapide"""
    for cx in range(16):
        sim.poke_idx("_grid", 18 * 16 + cx, 0)
    for cy in range(22):
        sim.poke_idx("_grid", cy * 16 + 8, 0)


def safe_center(sim):
    sim.poke("_player_x", 68)
    sim.poke("_player_y", 164)
    sim.poke("_facing_x", 1)
    sim.poke("_facing_y", 0)
    sim.poke("_invuln", 9999)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 0",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 1", sim.var("_start_skill") == 1)
tap(sim, "D"); tap(sim, "D")
check("D gira de volta ao nivel 0",
      sim.var("_start_skill") == 0)
tap(sim, "M")
check("teclado comeca no cemiterio",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_wave") == 1
      and sim.var("_zombies_left") == 5
      and sim.var("_pit_count") >= 7
      and sim.var("_digs_left") == 3,
      "vidas=%d onda=%d zumbis=%d pocos=%d" % (
          sim.var("_lives"), sim.var("_wave"),
          sim.var("_zombies_left"), sim.var("_pit_count")))
# zumbi levado ao poco cai e pontua
safe_center(sim)
px, py = pit_center(sim)
k0 = sim.var("_kills"); z0 = sim.var("_zombies_left")
poke_arr(sim, "_zombie_x", 0, px)
poke_arr(sim, "_zombie_y", 0, py)
sim.run(2.5)
check("zumbi cai no poco e pontua",
      sim.var("_kills") > k0
      and sim.var("_zombies_left") < z0
      and sim.var("_score") >= 100
      and var_arr(sim, "_zombie_alive", 0) == 0,
      "kills=%d zumbis=%d pts=%d" % (sim.var("_kills"),
                                     sim.var("_zombies_left"),
                                     sim.var("_score")))
# jogador pisando no poco morre
d0 = sim.var("_deaths"); v0 = sim.var("_lives")
sim.poke("_player_x", px)
sim.poke("_player_y", py)
sim.run(2.5)
check("jogador no poco morre e perde vida",
      sim.var("_deaths") > d0 and sim.var("_lives") == v0 - 1
      and sim.var("_game_state") == 2,
      "mortes=%d vidas=%d" % (sim.var("_deaths"),
                              sim.var("_lives")))
sim.run(2.0)
# mover nos quatro sentidos (teclado 5 8 7 6)
clear_cross(sim)
safe_center(sim)
hold_until(sim, "8", lambda: sim.var("_player_x") > 84)
check("8 move p/ direita", sim.var("_player_x") > 84,
      "x=%d" % sim.var("_player_x"))
hold_until(sim, "5", lambda: sim.var("_player_x") < 68)
check("5 move p/ esquerda", sim.var("_player_x") < 68,
      "x=%d" % sim.var("_player_x"))
safe_center(sim)
hold_until(sim, "7", lambda: sim.var("_player_y") < 140)
check("7 move p/ cima", sim.var("_player_y") < 140,
      "y=%d" % sim.var("_player_y"))
hold_until(sim, "6", lambda: sim.var("_player_y") > 158)
check("6 move p/ baixo", sim.var("_player_y") > 158,
      "y=%d" % sim.var("_player_y"))
# cavar poco com M a frente do jogador
safe_center(sim)
p0 = sim.var("_pit_count"); g0 = sim.var("_digs_left")
tap(sim, "M")
check("M cava poco a frente",
      sim.var("_digs_left") == g0 - 1
      and sim.var("_pit_count") == p0 + 1
      and sim.var_idx("_grid", 18 * 16 + 9) == 1,
      "pas=%d pocos=%d" % (sim.var("_digs_left"),
                           sim.var("_pit_count")))
# onda limpa: ultimo zumbi no poco cavado
sim.poke("_zombies_left", 1)
for i in range(1, 12):
    poke_arr(sim, "_zombie_alive", i, 0)
poke_arr(sim, "_zombie_alive", 0, 1)
poke_arr(sim, "_zombie_x", 0, 76)
poke_arr(sim, "_zombie_y", 0, 164)
sim.poke("_player_x", 20)
sim.poke("_player_y", 164)
sim.poke("_invuln", 9999)
w0 = sim.var("_wave")
for _ in range(60):
    if (sim.var("_wave") > w0 and sim.var("_zombies_left") >= 5
            and sim.var("_digs_left") == 3):
        break
    sim.run(0.25)
check("limpar a onda avanca p/ a proxima",
      sim.var("_wave") == w0 + 1
      and sim.var("_waves_cleared") >= 1
      and sim.var("_zombies_left") >= 5
      and sim.var("_digs_left") == 3,
      "onda=%d zumbis=%d pts=%d" % (sim.var("_wave"),
                                    sim.var("_zombies_left"),
                                    sim.var("_score")))
sim.run(2.0)
# zumbi alcanca o jogador
clear_cross(sim)
safe_center(sim)
sim.poke("_invuln", 0)
d0 = sim.var("_deaths")
poke_arr(sim, "_zombie_alive", 0, 1)
poke_arr(sim, "_zombie_x", 0, 68)
poke_arr(sim, "_zombie_y", 0, 164)
for _ in range(40):
    if sim.var("_deaths") > d0:
        break
    sim.run(0.25)
check("zumbi alcanca e mata",
      sim.var("_deaths") > d0 and sim.var("_game_state") == 2,
      "mortes=%d vidas=%d" % (sim.var("_deaths"),
                              sim.var("_lives")))
sim.run(2.0)
# pausa com ENTER congela
safe_center(sim)
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima vida, zumbi alcanca
sim.poke("_lives", 1)
safe_center(sim)
sim.poke("_invuln", 0)
poke_arr(sim, "_zombie_alive", 0, 1)
poke_arr(sim, "_zombie_x", 0, 68)
poke_arr(sim, "_zombie_y", 0, 164)
for _ in range(60):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.25)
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

# joystick: comeca, move nos 4 sentidos e cava com fogo
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
clear_cross(sim2)
safe_center(sim2)
hold_until(sim2, "1", lambda: sim2.var("_player_x") > 84)
check("joystick direita move", sim2.var("_player_x") > 84,
      "x=%d" % sim2.var("_player_x"))
hold_until(sim2, "Y", lambda: sim2.var("_player_x") < 68)
check("joystick esquerda move", sim2.var("_player_x") < 68,
      "x=%d" % sim2.var("_player_x"))
safe_center(sim2)
hold_until(sim2, "I", lambda: sim2.var("_player_y") < 140)
check("joystick cima move", sim2.var("_player_y") < 140,
      "y=%d" % sim2.var("_player_y"))
hold_until(sim2, "Q", lambda: sim2.var("_player_y") > 158)
check("joystick baixo (Q) move", sim2.var("_player_y") > 158,
      "y=%d" % sim2.var("_player_y"))
safe_center(sim2)
g0 = sim2.var("_digs_left")
tap(sim2, "9")
check("fogo do joystick cava poco",
      sim2.var("_digs_left") == g0 - 1
      and sim2.var_idx("_grid", 18 * 16 + 9) == 1,
      "pas=%d" % sim2.var("_digs_left"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural, fugindo p/ a direita
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
keys_on(sim3, "8")
sim3.run(0.35)
keys_off(sim3, "8")
sim3.run(1.4)
check("partida natural esta no cemiterio",
      sim3.var("_game_state") == 2
      and sim3.var("_zombies_left") > 0,
      "state=%d onda=%d x=%d y=%d mortes=%d" % (
          sim3.var("_game_state"), sim3.var("_wave"),
          sim3.var("_player_x"), sim3.var("_player_y"),
          sim3.var("_deaths")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
