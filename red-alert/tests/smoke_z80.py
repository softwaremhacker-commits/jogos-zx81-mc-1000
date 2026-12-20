"""Smoke RED ALERT (Softsync/Quicksilva, ZX81 16K; troca declarada por GoldenEye 007, sem edicao ZX81): titulo, ajuda, D, voo, tiro/abate, kamikaze/missil, montanha/topo, onda, fim, joystick."""



import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "red-alert"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/red-alert-sg6-screen.ppm" if SG6 else
    "/tmp/red-alert-mono-screen.ppm" if MONO else
    "/tmp/red-alert-screen.ppm")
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
             "_start_skill", "_level", "_lives",
             "_ship_x", "_ship_y", "_facing",
             "_kills", "_quota", "_cam", "_won",
             "_invuln", "_alien_x", "_alien_y",
             "_alien_vy", "_alien_on", "_alien_age", "_bullet_on",
             "_missile_on", "_heights",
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







check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

def arr(sim, name, idx):
    a = symbols[name] + idx * 2
    v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v

def poke_arr(sim, name, idx, value):
    a = symbols[name] + idx * 2
    sim.m.memory[a] = value & 0xFF
    sim.m.memory[a + 1] = (value >> 8) & 0xFF

def place_alien(sim, idx, x, y):
    poke_arr(sim, "_alien_on", idx, 1)
    poke_arr(sim, "_alien_x", idx, x)
    poke_arr(sim, "_alien_y", idx, y)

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
check("D gira 1-5 de volta ao 1", sim.var("_start_skill") == 1)
tap(sim, "M")
check("teclado comeca: onda 1, vidas 3, cota 8",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_quota") == 8
      and sim.var("_facing") == 1,
      "ond=%d pos=%d,%d cota=%d" % (
          sim.var("_level"), sim.var("_ship_x"),
          sim.var("_ship_y"), sim.var("_quota")))
# voo: direita rola/avanca, esquerda vira, cima/baixo altitude
sim.poke("_invuln", 999)
x0 = sim.var("_ship_x"); cam0 = sim.var("_cam")
hold(sim, "8", 0.7)
check("8 voa p/ direita (avanca ou rola paisagem)",
      sim.var("_facing") == 1
      and (sim.var("_ship_x") > x0 or sim.var("_cam") != cam0),
      "x=%d cam=%d" % (sim.var("_ship_x"), sim.var("_cam")))
hold(sim, "5", 0.7)
check("5 vira p/ esquerda", sim.var("_facing") == -1)
hold(sim, "8", 0.4)
y0 = sim.var("_ship_y")
hold(sim, "7", 0.5)
check("7 sobe", sim.var("_ship_y") < y0,
      "y %d->%d" % (y0, sim.var("_ship_y")))
y0 = sim.var("_ship_y")
hold(sim, "6", 0.5)
check("6 desce", sim.var("_ship_y") > y0,
      "y %d->%d" % (y0, sim.var("_ship_y")))
# tiro e abate: alienigena parado a frente, na mesma altura
sim.poke("_ship_x", 28); sim.poke("_ship_y", 70)
sim.poke("_facing", 1); sim.poke("_invuln", 999)
for i in range(5):
    poke_arr(sim, "_alien_on", i, 0)
place_alien(sim, 0, 70, 66)
poke_arr(sim, "_alien_vy", 0, 0)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
ok = False
for _ in range(10):
    hold(sim, "M", 0.35)
    if sim.var("_kills") > kills0:
        ok = True; break
    place_alien(sim, 0, 70, sim.var("_ship_y") - 4)
check("M atira e abate alienigena (+100)",
      ok and sim.var("_score") >= score0 + 100,
      "abates=%d pontos=%d" % (sim.var("_kills"),
          sim.var("_score")))
# kamikaze: alienigena perto, acima da nave, mergulha (vy>0)
sim.poke("_invuln", 999)
for i in range(5):
    poke_arr(sim, "_alien_on", i, 0)
place_alien(sim, 0, sim.var("_ship_x") + 24,
            sim.var("_ship_y") - 30)
sim.run(0.6)
check("alienigena perto mergulha kamikaze",
      arr(sim, "_alien_vy", 0) > 0,
      "vy=%d ay=%d sy=%d" % (arr(sim, "_alien_vy", 0),
          arr(sim, "_alien_y", 0), sim.var("_ship_y")))
# missil: alienigena envelhecido atira
for i in range(5):
    poke_arr(sim, "_alien_on", i, 0)
    poke_arr(sim, "_missile_on", i if i < 4 else 0, 0)
place_alien(sim, 0, 100, 60)
poke_arr(sim, "_alien_age", 0, 39)
missil_visto = False
for _ in range(16):
    sim.run(0.3)
    if any(arr(sim, "_missile_on", i) for i in range(4)):
        missil_visto = True
        break
    if not arr(sim, "_alien_on", 0):
        place_alien(sim, 0, 100, 60)
check("alienigena dispara missil", missil_visto,
      str([arr(sim, "_missile_on", i) for i in range(4)]))
# montanha mortal
sim.run(1.0)
lives0 = sim.var("_lives")
sim.poke("_invuln", 0); sim.poke("_ship_y", 180)
sim.run(0.8)
check("bater na montanha custa vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 2,
      "vidas=%d" % sim.var("_lives"))
# topo mortal
sim.run(2.0)
lives0 = sim.var("_lives")
sim.poke("_invuln", 0); sim.poke("_ship_y", 20)
sim.run(0.8)
check("bater no topo custa vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 2,
      "vidas=%d" % sim.var("_lives"))
# onda: ultimo abate da cota abre onda 2 com bonus
sim.run(2.0)
sim.poke("_lives", 3); sim.poke("_invuln", 999)
sim.poke("_ship_x", 28); sim.poke("_ship_y", 70)
sim.poke("_facing", 1)
sim.poke("_kills", sim.var("_quota") - 1)
for i in range(5):
    poke_arr(sim, "_alien_on", i, 0)
place_alien(sim, 0, 70, 66)
score0 = sim.var("_score")
for _ in range(10):
    hold(sim, "M", 0.35)
    if sim.var("_level") == 2:
        break
    if sim.var("_game_state") == 2:
        place_alien(sim, 0, 70, sim.var("_ship_y") - 4)
check("cota de abates abre onda 2 com bonus",
      sim.var("_level") == 2
      and sim.var("_game_state") == 2
      and sim.var("_score") > score0,
      "ond=%d pontos=%d" % (sim.var("_level"),
          sim.var("_score")))
# fim: ultima vida e montanha
sim.run(2.0)
sim.poke("_lives", 1); sim.poke("_invuln", 0)
sim.poke("_ship_y", 180)
sim.run(2.5)
check("sem vidas a nave se perde",
      sim.var("_game_state") == 3
      and sim.var("_lives") == 0,
      "state=%d vidas=%d" % (sim.var("_game_state"),
          sim.var("_lives")))
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "M")
check("M joga de novo", sim.var("_game_state") == 2
      and sim.var("_level") == 1
      and sim.var("_lives") == 3,
      "state=%d ond=%d vidas=%d" % (sim.var("_game_state"),
          sim.var("_level"), sim.var("_lives")))
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, voa nas quatro direcoes, fogo atira
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level") == 1)
sim2.poke("_invuln", 999)
y0 = sim2.var("_ship_y")
hold(sim2, "I", 0.6)
check("joystick cima sobe", sim2.var("_ship_y") < y0,
      "y %d->%d" % (y0, sim2.var("_ship_y")))
y0 = sim2.var("_ship_y")
hold(sim2, "Q", 0.6)
check("joystick baixo (Q) desce", sim2.var("_ship_y") > y0,
      "y %d->%d" % (y0, sim2.var("_ship_y")))
hold(sim2, "Y", 0.5)
check("joystick esquerda vira", sim2.var("_facing") == -1)
hold(sim2, "1", 0.5)
check("joystick direita vira de volta",
      sim2.var("_facing") == 1)
sim2.poke("_ship_x", 28); sim2.poke("_ship_y", 70)
for i in range(5):
    poke_arr(sim2, "_alien_on", i, 0)
place_alien(sim2, 0, 70, 66)
kills0 = sim2.var("_kills")
ok = False
for _ in range(10):
    hold(sim2, "9", 0.35)
    if sim2.var("_kills") > kills0:
        ok = True; break
    place_alien(sim2, 0, 70, sim2.var("_ship_y") - 4)
check("fogo do joystick atira e abate", ok,
      "abates=%d" % sim2.var("_kills"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural com alienigenas a vista
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
sim3.poke("_invuln", 999)
hold(sim3, "8", 0.8)
for i in range(5):
    poke_arr(sim3, "_alien_on", i, 0)
place_alien(sim3, 0, 88, 52)
place_alien(sim3, 1, 104, 84)
place_alien(sim3, 2, 72, 108)
sim3.run(0.5)
check("partida natural em andamento",
      sim3.var("_game_state") == 2
      and sim3.var("_level") == 1,
      "state=%d ond=%d" % (sim3.var("_game_state"),
          sim3.var("_level")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
