#!/usr/bin/env python3
"""Smoke test do BOUNCING BERT (troca declarada: Farmer Jack
nao e ZX81, so Spectrum 48K/128K; substituto Bouncing Bert,
Software Farm, ZX81 16K, 1985) num emulador Z80. Mesmo
harness das sequencias anteriores: binario em 0x0100,
entrada 0x0200 (gaming/TLOAD), AY e porta 0x80 simulados,
interrupt de 368 Hz, VRAM conferida. Tres variantes: CG6
(0x98), RG6/HGR mono (0x9E) e SG6 (0x60, renderizado aqui
pois o EMU1000 nao renderiza SG6). Roteiro digitado de
verdade na matriz, mesmo nas tres versoes: titulo, ajuda,
partida, andar 5/8 com camera rolando, pulo com 7 e com M
pousando em plataforma, pegar chave (+50), nao pegar a
segunda levando uma, devolver ao inicio (+200), erva e
caveira matando, queda no buraco devolvendo a chave, 3
chaves avancando de nivel, pausa ENTER, abandono T, fim
por ultima vida e, em maquina fresca, joystick (fogo
comeca, esquerda/direita, fogo e cima pulam, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bouncing-bert"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bouncing-bert-sg6-screen.ppm" if SG6 else
    "/tmp/bouncing-bert-mono-screen.ppm" if MONO else
    "/tmp/bouncing-bert-screen.ppm")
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
             "_lives", "_px", "_py", "_vy", "_camx",
             "_on_ground", "_keys_done", "_carrying",
             "_deaths", "_jumps", "_pickups", "_deposits",
             "_paused", "_frame_no", "_invuln",
             "_key_taken", "_skull_x", "_skull_y",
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


def place(sim, x, y):
    sim.poke("_px", x)
    sim.poke("_py", y)
    sim.poke("_vy", 0)
    sim.poke("_on_ground", 1)
    sim.poke("_invuln", 45)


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
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca: nivel 1, 3 vidas, 0 chaves, no inicio",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_keys_done") == 0
      and sim.var("_carrying") == 0
      and sim.var("_px") == 14
      and sim.var("_score") == 0)
# previa: Bert andando para a direita, camera rolando
place(sim, 120, 154)
hold(sim, "8", 0.5)
sim.run(1.5)
sim.poke("_invuln", 0)
sim.run(0.8)
save_images(sim, PPM, PREVIEW)
# andar 8/5 de verdade
place(sim, 14, 154)
hold(sim, "8", 0.4)
check("8 anda para a direita e camera segue",
      sim.var("_px") > 14, "px=%d cam=%d"
      % (sim.var("_px"), sim.var("_camx")))
place(sim, 100, 154)
hold(sim, "8", 0.4)
check("camera rola no cenario maior que a tela",
      sim.var("_camx") > 0, "cam=%d" % sim.var("_camx"))
place(sim, 60, 154)
hold(sim, "5", 0.8)
check("5 anda para a esquerda", sim.var("_px") < 60,
      "px=%d" % sim.var("_px"))
place(sim, 2, 154)
hold(sim, "5", 0.5)
check("borda esquerda segura o Bert", sim.var("_px") == 0)
# pulo com 7: sobe e pousa de volta
place(sim, 10, 154)
j0 = sim.var("_jumps")
hold(sim, "7", 0.25)
py_mid = sim.var("_py")
sim.run(2.5)
check("7 pula e pousa no chao",
      sim.var("_jumps") == j0 + 1 and py_mid < 154
      and sim.var("_py") == 154
      and sim.var("_on_ground") == 1,
      "py_mid=%d py=%d" % (py_mid, sim.var("_py")))
# pulo com M (fogo do teclado) sobe na plataforma
place(sim, 40, 154)
hold2(sim, "M", "8", 0.3)
sim.run(1.2)
check("M pula e pousa em plataforma alta",
      sim.var("_py") < 154 and sim.var("_on_ground") == 1,
      "py=%d px=%d" % (sim.var("_py"), sim.var("_px")))
# pegar a primeira chave andando ate ela
place(sim, 56, 74)   # plataforma da chave 1 (y=88)
sim.poke("_py", 74)
score0 = sim.var("_score"); pick0 = sim.var("_pickups")
hold(sim, "8", 1.2)
sim.run(0.5)
check("pega a chave: levando 1, +50",
      sim.var("_carrying") == 1
      and sim.var("_pickups") == pick0 + 1
      and sim.var("_score") == score0 + 50,
      "carrying=%d score=%d" % (sim.var("_carrying"),
                                sim.var("_score")))
# nao pega a segunda levando uma
place(sim, 148, 70)
hold(sim, "8", 1.2)
sim.run(0.5)
check("levando uma, nao pega a segunda",
      sim.var("_pickups") == pick0 + 1
      and sim.var("_carrying") == 1)
# devolver ao inicio: +200, chaves 1/3
place(sim, 40, 154)
score0 = sim.var("_score")
hold(sim, "5", 1.5)
sim.run(0.5)
check("devolve a chave ao inicio: +200, 1/3",
      sim.var("_keys_done") == 1
      and sim.var("_carrying") == 0
      and sim.var("_deposits") == 1
      and sim.var("_score") == score0 + 200,
      "done=%d score=%d" % (sim.var("_keys_done"),
                            sim.var("_score")))
# erva daninha mata: perde vida e renasce no inicio
place(sim, 92, 154)
sim.poke("_invuln", 0)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
hold(sim, "8", 1.2)
sim.run(0.5)
check("erva daninha mata e renasce no inicio",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_px") < 40,
      "lives=%d px=%d" % (sim.var("_lives"), sim.var("_px")))
# caveira patrulha e mata
sk0 = sim.var("_skull_x")
sim.run(1.0)
check("caveira patrulha", sim.var("_skull_x") != sk0,
      "skull=%d->%d" % (sk0, sim.var("_skull_x")))
place(sim, sim.var("_skull_x") - 12, 154)
sim.poke("_invuln", 0)
lives0 = sim.var("_lives")
hold(sim, "8", 2.0)
sim.run(0.5)
check("caveira mata", sim.var("_lives") == lives0 - 1,
      "lives=%d" % sim.var("_lives"))
# cair no buraco mata e a chave levada volta ao lugar
sim.poke("_lives", 3)
place(sim, 148, 70)
hold(sim, "8", 1.2); sim.run(0.5)
check("pega chave de novo p/ teste da queda",
      sim.var("_carrying") == 1)
place(sim, 74, 154)   # sobre o buraco entre chao 1 e 2
sim.poke("_on_ground", 0)
sim.poke("_invuln", 0)
lives0 = sim.var("_lives")
sim.run(2.0)
check("queda no buraco mata e chave volta ao lugar",
      sim.var("_lives") == lives0 - 1
      and sim.var("_carrying") == 0
      and sim.var("_px") == 14)
# completar as 3 chaves avanca de nivel com bonus
sim.poke("_keys_done", 2)
sim.poke("_deposits", 2)
place(sim, 148, 70)
hold(sim, "8", 1.2); sim.run(0.5)
place(sim, 40, 154)
score0 = sim.var("_score")
hold(sim, "5", 1.5)
sim.run(3.0); wait_game(sim)
check("3 chaves: nivel 2, bonus e vida extra",
      sim.var("_level") == 2
      and sim.var("_game_state") == 2
      and sim.var("_keys_done") == 0
      and sim.var("_score") > score0 + 200,
      "level=%d score=%d/%d lives=%d"
      % (sim.var("_level"), sim.var("_score"), score0,
         sim.var("_lives")))
# pausa, retomada e abandono
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
# fim de jogo: ultima vida na erva
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.poke("_lives", 1)
place(sim, 92, 154)
sim.poke("_invuln", 0)
hold(sim, "8", 1.2)
sim.run(2.0)
check("ultima vida perdida encerra o jogo",
      sim.var("_game_state") == 3
      and sim.var("_lives") <= 0,
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.run(1.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca, anda e pula com fogo
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_lives") == 3)
place(sim2, 60, 154)
hold(sim2, "Y", 0.4)
check("joystick esquerda anda", sim2.var("_px") < 60,
      "px=%d" % sim2.var("_px"))
place(sim2, 60, 154)
hold(sim2, "1", 0.4)
check("joystick direita anda", sim2.var("_px") > 60,
      "px=%d" % sim2.var("_px"))
place(sim2, 10, 154)
j0 = sim2.var("_jumps")
hold(sim2, "9", 0.25)
py_mid = sim2.var("_py")
sim2.run(2.5)
check("fogo do joystick pula e pousa",
      sim2.var("_jumps") == j0 + 1 and py_mid < 154
      and sim2.var("_py") == 154,
      "py_mid=%d py=%d" % (py_mid, sim2.var("_py")))
place(sim2, 10, 154)
j0 = sim2.var("_jumps")
hold(sim2, "I", 0.25)
sim2.run(2.5)
check("joystick cima tambem pula",
      sim2.var("_jumps") == j0 + 1
      and sim2.var("_py") == 154)
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick",
      sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
