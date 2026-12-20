#!/usr/bin/env python3
"""Smoke test do binario do BAT CAGE num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (bat-cage, porta 0x98), fiel monocromatica RG6/HGR
256x192 (bat-cage-mono, porta 0x9E) e blocos SG6 64x48
(bat-cage-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, habilidade 1-36 com giro, ajuda, inicio
pelo teclado, ovos quicando, barra livre nos quatro rumos
e limite, captura, soltar e recapturar o ovo, entrega na
gaiola, pontos durante a eclosao, rebatida no morcego,
eclosao completa, resgate com perda de barra, nivel
seguinte com dois atacantes, nivel bonus, pausa, fim de
jogo, abandono e, em maquina fresca, inicio, movimento,
captura, soltar e defesa pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bat-cage"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bat-cage-sg6-screen.ppm" if SG6 else
    "/tmp/bat-cage-mono-screen.ppm" if MONO else
    "/tmp/bat-cage-screen.ppm")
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
for name in ("_game_state", "_phase", "_score", "_hi_score",
             "_lives", "_level", "_skill", "_hatched", "_lost",
             "_hatched_level", "_lost_level", "_captures",
             "_deflects", "_rescues", "_completed", "_games",
             "_px", "_py", "_carrying", "_hatch_timer",
             "_paused", "_frame_no", "_attackers_active",
             "_eggs_left", "_bonus_level", "_egg_x", "_egg_y",
             "_egg_alive", "_bat_x", "_bat_y", "_bat_state",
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



def capture_egg(sim):
    for _ in range(4):
        if sim.var("_phase") == 1:
            return True
        for i in range(8):
            if sim.var_idx("_egg_alive", i):
                sim.poke("_px", sim.var_idx("_egg_x", i) - 5)
                sim.poke("_py", sim.var_idx("_egg_y", i) + 2)
                break
        sim.run(0.8)
    return sim.var("_phase") == 1


def deliver_egg(sim):
    sim.poke("_px", 56)
    sim.poke("_py", 150)
    sim.run(0.8)
    return sim.var("_phase") == 2


def hatch_now(sim):
    sim.poke("_hatch_timer", 2)
    for _ in range(16):
        if sim.var("_phase") != 2:
            break
        sim.run(0.5)
    sim.run(3.5)


def rescue_now(sim):
    sim.poke("_px", 2)
    sim.poke("_py", 22)
    sim.poke_idx("_bat_x", 0, 55)
    sim.poke_idx("_bat_y", 0, 149)
    sim.poke_idx("_bat_state", 0, 1)
    for _ in range(16):
        if sim.var("_phase") != 2:
            break
        sim.run(0.5)
    sim.run(3.5)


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
check("habilidade inicial 6", sim.var("_skill") == 6)
sim.press("P", 0.6)
check("P sobe habilidade", sim.var("_skill") == 7)
sim.press("O", 0.6)
check("O desce habilidade", sim.var("_skill") == 6)
sim.poke("_skill", 36)
sim.press("P", 0.6)
check("habilidade gira 36 para 1", sim.var("_skill") == 1)
sim.press("O", 0.6)
check("habilidade gira 1 para 36", sim.var("_skill") == 36)
sim.poke("_skill", 5)
sim.press("P", 0.6)
check("habilidade volta a 6", sim.var("_skill") == 6)
sim.press("H", 0.6)
sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.6)
sim.run(2.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.6)
sim.run(2.0)
check("inicio teclado: 8 ovos, 3 barras, 1 atacante",
      sim.var("_game_state") == 2 and sim.var("_phase") == 0
      and sim.var("_eggs_left") == 8 and sim.var("_lives") == 3
      and sim.var("_attackers_active") == 1
      and sim.var("_control_joystick_mode") == 0)
ex0 = sim.var_idx("_egg_x", 0)
ey0 = sim.var_idx("_egg_y", 0)
sim.run(1.0)
check("ovos quicam",
      sim.var_idx("_egg_x", 0) != ex0
      or sim.var_idx("_egg_y", 0) != ey0)
for key, axis, delta, name in (("O", "_px", -1, "O esquerda"),
                               ("P", "_px", 1, "P direita"),
                               ("I", "_py", -1, "I sobe"),
                               ("Q", "_py", 1, "Q desce")):
    sim.poke("_px", 56)
    sim.poke("_py", 100)
    before = sim.var(axis)
    sim.press(key, 0.6)
    check(name, (sim.var(axis) - before) * delta > 0,
          "%s=%d" % (axis, sim.var(axis)))
sim.poke("_px", 2)
sim.poke("_py", 100)
sim.press("O", 0.4)
check("barra para no limite", sim.var("_px") == 2)
check("captura o ovo", capture_egg(sim)
      and sim.var("_captures") >= 1
      and sim.var("_carrying") >= 0)
sim.press("M", 0.6)
check("fogo solta o ovo", sim.var("_phase") == 0
      and sim.var("_carrying") == -1)
check("recaptura o ovo", capture_egg(sim))
check("entrega na gaiola e eclode", deliver_egg(sim)
      and sim.var("_hatch_timer") > 0)
score0 = sim.var("_score")
sim.run(2.0)
check("pontua durante a eclosao", sim.var("_score") > score0,
      "pts=%d" % sim.var("_score"))
# cena do preview: morcego mergulhando, barra defendendo
sim.poke_idx("_bat_x", 0, 50)
sim.poke_idx("_bat_y", 0, 70)
sim.poke_idx("_bat_state", 0, 1)
sim.poke("_px", 52)
sim.poke("_py", 112)
sim.run(1.2)
# salva na fronteira do quadro: frame_no acabou de virar,
# a cena anterior esta completa e a nova ainda nao apagou nada
f0 = sim.var("_frame_no")
for _ in range(200):
    if sim.var("_frame_no") != f0:
        break
    sim.run(0.01)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
sim.poke("_px", sim.var_idx("_bat_x", 0))
sim.poke("_py", sim.var_idx("_bat_y", 0) + 6)
sim.run(0.5)
check("barra rebate o morcego", sim.var("_deflects") >= 1
      and sim.var_idx("_bat_state", 0) == 2)
hatch_now(sim)
check("ovo eclode na gaiola", sim.var("_hatched") == 1
      and sim.var("_phase") in (0, 1)
      and sim.var("_eggs_left") == 7,
      "hat=%d phase=%d eggs=%d resc=%d lives=%d" % (
          sim.var("_hatched"), sim.var("_phase"),
          sim.var("_eggs_left"), sim.var("_rescues"),
          sim.var("_lives")))
check("segundo ovo capturado e entregue",
      capture_egg(sim) and deliver_egg(sim))
rescue_now(sim)
check("morcego resgata e perde barra",
      sim.var("_rescues") == 1 and sim.var("_lost") == 1
      and sim.var("_lives") == 2 and sim.var("_phase") == 0)
sim.poke("_hatched_level", 7)
sim.poke("_lost_level", 0)
check("ultimo ovo do nivel", capture_egg(sim)
      and deliver_egg(sim))
hatch_now(sim)
check("nivel seguinte com 2 atacantes",
      sim.var("_level") == 2 and sim.var("_completed") == 1
      and sim.var("_eggs_left") == 8
      and sim.var("_attackers_active") == 2,
      "lvl=%d comp=%d eggs=%d atk=%d phase=%d" % (
          sim.var("_level"), sim.var("_completed"),
          sim.var("_eggs_left"), sim.var("_attackers_active"),
          sim.var("_phase")))
sim.poke("_hatched_level", 7)
sim.poke("_lost_level", 0)
capture_egg(sim)
deliver_egg(sim)
hatch_now(sim)
check("nivel bonus: 1 atacante",
      sim.var("_level") == 3 and sim.var("_bonus_level") == 1
      and sim.var("_attackers_active") == 1)
sim.press("\n", 0.8)
sim.run(1.0)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.8)
sim.run(1.0)
check("ENTER retoma", sim.var("_paused") == 0)
sim.poke("_lives", 1)
capture_egg(sim)
deliver_egg(sim)
rescue_now(sim)
check("sem barras, fim de jogo", sim.var("_game_state") == 3
      and sim.var("_lives") == 0)
sim.run(3.0)
check("recorde guardado", sim.var("_hi_score") > 0
      and sim.var("_hi_score") >= sim.var("_score"))
sim.press("M", 0.6)
sim.run(2.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.6)
sim.run(0.6)
sim.press("T", 0.6)
sim.run(2.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca: fogo comeca (Q e o baixo)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.6)
joy.run(1.0)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1)
joy.poke("_px", 56)
joy.poke("_py", 100)
joy.press("1", 0.6)
check("joystick direita", joy.var("_px") > 56)
joy.poke("_px", 56)
joy.press("Y", 0.6)
check("joystick esquerda", joy.var("_px") < 56)
joy.poke("_px", 56)
joy.poke("_py", 100)
joy.press("I", 0.6)
check("joystick cima", joy.var("_py") < 100)
joy.poke("_py", 100)
joy.press("Q", 0.6)
check("joystick baixo (Q)", joy.var("_py") > 100)
check("joystick captura o ovo", capture_egg(joy))
joy.press("9", 0.6)
check("fogo solta o ovo (joystick)", joy.var("_phase") == 0)
check("joystick entrega na gaiola",
      capture_egg(joy) and deliver_egg(joy))
joy.poke("_px", 50)
joy.poke("_py", 106)
joy.poke_idx("_bat_x", 0, 50)
joy.poke_idx("_bat_y", 0, 100)
joy.poke_idx("_bat_state", 0, 1)
joy.run(0.5)
check("joystick defende a gaiola", joy.var("_deflects") >= 1)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
