#!/usr/bin/env python3
"""Smoke test do ADMIRAL GRAF SPEE (ZX81, Temptation; troca declarada do Green Beret, sem edicao ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel 1-3, inicio teclado, velocidade/rumo no mapa, busca abrindo a vista tatica, canhoes, torpedo afundando, Altmark reabastecendo, cruzador revidando, vitoria no oitavo, sem combustivel, pausa, A, M de novo, X e joystick (fogo comeca e busca, I/Q velocidade, Y/1 rumo, cima+fogo torpedo, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "admiral-graf-spee"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/grafspee-sg6-screen.ppm" if SG6 else
    "/tmp/grafspee-mono-screen.ppm" if MONO else
    "/tmp/grafspee-screen.ppm")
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
for name in ("_game_state", "_start_level",
             "_paused", "_frame_no", "_won",
             "_score", "_level", "_fuel",
             "_shells", "_torps", "_damage",
             "_sunk", "_phase", "_px", "_py",
             "_heading", "_speed", "_bearing",
             "_distance", "_enemy_hp", "_enemy_type",
             "_shots", "_hits", "_torps_fired",
             "_resupplies", "_contact_x", "_contact_y",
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




check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com nivel 1 e estoques",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_fuel") == 100
      and sim.var("_shells") == 90
      and sim.var("_torps") == 4
      and sim.var("_sunk") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "cores=%s" % (sim.colors(),))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda o nivel", sim.var("_start_level") == 2)
press_until(sim, "D", lambda: sim.var("_start_level") == 1,
            tries=16)
check("D gira 1-3 e volta", sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca no mapa",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_phase") == 0
      and sim.var("_speed") == 0
      and sim.var("_score") == 0)
tap(sim, "7")
tap(sim, "7")
check("7 aumenta a velocidade", sim.var("_speed") >= 2,
      "vel=%d" % sim.var("_speed"))
y0 = sim.var("_py")
check("navio navega para o norte",
      wait_until(sim, lambda: sim.var("_py") < y0 - 3, 8.0),
      "y=%d->%d" % (y0, sim.var("_py")))
tap(sim, "8")
check("8 vira o rumo", sim.var("_heading") != 0,
      "rumo=%d" % sim.var("_heading"))
for _try in range(4):
    if sim.var("_heading") == 0:
        break
    tap(sim, "5")
check("5 vira de volta", sim.var("_heading") == 0)
tap(sim, "6")
tap(sim, "6")
check("6 reduz a velocidade", sim.var("_speed") == 0,
      "vel=%d" % sim.var("_speed"))
# aproxima de um cargueiro e busca com o fogo
sim.poke("_px", 64)
sim.poke("_py", 100)
poke_arr(sim, "_contact_x", 0, 64)
poke_arr(sim, "_contact_y", 0, 96)
press_until(sim, "M", lambda: sim.var("_phase") == 1)
check("fogo no mapa abre a vista tatica",
      sim.var("_phase") == 1
      and sim.var("_enemy_type") == 0
      and sim.var("_enemy_hp") == 30)
# captura fora do redesenho periodico do painel
wait_until(sim, lambda: 8 <= sim.var("_frame_no") % 30 <= 14)
sim.run(0.2)
save_images(sim, PPM, PREVIEW)
sim.poke("_bearing", 0)
sim.poke("_distance", 3000)
sh0 = sim.var("_shells")
tap(sim, "M")
check("canhoes atiram e acertam",
      wait_until(sim, lambda: sim.var("_shots") >= 1, 8.0)
      and sim.var("_shells") == sh0 - 6
      and sim.var("_hits") >= 1
      and sim.var("_enemy_hp") < 30,
      "balas=%d hp=%d" % (sim.var("_shells"),
                          sim.var("_enemy_hp")))
sim.poke("_bearing", 0)
tap(sim, "B")
check("B lanca torpedo",
      wait_until(sim, lambda: sim.var("_torps_fired") >= 1,
                 8.0)
      and sim.var("_torps") == 3)
check("torpedo afunda e volta ao mapa",
      wait_until(sim, lambda: sim.var("_sunk") >= 1, 12.0)
      and sim.var("_phase") == 0
      and sim.var("_score") >= 500,
      "af=%d pontos=%d" % (sim.var("_sunk"),
                           sim.var("_score")))
# Altmark reabastece
sim.poke("_fuel", 40)
sim.poke("_shells", 30)
sim.poke("_torps", 1)
sim.poke("_damage", 50)
poke_arr(sim, "_contact_x", 4, sim.var("_px"))
poke_arr(sim, "_contact_y", 4, sim.var("_py"))
press_until(sim, "M",
            lambda: sim.var("_resupplies") >= 1)
check("Altmark reabastece e repara",
      sim.var("_fuel") == 100
      and sim.var("_shells") == 120
      and sim.var("_torps") == 6
      and sim.var("_damage") == 30,
      "comb=%d dano=%d" % (sim.var("_fuel"),
                           sim.var("_damage")))
# cruzador armado revida
poke_arr(sim, "_contact_x", 3, sim.var("_px"))
poke_arr(sim, "_contact_y", 3, sim.var("_py") - 4)
press_until(sim, "M", lambda: sim.var("_phase") == 1)
check("cruzador na vista tatica",
      sim.var("_phase") == 1
      and sim.var("_enemy_type") == 1)
sim.poke("_bearing", 0)
sim.poke("_distance", 2000)
dmg0 = sim.var("_damage")
check("navio armado revida e causa dano",
      wait_until(sim, lambda: sim.var("_damage") > dmg0,
                 12.0),
      "dano=%d->%d" % (dmg0, sim.var("_damage")))
# vitoria ao afundar o oitavo
sim.poke("_sunk", 7)
for _try in range(12):
    if sim.var("_game_state") == 3:
        break
    sim.poke("_enemy_hp", 5)
    sim.poke("_bearing", 0)
    sim.poke("_distance", 2000)
    tap(sim, "M")
    sim.run(0.3)
check("oitavo afundamento vence a campanha",
      wait_until(sim, lambda: sim.var("_game_state") == 3,
                 8.0)
      and sim.var("_won") == 1
      and sim.var("_sunk") == 8,
      "estado=%d won=%d af=%d hp=%d rumo=%d dist=%d tiros=%d" % (
          sim.var("_game_state"), sim.var("_won"),
          sim.var("_sunk"), sim.var("_enemy_hp"),
          sim.var("_bearing"), sim.var("_distance"),
          sim.var("_shots")))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M joga de novo zerado",
      sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_sunk") == 0
      and sim.var("_damage") == 0)
sim.poke("_fuel", 1)
sim.poke("_speed", 3)
check("sem combustivel encerra",
      wait_until(sim, lambda: sim.var("_game_state") == 3,
                 12.0)
      and sim.var("_won") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
pause(sim)
fr = sim.var("_frame_no")
sim.run(1.2)
check("P pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == fr)
resume(sim)
check("P retoma", sim.var("_paused") == 0)
press_until(sim, "A", lambda: sim.var("_game_state") == 3)
check("A encerra", sim.var("_game_state") == 3)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_phase") == 0)
tap(sim2, "I")
check("joystick cima (I) acelera",
      sim2.var("_speed") >= 1, "vel=%d" % sim2.var("_speed"))
tap(sim2, "Q")
check("joystick baixo (Q) reduz",
      sim2.var("_speed") == 0, "vel=%d" % sim2.var("_speed"))
tap(sim2, "1")
check("joystick direita (1) vira",
      sim2.var("_heading") != 0)
for _try in range(4):
    if sim2.var("_heading") == 0:
        break
    tap(sim2, "Y")
check("joystick esquerda (Y) vira de volta",
      sim2.var("_heading") == 0)
sim2.poke("_px", 64)
sim2.poke("_py", 100)
poke_arr(sim2, "_contact_x", 0, 64)
poke_arr(sim2, "_contact_y", 0, 96)
press_until(sim2, "9", lambda: sim2.var("_phase") == 1)
check("fogo do joystick busca o contato",
      sim2.var("_phase") == 1)
sim2.poke("_bearing", 0)
sim2.press2("I", "9", 0.6)
check("cima+fogo lanca torpedo",
      wait_until(sim2,
                 lambda: sim2.var("_torps_fired") >= 1, 8.0))
pause(sim2)
check("fogo+baixo pausa", sim2.var("_paused") == 1)
resume(sim2)
check("fogo+baixo retoma", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
