#!/usr/bin/env python3
"""Smoke test do binario do ANDROIDS num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (androids, porta 0x98), fiel monocromatica RG6/HGR
256x192 (androids-mono, porta 0x9E) e blocos SG6 64x48
(androids-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado com
laser 7 e escudo 5, movimentos Q A O P, tiro que abate
androide e gasta municao, porta que o jogador atravessa
e o androide nao, recargas L e E, impacto no escudo,
morte e relancamento, saida para o nivel 2 espelhado,
pausa, fim de jogo, abandono com T e, em maquina fresca,
inicio pelo fogo com rumos e tiro do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "androids"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/androids-sg6-screen.ppm" if SG6 else
    "/tmp/androids-mono-screen.ppm" if MONO else
    "/tmp/androids-screen.ppm")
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
for name in ("_game_state", "_level", "_lives", "_score",
             "_hi_score", "_px", "_py", "_facing", "_ammo",
             "_shield", "_invuln", "_kills", "_deaths",
             "_completed", "_paused", "_recharges",
             "_ax", "_ay", "_aalive", "_acool",
             "_bullet_active", "_control_joystick_mode",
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


def calm(sim):
    for i in range(6):
        sim.poke_idx("_aalive", i, 0)
        sim.poke_idx("_acool", i, 9999)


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
check("inicio teclado laser7 escudo5",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_ammo") == 7 and sim.var("_shield") == 5
      and sim.var("_px") == 84 and sim.var("_py") == 174
      and sim.var_idx("_aalive", 0) == 1
      and sim.var_idx("_aalive", 2) == 1
      and sim.var_idx("_aalive", 3) == 0
      and sim.var("_control_joystick_mode") == 0,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
save_images(sim, PPM, PREVIEW)
calm(sim)
# movimentos Q A O P em areas livres
sim.poke("_px", 84); sim.poke("_py", 126)
sim.press("O", 0.3)
check("O esquerda", sim.var("_facing") == 4
      and sim.var("_px") < 84, "px=%d" % sim.var("_px"))
sim.poke("_px", 84); sim.poke("_py", 126)
sim.press("P", 0.3)
check("P direita", sim.var("_facing") == 2
      and sim.var("_px") > 84, "px=%d" % sim.var("_px"))
sim.poke("_px", 52); sim.poke("_py", 102)
sim.press("Q", 0.3)
check("Q cima", sim.var("_facing") == 1
      and sim.var("_py") < 102, "py=%d" % sim.var("_py"))
sim.poke("_px", 84); sim.poke("_py", 126)
sim.press("A", 0.3)
check("A baixo", sim.var("_facing") == 3
      and sim.var("_py") > 126, "py=%d" % sim.var("_py"))
# tiro abate androide e gasta municao
calm(sim)
sim.poke("_px", 36); sim.poke("_py", 126); sim.poke("_facing", 2)
sim.poke_idx("_ax", 0, 60); sim.poke_idx("_ay", 0, 126)
sim.poke_idx("_aalive", 0, 1); sim.poke_idx("_acool", 0, 9999)
sim.press("M", 0.4); sim.run(1.0)
check("tiro abate androide", sim.var("_kills") == 1
      and sim.var("_ammo") == 6 and sim.var("_score") >= 100
      and sim.var_idx("_aalive", 0) == 0,
      "ammo=%d score=%d" % (sim.var("_ammo"), sim.var("_score")))
# porta: jogador atravessa, androide nao
calm(sim)
sim.poke("_px", 44); sim.poke("_py", 54)
sim.press("P", 1.0)
check("jogador atravessa a porta", sim.var("_px") > 52,
      "px=%d" % sim.var("_px"))
calm(sim)
sim.poke("_px", 68); sim.poke("_py", 54); sim.poke("_invuln", 999)
sim.poke_idx("_ax", 0, 44); sim.poke_idx("_ay", 0, 54)
sim.poke_idx("_aalive", 0, 1); sim.poke_idx("_acool", 0, 9999)
sim.run(2.0)
check("androide nao atravessa a porta",
      sim.var_idx("_ax", 0) < 52
      and sim.var_idx("_aalive", 0) == 1,
      "ax=%d ay=%d" % (sim.var_idx("_ax", 0),
                       sim.var_idx("_ay", 0)))
# recargas L e E
calm(sim)
sim.poke("_ammo", 2); sim.poke("_px", 12); sim.poke("_py", 174)
sim.run(1.0)
check("quadrado L recarrega laser", sim.var("_ammo") == 7
      and sim.var("_recharges") >= 1)
sim.poke("_shield", 2); sim.poke("_px", 108); sim.poke("_py", 174)
sim.run(1.0)
check("quadrado E recarrega escudo", sim.var("_shield") == 5
      and sim.var("_recharges") >= 2)
# impacto no escudo e morte com relancamento
calm(sim)
sim.poke("_px", 84); sim.poke("_py", 126); sim.poke("_invuln", 0)
sim.poke_idx("_ax", 0, 84); sim.poke_idx("_ay", 0, 126)
sim.poke_idx("_aalive", 0, 1); sim.poke_idx("_acool", 0, 9999)
sim.run(1.0)
check("contato tira 1 do escudo", sim.var("_shield") == 4
      and sim.var("_lives") == 3)
sim.poke("_shield", 1); sim.poke("_invuln", 0)
sim.run(5.0)
check("escudo zerado mata e relanca",
      sim.var("_lives") == 2 and sim.var("_deaths") == 1
      and sim.var("_shield") == 5 and sim.var("_ammo") == 7
      and sim.var("_px") == 84 and sim.var("_py") == 174)
# saida para o nivel 2 espelhado
calm(sim)
score0 = sim.var("_score")
sim.poke("_px", 12); sim.poke("_py", 30)
sim.run(3.5)
check("saida avanca de nivel", sim.var("_completed") == 1
      and sim.var("_level") == 2
      and sim.var("_score") > score0
      and sim.var("_game_state") in (2, 4),
      "score=%d" % sim.var("_score"))
sim.run(5.0)
check("nivel 2 espelhado comeca",
      sim.var("_game_state") == 2 and sim.var("_level") == 2
      and sim.var("_px") == 44 and sim.var("_ammo") == 7
      and sim.var_idx("_aalive", 3) == 1)
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0, py0 = sim.var("_px"), sim.var("_py")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0 and sim.var("_py") == py0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim)
sim.poke("_lives", 1); sim.poke("_shield", 1)
sim.poke("_invuln", 0)
sim.poke_idx("_ax", 0, sim.var("_px"))
sim.poke_idx("_ay", 0, sim.var("_py"))
sim.poke_idx("_aalive", 0, 1); sim.poke_idx("_acool", 0, 9999)
sim.run(3.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == sim.var("_score"),
      "state=%d lives=%d shield=%d px=%d py=%d ax=%d ay=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_shield"), sim.var("_px"), sim.var("_py"),
         sim.var_idx("_ax", 0), sim.var_idx("_ay", 0)))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_ammo") == 7)
calm(sim2)
sim2.poke("_px", 84); sim2.poke("_py", 126)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_facing") == 4
      and sim2.var("_px") < 84, "px=%d" % sim2.var("_px"))
sim2.poke("_px", 84); sim2.poke("_py", 126)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_facing") == 2
      and sim2.var("_px") > 84, "px=%d" % sim2.var("_px"))
sim2.poke("_px", 52); sim2.poke("_py", 102)
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_facing") == 1
      and sim2.var("_py") < 102, "py=%d" % sim2.var("_py"))
sim2.poke("_px", 84); sim2.poke("_py", 126)
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_facing") == 3
      and sim2.var("_py") > 126, "py=%d" % sim2.var("_py"))
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick atira", sim2.var("_ammo") == 6)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
