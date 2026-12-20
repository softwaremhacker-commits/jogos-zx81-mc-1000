#!/usr/bin/env python3
"""Smoke PRIVATEER (substituto de Elden Ring, sem edicao ZX81). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes: cala a bateria ajustando elevacao/atraso, persegue e segura o alcance dos 5 corsarios e vence o duelo mirando 1-9 quando os canhoes estao prontos."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "privateer"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/privateer-sg6-screen.ppm" if SG6 else
    "/tmp/privateer-mono-screen.ppm" if MONO else
    "/tmp/privateer-screen.ppm")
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
for name in ("_game_state", "_difficulty", "_hull",
             "_score", "_win_flag", "_elevation",
             "_fuse_delay", "_dist_yards", "_battery_hp",
             "_shots", "_ship_x", "_ship_y", "_priv_x",
             "_priv_y", "_caught", "_hold_t", "_wind",
             "_aim", "_priv_pos", "_guns_ready",
             "_enemy_hp", "_paused", "_frame_no",
             "_demo_t", "_control_joystick_mode",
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
        if fw <= sim.m.pc < fw + 0x60:
            return True
        sim.m.ticks_to_stop = 3000
        sim.m.run()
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
# volta ao nivel 1 para a campanha caber no roteiro
while sim.var("_difficulty") != 1:
    cur = sim.var("_difficulty")
    go(sim, "D", lambda c=cur: sim.var("_difficulty") != c)

check("inicio teclado",
      go(sim, "M", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 0))
idle_snapshot(sim)
save_images(sim, PPM, PREVIEW)

# fase 1: ajusta elevacao ate a distancia (atraso 5 = neutro)
def set_elevation(sim, up, down):
    for _ in range(80):
        e = sim.var("_elevation")
        dist = sim.var("_dist_yards")
        if abs(e - dist) <= 1:
            return True
        key = up if e < dist else down
        if abs(e - dist) <= 6:
            sim.press(key, 0.5); sim.run(0.4)  # perto: toque unico
        else:
            hold_until(sim, [key],
                       lambda e=e: sim.var("_elevation") != e,
                       timeout=5.0)
    return abs(sim.var("_elevation")
               - sim.var("_dist_yards")) <= 3

check("elevacao ajustada", set_elevation(sim, "7", "6"),
      "elev=%d dist=%d" % (sim.var("_elevation"),
                            sim.var("_dist_yards")))
# atraso: 5 -> 6 -> 5 (esq/dir), conferindo as duas teclas
check("8 sobe atraso",
      go(sim, "8", lambda: sim.var("_fuse_delay") == 6))
check("5 desce atraso",
      go(sim, "5", lambda: sim.var("_fuse_delay") == 5))

check("pausa P", pause(sim))
check("retoma P", resume(sim))

# atira ate calar a bateria (3 acertos no nivel 1)
for i in range(6):
    if sim.var("_game_state") == 3:
        break
    hp = sim.var("_battery_hp")
    go(sim, "M",
       lambda hp=hp: sim.var("_battery_hp") != hp
       or sim.var("_game_state") == 3)
check("bateria calada, fase 2",
      sim.var("_game_state") == 3,
      "tiros=%d casco=%d" % (sim.var("_shots"),
                             sim.var("_hull")))
idle_snapshot(sim)
save_images(sim, PPM.replace(".ppm", "-hunt.ppm"),
            "/tmp/privateer-hunt.png")

# fase 2: persegue e segura o alcance dos 5 corsarios
def steer(sim, keys):
    # keys: dict direcao->tecla; le posicoes e anda
    for _ in range(200):
        if sim.var("_game_state") != 3:
            return True
        # mira um ponto acima do corsario: dentro do
        # alcance (24) mas fora da colisao (8)
        dx = sim.var("_priv_x") - sim.var("_ship_x")
        dy = (sim.var("_priv_y") - 16) - sim.var("_ship_y")
        if abs(dx) <= 10 and abs(dy) <= 8:
            sim.run(0.4)      # segura o alcance
            continue
        if abs(dx) > 10:
            k = keys["R"] if dx > 0 else keys["L"]
        elif abs(dy) > 8:
            k = keys["D"] if dy > 0 else keys["U"]
        else:
            sim.run(0.4)
            continue
        hold_key(sim, k)
        sim.run(0.35)
        release(sim, k)
        sim.run(0.1)
    return sim.var("_game_state") != 3

check("cinco corsarios alcancados, fase 3",
      steer(sim, {"L": "5", "R": "8", "U": "7", "D": "6"})
      and sim.var("_game_state") == 4
      and sim.var("_caught") == 5,
      "caught=%d casco=%d" % (sim.var("_caught"),
                              sim.var("_hull")))
idle_snapshot(sim)
save_images(sim, PPM.replace(".ppm", "-duel.ppm"),
            "/tmp/privateer-duel.png")

# fase 3: espera o imediato, mira e atira ate afundar
for i in range(8):
    if sim.var("_game_state") == 5:
        break
    wait_until(sim, lambda: sim.var("_guns_ready") == 1
               or sim.var("_game_state") == 5, timeout=15.0)
    if sim.var("_game_state") == 5:
        break
    # mira direta pela tecla do digito 1-9 (5/8 tambem
    # sao digitos: nao servem de esquerda/direita aqui)
    for _ in range(12):
        if sim.var("_aim") == sim.var("_priv_pos"):
            break
        go(sim, str(sim.var("_priv_pos")),
           lambda: sim.var("_aim") == sim.var("_priv_pos"))
    hp = sim.var("_enemy_hp")
    go(sim, "M",
       lambda hp=hp: sim.var("_enemy_hp") != hp
       or sim.var("_game_state") == 5)
check("duelo vencido", sim.var("_game_state") == 5
      and sim.var("_win_flag") == 1,
      "casco=%d pts=%d" % (sim.var("_hull"),
                           sim.var("_score")))
check("volta ao titulo",
      go(sim, "M", lambda: sim.var("_game_state") == 0))

# joystick: fogo comeca, I/Q elevacao, Y/1 atraso,
# combo pausa, fogo atira
check("inicio joystick",
      go(sim, "9", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 1))
e0 = sim.var("_elevation")
check("I sobe elevacao",
      go(sim, "I", lambda: sim.var("_elevation") > e0))
check("Q desce elevacao (baixo joy1)",
      go(sim, "Q", lambda: sim.var("_elevation") <= e0))
check("1 sobe atraso",
      go(sim, "1", lambda: sim.var("_fuse_delay") == 6))
check("Y desce atraso",
      go(sim, "Y", lambda: sim.var("_fuse_delay") == 5))
check("fogo+baixo pausa", pause(sim))
check("fogo+baixo retoma", resume(sim))
check("elevacao joystick", set_elevation(sim, "I", "Q"),
      "elev=%d dist=%d" % (sim.var("_elevation"),
                            sim.var("_dist_yards")))
hp = sim.var("_battery_hp")
check("fogo atira no joystick",
      go(sim, "9", lambda: sim.var("_battery_hp") != hp
         or sim.var("_game_state") == 3))

check("sem violacao de direcao AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

failed = checks.count(False)
print("SMOKE TEST:", "OK" if failed == 0 else
      "FALHOU (%d de %d)" % (failed, len(checks)),
      BIN, "checks=%d" % len(checks))
sys.exit(1 if failed else 0)
