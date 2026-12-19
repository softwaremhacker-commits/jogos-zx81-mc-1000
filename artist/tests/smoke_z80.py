#!/usr/bin/env python3
"""Smoke test do binario do ARTIST num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(artist, porta 0x98), fiel monocromatica RG6/HGR
256x192 (artist-mono, porta 0x9E) e blocos SG6 64x48
elementos (artist-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro: titulo, ajuda, inicio pelo 0, cursor nas teclas 1-9 e Q/A/O/P, traco com D, caneta erguida nao pinta, cor/pincel/carimbo 5, apagar com E, linha/retangulo/circulo, preenchimento, guardar nas memorias 3 e 5 (digito nao move nem carimba), limpar X X, desfazer/refazer, recuperar, memoria vazia nao apaga, inverter, ajuda a partir da tela e joystick (fogo alterna a caneta e desenha). Posicoes exatas por poke onde o roteiro precisa.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "artist"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/artist-sg6-screen.ppm" if SG6 else
    "/tmp/artist-mono-screen.ppm" if MONO else
    "/tmp/artist-screen.ppm")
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
for name in ("_game_state", "_cursor_x", "_cursor_y",
             "_pen_mode", "_ink", "_brush", "_score",
             "_mem_mask", "_mem_count", "_pending_op",
             "_tool_mode", "_anchor_x", "_anchor_y",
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

    def press(self, ch, sec=0.45):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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
    sim.run(0.15)


def cell_inked(sim, cx, cy):
    """Celula da tela de desenho (38x30) tem tinta na VRAM?"""
    if SG6:
        return sim.pixel(13 + cx, 10 + cy) != 4
    if MONO:
        # tinta 1 cheia, 2 metade de cima, 3 metade de baixo
        return (sim.pixel((26 + cx * 2) * 2 + 1,
                          36 + cy * 4 + 1) == 0 or
                sim.pixel((26 + cx * 2) * 2 + 1,
                          36 + cy * 4 + 3) == 0)
    return sim.pixel(26 + cx * 2, 36 + cy * 4 + 1) != 2


def goto(sim, cx, cy):
    sim.poke("_cursor_x", cx)
    sim.poke("_cursor_y", cy)
    sim.run(0.3)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H")
sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(2.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# inicio pelo 0 (teclado, etiqueta do Starfighter)
sim.press("0")
sim.run(3.0)
check("tela de desenho abre", sim.var("_game_state") == 1
      and sim.var("_cursor_x") == 19 and sim.var("_cursor_y") == 15
      and sim.var("_pen_mode") == 0 and sim.var("_score") == 0
      and sim.var("_control_joystick_mode") == 0)

# cursor nas teclas de 1 a 9 e Q/A/O/P, sem pintar
hold(sim, "6", 0.5)
check("6 move a direita", sim.var("_cursor_x") >= 22,
      "x=%d" % sim.var("_cursor_x"))
hold(sim, "8", 0.5)
check("8 move para cima", sim.var("_cursor_y") <= 12,
      "y=%d" % sim.var("_cursor_y"))
x1, y1 = sim.var("_cursor_x"), sim.var("_cursor_y")
hold(sim, "1", 0.5)
check("1 move diagonal", sim.var("_cursor_x") < x1 - 2
      and sim.var("_cursor_y") > y1 + 2,
      "x=%d y=%d" % (sim.var("_cursor_x"), sim.var("_cursor_y")))
x1, y1 = sim.var("_cursor_x"), sim.var("_cursor_y")
hold(sim, "9", 0.5)
check("9 move diagonal NE", sim.var("_cursor_x") > x1 + 2
      and sim.var("_cursor_y") < y1 - 2)
hold(sim, "O", 0.5)
check("O move a esquerda", sim.var("_cursor_x") < x1 + 2)
check("caneta erguida nao pinta", sim.var("_score") == 0)

# traco de verdade: D abaixa a caneta e 6 desenha a linha
goto(sim, 10, 20)
sim.press("D")
sim.run(0.5)
check("D abaixa a caneta e carimba", sim.var("_pen_mode") == 1
      and sim.var("_score") == 1 and cell_inked(sim, 10, 20),
      "cel=%d" % sim.var("_score"))
hold(sim, "6", 1.0)
score_stroke = sim.var("_score")
check("traco horizontal desenhado", score_stroke >= 6
      and cell_inked(sim, 13, 20),
      "cel=%d x=%d" % (score_stroke, sim.var("_cursor_x")))
sim.press("M")
sim.run(0.5)
hold(sim, "8", 0.5)
check("M ergue e mover nao pinta", sim.var("_pen_mode") == 0
      and sim.var("_score") == score_stroke)

# cor, pincel e carimbo com 5
ink0 = sim.var("_ink")
sim.press("C")
sim.run(0.5)
check("C troca a cor", sim.var("_ink") == ink0 % 3 + 1,
      "cor=%d" % sim.var("_ink"))
sim.press("B")
sim.run(0.5)
goto(sim, 34, 25)
score0 = sim.var("_score")
sim.press("5")
sim.run(0.5)
check("pincel 2 carimba 2x2 com 5", sim.var("_brush") == 2
      and sim.var("_score") == score0 + 4
      and cell_inked(sim, 35, 26),
      "cel=%d" % sim.var("_score"))
sim.press("B")
sim.run(0.3)
sim.press("B")
sim.run(0.5)
check("pincel volta a 1", sim.var("_brush") == 1)

# apagar com E sobre o traco
goto(sim, 10, 20)
score0 = sim.var("_score")
sim.press("E")
sim.run(0.5)
check("E apaga a celula", sim.var("_pen_mode") == 2
      and sim.var("_score") == score0 - 1)
sim.press("M")
sim.run(0.5)

# linha com L
goto(sim, 5, 5)
sim.press("L")
sim.run(0.5)
check("L marca a ancora", sim.var("_tool_mode") == 1
      and sim.var("_anchor_x") == 5 and sim.var("_anchor_y") == 5)
goto(sim, 15, 5)
score0 = sim.var("_score")
sim.press("L")
sim.run(1.0)
check("linha desenhada", sim.var("_tool_mode") == 0
      and sim.var("_score") == score0 + 11
      and cell_inked(sim, 10, 5),
      "cel=%d" % sim.var("_score"))

# retangulo com R
goto(sim, 20, 8)
sim.press("R")
sim.run(0.5)
goto(sim, 30, 16)
score0 = sim.var("_score")
sim.press("R")
sim.run(1.0)
check("retangulo desenhado", sim.var("_score") == score0 + 36
      and cell_inked(sim, 25, 8) and cell_inked(sim, 20, 12)
      and not cell_inked(sim, 25, 12),
      "cel=%d" % sim.var("_score"))

# circulo com K (centro 10,12, raio 4)
goto(sim, 10, 12)
sim.press("K")
sim.run(0.5)
goto(sim, 14, 12)
score0 = sim.var("_score")
expected = sum(1 for yy in range(30) for xx in range(38)
               if int(((xx - 10) ** 2 + (yy - 12) ** 2) ** 0.5) == 4)
sim.press("K")
sim.run(1.0)
check("circulo desenhado", sim.var("_score") == score0 + expected
      and cell_inked(sim, 14, 12) and cell_inked(sim, 10, 8),
      "cel=%d esperado=+%d" % (sim.var("_score"), expected))

# preenchimento dentro do retangulo: interior 9x7 = 63
goto(sim, 25, 12)
score0 = sim.var("_score")
sim.press("F")
sim.run(6.0)
check("preenchimento enche o interior",
      sim.var("_score") == score0 + 63
      and cell_inked(sim, 25, 12),
      "cel=%d" % sim.var("_score"))
score_full = sim.var("_score")

goto(sim, 2, 28)
sim.run(0.5)

# guardar na memoria 3: o digito nao move nem alterna a caneta
sim.press("S")
sim.run(0.5)
check("S pede a memoria", sim.var("_pending_op") == 1)
cx, cy = sim.var("_cursor_x"), sim.var("_cursor_y")
sim.press("3")
sim.run(0.8)
check("guardado na memoria 3", sim.var("_pending_op") == 0
      and sim.var("_mem_count") == 1
      and sim.var("_mem_mask") == (1 << 3)
      and sim.var("_cursor_x") == cx and sim.var("_cursor_y") == cy
      and sim.var("_pen_mode") == 0
      and sim.var("_score") == score_full,
      "mascara=%d" % sim.var("_mem_mask"))
check("placar espelhado", sim.m.memory[0x0124] == 1,
      str(sim.m.memory[0x0124]))

# limpar com X duas vezes e desfazer/refazer com U
sim.press("X")
sim.run(0.5)
check("um X so arma a limpeza", sim.var("_score") == score_full)
sim.press("X")
sim.run(2.0)
check("X X limpa a tela", sim.var("_score") == 0)
sim.press("U")
sim.run(2.0)
check("U desfaz a limpeza", sim.var("_score") == score_full)
sim.press("U")
sim.run(2.0)
check("U de novo refaz", sim.var("_score") == 0)

# recuperar da memoria 3; memoria vazia nao apaga
sim.press("G")
sim.run(0.5)
sim.press("3")
sim.run(2.0)
check("recuperado da memoria 3", sim.var("_score") == score_full
      and cell_inked(sim, 25, 12))
# preview com o desenho recuperado (redesenho total, sem artefato)
for _ in range(10):
    sim.run(0.2)
    if sim.var("_cursor_shown"):
        break
save_images(sim, PPM, PREVIEW)
sim.press("G")
sim.run(0.5)
sim.press("7")
sim.run(1.0)
check("memoria vazia nao apaga", sim.var("_score") == score_full
      and sim.var("_mem_count") == 1)

# guardar na memoria 5 nao carimba (regressao do digito 5)
sim.press("S")
sim.run(0.5)
sim.press("5")
sim.run(0.8)
check("guardado na memoria 5 sem carimbar",
      sim.var("_mem_count") == 2
      and sim.var("_mem_mask") == (1 << 3) | (1 << 5)
      and sim.var("_score") == score_full)

# inverter e desfazer
sim.press("N")
sim.run(4.0)
# rotacao v -> v+1 mod 4: so as celulas de tinta 3 apagam
check("N inverte as tintas", sim.var("_score") >= 1100
      and cell_inked(sim, 2, 28),
      "cel=%d" % sim.var("_score"))
sim.press("U")
sim.run(2.0)
check("U desfaz a inversao", sim.var("_score") == score_full)

# ajuda a partir da tela preserva o desenho
sim.press("H")
sim.run(2.0)
check("ajuda abre da tela", sim.var("_game_state") == 3)
sim.press("M")
sim.run(3.0)
check("ajuda volta ao desenho", sim.var("_game_state") == 1
      and sim.var("_score") == score_full)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo abre, direcoes movem, fogo abaixa a caneta
sim = Sim()
sim.run(3.0)
sim.press("9")                          # fogo do joystick
sim.run(3.0)
check("inicio por fogo", sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1)
hold(sim, "Y", 0.5)                     # joystick esquerda
check("joystick move a esquerda", sim.var("_cursor_x") <= 17,
      "x=%d" % sim.var("_cursor_x"))
hold(sim, "I", 0.5)                     # joystick sobe
check("joystick move para cima", sim.var("_cursor_y") <= 12,
      "y=%d" % sim.var("_cursor_y"))
sim.press("9", sec=0.5)                 # fogo abaixa a caneta
sim.run(0.8)
check("fogo abaixa a caneta e pinta", sim.var("_pen_mode") == 1
      and sim.var("_score") >= 1,
      "cel=%d" % sim.var("_score"))
hold(sim, "1", 1.0)                     # joystick direita
check("joystick desenha o traco", sim.var("_score") >= 5,
      "cel=%d" % sim.var("_score"))
sim.press("9", sec=0.5)
sim.run(0.8)
check("fogo ergue a caneta", sim.var("_pen_mode") == 0)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
