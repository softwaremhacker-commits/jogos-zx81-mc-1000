"""Smoke test do FORTRESS OF ZORLAC ZX81 (troca declarada: Shinobi sem edicao ZX81 confirmada -- arcade 1987, ZX Spectrum 48K 1989; Fortress of Zorlac da Timex, ZX81/TS1000 16K 1982, confirmado em descricoes publicas): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D habilidade 1-5, comeco teclado, mover nos 4 sentidos, torpedo quebra bloco, canhoes atiram mirando, fortaleza avanca, Zorlac acertado sobe de nivel, morte, pausa, fim de jogo, X e joystick (mover e atirar)."""

import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fortress-of-zorlac"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/fortress-of-zorlac-sg6-screen.ppm" if SG6 else
    "/tmp/fortress-of-zorlac-mono-screen.ppm" if MONO else
    "/tmp/fortress-of-zorlac-screen.ppm")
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
             "_start_skill", "_ships", "_level",
             "_aliens_hit", "_blocks_broken",
             "_deaths", "_shots_fired", "_gun_shots",
             "_wall_alive", "_player_x", "_player_y",
             "_fortress_x", "_alien_y", "_torp_active",
             "_paused", "_frame_no", "_invuln",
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


def safe(sim, x=12, y=104):
    sim.poke("_player_x", x)
    sim.poke("_player_y", y)
    sim.poke("_invuln", 9999)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo habilidade 1",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe habilidade p/ 2", sim.var("_start_skill") == 2)
for _ in range(4):
    tap(sim, "D")
check("D gira 1-5 de volta ao 1",
      sim.var("_start_skill") == 1)
tap(sim, "M")
check("teclado comeca diante da fortaleza",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_ships") == 5
      and sim.var("_level") == 1
      and sim.var("_wall_alive") == 48
      and sim.var("_fortress_x") == 100,
      "naves=%d nivel=%d muralha=%d fx=%d" % (
          sim.var("_ships"), sim.var("_level"),
          sim.var("_wall_alive"), sim.var("_fortress_x")))
# mover nos quatro sentidos (teclado 5 8 7 6)
safe(sim)
hold_until(sim, "8", lambda: sim.var("_player_x") > 32)
check("8 move p/ direita", sim.var("_player_x") > 32,
      "x=%d" % sim.var("_player_x"))
hold_until(sim, "5", lambda: sim.var("_player_x") < 20)
check("5 move p/ esquerda", sim.var("_player_x") < 20,
      "x=%d" % sim.var("_player_x"))
safe(sim)
hold_until(sim, "7", lambda: sim.var("_player_y") < 84)
check("7 move p/ cima", sim.var("_player_y") < 84,
      "y=%d" % sim.var("_player_y"))
hold_until(sim, "6", lambda: sim.var("_player_y") > 100)
check("6 move p/ baixo", sim.var("_player_y") > 100,
      "y=%d" % sim.var("_player_y"))
# torpedo quebra bloco da muralha
safe(sim, 40, 104)
for _ in range(8):
    if sim.var("_blocks_broken") > 0:
        break
    safe(sim, 40, 104)
    tap(sim, "M")
    sim.run(1.5)
check("torpedo quebra bloco e pontua",
      sim.var("_shots_fired") >= 1
      and sim.var("_blocks_broken") >= 1
      and sim.var("_wall_alive") < 48
      and sim.var("_score") > 0,
      "tiros=%d blocos=%d muralha=%d pts=%d" % (
          sim.var("_shots_fired"), sim.var("_blocks_broken"),
          sim.var("_wall_alive"), sim.var("_score")))
# canhoes fixos atiram mirando
for _ in range(40):
    if sim.var("_gun_shots") > 0:
        break
    safe(sim)
    sim.run(0.5)
check("canhoes atiram na nave", sim.var("_gun_shots") > 0,
      "tiros_canhao=%d" % sim.var("_gun_shots"))
# a fortaleza avanca devagar
fx0 = sim.var("_fortress_x")
for _ in range(60):
    if sim.var("_fortress_x") < fx0:
        break
    safe(sim)
    sim.run(0.5)
check("fortaleza avanca p/ a esquerda",
      sim.var("_fortress_x") < fx0,
      "fx %d -> %d" % (fx0, sim.var("_fortress_x")))
# acertar Zorlac de dentro da muralha: sobe de nivel
safe(sim, 30, 104)
sim.poke("_fortress_x", 40)
sim.poke("_alien_y", 104)
lv0 = sim.var("_level"); ah0 = sim.var("_aliens_hit")
sc0 = sim.var("_score")
tap(sim, "M")
for _ in range(40):
    if sim.var("_level") > lv0:
        break
    sim.run(0.25)
check("acertar Zorlac sobe de nivel e repoe muralha",
      sim.var("_level") == lv0 + 1
      and sim.var("_aliens_hit") == ah0 + 1
      and sim.var("_wall_alive") == 48
      and sim.var("_fortress_x") == 100
      and sim.var("_score") > sc0 + 50,
      "nivel=%d zorlac=%d pts=%d" % (sim.var("_level"),
                                     sim.var("_aliens_hit"),
                                     sim.var("_score")))
sim.run(2.0)
# morte: nave sobre Zorlac sem invulnerabilidade
d0 = sim.var("_deaths"); v0 = sim.var("_ships")
sim.poke("_player_x", sim.var("_fortress_x"))
sim.poke("_player_y", sim.var("_alien_y"))
sim.poke("_invuln", 0)
for _ in range(40):
    if sim.var("_deaths") > d0:
        break
    sim.run(0.25)
check("colisao mata e perde nave",
      sim.var("_deaths") > d0 and sim.var("_ships") == v0 - 1
      and sim.var("_game_state") == 2,
      "mortes=%d naves=%d" % (sim.var("_deaths"),
                              sim.var("_ships")))
sim.run(2.0)
# pausa com ENTER congela
safe(sim)
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima nave, colisao
sim.poke("_ships", 1)
sim.poke("_player_x", sim.var("_fortress_x"))
sim.poke("_player_y", sim.var("_alien_y"))
sim.poke("_invuln", 0)
for _ in range(60):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.25)
check("ultima nave encerra o jogo",
      sim.var("_game_state") == 3,
      "state=%d mortes=%d" % (sim.var("_game_state"),
                              sim.var("_deaths")))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, move nos 4 sentidos e atira com fogo
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
safe(sim2)
hold_until(sim2, "1", lambda: sim2.var("_player_x") > 32)
check("joystick direita move", sim2.var("_player_x") > 32,
      "x=%d" % sim2.var("_player_x"))
hold_until(sim2, "Y", lambda: sim2.var("_player_x") < 20)
check("joystick esquerda move", sim2.var("_player_x") < 20,
      "x=%d" % sim2.var("_player_x"))
safe(sim2)
hold_until(sim2, "I", lambda: sim2.var("_player_y") < 84)
check("joystick cima move", sim2.var("_player_y") < 84,
      "y=%d" % sim2.var("_player_y"))
hold_until(sim2, "Q", lambda: sim2.var("_player_y") > 100)
check("joystick baixo (Q) move", sim2.var("_player_y") > 100,
      "y=%d" % sim2.var("_player_y"))
safe(sim2, 40, 104)
s0 = sim2.var("_shots_fired")
tap(sim2, "9")
check("fogo do joystick atira torpedo",
      sim2.var("_shots_fired") > s0,
      "tiros=%d" % sim2.var("_shots_fired"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural, avancando e atirando
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
hold(sim3, "8", 0.5)
tap(sim3, "M")
sim3.run(1.31)
check("partida natural diante da fortaleza",
      sim3.var("_game_state") == 2
      and sim3.var("_wall_alive") > 0,
      "state=%d nivel=%d x=%d y=%d muralha=%d mortes=%d" % (
          sim3.var("_game_state"), sim3.var("_level"),
          sim3.var("_player_x"), sim3.var("_player_y"),
          sim3.var("_wall_alive"), sim3.var("_deaths")))
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
