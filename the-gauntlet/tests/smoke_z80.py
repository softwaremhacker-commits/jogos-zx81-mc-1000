#!/usr/bin/env python3
"""Smoke test do THE GAUNTLET (ZX81, Colourmatic 1982/PSS 1984; troca declarada do Teenage Mutant Hero Turtles, sem edicao ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel 1-3, inicio teclado na fase aberta, voo 5/8/7/6, laser, bomba, laser abatendo alienigena, foguetes gerados, bomba reabastecendo, fases 2-6 (caverna com alienigenas, meteoros, canal estreito, base, final), nave extra aos 6.000, colisao, sem combustivel, vitoria nas 6 fases, pausa, A, M de novo, X e joystick (fogo comeca, I/Q/Y/1 voa, fogo laser, cima+fogo bomba, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "gauntlet"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gauntlet-sg6-screen.ppm" if SG6 else
    "/tmp/gauntlet-mono-screen.ppm" if MONO else
    "/tmp/gauntlet-screen.ppm")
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
             "_score", "_lives", "_level",
             "_fuel", "_stage", "_dist",
             "_px", "_py", "_invuln",
             "_shots", "_bombs_dropped", "_hits",
             "_kills", "_refuels", "_deaths",
             "_aliens_spawned", "_missiles_launched",
             "_targets_down", "_next_extra", "_extras",
             "_alien_x", "_alien_y",
             "_alien_on", "_miss_x", "_miss_y",
             "_miss_on", "_targ_x", "_targ_type",
             "_targ_on", "_control_joystick_mode",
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
check("titulo com nivel 1, 3 vidas e combustivel",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_fuel") == 100
      and sim.var("_stage") == 0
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
check("teclado comeca na fase aberta",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_stage") == 0
      and sim.var("_lives") == 3
      and sim.var("_score") == 0)
sim.run(1.5)
# cena do preview: alienigena e missil a vista
poke_arr(sim, "_alien_x", 0, 92)
poke_arr(sim, "_alien_y", 0, 52)
sim.poke_idx("_alien_on", 0, 1)
poke_arr(sim, "_miss_x", 0, 70)
poke_arr(sim, "_miss_y", 0, 96)
sim.poke_idx("_miss_on", 0, 1)
# captura fora do meio do redesenho do terreno: espera
# a nave estar desenhada na tela
sim.run(0.12)
for _try in range(60):
    if SG6:
        drawn = sim.pixel(14, 18) != 4
    elif MONO:
        drawn = sim.pixel(56, 76) == 0
    else:
        drawn = sim.pixel(28, 76) == 1
    if drawn:
        break
    sim.run(0.03)
save_images(sim, PPM, PREVIEW)
sim.poke("_invuln", 600)
y0 = sim.var("_py")
check("7 sobe", hold_until(sim, ["7"],
      lambda: sim.var("_py") < y0 - 8, 6.0),
      "y=%d->%d" % (y0, sim.var("_py")))
y0 = sim.var("_py")
check("6 desce", hold_until(sim, ["6"],
      lambda: sim.var("_py") > y0 + 8, 6.0),
      "y=%d->%d" % (y0, sim.var("_py")))
x0 = sim.var("_px")
check("8 vai para a direita", hold_until(sim, ["8"],
      lambda: sim.var("_px") > x0 + 8, 6.0),
      "x=%d->%d" % (x0, sim.var("_px")))
x0 = sim.var("_px")
check("5 vai para a esquerda", hold_until(sim, ["5"],
      lambda: sim.var("_px") < x0 - 8, 6.0),
      "x=%d->%d" % (x0, sim.var("_px")))
sim.poke("_px", 24)
sim.poke("_py", 72)
for _try in range(6):
    if sim.var("_shots") >= 1:
        break
    tap(sim, "M")
check("M dispara o laser", sim.var("_shots") >= 1)
for _try in range(6):
    if sim.var("_bombs_dropped") >= 1:
        break
    tap(sim, "B")
check("B solta bomba", sim.var("_bombs_dropped") >= 1)
# laser abate alienigena a frente
k0 = sim.var("_kills")
for _try in range(8):
    if sim.var("_kills") > k0:
        break
    sim.poke("_px", 24)
    sim.poke("_py", 72)
    sim.poke("_invuln", 600)
    poke_arr(sim, "_alien_x", 0, 72)
    poke_arr(sim, "_alien_y", 0, 72)
    sim.poke_idx("_alien_on", 0, 1)
    tap(sim, "M")
    sim.run(0.8)
check("laser abate alienigena e pontua",
      sim.var("_kills") > k0 and sim.var("_score") >= 200,
      "kills=%d pontos=%d" % (sim.var("_kills"),
                              sim.var("_score")))
check("foguetes sao gerados na fase aberta",
      wait_until(sim, lambda: sim.var("_missiles_launched") >= 1,
                 30.0),
      "foguetes=%d" % sim.var("_missiles_launched"))
# bomba no deposito de combustivel reabastece
for _try in range(10):
    if sim.var("_refuels") >= 1:
        break
    sim.poke("_px", 24)
    sim.poke("_py", 104)
    sim.poke("_invuln", 600)
    sim.poke("_fuel", 50)
    poke_arr(sim, "_targ_x", 0, 54)
    sim.poke_idx("_targ_type", 0, 0)
    sim.poke_idx("_targ_on", 0, 1)
    tap(sim, "B")
    sim.run(1.2)
check("bomba no deposito reabastece",
      sim.var("_refuels") >= 1 and sim.var("_fuel") > 50,
      "refuels=%d comb=%d alvos=%d" % (sim.var("_refuels"),
                                       sim.var("_fuel"),
                                       sim.var("_targets_down")))
# fases 2-6: caverna, meteoros, canal, base, final
sim.poke("_invuln", 900)
sim.poke("_fuel", 100)
sim.poke("_dist", 690)
check("fase 2 e a caverna",
      wait_until(sim, lambda: sim.var("_stage") == 1, 10.0),
      "dist=%d stage=%d" % (sim.var("_dist"),
                            sim.var("_stage")))
check("alienigenas sao gerados na caverna",
      wait_until(sim, lambda: sim.var("_aliens_spawned") >= 1,
                 30.0),
      "aliens=%d" % sim.var("_aliens_spawned"))
sim.poke("_dist", 1390)
sim.poke("_fuel", 100)
check("fase 3 e a dos meteoros",
      wait_until(sim, lambda: sim.var("_stage") == 2, 10.0),
      "dist=%d stage=%d" % (sim.var("_dist"),
                            sim.var("_stage")))
sim.poke("_py", 72)
sim.poke("_dist", 2090)
sim.poke("_fuel", 100)
check("fase 4 e o canal estreito e centra a nave",
      wait_until(sim, lambda: sim.var("_stage") == 3
                 and sim.var("_py") >= 84, 10.0),
      "dist=%d stage=%d py=%d" % (sim.var("_dist"),
                                  sim.var("_stage"),
                                  sim.var("_py")))
sim.poke("_dist", 2790)
sim.poke("_fuel", 100)
check("fase 5 e a base",
      wait_until(sim, lambda: sim.var("_stage") == 4, 10.0),
      "dist=%d stage=%d" % (sim.var("_dist"),
                            sim.var("_stage")))
sim.poke("_dist", 3490)
sim.poke("_fuel", 100)
check("fase 6 e a final",
      wait_until(sim, lambda: sim.var("_stage") == 5
                 and sim.var("_level") == 6, 10.0),
      "dist=%d stage=%d nivel=%d" % (sim.var("_dist"),
                                     sim.var("_stage"),
                                     sim.var("_level")))
# nave extra a cada 6.000 pontos (regra do original)
lv0 = sim.var("_lives")
sim.poke("_score", 6100)
check("nave extra aos 6.000 pontos",
      wait_until(sim, lambda: sim.var("_extras") >= 1
                 and sim.var("_lives") == lv0 + 1
                 and sim.var("_next_extra") == 12000, 10.0),
      "vidas=%d->%d extras=%d proxima=%d" % (
          lv0, sim.var("_lives"), sim.var("_extras"),
          sim.var("_next_extra")))
# bater na superficie custa uma vida
lv0 = sim.var("_lives")
sim.poke("_invuln", 0)
sim.poke("_fuel", 100)
sim.poke("_py", 155)
check("bater na superficie custa vida",
      wait_until(sim, lambda: sim.var("_lives") < lv0, 10.0),
      "vidas=%d->%d mortes=%d" % (lv0, sim.var("_lives"),
                                  sim.var("_deaths")))
# sem combustivel custa outra (espera o respawn assentar)
sim.run(1.5)
lv0 = sim.var("_lives")
sim.poke("_invuln", 900)
sim.poke("_fuel", 1)
check("sem combustivel custa vida",
      wait_until(sim, lambda: sim.var("_lives") < lv0, 12.0),
      "vidas=%d->%d comb=%d mortes=%d estado=%d dist=%d frame=%d" % (
          lv0, sim.var("_lives"), sim.var("_fuel"),
          sim.var("_deaths"), sim.var("_game_state"),
          sim.var("_dist"), sim.var("_frame_no")))
# vitoria ao limpar as 6 fases
sim.run(1.5)
sim.poke("_invuln", 900)
sim.poke("_fuel", 100)
sim.poke("_dist", 4190)
check("limpar as 6 fases vence",
      wait_until(sim, lambda: sim.var("_game_state") == 3,
                 10.0)
      and sim.var("_won") == 1,
      "estado=%d won=%d dist=%d" % (sim.var("_game_state"),
                                    sim.var("_won"),
                                    sim.var("_dist")))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M joga de novo zerado",
      sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_fuel") >= 97)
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
      and sim2.var("_stage") == 0)
sim2.poke("_invuln", 900)
y0 = sim2.var("_py")
check("joystick cima (I) sobe",
      hold_until(sim2, ["I"],
                 lambda: sim2.var("_py") < y0 - 8, 6.0),
      "y=%d->%d" % (y0, sim2.var("_py")))
y0 = sim2.var("_py")
check("joystick baixo (Q) desce",
      hold_until(sim2, ["Q"],
                 lambda: sim2.var("_py") > y0 + 8, 6.0),
      "y=%d->%d" % (y0, sim2.var("_py")))
x0 = sim2.var("_px")
check("joystick direita (1) avanca",
      hold_until(sim2, ["1"],
                 lambda: sim2.var("_px") > x0 + 8, 6.0),
      "x=%d->%d" % (x0, sim2.var("_px")))
x0 = sim2.var("_px")
check("joystick esquerda (Y) recua",
      hold_until(sim2, ["Y"],
                 lambda: sim2.var("_px") < x0 - 8, 6.0),
      "x=%d->%d" % (x0, sim2.var("_px")))
tap(sim2, "9")
check("fogo do joystick dispara laser",
      wait_until(sim2, lambda: sim2.var("_shots") >= 1, 8.0))
sim2.press2("I", "9", 0.6)
check("cima+fogo solta bomba",
      wait_until(sim2,
                 lambda: sim2.var("_bombs_dropped") >= 1, 8.0))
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
