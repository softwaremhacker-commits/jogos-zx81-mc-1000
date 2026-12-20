"""Smoke SUBSTRIKE (Sinclair Cassette 4, 1981, ZX81; troca declarada por Fallout, sem edicao ZX81): titulo, ajuda, D, movimento, afundar, erro/sonar, torpedo, patrulha, fim, joystick."""


import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "substrike"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/substrike-sg6-screen.ppm" if SG6 else
    "/tmp/substrike-mono-screen.ppm" if MONO else
    "/tmp/substrike-screen.ppm")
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
             "_start_skill", "_patrol", "_hull",
             "_subs_left", "_sunk", "_charges",
             "_px", "_py", "_moves", "_drops",
             "_nearest", "_won", "_torp_active",
             "_torp_x", "_torp_y", "_torp_timer",
             "_sub_grid", "_visited",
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


def geti(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def find_sub(sim):
    for i in range(120):
        if sim.var_idx("_sub_grid", i) == 1:
            return i % 12, i // 12
    return None


def find_empty(sim):
    for i in range(120):
        if sim.var_idx("_sub_grid", i) == 0:
            return i % 12, i // 12
    return None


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
check("teclado comeca: patrulha 1, 10 subs, casco 3",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_patrol") == 1
      and sim.var("_subs_left") == 10
      and sim.var("_hull") == 3
      and sim.var("_px") == 5 and sim.var("_py") == 9
      and sim.var("_charges") == 32,
      "pat=%d subs=%d pos=%d,%d cargas=%d" % (
          sim.var("_patrol"), sim.var("_subs_left"),
          sim.var("_px"), sim.var("_py"),
          sim.var("_charges")))
tap(sim, "8")
check("8 move fragata p/ direita", sim.var("_px") == 6)
tap(sim, "5")
check("5 move fragata p/ esquerda", sim.var("_px") == 5)
tap(sim, "7")
check("7 move fragata p/ cima", sim.var("_py") == 8)
tap(sim, "6")
check("6 move fragata p/ baixo", sim.var("_py") == 9)
# afunda um submarino: teleporta p/ cima dele e lanca
sx, sy = find_sub(sim)
sim.poke("_px", sx); sim.poke("_py", sy)
tap(sim, "M")
check("carga afunda submarino, pontos sobem",
      sim.var("_sunk") == 1
      and sim.var("_subs_left") == 9
      and sim.var("_score") >= 200
      and sim.var_idx("_sub_grid", sy * 12 + sx) == 2,
      "afundados=%d subs=%d pontos=%d" % (
          sim.var("_sunk"), sim.var("_subs_left"),
          sim.var("_score")))
# erro: numero de distancia na casa e torpedo lancado
ex, ey = find_empty(sim)
sim.poke("_px", ex); sim.poke("_py", ey)
drops0 = sim.var("_drops")
tap(sim, "M")
check("erro marca distancia e atrai torpedo",
      sim.var("_drops") == drops0 + 1
      and sim.var("_torp_active") == 1
      and sim.var("_torp_x") == ex
      and sim.var("_torp_y") == ey
      and sim.var_idx("_visited", ey * 12 + ex) > 1
      and sim.var("_nearest") > 0,
      "sonar=%d torp=%d,%d" % (sim.var("_nearest"),
          sim.var("_torp_x"), sim.var("_torp_y")))
# sai da casa miradia: torpedo erra
sim.poke("_torp_timer", 1)
tap(sim, "8" if ex < 11 else "5")
check("sair da casa faz torpedo errar",
      sim.var("_torp_active") == 0
      and sim.var("_hull") == 3)
# ficar na casa: torpedo acerta o casco
ex, ey = find_empty(sim)
sim.poke("_px", ex); sim.poke("_py", ey)
tap(sim, "M")
sim.poke("_torp_timer", 1)
tap(sim, "M")
check("ficar na casa faz torpedo acertar",
      sim.var("_hull") == 2,
      "casco=%d" % sim.var("_hull"))
# limpa a patrulha: ultimo submarino
sim.poke("_subs_left", 1)
sx, sy = find_sub(sim)
sim.poke("_px", sx); sim.poke("_py", sy)
tap(sim, "M")
check("afundar o ultimo abre patrulha 2 com 10 subs",
      sim.var("_patrol") == 2
      and sim.var("_subs_left") == 10
      and sim.var("_game_state") == 2,
      "pat=%d subs=%d" % (sim.var("_patrol"),
          sim.var("_subs_left")))
# fim de jogo: casco 1 e torpedo acerta
sim.poke("_hull", 1)
ex, ey = find_empty(sim)
sim.poke("_px", ex); sim.poke("_py", ey)
tap(sim, "M")
sim.poke("_torp_timer", 1)
tap(sim, "M")
check("casco destruido encerra a patrulha",
      sim.var("_game_state") == 3 and sim.var("_won") == 0
      and sim.var("_hull") == 0,
      "state=%d casco=%d" % (sim.var("_game_state"),
          sim.var("_hull")))
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "M")
check("M joga de novo", sim.var("_game_state") == 2
      and sim.var("_patrol") == 1
      and sim.var("_hull") == 3,
      "state=%d pat=%d casco=%d" % (sim.var("_game_state"),
          sim.var("_patrol"), sim.var("_hull")))
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, move nas 4 direcoes, fogo lanca carga
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_patrol") == 1)
hold(sim2, "1", 0.3)
check("joystick direita move fragata", sim2.var("_px") == 6,
      "px=%d" % sim2.var("_px"))
hold(sim2, "Y", 0.3)
check("joystick esquerda move fragata", sim2.var("_px") == 5)
hold(sim2, "I", 0.3)
check("joystick cima move fragata", sim2.var("_py") == 8)
hold(sim2, "Q", 0.3)
check("joystick baixo (Q) move fragata", sim2.var("_py") == 9)
tap(sim2, "9")
check("fogo lanca carga de profundidade",
      sim2.var("_drops") == 1
      and sim2.var("_charges") == 31,
      "lanc=%d cargas=%d" % (sim2.var("_drops"),
          sim2.var("_charges")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
tap(sim3, "7")
tap(sim3, "8")
tap(sim3, "M")
sim3.run(1.0)
check("partida natural em andamento",
      sim3.var("_game_state") == 2
      and sim3.var("_patrol") == 1
      and sim3.var("_drops") == 1,
      "state=%d lanc=%d" % (sim3.var("_game_state"),
          sim3.var("_drops")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
