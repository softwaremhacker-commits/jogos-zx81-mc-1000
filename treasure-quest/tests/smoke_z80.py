"""Smoke test do TREASURE QUEST ZX81 (troca declarada: The Way of the Exploding Fist sem edicao ZX81 confirmada -- C64/Spectrum/CPC/BBC/Electron/C16; Treasure Quest brasileiro de 1986 para ZX81 confirmado em descricoes publicas): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, comeco teclado, correr, pular, abaixar, troca de tela, tesouro, mortes por pedra/fogo/rio, cipo, pausa, vitoria, fim de jogo, X e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "treasure-quest"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/treasure-quest-sg6-screen.ppm" if SG6 else
    "/tmp/treasure-quest-mono-screen.ppm" if MONO else
    "/tmp/treasure-quest-screen.ppm")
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
             "_start_skill", "_lives", "_treasures",
             "_screen_no", "_time_left", "_hero_x",
             "_hero_y", "_hero_vy", "_on_ground",
             "_on_vine", "_facing", "_ducking",
             "_hazard_x", "_won", "_paused",
             "_frame_no", "_deaths", "_jumps",
             "_collected", "_control_joystick_mode",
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


def reset_hero(sim, screen=0, x=8):
    sim.poke("_screen_no", screen)
    sim.poke("_hero_x", x)
    sim.poke("_hero_y", 152)
    sim.poke("_hero_vy", 0)
    sim.poke("_on_ground", 1)
    sim.poke("_on_vine", 0)
    sim.poke("_time_left", 240)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 0",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 1", sim.var("_start_skill") == 1)
tap(sim, "D"); tap(sim, "D")
check("D gira de volta ao nivel 0",
      sim.var("_start_skill") == 0)
tap(sim, "M")
check("teclado comeca na selva",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_screen_no") == 0
      and sim.var("_time_left") > 200,
      "vidas=%d tela=%d tempo=%d" % (sim.var("_lives"),
                                     sim.var("_screen_no"),
                                     sim.var("_time_left")))
# correr p/ direita e esquerda (tela 0: pedra longe)
reset_hero(sim, 0, 20)
sim.poke("_hazard_x", 110)
hold_until(sim, "8", lambda: sim.var("_hero_x") > 40)
check("8 corre p/ direita", sim.var("_hero_x") > 40,
      "x=%d" % sim.var("_hero_x"))
hold_until(sim, "5", lambda: sim.var("_hero_x") < 26)
check("5 corre p/ esquerda", sim.var("_hero_x") < 26,
      "x=%d" % sim.var("_hero_x"))
# pular com 7
reset_hero(sim, 0, 20)
sim.poke("_hazard_x", 110)
j0 = sim.var("_jumps")
keys_on(sim, "7")
for _ in range(30):
    if sim.var("_hero_y") < 130:
        break
    sim.run(0.05)
keys_off(sim, "7")
check("7 pula", sim.var("_jumps") > j0
      and sim.var("_hero_y") < 140,
      "y=%d pulos=%d" % (sim.var("_hero_y"), sim.var("_jumps")))
for _ in range(40):
    if sim.var("_on_ground") == 1:
        break
    sim.run(0.25)
check("pousa de volta no chao",
      sim.var("_on_ground") == 1 and sim.var("_hero_y") == 152)
# abaixar com 6
reset_hero(sim, 0, 20)
sim.poke("_hazard_x", 110)
keys_on(sim, "6")
for _ in range(30):
    if sim.var("_ducking") == 1:
        break
    sim.run(0.05)
keys_off(sim, "6")
check("6 abaixa", sim.var("_ducking") == 1)
sim.run(0.5)
# troca de tela na borda direita
reset_hero(sim, 0, 108)
sim.poke("_hazard_x", 20)
hold_until(sim, "8", lambda: sim.var("_screen_no") == 1)
check("borda direita troca de tela",
      sim.var("_screen_no") == 1 and sim.var("_score") >= 10,
      "tela=%d pts=%d" % (sim.var("_screen_no"),
                          sim.var("_score")))
# tesouro na tela 3 (indice 3)
reset_hero(sim, 3, 88)
sim.poke("_hazard_x", 20)
t0 = sim.var("_treasures")
hold_until(sim, "8",
           lambda: sim.var("_treasures") > t0, tries=25)
check("coleta tesouro",
      sim.var("_treasures") == t0 + 1
      and sim.var("_score") >= 500,
      "tes=%d pts=%d" % (sim.var("_treasures"),
                         sim.var("_score")))
# morte pela pedra rolante (tela 0)
reset_hero(sim, 0, 60)
sim.poke("_hazard_x", 58)
d0 = sim.var("_deaths"); v0 = sim.var("_lives")
sim.run(3.2)
check("pedra mata e perde vida",
      sim.var("_deaths") > d0 and sim.var("_lives") == v0 - 1
      and sim.var("_game_state") == 2,
      "mortes=%d vidas=%d" % (sim.var("_deaths"),
                              sim.var("_lives")))
sim.run(3.0)
# morte no fogo (tela 2)
reset_hero(sim, 2, 20)
sim.poke("_hazard_x", 54)
sim.run(3.5)
d0 = sim.var("_deaths")
sim.poke("_hero_x", 60)
for _ in range(60):
    if sim.var("_deaths") > d0:
        break
    sim.run(0.25)
check("fogo mata", sim.var("_deaths") > d0,
      "mortes=%d x=%d y=%d tela=%d state=%d frame=%d" % (sim.var("_deaths"), sim.var("_hero_x"), sim.var("_hero_y"), sim.var("_screen_no"), sim.var("_game_state"), sim.var("_frame_no")))
sim.run(3.0)
# rio: cair na agua mata (tela 4)
sim.poke("_lives", 3)
reset_hero(sim, 4, 66)
sim.poke("_hero_y", 140)
sim.poke("_on_ground", 0)
sim.poke("_hero_vy", 6)
d0 = sim.var("_deaths")
sim.run(3.2)
check("rio mata quem cai na agua",
      sim.var("_deaths") > d0,
      "mortes=%d y=%d" % (sim.var("_deaths"),
                          sim.var("_hero_y")))
sim.run(3.0)
# cipo: agarrar no ar e soltar com pulo (tela 6)
reset_hero(sim, 6, 56)
sim.poke("_hero_y", 138)
sim.poke("_on_ground", 0)
sim.poke("_hero_vy", 2)
for _ in range(40):
    if sim.var("_on_vine") == 1:
        break
    sim.run(0.05)
check("agarra o cipo no ar", sim.var("_on_vine") == 1,
      "cipo=%d x=%d y=%d" % (sim.var("_on_vine"),
                             sim.var("_hero_x"),
                             sim.var("_hero_y")))
sim.run(0.8)
keys_on(sim, "7")
for _ in range(30):
    if sim.var("_on_vine") == 0:
        break
    sim.run(0.05)
keys_off(sim, "7")
check("solta do cipo com pulo", sim.var("_on_vine") == 0)
sim.run(1.0)
# pausa com ENTER congela
reset_hero(sim, 0, 20)
sim.poke("_hazard_x", 110)
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# vitoria: 6 tesouros + coletar o setimo na tela 27
sim.poke("_treasures", 6)
sim.poke("_collected", 0)
reset_hero(sim, 27, 88)
sim.poke("_hazard_x", 20)
hold_until(sim, "8", lambda: sim.var("_game_state") == 3,
           tries=25)
check("setimo tesouro vence",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_treasures") == 7,
      "state=%d tes=%d pts=%d" % (sim.var("_game_state"),
                                  sim.var("_treasures"),
                                  sim.var("_score")))
sim.run(2.0)
tap(sim, "M")
check("M recomeca apos vencer", sim.var("_game_state") == 2)
# fim de jogo: ultima vida na pedra
sim.poke("_lives", 1)
reset_hero(sim, 0, 60)
sim.poke("_hazard_x", 58)
for _ in range(60):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.25)
check("ultima vida encerra o jogo",
      sim.var("_game_state") == 3 and sim.var("_won") == 0)
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, corre, pula com fogo
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
reset_hero(sim2, 0, 20)
sim2.poke("_hazard_x", 110)
hold_until(sim2, "1", lambda: sim2.var("_hero_x") > 40)
check("joystick direita corre", sim2.var("_hero_x") > 40,
      "x=%d" % sim2.var("_hero_x"))
hold_until(sim2, "Y", lambda: sim2.var("_hero_x") < 26)
check("joystick esquerda corre", sim2.var("_hero_x") < 26,
      "x=%d" % sim2.var("_hero_x"))
reset_hero(sim2, 0, 20)
sim2.poke("_hazard_x", 110)
j0 = sim2.var("_jumps")
keys_on(sim2, "9")
for _ in range(30):
    if sim2.var("_hero_y") < 135:
        break
    sim2.run(0.05)
keys_off(sim2, "9")
check("fogo do joystick pula",
      sim2.var("_jumps") > j0 and sim2.var("_hero_y") < 145,
      "y=%d pulos=%d" % (sim2.var("_hero_y"),
                         sim2.var("_jumps")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: tela inicial, pedra rolante ao fundo
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
keys_on(sim3, "8")
sim3.run(0.35)
keys_off(sim3, "8")
sim3.run(1.4)
check("partida natural esta na selva",
      sim3.var("_game_state") == 2,
      "state=%d tela=%d x=%d y=%d mortes=%d" % (
          sim3.var("_game_state"), sim3.var("_screen_no"),
          sim3.var("_hero_x"), sim3.var("_hero_y"),
          sim3.var("_deaths")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
