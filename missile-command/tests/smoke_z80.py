#!/usr/bin/env python3
"""Smoke Missile Command: mesmo harness/roteiro nas 3 versoes (CG6/RG6/SG6), matriz teclado+joystick, titulo/ajuda, mira QAOP, tiro, explosao, impactos, onda, pausa, fim, T e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "missile-command"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/missile-command-sg6-screen.ppm" if SG6 else
    "/tmp/missile-command-mono-screen.ppm" if MONO else
    "/tmp/missile-command-screen.ppm")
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
for name in ("_game_state", "_level", "_score",
             "_hi_score", "_cities", "_cx", "_cy", "_shots",
             "_kills", "_lost_cities", "_completed", "_paused",
             "_wave_left", "_city_alive", "_base_alive",
             "_base_ammo", "_e_active", "_e_sx", "_e_tx",
             "_e_prog", "_e_hx", "_e_hy",
             "_control_joystick_mode", "_ticks",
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value


    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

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


def clear_enemies(sim):
    for i in range(8):
        sim.poke_idx("_e_active", i, 0)
    sim.poke("_wave_left", 5)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
check("inicio teclado 6 cidades municao 10",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_cities") == 6 and sim.var("_score") == 0
      and sim.var_idx("_base_ammo", 0) == 10
      and sim.var_idx("_base_ammo", 1) == 10
      and sim.var("_control_joystick_mode") == 0,
      "cx=%d cy=%d wave=%d" % (sim.var("_cx"), sim.var("_cy"),
                               sim.var("_wave_left")))
save_images(sim, PPM, PREVIEW)
clear_enemies(sim)
sim.poke("_cx", 64); sim.poke("_cy", 90)
sim.press("O", 0.2)
check("O mira esquerda", sim.var("_cx") < 64, "cx=%d" % sim.var("_cx"))
sim.poke("_cx", 64); sim.press("P", 0.2)
check("P mira direita", sim.var("_cx") > 64, "cx=%d" % sim.var("_cx"))
sim.poke("_cy", 90); sim.press("Q", 0.2)
check("Q mira cima", sim.var("_cy") < 90, "cy=%d" % sim.var("_cy"))
sim.poke("_cy", 90); sim.press("A", 0.2)
check("A mira baixo", sim.var("_cy") > 90, "cy=%d" % sim.var("_cy"))
# tiro da base central gasta municao
clear_enemies(sim)
sim.poke("_cx", 64); sim.poke("_cy", 60)
sim.press("M", 0.3); sim.run(1.0)
check("tiro gasta municao da base perto",
      sim.var("_shots") == 1
      and sim.var_idx("_base_ammo", 1) == 9,
      "shots=%d ammo=%d" % (sim.var("_shots"),
                            sim.var_idx("_base_ammo", 1)))
# explosao destroi missil inimigo
clear_enemies(sim)
sim.poke("_cx", 64); sim.poke("_cy", 90)
sim.poke_idx("_e_active", 0, 1); sim.poke_idx("_e_sx", 0, 64)
sim.poke_idx("_e_tx", 0, 64); sim.poke_idx("_e_prog", 0, 120)
sim.poke_idx("_e_hx", 0, 64); sim.poke_idx("_e_hy", 0, 90)
sim.press("M", 0.3); sim.run(2.0)
check("explosao abate missil", sim.var("_kills") >= 1
      and sim.var("_score") >= 25,
      "kills=%d score=%d" % (sim.var("_kills"), sim.var("_score")))
# impacto destroi cidade
clear_enemies(sim)
sim.poke_idx("_e_active", 0, 1); sim.poke_idx("_e_sx", 0, 24)
sim.poke_idx("_e_tx", 0, 24); sim.poke_idx("_e_prog", 0, 255)
sim.run(2.5)
check("impacto destroi cidade", sim.var("_cities") == 5
      and sim.var("_lost_cities") == 1
      and sim.var_idx("_city_alive", 0) == 0)
# impacto destroi base
clear_enemies(sim)
sim.poke_idx("_e_active", 0, 1); sim.poke_idx("_e_sx", 0, 64)
sim.poke_idx("_e_tx", 0, 64); sim.poke_idx("_e_prog", 0, 255)
sim.run(2.5)
check("impacto destroi base",
      sim.var_idx("_base_alive", 1) == 0
      and sim.var_idx("_base_ammo", 1) == 0)
# fim de onda: bonus, nivel 2, bases restauradas
clear_enemies(sim)
sim.poke("_wave_left", 0)
score0 = sim.var("_score")
sim.run(2.0)
check("onda defendida avanca", sim.var("_completed") == 1
      and sim.var("_level") == 2 and sim.var("_score") > score0
      and sim.var("_game_state") in (2, 4),
      "score=%d" % sim.var("_score"))
for _ in range(24):
    if sim.var("_game_state") == 2 and sim.var("_level") == 2:
        break
    sim.run(0.5)
check("nivel 2 bases restauradas",
      sim.var("_game_state") == 2
      and sim.var_idx("_base_alive", 1) == 1
      and sim.var_idx("_base_ammo", 1) == 10
      and sim.var("_cities") == 5)
# pausa
sim.press("\n"); sim.run(0.5)
cx0 = sim.var("_cx")
sim.run(1.0)
check("ENTER pausa", sim.var("_paused") == 1
      and sim.var("_cx") == cx0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima cidade cai
clear_enemies(sim)
for i in range(6):
    sim.poke_idx("_city_alive", i, 1 if i == 0 else 0)
sim.poke("_cities", 1)
sim.poke_idx("_e_active", 0, 1); sim.poke_idx("_e_sx", 0, 24)
sim.poke_idx("_e_tx", 0, 24); sim.poke_idx("_e_prog", 0, 255)
sim.run(2.0)
check("fim sem cidades", sim.var("_game_state") == 3
      and sim.var("_cities") == 0,
      "state=%d" % sim.var("_game_state"))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca joystick", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_cities") == 6)
clear_enemies(sim2)
sim2.poke("_cx", 64); sim2.press("Y", 0.2)
check("joystick esquerda", sim2.var("_cx") < 64)
sim2.poke("_cx", 64); sim2.press("1", 0.2)
check("joystick direita", sim2.var("_cx") > 64)
sim2.poke("_cy", 90); sim2.press("I", 0.2)
check("joystick cima", sim2.var("_cy") < 90)
sim2.poke("_cy", 90); sim2.press("Q", 0.2)
check("joystick baixo", sim2.var("_cy") > 90)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo joystick atira", sim2.var("_shots") == 1,
      "shots=%d cx=%d cy=%d state=%d" % (sim2.var("_shots"), sim2.var("_cx"), sim2.var("_cy"), sim2.var("_game_state")))
check("joystick sem violacao AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
