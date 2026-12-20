#!/usr/bin/env python3
"""Smoke test do CITY OF XON (ZX81/TS1000, PleasanTrees; troca declarada do Zaxxon, sem edicao ZX81 classica confirmada): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel 1-5, inicio teclado, altitude/profundidade nas quatro direcoes, phaser e disruptor destruindo alvos, rolagem e surgimento de alvos, combustivel drenando, gancho de combustivel, conversao de pontos, armadura liga/desliga e salvando na colisao, Xon aos 3000 e gancho vencendo, pausa, X, A, fim por colisao, missil e combustivel, e joystick (fogo comeca, I/Q/Y/1, fogo phaser, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "city-of-xon"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/city-of-xon-sg6-screen.ppm" if SG6 else
    "/tmp/city-of-xon-mono-screen.ppm" if MONO else
    "/tmp/city-of-xon-screen.ppm")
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
             "_start_level", "_ship_depth", "_ship_alt",
             "_fuel", "_armour", "_xon_state",
             "_kills", "_shots", "_grapples",
             "_converts", "_armour_saves",
             "_freeze_t", "_spawn_t",
             "_target_x", "_target_depth",
             "_target_type", "_target_hp",
             "_target_alive", "_shot_alive",
             "_miss_x", "_miss_alt", "_miss_depth",
             "_miss_alive", "_won", "_paused",
             "_frame_no", "_control_joystick_mode",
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


def hold_until(sim, keys, cond, timeout=8.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok



def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value



def clear_field(sim):
    for idx in range(8):
        poke_arr(sim, "_target_alive", idx, 0)
    for idx in range(4):
        poke_arr(sim, "_shot_alive", idx, 0)
        poke_arr(sim, "_miss_alive", idx, 0)
    sim.poke("_spawn_t", 9999)
    sim.poke("_freeze_t", 0)
    sim.poke("_fuel", 100)
    sim.poke("_armour", 0)


def place_ship(sim, depth, alt):
    sim.poke("_ship_depth", depth)
    sim.poke("_ship_alt", alt)


def place_target(sim, idx, x, depth, typ, hp):
    poke_arr(sim, "_target_x", idx, x)
    poke_arr(sim, "_target_depth", idx, depth)
    poke_arr(sim, "_target_type", idx, typ)
    poke_arr(sim, "_target_hp", idx, hp)
    poke_arr(sim, "_target_alive", idx, 1)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com crista, alvos e nivel 1",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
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
            tries=30)
check("D gira 1-5 e volta ao nivel 1",
      sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca: combustivel cheio, altitude 24",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_fuel") >= 95
      and sim.var("_ship_alt") == 24
      and sim.var("_ship_depth") == 6
      and sim.var("_score") == 0,
      "fuel=%d" % sim.var("_fuel"))
hold_key(sim, "M")
sim.run(0.4)
release(sim, "M")
sim.run(0.3)
sim.poke("_freeze_t", 9999)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.poke("_freeze_t", 0)
clear_field(sim)
place_ship(sim, 6, 24)
check("cima (7) sobe a altitude",
      hold_until(sim, ["7"],
                 lambda: sim.var("_ship_alt") > 32),
      "alt=%d" % sim.var("_ship_alt"))
clear_field(sim)
place_ship(sim, 6, 24)
check("baixo (6) desce a altitude",
      hold_until(sim, ["6"],
                 lambda: sim.var("_ship_alt") < 16),
      "alt=%d" % sim.var("_ship_alt"))
clear_field(sim)
place_ship(sim, 6, 24)
check("esquerda (5) sai da tela (profundidade)",
      hold_until(sim, ["5"],
                 lambda: sim.var("_ship_depth") < 3),
      "depth=%d" % sim.var("_ship_depth"))
clear_field(sim)
place_ship(sim, 6, 24)
check("direita (8) entra na tela (profundidade)",
      hold_until(sim, ["8"],
                 lambda: sim.var("_ship_depth") > 9),
      "depth=%d" % sim.var("_ship_depth"))
clear_field(sim)
place_ship(sim, 6, 10)
place_target(sim, 0, 80, 6, 1, 1)
check("phaser (M) destroi bateria e pontua",
      hold_until(sim, ["M"],
                 lambda: sim.var("_kills") >= 1 and sim.var("_score") >= 100),
      "shots=%d score=%d fuel=%d" % (sim.var("_shots"),
                                     sim.var("_score"),
                                     sim.var("_fuel")))
clear_field(sim)
place_ship(sim, 6, 10)
place_target(sim, 0, 80, 6, 3, 3)
k0 = sim.var("_kills")
check("disruptor (N) derruba fabrica de uma vez",
      hold_until(sim, ["N"],
                 lambda: sim.var("_kills") > k0 and sim.var("_score") >= 350),
      "kills=%d score=%d" % (sim.var("_kills"),
                             sim.var("_score")))
clear_field(sim)
place_ship(sim, 6, 44)
place_target(sim, 0, 100, 2, 4, 3)
check("fortaleza rola para a esquerda",
      wait_until(sim,
                 lambda: arr(sim, "_target_x", 0) < 92, 8.0),
      "x=%d" % arr(sim, "_target_x", 0))
clear_field(sim)
place_ship(sim, 6, 44)
sim.poke("_spawn_t", 2)
check("novos alvos surgem na crista",
      wait_until(sim,
                 lambda: any(arr(sim, "_target_alive", i)
                             for i in range(8)), 8.0))
clear_field(sim)
place_ship(sim, 6, 44)
sim.poke("_fuel", 50)
check("combustivel diminui com o voo",
      wait_until(sim, lambda: sim.var("_fuel") < 50, 8.0),
      "fuel=%d" % sim.var("_fuel"))
clear_field(sim)
place_ship(sim, 6, 10)
sim.poke("_fuel", 40)
place_target(sim, 0, 34, 6, 0, 1)
press_until(sim, "G", lambda: sim.var("_grapples") >= 1)
check("gancho (G) pega combustivel",
      sim.var("_grapples") >= 1 and sim.var("_fuel") > 60,
      "fuel=%d" % sim.var("_fuel"))
clear_field(sim)
place_ship(sim, 6, 44)
sim.poke("_score", 1000)
sim.poke("_fuel", 50)
press_until(sim, "C", lambda: sim.var("_converts") >= 1)
check("C converte pontos em combustivel",
      sim.var("_converts") >= 1
      and sim.var("_fuel") >= 65
      and sim.var("_score") <= 500,
      "score=%d fuel=%d" % (sim.var("_score"),
                            sim.var("_fuel")))
press_until(sim, "S", lambda: sim.var("_armour") == 1)
check("S liga a armadura", sim.var("_armour") == 1)
press_until(sim, "S", lambda: sim.var("_armour") == 0)
check("S desliga a armadura", sim.var("_armour") == 0)
clear_field(sim)
place_ship(sim, 6, 0)
sim.poke("_armour", 1)
place_target(sim, 0, 34, 6, 1, 1)
check("armadura abre caminho na colisao",
      wait_until(sim,
                 lambda: sim.var("_armour_saves") >= 1
                 and sim.var("_game_state") == 2, 8.0),
      "saves=%d" % sim.var("_armour_saves"))
clear_field(sim)
place_ship(sim, 6, 10)
sim.poke("_score", 2950)
sim.poke("_xon_state", 0)
place_target(sim, 0, 80, 6, 1, 1)
hold_until(sim, ["M"],
           lambda: sim.var("_xon_state") == 1)
check("3000 pontos fazem Xon aparecer",
      sim.var("_xon_state") == 1
      and any(arr(sim, "_target_alive", i)
              and arr(sim, "_target_type", i) == 6
              for i in range(8)),
      "score=%d" % sim.var("_score"))
clear_field(sim)
place_ship(sim, 6, 20)
place_target(sim, 0, 40, 6, 6, 99)
g0 = sim.var("_grapples")
press_until(sim, "G",
            lambda: sim.var("_game_state") == 3)
check("gancho em Xon vence o jogo",
      sim.var("_game_state") == 3
      and sim.var("_won") == 1
      and sim.var("_grapples") > g0,
      "score=%d" % sim.var("_score"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M joga de novo",
      sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_fuel") >= 95)
pause(sim)
fr = sim.var("_frame_no")
sim.run(1.2)
check("P pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == fr)
resume(sim)
check("P retoma", sim.var("_paused") == 0)
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
press_until(sim, "A", lambda: sim.var("_game_state") == 3)
check("A encerra", sim.var("_game_state") == 3)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
clear_field(sim)
place_ship(sim, 6, 0)
place_target(sim, 0, 34, 6, 1, 1)
check("bater na fortaleza encerra o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3
                 and sim.var("_won") == 0, 8.0),
      "state=%d" % sim.var("_game_state"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
clear_field(sim)
place_ship(sim, 6, 20)
poke_arr(sim, "_miss_x", 0, 44)
poke_arr(sim, "_miss_alt", 0, 20)
poke_arr(sim, "_miss_depth", 0, 6)
poke_arr(sim, "_miss_alive", 0, 1)
check("missil inimigo encerra sem armadura",
      wait_until(sim, lambda: sim.var("_game_state") == 3
                 and sim.var("_won") == 0, 8.0),
      "state=%d" % sim.var("_game_state"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
clear_field(sim)
place_ship(sim, 6, 44)
sim.poke("_fuel", 1)
check("ficar sem combustivel encerra o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3
                 and sim.var("_won") == 0, 8.0),
      "state=%d fuel=%d" % (sim.var("_game_state"),
                            sim.var("_fuel")))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2
      and sim.var("_fuel") >= 95)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_fuel") >= 95)
clear_field(sim2)
place_ship(sim2, 6, 24)
check("joystick cima (I) sobe",
      hold_until(sim2, ["I"],
                 lambda: sim2.var("_ship_alt") > 32),
      "alt=%d" % sim2.var("_ship_alt"))
clear_field(sim2)
place_ship(sim2, 6, 24)
check("joystick baixo (Q) desce",
      hold_until(sim2, ["Q"],
                 lambda: sim2.var("_ship_alt") < 16),
      "alt=%d" % sim2.var("_ship_alt"))
clear_field(sim2)
place_ship(sim2, 6, 24)
check("joystick esquerda (Y) sai",
      hold_until(sim2, ["Y"],
                 lambda: sim2.var("_ship_depth") < 3),
      "depth=%d" % sim2.var("_ship_depth"))
clear_field(sim2)
place_ship(sim2, 6, 24)
check("joystick direita (1) entra",
      hold_until(sim2, ["1"],
                 lambda: sim2.var("_ship_depth") > 9),
      "depth=%d" % sim2.var("_ship_depth"))
clear_field(sim2)
place_ship(sim2, 6, 10)
place_target(sim2, 0, 80, 6, 1, 1)
check("joystick fogo dispara o phaser",
      hold_until(sim2, ["9"],
                 lambda: sim2.var("_kills") >= 1 and sim2.var("_score") >= 100),
      "shots=%d" % sim2.var("_shots"))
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
