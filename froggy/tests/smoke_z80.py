#!/usr/bin/env python3
"""Smoke FROGGY (substituto de Dishonored, sem edicao ZX81). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes: ajuda, nivel, pausa, saltos, atravessa estrada e rio enchendo as 5 casas ate a tela 2, titulo e joystick completo (Q = baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "froggy"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/froggy-sg6-screen.ppm" if SG6 else
    "/tmp/froggy-mono-screen.ppm" if MONO else
    "/tmp/froggy-screen.ppm")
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
for name in ("_game_state", "_difficulty", "_score",
             "_lives", "_level", "_frog_x", "_frog_row",
             "_hop_cd", "_homes", "_homes_filled",
             "_croc_home", "_time_left", "_deaths",
             "_baby_carried", "_msg", "_lane_w", "_lane_state", "_lane_dir",
             "_obj_x", "_paused", "_frame_no", "_demo_t",
             "_control_joystick_mode",
             "_frame_wait", "_ticks", "__BSS_END_head"):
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
    sim.pressed[line] |= mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] &= ~mask


def press_until(sim, ch, cond, tries=10):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


def tap_until(sim, ch, cond, tries=12):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.25)
        sim.run(0.25)
    return cond()


def combo_pause(sim, want):
    for _ in range(10):
        if sim.var("_paused") == want:
            return True
        hold_key(sim, "9")
        hold_key(sim, "Q")
        sim.run(0.6)
        release(sim, "9")
        release(sim, "Q")
        sim.run(0.6)
    return sim.var("_paused") == want


def pause(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 1)
    return press_until(sim, "P", lambda: sim.var("_paused") == 1)


def resume(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 0)
    return press_until(sim, "P", lambda: sim.var("_paused") == 0)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def hold_until(sim, keys, cond, timeout=8.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok


def tap(sim, ch):
    # SG6 redesenha mais devagar (blocos): toque mais longo,
    # mesmo roteiro nas tres versoes
    d = 0.6 if SG6 else 0.25
    if SG6:
        sim.run(0.5)   # deixa o redesenho SG6 terminar
    sim.press(ch, d)
    sim.run(d)







def idle_snapshot(sim):
    # avanca em passos finos ate o PC entrar no frame_wait:
    # nesse ponto o desenho do quadro ja terminou (importa
    # no SG6, que desenha devagar elemento a elemento)
    fw = symbols["_frame_wait"]
    for _ in range(40000):
        sim.m.ticks_to_stop = 3000
        sim.m.run()
        if fw <= sim.m.pc < fw + 0x60:
            sim.m.on_handle_active_int()
            return True
        sim.m.on_handle_active_int()
    return False


def go(sim, ch, cond):
    return press_until(sim, ch, cond, tries=14)


sim = Sim()
sim.run(2.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0)
cols = sim.colors()
check("titulo desenhado", sum(1 for c in cols if c > 50) >= 2,
      str(cols))
sim.run(1.0)
idle_snapshot(sim)
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

check("ajuda", go(sim, "H",
      lambda: sim.var("_game_state") == 1))
check("volta ao titulo", go(sim, "M",
      lambda: sim.var("_game_state") == 0))
d0 = sim.var("_difficulty")
check("D troca nivel",
      go(sim, "D", lambda: sim.var("_difficulty") != d0),
      str(sim.var("_difficulty")))
while sim.var("_difficulty") != 1:
    cur = sim.var("_difficulty")
    go(sim, "D", lambda c=cur: sim.var("_difficulty") != c)

check("inicio teclado",
      go(sim, "M", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 0))
sim.run(0.8)
idle_snapshot(sim)
save_images(sim, PPM, PREVIEW)
check("sapo na partida", sim.var("_frog_row") == 9
      and sim.var("_lives") == 5,
      "vidas=%d" % sim.var("_lives"))

check("pausa P", pause(sim))
check("retoma P", resume(sim))


def hop_key(sim, ch):
    # SG6 redesenha mais devagar: toque mais longo,
    # mesmo roteiro nas tres versoes
    d = 0.5 if SG6 else 0.2
    hold_key(sim, ch)
    sim.run(d)
    release(sim, ch)
    sim.run(d / 2)


def hop_until(ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        hop_key(sim, ch)
    return cond()


x0 = sim.var("_frog_x")
check("5 salta p/ esquerda",
      hop_until("5", lambda: sim.var("_frog_x") < x0),
      "x=%d" % sim.var("_frog_x"))
check("8 salta p/ direita",
      hop_until("8", lambda: sim.var("_frog_x") >= x0),
      "x=%d" % sim.var("_frog_x"))


def objx(lane, i):
    return arr(sim, "_obj_x", lane * 2 + i)


def lane_w(lane):
    return arr(sim, "_lane_w", lane)


def supported_at(lane, x, inset=0):
    if arr(sim, "_lane_state", lane) == 2:
        return False
    cx = x + 4
    for i in range(2):
        if objx(lane, i) + inset <= cx \
                < objx(lane, i) + lane_w(lane) - inset:
            return True
    return False


def road_safe(lane, x, margin):
    # margem so do lado de onde o veiculo vem
    d = arr(sim, "_lane_dir", lane)
    for i in range(2):
        ox = objx(lane, i)
        lo = ox - margin if d > 0 else ox - 2
        hi = ox + lane_w(lane) + 2 if d > 0 \
            else ox + lane_w(lane) + margin
        if x + 7 > lo and x + 1 < hi:
            return False
    return True


def turtle_late(lane):
    return (arr(sim, "_lane_state", lane) == 1
            and sim.var("_frame_no") % 120 > 80)


def campaign(sim):
    campaign.last_deaths = sim.var("_deaths")
    campaign.last_homes = sim.var("_homes_filled")
    campaign.last_row = 9
    campaign.last_x = 60
    # joga de verdade: espera apoio no rio e brecha na
    # estrada, enche as 5 casas e entra na tela 2
    for _ in range(14000):
        if sim.var("_level") >= 2:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_hop_cd") > 0:
            sim.run(0.05)
            continue
        if sim.var("_deaths") != campaign.last_deaths:
            campaign.last_deaths = sim.var("_deaths")
            m = bytes(sim.m.memory[symbols["_msg"]:
                                   symbols["_msg"] + 20])
            print("  morte", campaign.last_deaths,
                  "vidas", sim.var("_lives"),
                  m.split(b"\0")[0],
                  "ultima fileira", campaign.last_row,
                  "x", campaign.last_x,
                  "tempo", sim.var("_time_left"))
        if sim.var("_homes_filled") != campaign.last_homes:
            campaign.last_homes = sim.var("_homes_filled")
            print("  casa cheia", campaign.last_homes,
                  "pts", sim.var("_score"))
        row = sim.var("_frog_row")
        x = sim.var("_frog_x")
        campaign.last_row = row
        campaign.last_x = x
        # casa alvo: vazia, sem jacare, mais perto
        target = None
        for i in range(5):
            if arr(sim, "_homes", i) == 0 \
                    and i != sim.var("_croc_home"):
                tx = 12 + i * 24
                if target is None or abs(tx - x) < abs(target - x):
                    target = tx
        if target is None:
            target = 60
        act = None
        if 1 <= row <= 4 and (x > 112 or x < 8):
            # nao deixar a correnteza levar o sapo
            if row == 1 and abs(x - target) <= 8:
                act = "7"
            elif x > 112 and supported_at(row - 1, x - 8, 4):
                act = "5"
            elif x < 8 and supported_at(row - 1, x + 8, 4):
                act = "8"
            elif row == 4:
                act = "6"
            elif supported_at(row, x, 3):
                act = "6"
        if act is None and row == 9:
            if road_safe(6, x, 18):
                act = "7"
            elif x < target:
                act = "8"
            elif x > target:
                act = "5"
        elif act is None and row >= 6:      # estrada
            lane = row - 2
            if row == 6:
                act = "7"                   # margem segura
            elif road_safe(lane - 1, x, 18):
                act = "7"
            elif not road_safe(lane, x, 16):
                if road_safe(lane - 1, x, 6):
                    act = "7"
                elif row < 8 and road_safe(lane + 1, x, 12):
                    act = "6"
                elif row == 8:
                    act = "6"               # volta a partida
                else:
                    act = "5" if x > 60 else "8"
        elif act is None and row == 5:      # margem
            if supported_at(3, x, 4) and not turtle_late(3):
                act = "7"
            elif x < target - 4:
                act = "8"
            elif x > target + 4:
                act = "5"
            else:
                # anda ate alinhar com o objeto de cima
                best = None
                for i in range(2):
                    cx = objx(3, i) + lane_w(3) // 2 - 4
                    if best is None or abs(cx - x) < abs(best - x):
                        best = cx
                if best is not None and best > x + 4:
                    act = "8"
                elif best is not None and best < x - 4:
                    act = "5"
        elif act is None and row >= 2:      # rio
            lane = row - 1
            if supported_at(lane - 1, x, 3) \
                    and not turtle_late(lane - 1):
                act = "7"
            elif turtle_late(lane) and supported_at(lane - 1, x):
                act = "7"
            else:
                # desliza sobre o apoio rumo ao objeto de cima
                best = None
                for i in range(2):
                    cx = objx(lane - 1, i) + lane_w(lane - 1) // 2 - 4
                    if best is None or abs(cx - x) < abs(best - x):
                        best = cx
                if best is not None and best > x + 4 \
                        and supported_at(lane, x + 8, 6):
                    act = "8"
                elif best is not None and best < x - 4 \
                        and supported_at(lane, x - 8, 6):
                    act = "5"
        elif act is None and row == 1:      # topo
            if abs(x - target) <= 8:
                act = "7"
            elif x < target and supported_at(0, x + 8, 6):
                act = "8"
            elif x > target and supported_at(0, x - 8, 6):
                act = "5"
        if act:
            hop_key(sim, act)
        else:
            sim.run(0.07)
    return sim.var("_level") >= 2


check("encheu as 5 casas, tela 2", campaign(sim),
      "tela=%d pts=%d vidas=%d mortes=%d casas=%d"
      % (sim.var("_level"), sim.var("_score"),
         sim.var("_lives"), sim.var("_deaths"),
         sim.var("_homes_filled")))
check("pontos da travessia", sim.var("_score") >= 500,
      "pts=%d" % sim.var("_score"))
idle_snapshot(sim)
save_images(sim, PPM.replace(".ppm", "-tela2.ppm"),
            "/tmp/froggy-tela2.png")

check("X volta ao titulo",
      go(sim, "X", lambda: sim.var("_game_state") == 0))

# joystick: fogo comeca, Y/1 lados, I sobe, Q desce
# (baixo joy1), combo pausa, fogo salta p/ cima
check("inicio joystick",
      go(sim, "9", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 1))
sim.run(0.5)
x0 = sim.var("_frog_x")
check("Y salta p/ esquerda",
      hop_until("Y", lambda: sim.var("_frog_x") < x0),
      "x=%d" % sim.var("_frog_x"))
check("1 salta p/ direita",
      hop_until("1", lambda: sim.var("_frog_x") >= x0),
      "x=%d" % sim.var("_frog_x"))


def wait_road_gap():
    for _ in range(200):
        if road_safe(6, sim.var("_frog_x"), 18):
            return True
        sim.run(0.1)
    return False


check("brecha na estrada", wait_road_gap())
check("I salta p/ cima",
      hop_until("I", lambda: sim.var("_frog_row") == 8),
      "fileira=%d" % sim.var("_frog_row"))
check("Q desce (baixo joy1)",
      hop_until("Q", lambda: sim.var("_frog_row") == 9),
      "fileira=%d" % sim.var("_frog_row"))
check("fogo+baixo pausa", pause(sim))
check("fogo+baixo retoma", resume(sim))
wait_road_gap()
check("fogo salta p/ cima",
      hop_until("9", lambda: sim.var("_frog_row") == 8),
      "fileira=%d" % sim.var("_frog_row"))
hop_until("Q", lambda: sim.var("_frog_row") == 9)

check("sem violacao de direcao AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

failed = checks.count(False)
print("SMOKE TEST:", "OK" if failed == 0 else
      "FALHOU (%d de %d)" % (failed, len(checks)),
      BIN, "checks=%d" % len(checks))
sys.exit(1 if failed else 0)
