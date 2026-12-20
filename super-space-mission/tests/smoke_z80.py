#!/usr/bin/env python3
"""Smoke test do SUPER SPACE MISSION num emulador Z80.

Mesmo harness das sequencias anteriores: binario em 0x0100,
entrada em 0x0200 (gaming/TLOAD), AY-3-8910 e porta 0x80
simulados, interrupt de 368 Hz, VRAM conferida. Tres
variantes: CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado pelo datasheet do MC6847; EMU1000 nao
renderiza SG6). A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, sete niveis de habilidade, ajuda, inicio
pelo teclado, voo nas quatro direcoes, laser, alienigena
abatido, meteoro destruido, tiro lateral
(multidirecional), pausa, nave perdida, onda limpa e
bonus, onda 2, fim de jogo, nivel 7 com cota maior e, em
maquina fresca, inicio, voo e tiro pelo joystick.
Posicoes de entidades sao forcadas por poke apenas para
encurtar o roteiro; o jogo roda de verdade.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "super-space-mission"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/super-space-mission-sg6-screen.ppm" if SG6 else
    "/tmp/super-space-mission-mono-screen.ppm" if MONO else
    "/tmp/super-space-mission-screen.ppm")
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
for name in ("_game_state", "_skill", "_wave", "_score",
             "_hi_score", "_lives", "_aliens_left",
             "_aliens_killed", "_meteors_hit", "_shots",
             "_paused", "_frame_no", "_games", "_ship_x",
             "_ship_y", "_facing", "_invuln", "_hud_dirty",
             "_alien_x", "_alien_y", "_alien_on",
             "_alien_base", "_alien_phase",
             "_meteor_x", "_meteor_y", "_meteor_on",
             "_meteor_dx", "_bullet_on", "_ebullet_on",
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






def clear_entities(sim):
    for i in range(6):
        sim.poke_idx("_alien_on", i, 0)
    for i in range(4):
        sim.poke_idx("_meteor_on", i, 0)
    for i in range(3):
        sim.poke_idx("_ebullet_on", i, 0)


def place_alien(sim, idx, x, y):
    sim.poke_idx("_alien_on", idx, 1)
    sim.poke_idx("_alien_x", idx, x)
    sim.poke_idx("_alien_base", idx, y)
    sim.poke_idx("_alien_y", idx, y)
    sim.poke_idx("_alien_phase", idx, 0)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 1", sim.var("_game_state") == 0
      and sim.var("_skill") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
# sete niveis de habilidade
sim.press("P", 0.5)
check("P sobe nivel", sim.var("_skill") == 2)
sim.press("O", 0.5)
check("O desce nivel", sim.var("_skill") == 1)
sim.press("7", 0.5)
check("tecla 7 nivel maximo", sim.var("_skill") == 7)
sim.press("P", 0.5)
check("nivel gira 7 para 1", sim.var("_skill") == 1)
sim.press("H", 0.9)
sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7)
sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7)
sim.run(1.0)
check("inicio teclado: 3 naves, onda 1, cota 9",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_wave") == 1 and sim.var("_aliens_left") == 9
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_ship_x") == 59 and sim.var("_ship_y") == 164,
      "cota=%d" % sim.var("_aliens_left"))
check("alienigenas em voo",
      sum(sim.var_idx("_alien_on", i) for i in range(6)) >= 3)
# voo nas quatro direcoes
sim.press("O", 0.3)
check("O voa esquerda", sim.var("_ship_x") < 59
      and sim.var("_facing") == 2, "x=%d" % sim.var("_ship_x"))
sim.press("P", 0.6)
check("P voa direita", sim.var("_ship_x") > 59
      and sim.var("_facing") == 3, "x=%d" % sim.var("_ship_x"))
sim.press("I", 0.3)
check("I voa cima", sim.var("_ship_y") < 164
      and sim.var("_facing") == 0, "y=%d" % sim.var("_ship_y"))
sim.press("Q", 0.3)
check("Q voa baixo", sim.var("_ship_y") > 146
      and sim.var("_facing") == 1, "y=%d" % sim.var("_ship_y"))
# laser para cima abate alienigena a frente
sim.poke("_ship_x", 59)
sim.poke("_ship_y", 164)
sim.poke("_facing", 0)
sim.poke("_invuln", 900)
clear_entities(sim)
place_alien(sim, 0, 59, 124)
shots0 = sim.var("_shots")
sim.press("M", 0.2)
sim.run(1.2)
check("laser disparado", sim.var("_shots") > shots0)
check("alienigena abatido +100",
      sim.var("_aliens_killed") >= 1 and sim.var("_score") >= 100
      and sim.var("_aliens_left") <= 8,
      "pt=%d cota=%d" % (sim.var("_score"),
                         sim.var("_aliens_left")))
# meteoro destruido vale 50
clear_entities(sim)
sim.poke_idx("_meteor_on", 0, 1)
sim.poke_idx("_meteor_x", 0, 61)
sim.poke_idx("_meteor_y", 0, 134)
sim.poke_idx("_meteor_dx", 0, 1)
sim.press("M", 0.2)
sim.run(1.2)
check("meteoro destruido +50",
      sim.var("_meteors_hit") >= 1 and sim.var("_score") >= 150,
      "pt=%d" % sim.var("_score"))
# tiro lateral: multidirecional
sim.press("P", 0.25)
check("virada para direita", sim.var("_facing") == 3)
clear_entities(sim)
place_alien(sim, 0, sim.var("_ship_x") + 32,
            sim.var("_ship_y") - 4)
sim.press("M", 0.2)
sim.run(1.2)
check("tiro lateral abate alienigena",
      sim.var("_aliens_killed") >= 2 and sim.var("_score") >= 250,
      "pt=%d" % sim.var("_score"))
# preview de jogo com entidades em cena
sim.poke("_ship_x", 59)
sim.poke("_ship_y", 164)
sim.poke("_facing", 0)
clear_entities(sim)
place_alien(sim, 0, 24, 44)
place_alien(sim, 1, 84, 62)
place_alien(sim, 2, 54, 88)
sim.poke_idx("_meteor_on", 0, 1)
sim.poke_idx("_meteor_x", 0, 96)
sim.poke_idx("_meteor_y", 0, 110)
sim.poke_idx("_meteor_dx", 0, 1)
sim.poke("_aliens_left", 3)
sim.poke("_invuln", 900)
sim.press("\n", 0.5)
sim.press("\n", 0.5)
for _ in range(1000):
    sx, sy = sim.var("_ship_x"), sim.var("_ship_y")
    if SG6:
        visible = sim.pixel((sx + 5) // 2, sy // 4) == 0
    elif MONO:
        visible = sim.pixel((sx + 5) * 2, sy + 4) == 0
    else:
        visible = sim.pixel(sx + 5, sy + 4) == 0
    ax = sim.var_idx("_alien_x", 0)
    ay = sim.var_idx("_alien_y", 0)
    lit = 0
    for dy in range(7):
        for dx in range(10):
            if SG6:
                if sim.pixel((ax + dx) // 2,
                             (ay + dy) // 4) != 4:
                    lit += 1
            elif MONO:
                if sim.pixel((ax + dx) * 2, ay + dy) == 0:
                    lit += 1
            else:
                if sim.pixel(ax + dx, ay + dy) == 3:
                    lit += 1
    alien_seen = lit >= 12
    if visible and alien_seen and sim.var("_hud_dirty") == 0:
        break
    sim.run(0.01)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# pausa e retomada
sim.press("\n", 0.7)
sim.run(0.6)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.7)
sim.run(0.6)
check("ENTER retoma", sim.var("_paused") == 0)
# colisao custa uma nave e renasce invulneravel
clear_entities(sim)
sim.poke("_invuln", 0)
place_alien(sim, 0, sim.var("_ship_x"), sim.var("_ship_y"))
sim.run(2.5)
check("colisao perde nave e renasce",
      sim.var("_lives") == 2 and sim.var("_game_state") == 2
      and sim.var("_invuln") > 0,
      "vidas=%d" % sim.var("_lives"))
# onda limpa: ultimo alienigena, bonus, onda 2
clear_entities(sim)
sim.poke("_aliens_left", 1)
sim.poke("_invuln", 900)
sim.poke("_ship_x", 59)
sim.poke("_ship_y", 164)
sim.poke("_facing", 0)
place_alien(sim, 0, 59, 124)
score0 = sim.var("_score")
sim.press("M", 0.2)
for _ in range(20):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.3)
check("onda limpa com bonus",
      sim.var("_game_state") == 3
      and sim.var("_score") == score0 + 100 + 300,
      "pt=%d esperado=%d" % (sim.var("_score"), score0 + 400))
sim.run(3.5)
check("onda 2 com cota maior",
      sim.var("_game_state") == 2 and sim.var("_wave") == 2
      and sim.var("_aliens_left") == 11,
      "onda=%d cota=%d" % (sim.var("_wave"),
                           sim.var("_aliens_left")))
# fim de jogo sem naves
clear_entities(sim)
sim.poke("_lives", 1)
sim.poke("_invuln", 0)
place_alien(sim, 0, sim.var("_ship_x"), sim.var("_ship_y"))
sim.run(3.0)
check("fim de jogo", sim.var("_game_state") == 4
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == sim.var("_score"))
sim.press("M", 0.7)
sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# nivel 7: cota e enxame maiores
sim.press("7", 0.5)
sim.press("M", 0.7)
sim.run(1.0)
check("nivel 7 cota 15 enxame 6",
      sim.var("_game_state") == 2 and sim.var("_skill") == 7
      and sim.var("_aliens_left") == 15
      and sum(sim.var_idx("_alien_on", i)
              for i in range(6)) == 6,
      "cota=%d" % sim.var("_aliens_left"))
sim.press("T", 0.7)
sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca: fogo comeca (Q e o baixo)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.0)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1)
joy.press("Q", 0.3)
check("joystick baixo (Q)", joy.var("_ship_y") > 164
      and joy.var("_facing") == 1, "y=%d" % joy.var("_ship_y"))
joy.press("I", 0.5)
check("joystick cima", joy.var("_ship_y") < 164
      and joy.var("_facing") == 0, "y=%d" % joy.var("_ship_y"))
joy.press("Y", 0.3)
check("joystick esquerda", joy.var("_ship_x") < 59
      and joy.var("_facing") == 2, "x=%d" % joy.var("_ship_x"))
joy.press("1", 0.5)
check("joystick direita", joy.var("_ship_x") > 59
      and joy.var("_facing") == 3, "x=%d" % joy.var("_ship_x"))
joy.press("9", 0.35)
joy.run(0.6)
check("joystick fogo atira", joy.var("_shots") >= 1)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
