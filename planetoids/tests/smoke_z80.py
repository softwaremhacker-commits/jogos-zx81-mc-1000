#!/usr/bin/env python3
"""Smoke test do PLANETOIDS (ZX81, Macronics 1981) num emulador Z80.

Mesmo harness das sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta 0x80 simulados, IRQ de 368 Hz,
VRAM em 0x8000. Variantes CG6 (0x98), RG6/HGR mono (0x9E) e SG6
(0x60, renderizado pelo datasheet do MC6847; EMU1000 nao renderiza
SG6). Variaveis pelos enderecos do .map; a direcao do reg7 do AY
comeca errada de proposito.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda, inicio pelo teclado, girar/propulsar/atirar/
hiperespaco, destruir um planetoides grande mirando pela memoria
(parte em dois medios), limpar a onda atirando no ultimo pequeno,
nave alienigena forcada e destruida, morte por colisao, fim de
jogo com 1 vida, pausa, abandono e, em maquina fresca, inicio,
giro/propulsao/tiro/hiperespaco pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "planetoids"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/planetoids-sg6-screen.ppm" if SG6 else
    "/tmp/planetoids-mono-screen.ppm" if MONO else
    "/tmp/planetoids-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score", "_lives",
             "_wave", "_ship_x", "_ship_y", "_ship_angle",
             "_ast_count", "_shots", "_kills", "_deaths",
             "_completed", "_paused", "_frame_no",
             "_alien_active", "_alien_kills", "_hyper_count",
             "_invuln", "_ast_fx", "_ast_fy", "_ast_size",
             "_alien_fx", "_alien_fy", "_alien_vx",
             "_alien_timer", "_ast_vx", "_ast_vy",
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

    def press(self, ch, sec=1.2):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=1.2):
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
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(0.15)


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def only_ast(sim, size, x, y):
    for i in range(14):
        sim.poke_idx("_ast_size", i, 0)
    sim.poke_idx("_ast_size", 0, size)
    poke16(sim, "_ast_fx", 0, x << 4)
    poke16(sim, "_ast_fy", 0, y << 4)
    poke16(sim, "_ast_vx", 0, 0)
    poke16(sim, "_ast_vy", 0, 0)


def tap_fire(sim):
    hold(sim, "M", 0.3)
    sim.run(2.0)


def aim(sim, dist):
    """alvo a dist px na frente da nave, dentro do campo"""
    y = sim.var("_ship_y")
    if y - dist >= 20:
        sim.poke("_ship_angle", 0)
        return sim.var("_ship_x"), y - dist
    sim.poke("_ship_angle", 8)
    return sim.var("_ship_x"), y + dist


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
sim.press("H"); sim.run(0.9)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(0.9)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.5)
check("inicio teclado onda 1 com 4 rochas e 3 vidas",
      sim.var("_game_state") == 2 and sim.var("_wave") == 1
      and sim.var("_ast_count") >= 4 and sim.var("_lives") == 3
      and sim.var("_control_joystick_mode") == 0,
      "ast=%d vidas=%d" % (sim.var("_ast_count"),
                           sim.var("_lives")))
sim.poke("_invuln", 3000)
ang0 = sim.var("_ship_angle")
hold(sim, "P", 1.2)
check("P gira a nave", sim.var("_ship_angle") != ang0,
      "ang=%d" % sim.var("_ship_angle"))
ang1 = sim.var("_ship_angle")
hold(sim, "O", 1.2)
check("O gira de volta", sim.var("_ship_angle") != ang1,
      "ang=%d" % sim.var("_ship_angle"))
pos0 = (sim.var("_ship_x"), sim.var("_ship_y"))
hold(sim, "I", 1.0)
check("I propulsao move a nave",
      (sim.var("_ship_x"), sim.var("_ship_y")) != pos0,
      "pos=%d,%d" % (sim.var("_ship_x"), sim.var("_ship_y")))
hold(sim, "M", 0.4)
check("M atira", sim.var("_shots") >= 1,
      "tiros=%d" % sim.var("_shots"))
sim.press("H", 0.5); sim.run(0.5)
check("H hiperespaco", sim.var("_hyper_count") >= 1)
# destruir um grande: parte em dois medios, 100 pontos
sim.poke("_invuln", 3000)
score0, kills0 = sim.var("_score"), sim.var("_kills")
for _try in range(8):
    if sim.var("_kills") > kills0:
        break
    ax, ay = aim(sim, 30)
    only_ast(sim, 3, ax, ay)
    tap_fire(sim)
check("grande destruido parte em dois medios",
      sim.var("_kills") >= kills0 + 1
      and sim.var("_score") >= score0 + 100
      and sim.var("_ast_count") >= 2,
      "pts=%d ast=%d" % (sim.var("_score"),
                         sim.var("_ast_count")))
# limpar a onda: ultimo pequeno vale 300 e abre a onda 2
score0 = sim.var("_score")
for _try in range(10):
    if sim.var("_wave") == 2:
        break
    ax, ay = aim(sim, 25)
    only_ast(sim, 1, ax, ay)
    tap_fire(sim)
sim.run(0.5)
check("limpar a onda abre a onda 2 com 5 rochas",
      sim.var("_wave") == 2 and sim.var("_completed") >= 1
      and sim.var("_ast_count") == 5
      and sim.var("_score") >= score0 + 300,
      "onda=%d ast=%d pts=%d" % (sim.var("_wave"),
                                 sim.var("_ast_count"),
                                 sim.var("_score")))
sim.poke("_invuln", 0)  # nave visivel na previa
for _try in range(60):
    cx, cy = sim.var("_ship_x"), sim.var("_ship_y")
    if SG6:
        cx, cy = cx >> 1, cy >> 2
        box = [(cx + dx, cy + dy) for dx in range(-4, 5)
               for dy in range(-2, 3)]
    else:
        box = [(cx + dx, cy + dy) for dx in range(-6, 7)
               for dy in range(-6, 7)]
    if sum(1 for (x, y) in box if sim.pixel(x, y) == 0) >= 3:
        break
    sim.run(0.2)
save_images(sim, PPM, PREVIEW)
# nave alienigena forcada e destruida: 500 pontos
sim.poke("_invuln", 3000)
sim.poke("_alien_timer", 1)
sim.run(2.5)
check("alienigena aparece", sim.var("_alien_active") == 1)
score0 = sim.var("_score")
for _try in range(8):
    if sim.var("_alien_kills") >= 1:
        break
    ax, ay = aim(sim, 30)
    sim.poke("_alien_fx", ax << 4)
    sim.poke("_alien_fy", ay << 4)
    sim.poke("_alien_vx", 0)
    tap_fire(sim)
check("alienigena destruida vale 500",
      sim.var("_alien_kills") >= 1
      and sim.var("_alien_active") == 0
      and sim.var("_score") >= score0 + 500,
      "pts=%d" % sim.var("_score"))
# morte por colisao com uma rocha
lives0, deaths0 = sim.var("_lives"), sim.var("_deaths")
only_ast(sim, 3, sim.var("_ship_x"), sim.var("_ship_y"))
sim.poke("_invuln", 0)
sim.run(2.5)
check("colisao mata e perde uma vida",
      sim.var("_deaths") == deaths0 + 1
      and sim.var("_lives") == lives0 - 1,
      "vidas=%d mortes=%d" % (sim.var("_lives"),
                              sim.var("_deaths")))
sim.run(5.0)  # explosao termina, nave renasce invulneravel
check("renasce apos a explosao",
      sim.var("_game_state") == 2 and sim.var("_invuln") > 0)
# fim de jogo com 1 vida
sim.poke("_lives", 1)
only_ast(sim, 3, sim.var("_ship_x"), sim.var("_ship_y"))
sim.poke("_invuln", 0)
sim.run(8.0)
check("fim de jogo sem vidas",
      sim.var("_game_state") == 3 and sim.var("_lives") == 0)
sim.press("M"); sim.run(0.9)
check("volta ao titulo", sim.var("_game_state") == 0)
# pausa e abandono
sim.press("M"); sim.run(1.5)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(0.9)
check("abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca e joga
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.5)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_ast_count") >= 4)
sim2.poke("_invuln", 3000)
ang0 = sim2.var("_ship_angle")
hold(sim2, "1", 1.2)
check("joystick direita gira", sim2.var("_ship_angle") != ang0)
ang1 = sim2.var("_ship_angle")
hold(sim2, "Y", 1.2)
check("joystick esquerda gira", sim2.var("_ship_angle") != ang1)
pos0 = (sim2.var("_ship_x"), sim2.var("_ship_y"))
hold(sim2, "I", 1.0)
check("joystick cima propulsao",
      (sim2.var("_ship_x"), sim2.var("_ship_y")) != pos0)
hold(sim2, "9", 0.4)
check("fogo atira", sim2.var("_shots") >= 1)
hold(sim2, "Q", 0.35)
check("joystick baixo hiperespaco",
      sim2.var("_hyper_count") >= 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
