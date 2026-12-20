#!/usr/bin/env python3
"""Smoke test do binario do BYTE-MAN num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (byte-man, porta 0x98), fiel monocromatica RG6/HGR
256x192 (byte-man-mono, porta 0x9E) e blocos SG6 64x48
(byte-man-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado no
nivel 1 com 166 pontos, movimentos O/P/I/Q, parede que
bloqueia, ponto de 10, energizador de 50 que assusta,
fantasma comido por 200 e cadeia de 400, susto que acaba,
fruta apos 70 pontos valendo 100, tunel lateral, contato
que mata mantendo os pontos, nivel limpo avancando,
pausa, fim de jogo, abandono com T e, em maquina fresca,
inicio pelo fogo com rumos e pausa do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "byte-man"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/byte-man-sg6-screen.ppm" if SG6 else
    "/tmp/byte-man-mono-screen.ppm" if MONO else
    "/tmp/byte-man-screen.ppm")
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
for name in ("_game_state", "_level", "_lives",
             "_score", "_hi_score", "_px", "_py", "_pdir",
             "_pwant", "_dots_left", "_dots_eaten",
             "_ghosts_eaten", "_deaths", "_completed",
             "_paused", "_fright_timer", "_fright_chain",
             "_fruit_active", "_fruit_taken",
             "_grace_timer", "_frame_no",
             "_gx", "_gy", "_gdir", "_gstate", "_gtimer",
             "_cell", "_control_joystick_mode",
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


def place(sim, col, row, pdir=1):
    sim.poke("_px", col * 8 + 4)
    sim.poke("_py", 16 + row * 8 + 4)
    sim.poke("_pdir", pdir)
    sim.poke("_pwant", pdir)


def set_ghost(sim, i, col, row, state, gdir=1):
    sim.poke_idx("_gx", i, col * 8 + 4)
    sim.poke_idx("_gy", i, 16 + row * 8 + 4)
    sim.poke_idx("_gstate", i, state)
    sim.poke_idx("_gdir", i, gdir)


def calm(sim):
    """Fantasmas renascendo longe, tregua longa, sem susto/fruta."""
    for i in range(4):
        set_ghost(sim, i, 7 + (i & 1), 9, 2)
        addr = symbols["_gtimer"] + i * 2
        sim.m.memory[addr] = 0xFF
        sim.m.memory[addr + 1] = 0x7F
    sim.poke("_grace_timer", 999)
    sim.poke("_fright_timer", 0)
    sim.poke("_fruit_active", 0)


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
check("inicio teclado nivel 1 com 166 pontos",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") <= 60
      and 155 <= sim.var("_dots_left") <= 166
      and sim.var("_px") < 60
      and sim.var("_control_joystick_mode") == 0,
      "dots=%d px=%d" % (sim.var("_dots_left"), sim.var("_px")))
sim.poke("_grace_timer", 999)  # previa sem captura no meio do quadro
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
# movimentos na linha 15 (corredor aberto) e coluna 1
calm(sim)
place(sim, 8, 15)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 68 and sim.var("_pdir") == 1,
      "px=%d" % sim.var("_px"))
place(sim, 8, 15)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 68 and sim.var("_pdir") == 0,
      "px=%d" % sim.var("_px"))
place(sim, 4, 15)
sim.press("I", 0.3)
check("I sobe", sim.var("_py") < 16 + 15 * 8 + 4
      and sim.var("_pdir") == 3, "py=%d" % sim.var("_py"))
place(sim, 4, 3)
sim.press("Q", 0.3)
check("Q desce", sim.var("_py") > 16 + 3 * 8 + 4
      and sim.var("_pdir") == 2, "py=%d" % sim.var("_py"))
# parede bloqueia: coluna 1 linha 1, para cima e parede (linha 0)
calm(sim)
place(sim, 1, 1, 3)
sim.run(1.0)
check("parede bloqueia", sim.var("_py") == 16 + 8 + 4,
      "py=%d" % sim.var("_py"))
# comer ponto comum vale 10
calm(sim)
place(sim, 7, 3, 0)
score0 = sim.var("_score"); dots0 = sim.var("_dots_left")
sim.run(1.0)
check("ponto comum vale 10 e some",
      sim.var("_score") >= score0 + 10
      and sim.var("_dots_left") < dots0
      and sim.var("_dots_eaten") >= 1,
      "score=%d dots=%d" % (sim.var("_score"),
                            sim.var("_dots_left")))
# energizador: 50 e fantasmas assustados
calm(sim)
for i in range(4):
    sim.poke_idx("_gstate", i, 0)
sim.poke("_grace_timer", 999)
place(sim, 13, 17, 0)
score0 = sim.var("_score")
sim.run(1.5)
check("energizador vale 50 e assusta",
      sim.var("_score") >= score0 + 50
      and sim.var("_fright_timer") > 0
      and sim.var_idx("_gstate", 0) == 1,
      "score=%d fright=%d" % (sim.var("_score"),
                              sim.var("_fright_timer")))
# comer fantasma assustado: 200 e renasce no centro
place(sim, 8, 15, 0)
set_ghost(sim, 0, 8, 15, 1)
sim.poke("_fright_timer", 300)
score0 = sim.var("_score"); eaten0 = sim.var("_ghosts_eaten")
sim.run(1.0)
check("fantasma assustado vale 200 e renasce",
      sim.var("_score") == score0 + 200
      and sim.var("_ghosts_eaten") == eaten0 + 1
      and sim.var_idx("_gstate", 0) == 2,
      "score=%d" % sim.var("_score"))
# cadeia: segundo fantasma vale 400
calm(sim)
place(sim, 8, 15, 0)
set_ghost(sim, 1, 8, 15, 1)
sim.poke("_fright_timer", 300)
sim.poke("_fright_chain", 1)
score0 = sim.var("_score")
sim.run(1.0)
check("cadeia vale 400", sim.var("_score") == score0 + 400,
      "score=%d" % sim.var("_score"))
# susto acaba e fantasma volta ao normal
calm(sim)
set_ghost(sim, 0, 7, 9, 1)
sim.poke("_fright_timer", 3)
sim.run(1.0)
check("susto acaba", sim.var("_fright_timer") <= 0
      and sim.var_idx("_gstate", 0) == 0)
# fruta aparece apos 70 pontos e vale 100 x nivel
calm(sim)
sim.poke("_dots_eaten", 69)
place(sim, 4, 11, 0)
sim.run(1.0)
check("fruta aparece apos 70 pontos",
      sim.var("_fruit_active") == 1,
      "eaten=%d" % sim.var("_dots_eaten"))
place(sim, 6, 12, 1)
score0 = sim.var("_score"); taken0 = sim.var("_fruit_taken")
sim.run(1.0)
check("fruta vale 100 no nivel 1",
      sim.var("_score") >= score0 + 100
      and sim.var("_fruit_taken") == taken0 + 1
      and sim.var("_fruit_active") == 0,
      "score=%d" % sim.var("_score"))
# tunel lateral: sai pela esquerda, volta pela direita
calm(sim)
place(sim, 1, 9, 1)
sim.run(2.0)
check("tunel atravessa a tela", sim.var("_px") > 100,
      "px=%d" % sim.var("_px"))
# contato com fantasma normal mata e relanca mantendo pontos
calm(sim)
place(sim, 8, 15, 0)
set_ghost(sim, 0, 8, 15, 0)
sim.poke("_grace_timer", 0)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
dots0 = sim.var("_dots_left")
sim.run(2.0); wait_game(sim)
check("contato mata e relanca mantendo pontos",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_level") == 1
      and dots0 - 3 <= sim.var("_dots_left") <= dots0
      and sim.var("_px") <= 60,
      "lives=%d dots=%d" % (sim.var("_lives"),
                            sim.var("_dots_left")))
# limpar o nivel avanca (resta 1 ponto, comer ele)
calm(sim)
for idx in range(320):
    if sim.var_idx("_cell", idx) >= 2:
        sim.poke_idx("_cell", idx, 0)
sim.poke_idx("_cell", 15 * 16 + 8, 2)
sim.poke("_dots_left", 1)
place(sim, 7, 15, 0)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.run(2.0)
check("nivel limpo anuncia", sim.var("_game_state") == 4
      and sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1,
      "state=%d level=%d" % (sim.var("_game_state"),
                             sim.var("_level")))
sim.run(3.0); wait_game(sim)
check("nivel 2 com pontos novos", sim.var("_game_state") == 2
      and sim.var("_level") == 2
      and 155 <= sim.var("_dots_left") <= 166)
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim)
sim.poke("_lives", 1)
place(sim, 8, 15, 0)
set_ghost(sim, 0, 8, 15, 0)
sim.poke("_grace_timer", 0)
sim.run(3.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e pausa
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and 155 <= sim2.var("_dots_left") <= 166)
calm(sim2)
place(sim2, 8, 15)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 68,
      "px=%d" % sim2.var("_px"))
place(sim2, 8, 15)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 68,
      "px=%d" % sim2.var("_px"))
place(sim2, 4, 15)
sim2.press("I", 0.3)
check("joystick sobe", sim2.var("_py") < 16 + 15 * 8 + 4,
      "py=%d" % sim2.var("_py"))
place(sim2, 4, 3)
sim2.press("Q", 0.3)
check("joystick desce", sim2.var("_py") > 16 + 3 * 8 + 4,
      "py=%d" % sim2.var("_py"))
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick pausa", sim2.var("_paused") == 1)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick retoma", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
