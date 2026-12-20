#!/usr/bin/env python3
"""Smoke test do MUNCHES (Quicksilva, ZX81 16K, 1983;
substituto declarado de The Sorcerer, sem edicao ZX81
confirmada) num emulador Z80. Mesmo harness das
sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta 0x80 simulados,
interrupt de 368 Hz, VRAM conferida. Tres variantes:
CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado aqui pois o EMU1000 nao renderiza SG6).
Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, escolha de 2 fantasmas, ajuda,
partida, movimentos 5/6/7/8 comendo pontos, parede,
porta lateral, power pill, fantasma assustado comido
(olhos), morte e renascimento, fruta, Munchee extra
aos 10000, labirinto limpo avancando nivel, pausa
ENTER, abandono T, fim por ultima vida e, em maquina
fresca, escolha de 3 fantasmas e joystick (fogo
comeca, I/Q/Y/1 movem, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "munchees"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/munchees-sg6-screen.ppm" if SG6 else
    "/tmp/munchees-mono-screen.ppm" if MONO else
    "/tmp/munchees-screen.ppm")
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
for name in ("_game_state", "_level", "_score", "_hi_score",
             "_lives", "_px", "_py", "_pdir", "_pdesired",
             "_ghosts_sel", "_ghosts_active",
             "_ghost_x", "_ghost_y", "_ghost_dir",
             "_ghost_mode", "_ghost_delay",
             "_dots_left", "_dots_eaten", "_fright_timer",
             "_fruit_active", "_fruit_timer", "_fruit_eaten",
             "_deaths", "_ghosts_eaten", "_levels_cleared",
             "_bonus_life_given", "_paused", "_frame_no",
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



def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] = 0
    sim.pressed[l2] = 0


def wait_game(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def freeze_ghosts(sim):
    for i in range(4):
        poke_arr(sim, "_ghost_mode", i, 0)
        poke_arr(sim, "_ghost_delay", i, 10000)


def place(sim, cx, cy, direction):
    sim.poke("_px", 4 + cx * 8)
    sim.poke("_py", 16 + cy * 8)
    sim.poke("_pdir", direction)
    sim.poke("_pdesired", direction)
    sim.poke("_fright_timer", 0)
    sim.poke("_fruit_active", 0)
    freeze_ghosts(sim)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo: 4 fantasmas por padrao",
      sim.var("_game_state") == 0
      and sim.var("_ghosts_sel") == 4
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("2"); sim.run(0.5)
check("tecla 2 escolhe 2 fantasmas", sim.var("_ghosts_sel") == 2
      and sim.var("_game_state") == 0)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca: nivel 1, 3 vidas, 2 fantasmas, labirinto cheio",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_ghosts_active") == 2
      and sim.var("_dots_left") > 100,
      "dots=%d score=%d" % (sim.var("_dots_left"), sim.var("_score")))
place(sim, 7, 17, 2)
sim.poke("_fruit_active", 1)
sim.poke("_fruit_timer", 10000)
sim.run(1.0)
for _ in range(40):
    sim.run(0.07)
    _px, _py = sim.var("_px"), sim.var("_py")
    _gx, _gy = var_arr(sim, "_ghost_x", 0), var_arr(sim, "_ghost_y", 0)
    if SG6:
        _vis = sim.pixel(_px // 2, _py // 4) == 1
        _vis = _vis and sim.pixel(_gx // 2, _gy // 4 + 1) == 3
    elif MONO:
        _vis = sim.pixel(_px + 2, _py + 2) == 0
        _vis = _vis and sim.pixel(_gx + 2, _gy + 3) == 0
    else:
        _vis = sim.pixel(_px + 2, _py + 2) == 1
        _vis = _vis and sim.pixel(_gx + 2, _gy + 3) == 3
    if _vis:
        break
save_images(sim, PPM, PREVIEW)
sim.poke("_fruit_active", 0)
place(sim, 1, 1, 3)
score0 = sim.var("_score")
hold(sim, "8", 1.3)
check("8 anda para a direita e come pontos",
      sim.var("_px") > 4 + 8 and sim.var("_score") > score0,
      "px=%d score=%d/%d" % (sim.var("_px"), sim.var("_score"), score0))
place(sim, 5, 1, 1)
hold(sim, "5", 1.3)
check("5 anda para a esquerda", sim.var("_px") < 4 + 5 * 8,
      "px=%d" % sim.var("_px"))
place(sim, 1, 1, 2)
hold(sim, "6", 1.3)
check("6 desce pelo corredor", sim.var("_py") > 16 + 8,
      "py=%d" % sim.var("_py"))
place(sim, 1, 5, 0)
hold(sim, "7", 1.3)
check("7 sobe pelo corredor", sim.var("_py") < 16 + 5 * 8,
      "py=%d" % sim.var("_py"))
place(sim, 1, 1, 1)
hold(sim, "5", 1.3)
check("parede bloqueia o Munchee", sim.var("_px") == 4 + 8,
      "px=%d" % sim.var("_px"))
place(sim, 1, 8, 1)
hold(sim, "5", 1.6)
check("porta lateral envolve para a direita",
      sim.var("_px") > 80 and sim.var("_py") == 16 + 8 * 8,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
place(sim, 13, 4, 0)
score0 = sim.var("_score")
hold(sim, "7", 1.3)
check("power pill: pilula comida e fantasmas assustados",
      sim.var("_fright_timer") > 0
      and sim.var("_score") >= score0 + 50,
      "fright=%d score=%d/%d" % (sim.var("_fright_timer"),
                                 sim.var("_score"), score0))
place(sim, 7, 17, 1)
sim.poke("_fright_timer", 300)
poke_arr(sim, "_ghost_mode", 0, 1)
poke_arr(sim, "_ghost_delay", 0, 0)
poke_arr(sim, "_ghost_x", 0, sim.var("_px"))
poke_arr(sim, "_ghost_y", 0, sim.var("_py"))
poke_arr(sim, "_ghost_dir", 0, 0)
score0 = sim.var("_score")
sim.run(1.0)
check("fantasma assustado comido vale 200 e vira olhos",
      sim.var("_ghosts_eaten") >= 1
      and sim.var("_score") >= score0 + 200
      and var_arr(sim, "_ghost_mode", 0) == 2,
      "score=%d/%d mode=%d" % (sim.var("_score"), score0,
                               var_arr(sim, "_ghost_mode", 0)))
place(sim, 7, 17, 1)
poke_arr(sim, "_ghost_mode", 0, 1)
poke_arr(sim, "_ghost_delay", 0, 0)
poke_arr(sim, "_ghost_x", 0, sim.var("_px"))
poke_arr(sim, "_ghost_y", 0, sim.var("_py"))
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(1.5)
check("fantasma pega: perde vida e renasce embaixo",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_py") == 16 + 17 * 8,
      "lives=%d py=%d" % (sim.var("_lives"), sim.var("_py")))
place(sim, 7, 12, 0)
sim.poke("_fruit_active", 1)
sim.poke("_fruit_timer", 10000)
score0 = sim.var("_score")
hold(sim, "7", 1.3)
check("fruta comida vale bonus",
      sim.var("_fruit_eaten") >= 1
      and sim.var("_score") > score0,
      "score=%d/%d" % (sim.var("_score"), score0))
place(sim, 13, 15, 1)
sim.poke("_score", 9990)
sim.poke("_bonus_life_given", 0)
lives0 = sim.var("_lives")
hold(sim, "5", 1.3)
check("10000 pontos dao Munchee extra",
      sim.var("_bonus_life_given") == 1
      and sim.var("_lives") == lives0 + 1
      and sim.var("_score") >= 10000,
      "lives=%d score=%d" % (sim.var("_lives"), sim.var("_score")))
place(sim, 13, 17, 1)
sim.poke("_dots_left", 1)
level0 = sim.var("_level")
hold(sim, "5", 1.3)
sim.run(3.0); wait_game(sim)
check("ultimo ponto limpa o labirinto e avanca o nivel",
      sim.var("_level") == level0 + 1
      and sim.var("_levels_cleared") >= 1
      and sim.var("_game_state") == 2
      and sim.var("_dots_left") > 100,
      "level=%d dots=%d" % (sim.var("_level"), sim.var("_dots_left")))
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.poke("_lives", 1)
place(sim, 7, 17, 1)
poke_arr(sim, "_ghost_mode", 0, 1)
poke_arr(sim, "_ghost_delay", 0, 0)
poke_arr(sim, "_ghost_x", 0, sim.var("_px"))
poke_arr(sim, "_ghost_y", 0, sim.var("_py"))
sim.run(2.0)
check("ultima vida perdida encerra o jogo",
      sim.var("_game_state") == 3 and sim.var("_lives") <= 0,
      "state=%d lives=%d" % (sim.var("_game_state"), sim.var("_lives")))
sim.run(1.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("3"); sim2.run(0.5)
check("tecla 3 escolhe 3 fantasmas", sim2.var("_ghosts_sel") == 3)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick com 3 fantasmas",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_ghosts_active") == 3
      and sim2.var("_lives") == 3)
place(sim2, 1, 5, 0)
hold(sim2, "I", 1.3)
check("joystick cima sobe", sim2.var("_py") < 16 + 5 * 8,
      "py=%d" % sim2.var("_py"))
place(sim2, 1, 1, 2)
hold(sim2, "Q", 1.3)
check("joystick baixo (Q) desce", sim2.var("_py") > 16 + 8,
      "py=%d" % sim2.var("_py"))
place(sim2, 5, 1, 1)
hold(sim2, "Y", 1.3)
check("joystick esquerda anda", sim2.var("_px") < 4 + 5 * 8,
      "px=%d" % sim2.var("_px"))
place(sim2, 1, 1, 3)
hold(sim2, "1", 1.3)
check("joystick direita anda", sim2.var("_px") > 4 + 8,
      "px=%d" % sim2.var("_px"))
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick", sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0, str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
