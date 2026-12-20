#!/usr/bin/env python3
"""Smoke test do SPACE INTRUDERS num emulador Z80.

Mesmo harness das sequencias anteriores: binario em 0x0100,
entrada em 0x0200 (gaming/TLOAD), AY-3-8910 e porta 0x80
simulados, interrupt de 368 Hz, VRAM conferida. Tres
variantes: CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado pelo datasheet do MC6847; EMU1000 nao
renderiza SG6). A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, inicio pelo teclado, esquadrão
de 40, movimento, varredura sem descer, tiro continuo,
alienigena abatido, bombas, pausa, bunker erodido,
canhao perdido, esquadrão destruido com bonus,
esquadrão 2, fim de jogo, demonstracao jogando sozinha
e, em maquina fresca, inicio, movimento e fogo continuo
pelo joystick. Posicoes sao forcadas por poke apenas
para encurtar o roteiro; o jogo roda de verdade.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "space-intruders"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/space-intruders-sg6-screen.ppm" if SG6 else
    "/tmp/space-intruders-mono-screen.ppm" if MONO else
    "/tmp/space-intruders-screen.ppm")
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
for name in ("_game_state", "_wave", "_score",
             "_hi_score", "_lives", "_aliens_alive",
             "_aliens_killed", "_shots", "_bombs_dropped",
             "_paused", "_frame_no", "_games", "_cannon_x",
             "_form_x", "_form_dir", "_invuln", "_hud_dirty",
             "_demo", "_alien_on", "_bullet_on", "_bomb_on",
             "_bomb_x", "_bomb_y", "_bullet_x", "_bullet_y",
             "_bunker_hp",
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


def alive(sim):
    return sum(sim.var_idx("_alien_on", i) for i in range(40))


def clear_bombs(sim):
    for i in range(3):
        sim.poke_idx("_bomb_on", i, 0)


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
sim.press("H", 0.9)
sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7)
sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7)
sim.run(1.0)
check("inicio teclado: 3 canhoes, esquadrao de 40",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_wave") == 1
      and sim.var("_aliens_alive") + sim.var("_aliens_killed") == 40
      and alive(sim) == sim.var("_aliens_alive")
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_cannon_x") == 59,
      "vivos=%d" % alive(sim))
# movimento do canhao
sim.press("O", 0.3)
check("O move esquerda", sim.var("_cannon_x") < 59,
      "x=%d" % sim.var("_cannon_x"))
sim.press("P", 0.6)
check("P move direita", sim.var("_cannon_x") > 59,
      "x=%d" % sim.var("_cannon_x"))
# formacao varre sem descer: form_x muda, fileiras fixas
fx0 = sim.var("_form_x")
sim.run(2.0)
check("esquadrao varre a tela", sim.var("_form_x") != fx0,
      "form_x %d->%d" % (fx0, sim.var("_form_x")))
# tiro continuo: segurar M dispara varias vezes
sim.poke("_invuln", 900)
clear_bombs(sim)
shots0 = sim.var("_shots")
sim.press("M", 0.9)
check("tiro continuo segurando M",
      sim.var("_shots") >= shots0 + 3,
      "tiros=%d" % sim.var("_shots"))
# abater alienigena: canhao sob a coluna 0, fogo
for _ in range(30):
    if sim.var("_aliens_killed") >= 1:
        break
    sim.poke("_cannon_x", sim.var("_form_x") - 4 + 4)
    sim.poke("_invuln", 900)
    clear_bombs(sim)
    sim.press("M", 0.25)
    sim.run(0.8)
check("alienigena abatido pontua",
      sim.var("_aliens_killed") >= 1 and sim.var("_score") >= 10
      and sim.var("_aliens_alive") == 40 - sim.var("_aliens_killed"),
      "pt=%d mortos=%d" % (sim.var("_score"),
                           sim.var("_aliens_killed")))
# bombas sao lancadas
for _ in range(20):
    if sim.var("_bombs_dropped") >= 1:
        break
    sim.poke("_invuln", 900)
    sim.run(0.5)
check("alienigenas lancam bombas", sim.var("_bombs_dropped") >= 1,
      "bombas=%d" % sim.var("_bombs_dropped"))
# preview de jogo: esquadrao, canhao, bunkers, tiro e bomba
sim.poke("_cannon_x", 59)
sim.poke("_invuln", 900)
sim.poke_idx("_bullet_on", 0, 1)
sim.poke_idx("_bullet_x", 0, 63)
sim.poke_idx("_bullet_y", 0, 120)
sim.poke_idx("_bomb_on", 0, 1)
sim.poke_idx("_bomb_x", 0, 90)
sim.poke_idx("_bomb_y", 0, 110)
sim.press("\n", 0.5)
sim.press("\n", 0.5)
for _ in range(1000):
    cx = sim.var("_cannon_x")
    if SG6:
        visible = sim.pixel((cx + 5) // 2, 45) == 0
    elif MONO:
        visible = sim.pixel((cx + 5) * 2, 180) == 0
    else:
        visible = sim.pixel(cx + 5, 180) == 0
    if visible and sim.var("_hud_dirty") == 0:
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
# bomba erode bunker
hp0 = sim.var_idx("_bunker_hp", 1)
clear_bombs(sim)
sim.poke_idx("_bomb_on", 0, 1)
sim.poke_idx("_bomb_x", 0, 8 + 32 + 6)
sim.poke_idx("_bomb_y", 0, 146)
sim.run(0.6)
check("bomba erode bunker",
      sim.var_idx("_bunker_hp", 1) == hp0 - 1,
      "hp %d->%d" % (hp0, sim.var_idx("_bunker_hp", 1)))
# bomba no canhao custa um canhao e renasce invulneravel
clear_bombs(sim)
sim.poke("_invuln", 0)
sim.poke_idx("_bomb_on", 0, 1)
sim.poke_idx("_bomb_x", 0, sim.var("_cannon_x") + 4)
sim.poke_idx("_bomb_y", 0, 168)
sim.run(2.5)
check("bomba perde canhao e renasce",
      sim.var("_lives") == 2 and sim.var("_game_state") == 2
      and sim.var("_invuln") > 0,
      "vidas=%d" % sim.var("_lives"))
# esquadrao limpo: ultimo alienigena, bonus, esquadrao 2
for i in range(40):
    sim.poke_idx("_alien_on", i, 1 if i == 32 else 0)
sim.poke("_aliens_alive", 1)
sim.poke("_invuln", 900)
clear_bombs(sim)
score0 = sim.var("_score")
for _ in range(30):
    if sim.var("_game_state") == 3:
        break
    sim.poke("_cannon_x", sim.var("_form_x"))
    sim.poke("_invuln", 900)
    clear_bombs(sim)
    sim.press("M", 0.25)
    sim.run(0.8)
check("esquadrao destruido com bonus",
      sim.var("_game_state") == 3
      and sim.var("_score") == score0 + 10 + 100,
      "pt=%d esperado=%d" % (sim.var("_score"), score0 + 110))
for _ in range(30):
    if sim.var("_game_state") == 2:
        break
    sim.run(0.3)
check("esquadrao 2 com 40 novos",
      sim.var("_game_state") == 2 and sim.var("_wave") == 2
      and sim.var("_aliens_alive") == 40 and alive(sim) == 40,
      "estado=%d onda=%d vivos=%d var=%d" % (sim.var("_game_state"),
      sim.var("_wave"), alive(sim), sim.var("_aliens_alive")))
# fim de jogo sem canhoes
clear_bombs(sim)
sim.poke("_lives", 1)
sim.poke("_invuln", 0)
sim.poke_idx("_bomb_on", 0, 1)
sim.poke_idx("_bomb_x", 0, sim.var("_cannon_x") + 4)
sim.poke_idx("_bomb_y", 0, 168)
sim.run(3.0)
check("fim de jogo", sim.var("_game_state") == 4
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == sim.var("_score"))
sim.press("M", 0.7)
sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# demonstracao: a maquina joga sozinha
sim.press("D", 0.7)
sim.run(1.0)
check("demo comeca", sim.var("_game_state") == 5
      and sim.var("_demo") == 1)
cx0 = sim.var("_cannon_x")
shots0 = sim.var("_shots")
sim.run(4.0)
check("demo move e atira sozinha",
      sim.var("_shots") > shots0
      and (sim.var("_cannon_x") != cx0
           or sim.var("_aliens_killed") > 0),
      "tiros=%d x=%d" % (sim.var("_shots"),
                         sim.var("_cannon_x")))
sim.press("M", 0.7)
sim.run(1.0)
check("demo sai para o titulo", sim.var("_game_state") == 0
      and sim.var("_demo") == 0)
sim.press("M", 0.7)
sim.run(1.0)
check("nova partida apos demo",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_aliens_alive") + sim.var("_aliens_killed") == 40)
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
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_aliens_alive") + joy.var("_aliens_killed") == 40)
joy.press("Y", 0.3)
check("joystick esquerda", joy.var("_cannon_x") < 59,
      "x=%d" % joy.var("_cannon_x"))
joy.press("1", 0.6)
check("joystick direita", joy.var("_cannon_x") > 59,
      "x=%d" % joy.var("_cannon_x"))
joy.press("9", 0.5)
joy.run(0.6)
check("joystick fogo continuo", joy.var("_shots") >= 2,
      "tiros=%d" % joy.var("_shots"))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
