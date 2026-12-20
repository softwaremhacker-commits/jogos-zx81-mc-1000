#!/usr/bin/env python3
"""Smoke test do binario do Z-XTRICATOR num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (z-xtricator, porta 0x98), fiel monocromatica RG6/HGR
256x192 (z-xtricator-mono, porta 0x9E) e blocos SG6 64x48
(z-xtricator-sg6, porta 0x60; renderizado aqui pelo datasheet
do MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, inicio pelo teclado, movimentos,
gravidade, laser que abate, bomba Zapper (e bomba vazia),
resgate voando baixo, prisioneiro perdido, nova onda,
colisao, tiro inimigo, chao, pausa, fim de jogo, abandono
e, em maquina fresca, inicio, movimento, laser e Zapper
pelo joystick. (Quest Adventure e so Spectrum 48K; o
substituto Z-XTRICATOR e ZX81 16K da Software Farm.)
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "z-xtricator"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/z-xtricator-sg6-screen.ppm" if SG6 else
    "/tmp/z-xtricator-mono-screen.ppm" if MONO else
    "/tmp/z-xtricator-screen.ppm")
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
             "_wave", "_bombs", "_px", "_py", "_vy", "_paused",
             "_frame_no", "_rescued", "_kills", "_missed",
             "_wave_rescued", "_shots_fired", "_bombs_used",
             "_invuln", "_prisoner_x", "_prisoner_alive",
             "_ex", "_ey", "_ealive", "_etype",
             "_ebx", "_eby", "_ebalive",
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


def place(sim, x, y):
    sim.poke("_px", x)
    sim.poke("_py", y)
    sim.poke("_vy", 0)
    sim.poke("_invuln", 600)


def clear_enemies(sim):
    for i in range(6):
        sim.poke_idx("_ealive", i, 0)
    for i in range(3):
        sim.poke_idx("_ebalive", i, 0)


def put_enemy(sim, i, x, y, etype=0):
    sim.poke_idx("_ex", i, x)
    sim.poke_idx("_ey", i, y)
    sim.poke_idx("_etype", i, etype)
    sim.poke_idx("_ealive", i, 1)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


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
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_bombs") == 3 and sim.var("_wave") == 1
      and sim.var("_control_joystick_mode") == 0)
put_enemy(sim, 0, 84, 52, 0)
put_enemy(sim, 1, 100, 96, 2)
sim.poke("_prisoner_alive", 1)
sim.poke("_prisoner_x", 88)
place(sim, 24, 70)
sim.poke("_invuln", 0)
# captura no fim de um quadro desenhado (asa vermelha da nave
# visivel), nao no meio do apagar/redesenhar incremental
for _ in range(120):
    sim.run(0.01)
    py_now = sim.var("_py")
    if SG6:
        visible = sim.pixel(13, (py_now + 5) // 4) == 3
    elif MONO:
        visible = sim.pixel(52, py_now + 5) == 1
    else:
        visible = sim.pixel(26, py_now + 5) == 3
    if visible:
        break
save_images(sim, PPM, PREVIEW)
clear_enemies(sim)
sim.poke("_prisoner_alive", 0)
place(sim, 30, 80)
sim.press("I", 0.3)
check("I sobe contra a gravidade", sim.var("_py") < 80,
      "py=%d" % sim.var("_py"))
place(sim, 30, 60)
sim.press("Q", 0.3)
check("Q desce", sim.var("_py") > 60, "py=%d" % sim.var("_py"))
place(sim, 30, 60)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 30,
      "px=%d" % sim.var("_px"))
place(sim, 30, 60)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 30,
      "px=%d" % sim.var("_px"))
place(sim, 30, 50)
sim.run(1.2)
check("gravidade puxa para baixo", sim.var("_py") > 54,
      "py=%d" % sim.var("_py"))
clear_enemies(sim)
place(sim, 20, 60)
put_enemy(sim, 0, 62, 60, 0)
kills0 = sim.var("_kills")
score0 = sim.var("_score")
shots0 = sim.var("_shots_fired")
sim.press("M", 0.3); sim.run(1.5)
check("laser dispara e abate",
      sim.var("_shots_fired") > shots0
      and sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 100,
      "kills=%d pts=%d" % (sim.var("_kills"), sim.var("_score")))
clear_enemies(sim)
place(sim, 20, 60)
put_enemy(sim, 0, 80, 40, 1)
put_enemy(sim, 1, 95, 110, 2)
kills0 = sim.var("_kills")
sim.press("B", 0.3); sim.run(1.0)
check("Zapper destroi todos",
      sim.var("_bombs") == 2 and sim.var("_bombs_used") == 1
      and sim.var("_kills") == kills0 + 2
      and sim.var_idx("_ealive", 0) == 0
      and sim.var_idx("_ealive", 1) == 0)
sim.poke("_bombs", 0)
put_enemy(sim, 0, 80, 40, 0)
sim.press("B", 0.3); sim.run(1.0)
check("sem bomba nao usa Zapper",
      sim.var("_bombs") == 0 and sim.var("_bombs_used") == 1
      and sim.var_idx("_ealive", 0) == 1)
sim.poke("_bombs", 3)
clear_enemies(sim)
place(sim, 40, 140)
sim.poke("_prisoner_alive", 1)
sim.poke("_prisoner_x", 48)
score0 = sim.var("_score")
sim.run(0.8)
check("resgate voando baixo",
      sim.var("_rescued") == 1
      and sim.var("_prisoner_alive") == 0
      and sim.var("_score") == score0 + 250,
      "pts=%d" % sim.var("_score"))
place(sim, 40, 40)
sim.poke("_prisoner_alive", 1)
sim.poke("_prisoner_x", 48)
sim.run(0.6)
check("alto nao resgata", sim.var("_rescued") == 1
      and sim.var("_prisoner_alive") == 1)
place(sim, 40, 40)
sim.poke("_prisoner_x", 3)
sim.run(1.0)
check("prisioneiro perdido", sim.var("_missed") == 1
      and sim.var("_prisoner_alive") == 0)
sim.poke("_wave_rescued", 4)
place(sim, 40, 140)
sim.poke("_prisoner_alive", 1)
sim.poke("_prisoner_x", 48)
sim.run(1.5)
check("nova onda com bomba extra",
      sim.var("_wave") == 2 and sim.var("_wave_rescued") == 0
      and sim.var("_bombs") == 4,
      "onda=%d bom=%d" % (sim.var("_wave"), sim.var("_bombs")))
place(sim, 30, 60)
sim.press("\n"); sim.run(0.5)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
clear_enemies(sim)
place(sim, 40, 70)
sim.poke("_invuln", 0)
put_enemy(sim, 0, 44, 70, 0)
lives0 = sim.var("_lives")
sim.run(0.8)
check("colisao custa vida", sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 2,
      "vid=%d" % sim.var("_lives"))
clear_enemies(sim)
place(sim, 40, 70)
sim.poke("_invuln", 0)
sim.poke_idx("_ebx", 0, 58)
sim.poke_idx("_eby", 0, 73)
sim.poke_idx("_ebalive", 0, 1)
lives0 = sim.var("_lives")
sim.run(0.8)
check("tiro inimigo custa vida",
      sim.var("_lives") == lives0 - 1,
      "vid=%d" % sim.var("_lives"))
clear_enemies(sim)
sim.poke("_lives", 3)
place(sim, 40, 162)
sim.poke("_invuln", 600)
lives0 = sim.var("_lives")
sim.run(0.8)
check("chao custa vida", sim.var("_lives") == lives0 - 1,
      "vid=%d" % sim.var("_lives"))
clear_enemies(sim)
sim.poke("_lives", 1)
place(sim, 40, 70)
sim.poke("_invuln", 0)
put_enemy(sim, 0, 44, 70, 0)
sim.run(2.5)
check("fim de jogo", sim.var("_game_state") == 3
      and sim.var("_lives") == 0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
place(sim2, 30, 80)
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_py") < 80)
place(sim2, 30, 60)
sim2.press("Q", 0.3)
check("joystick baixo (Q)", sim2.var("_py") > 60)
place(sim2, 30, 60)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 30)
place(sim2, 30, 60)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 30)
clear_enemies(sim2)
place(sim2, 20, 60)
put_enemy(sim2, 0, 62, 60, 0)
sim2.press("9", 0.3); sim2.run(1.5)
check("fogo do joystick abate com laser",
      sim2.var("_kills") == 1 and sim2.var("_shots_fired") >= 1)
clear_enemies(sim2)
place(sim2, 20, 60)
put_enemy(sim2, 0, 85, 50, 0)
sim2.press2("Q", "9", 0.3); sim2.run(1.0)
check("baixo+fogo usa o Zapper",
      sim2.var("_bombs") == 2
      and sim2.var_idx("_ealive", 0) == 0
      and sim2.var("_kills") == 2)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
