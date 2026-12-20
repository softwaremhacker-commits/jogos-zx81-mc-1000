"""Smoke PENNY SHOOT (moedas) (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "penny-shoot"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/penny-shoot-sg6-screen.ppm" if SG6 else
    "/tmp/penny-shoot-mono-screen.ppm" if MONO else
    "/tmp/penny-shoot-screen.ppm")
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
             "_games", "_frame_no", "_diff_opt",
             "_mode_opt", "_first_opt", "_robot_x",
             "_bullet_on", "_hits_no", "_misses_no",
             "_shots_no", "_spawned_no", "_active_no",
             "_quota_no", "_lives_left", "_level_no",
             "_end_reason", "_wins_no", "_losses_no",
             "_last_hit_val", "_illegal_no",
             "_penny_x", "_penny_y", "_penny_val",
             "_penny_on", "_control_joystick_mode", "_ev_char", "_ev_prev",
             "__BSS_END_head"):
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
        self.ay_regs[7] = 0xFF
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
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
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.45); sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.35); sim.run(0.6)


def arr(sim, name):
    base = symbols[name]
    out = []
    for i in range(6):
        v = sim.m.memory[base + i * 2] | \
            (sim.m.memory[base + i * 2 + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def conservation(sim):
    on = arr(sim, "_penny_on")
    return (sim.var("_spawned_no") ==
            sim.var("_hits_no") + sim.var("_misses_no")
            + sum(1 for v in on if v)
            and sim.var("_active_no") ==
            sum(1 for v in on if v))


def aim_and_fire(sim, joy=False):
    """alinha o robo sob a moeda mais baixa e atira"""
    for _ in range(60):
        if sim.var("_game_state") != 2:
            return False
        on = arr(sim, "_penny_on")
        xs = arr(sim, "_penny_x")
        ys = arr(sim, "_penny_y")
        cand = [i for i in range(6) if on[i]]
        if not cand:
            sim.run(0.5)
            continue
        i = max(cand, key=lambda k: ys[k])
        target = xs[i] - 2
        if target < 0:
            target = 0
        if target > 112:
            target = 112
        rx = sim.var("_robot_x")
        if abs(rx - target) <= 4:
            hold(sim, "9" if joy else "M", 0.35)
            sim.run(0.8)
            return True
        if rx < target:
            hold(sim, "1" if joy else "P", 0.12)
        else:
            hold(sim, "Y" if joy else "O", 0.12)
        sim.run(0.08)
    return False


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/penny-title.ppm", PREVIEW_TITLE)

# opcoes: A velocidade (default 1 normal)
tap_fast(sim, "A"); check("A rapida", sim.var("_diff_opt") == 2)
tap_fast(sim, "A"); tap_fast(sim, "A")
check("A lenta", sim.var("_diff_opt") == 0)
# Z meta (default 1=10)
tap_fast(sim, "Z"); check("Z meta 15", sim.var("_mode_opt") == 2)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z meta 5", sim.var("_mode_opt") == 0)
# 2 vidas (default 1=5)
tap_fast(sim, "2"); check("2 vidas 8", sim.var("_first_opt") == 2)
tap_fast(sim, "2"); tap_fast(sim, "2")
check("2 vidas 3", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(1.5)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("meta 5 e 3 vidas aplicadas",
      sim.var("_quota_no") == 5
      and sim.var("_lives_left") == 3)
check("moeda inicial ativa e conservacao",
      sim.var("_active_no") >= 1 and conservation(sim),
      "spawn=%d ativas=%d" % (sim.var("_spawned_no"),
                              sim.var("_active_no")))
vals = [v for v, o in zip(arr(sim, "_penny_val"),
                          arr(sim, "_penny_on")) if o]
check("valores das moedas em 1/2/5",
      all(v in (1, 2, 5) for v in vals), str(vals))
xs = [v for v, o in zip(arr(sim, "_penny_x"),
                        arr(sim, "_penny_on")) if o]
check("moedas dentro da tela",
      all(0 <= v <= 116 for v in xs), str(xs))
sim.run(1.0); save_images(sim, PPM, PREVIEW)

rx0 = sim.var("_robot_x")
hold(sim, "Q", 0.4); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_robot_x") == rx0)
hold(sim, "O", 0.5); sim.run(0.2)
check("O move p/ esquerda", sim.var("_robot_x") < rx0)
rx1 = sim.var("_robot_x")
hold(sim, "P", 0.5); sim.run(0.2)
check("P move p/ direita", sim.var("_robot_x") > rx1)

# acerta moedas ate a meta 5 (lenta, 3 vidas)
for _ in range(14):
    if sim.var("_game_state") != 2:
        break
    aim_and_fire(sim)
check("meta de 5 acertos vence",
      sim.var("_hits_no") >= 5
      and sim.var("_game_state") == 5
      and sim.var("_end_reason") == 1,
      "acertos=%d tiros=%d perdas=%d estado=%d"
      % (sim.var("_hits_no"), sim.var("_shots_no"),
         sim.var("_misses_no"), sim.var("_game_state")))
check("conservacao das moedas no fim",
      conservation(sim),
      "spawn=%d acertos=%d perdas=%d ativas=%d"
      % (sim.var("_spawned_no"), sim.var("_hits_no"),
         sim.var("_misses_no"), sim.var("_active_no")))
check("pontos com bonus de 200",
      sim.var("_score") >= 250
      and sim.var("_hi_score") == sim.var("_score"),
      "pontos=%d" % sim.var("_score"))
check("vitoria registrada",
      sim.var("_wins_no") == 1
      and sim.var("_losses_no") == 0)

sim.run(4.0)
tap_fast(sim, "M"); sim.run(5.0)
check("M volta ao titulo apos fim",
      sim.var("_game_state") == 0)
sim.run(1.0)
tap_fast(sim, "M"); sim.run(5.0)
check("nova partida jogando",
      sim.var("_game_state") == 2
      and sim.var("_hits_no") == 0)
hold(sim, "T", 2.0); sim.run(1.0)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 2.0); sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# derrota: turbo, 3 vidas, sem atirar
sim3 = Sim(); sim3.run(2.0)
tap_fast(sim3, "A"); tap_fast(sim3, "A")   # turbo
for _ in range(3):
    tap_fast(sim3, "2")                    # 3 vidas
tap_fast(sim3, "M"); sim3.run(1.0)
for _ in range(30):
    if sim3.var("_game_state") != 2:
        break
    sim3.run(1.0)
check("moedas no chao esgotam vidas",
      sim3.var("_misses_no") >= 3
      and sim3.var("_lives_left") <= 0
      and sim3.var("_game_state") == 5
      and sim3.var("_end_reason") == 2
      and sim3.var("_losses_no") == 1,
      "perdas=%d vidas=%d estado=%d"
      % (sim3.var("_misses_no"), sim3.var("_lives_left"),
         sim3.var("_game_state")))
check("conservacao na derrota", conservation(sim3))

# joystick: comeca, move e acerta
sim2 = Sim(); sim2.run(2.0)
for _ in range(3):
    tap_fast(sim2, "A")                    # lenta
tap_fast(sim2, "9"); sim2.run(1.5)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
rx0 = sim2.var("_robot_x")
hold(sim2, "Y", 0.5); sim2.run(0.2)
check("joy Y move p/ esquerda",
      sim2.var("_robot_x") < rx0)
for _ in range(8):
    if sim2.var("_hits_no") >= 1:
        break
    aim_and_fire(sim2, joy=True)
check("joy fogo acerta moeda",
      sim2.var("_hits_no") >= 1
      and sim2.var("_shots_no") >= 1
      and sim2.var("_score") >= 10,
      "acertos=%d tiros=%d pontos=%d"
      % (sim2.var("_hits_no"), sim2.var("_shots_no"),
         sim2.var("_score")))
sim2.run(1.5)
check("conservacao no joystick", conservation(sim2), "spawn=%d ac=%d pe=%d at=%d on=%s"%(sim2.var("_spawned_no"),sim2.var("_hits_no"),sim2.var("_misses_no"),sim2.var("_active_no"),arr(sim2,"_penny_on")))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
