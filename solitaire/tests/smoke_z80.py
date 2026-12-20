#!/usr/bin/env python3
"""Smoke test do binario do SOLITAIRE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(solitaire, porta 0x98), fiel monocromatica RG6/HGR 256x192
(solitaire-mono, porta 0x9E) e blocos SG6 64x48 elementos
(solitaire-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado conferindo a
distribuicao real (monte 24, colunas 1-7), D virando carta, e
cenarios com a mesa arranjada pelo harness (poke nas pilhas;
todo o jogo e pela matriz) cobrindo descarte->coluna, movimento
ilegal e cancelamento, sequencia de 3 estendendo a selecao e
virando a carta exposta, dama recusada e rei aceito em coluna
vazia, as e 2 para o fundo com F, fundo->coluna com penalidade,
reciclagem do descarte, F ilegal, e vitoria montada (fundos
A-D de cada naipe, reis nas colunas, F quatro vezes); volta ao
titulo e, em maquina fresca, inicio por fogo (joystick) com
virada, selecao e movimento pelo fogo. Precisa do pacote Python
z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "solitaire"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/solitaire-sg6-screen.ppm" if SG6 else
    "/tmp/solitaire-mono-screen.ppm" if MONO else
    "/tmp/solitaire-screen.ppm")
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
for name in ("_game_state", "_score", "_moves", "_illegal",
             "_games", "_won", "_flips", "_redeals", "_cursor",
             "_sel_pile", "_sel_count", "_stock", "_stock_n",
             "_waste", "_waste_n", "_found", "_found_n",
             "_tab", "_tab_n", "_tab_down",
             "_control_joystick_mode", "__BSS_END_head"):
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

    def press(self, ch, sec=0.60):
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


def card(rank, suit=0):
    """rank 1-13 (1=as, 11=J, 12=Q, 13=K), naipe 0-3."""
    return suit * 13 + rank - 1




def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def found_total(sim):
    return sum(sim.var_idx("_found_n", i) for i in range(4))


def clear_table(sim, cursor=0, score=0):
    """Mesa vazia arranjada pelo harness; o jogo e pela matriz."""
    sim.poke("_stock_n", 0)
    sim.poke("_waste_n", 0)
    for i in range(4):
        poke_idx(sim, "_found_n", i, 0)
    for i in range(7):
        poke_idx(sim, "_tab_n", i, 0)
        poke_idx(sim, "_tab_down", i, 0)
    sim.poke("_score", score)
    sim.poke("_moves", 0)
    sim.poke("_illegal", 0)
    sim.poke("_flips", 0)
    sim.poke("_redeals", 0)
    sim.poke("_sel_pile", -1)
    sim.poke("_sel_count", 0)
    sim.poke("_cursor", cursor)


def set_tab(sim, col, cards, down=0):
    for i, c in enumerate(cards):
        poke_idx(sim, "_tab", col * 19 + i, c)
    poke_idx(sim, "_tab_n", col, len(cards))
    poke_idx(sim, "_tab_down", col, down)


def set_waste(sim, cards):
    for i, c in enumerate(cards):
        poke_idx(sim, "_waste", i, c)
    sim.poke("_waste_n", len(cards))


def set_found(sim, f, cards):
    for i, c in enumerate(cards):
        poke_idx(sim, "_found", f * 13 + i, c)
    poke_idx(sim, "_found_n", f, len(cards))


# BSS abaixo de $4000 (limite 16 KB)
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
tab_counts = [sim.var_idx("_tab_n", i) for i in range(7)]
tab_downs = [sim.var_idx("_tab_down", i) for i in range(7)]
check("inicio: distribuicao real",
      sim.var("_game_state") == 2
      and sim.var("_stock_n") == 24
      and sim.var("_waste_n") == 0
      and tab_counts == [1, 2, 3, 4, 5, 6, 7]
      and tab_downs == [0, 1, 2, 3, 4, 5, 6]
      and sim.var("_cursor") == 0
      and sim.var("_control_joystick_mode") == 0,
      "colunas=%s" % tab_counts)
sim.press("D"); sim.run(1.0)
check("D vira carta do monte",
      sim.var("_stock_n") == 23 and sim.var("_waste_n") == 1
      and sim.var("_moves") == 1)
save_images(sim, PPM, PREVIEW)

# descarte 7 de copas sobre 8 de espadas
clear_table(sim, cursor=1)
set_waste(sim, [card(7, 1)])
set_tab(sim, 0, [card(8, 0)])
sim.press("\n"); sim.run(0.8)
check("ENTER pega o descarte",
      sim.var("_sel_pile") == 1 and sim.var("_sel_count") == 1)
sim.press("A"); sim.run(0.6)            # cursor p/ coluna 1
sim.press("O"); sim.run(0.6)            # cursor p/ coluna 0
check("cursor navega Q/A/O/P", sim.var("_cursor") == 7)
sim.press("\n"); sim.run(1.0)
check("7 vermelho sobre 8 preto",
      sim.var_idx("_tab_n", 0) == 2
      and sim.var("_waste_n") == 0
      and sim.var("_score") == 5 and sim.var("_moves") == 1
      and sim.var("_sel_pile") == -1)
check("pontos espelhados no modo de jogo",
      sim.m.memory[0x0123] == 5)

# ilegal: 7 vermelho sobre 8 vermelho; C cancela
clear_table(sim, cursor=1)
set_waste(sim, [card(7, 1)])
set_tab(sim, 0, [card(8, 1)])
sim.press("\n"); sim.run(0.6)
sim.press("A"); sim.run(0.6)
sim.press("O"); sim.run(0.6)
sim.press("\n"); sim.run(0.8)
check("mesma cor e recusado",
      sim.var("_illegal") == 1 and sim.var("_waste_n") == 1
      and sim.var_idx("_tab_n", 0) == 1
      and sim.var("_sel_pile") == 1)
sim.press("C"); sim.run(0.6)
check("C cancela a selecao", sim.var("_sel_pile") == -1)

# sequencia de 3 estendendo a selecao, virando a exposta
clear_table(sim, cursor=7)
set_tab(sim, 0, [card(3, 3), card(8, 0), card(7, 1),
                 card(6, 0)], down=1)
set_tab(sim, 1, [card(9, 1)])
sim.press("\n"); sim.run(0.6)
sim.press("\n"); sim.run(0.6)
sim.press("\n"); sim.run(0.8)
check("ENTER de novo pega mais cartas",
      sim.var("_sel_pile") == 7 and sim.var("_sel_count") == 3)
sim.press("P"); sim.run(0.6)            # cursor p/ coluna 1
sim.press("\n"); sim.run(1.0)
check("sequencia move e vira a exposta",
      sim.var_idx("_tab_n", 1) == 4
      and sim.var_idx("_tab_n", 0) == 1
      and sim.var_idx("_tab_down", 0) == 0
      and sim.var("_flips") == 1 and sim.var("_score") == 5)

# coluna vazia: dama recusada, rei aceito
clear_table(sim, cursor=1)
set_waste(sim, [card(12, 1)])
sim.press("\n"); sim.run(0.6)
sim.press("A"); sim.run(0.6)
sim.press("O"); sim.run(0.6)
sim.press("\n"); sim.run(0.8)
check("dama em coluna vazia recusada",
      sim.var("_illegal") == 1 and sim.var("_waste_n") == 1)
clear_table(sim, cursor=1)
set_waste(sim, [card(13, 0)])
sim.press("\n"); sim.run(0.6)
sim.press("A"); sim.run(0.6)
sim.press("O"); sim.run(0.6)
sim.press("\n"); sim.run(0.8)
check("rei em coluna vazia aceito",
      sim.var_idx("_tab_n", 0) == 1 and sim.var("_waste_n") == 0
      and sim.var("_score") == 5)

# F manda as e depois o 2 de copas para o fundo
clear_table(sim, cursor=1)
set_waste(sim, [card(2, 1), card(1, 1)])
sim.press("F"); sim.run(0.8)
check("F manda o as p/ o fundo",
      found_total(sim) == 1 and sim.var("_waste_n") == 1
      and sim.var("_score") == 10)
sim.press("F"); sim.run(0.8)
check("F manda o 2 sobre o as",
      found_total(sim) == 2 and sim.var("_waste_n") == 0
      and sim.var("_score") == 20)

# F ilegal: 5 sem fundo compativel
clear_table(sim, cursor=1)
set_waste(sim, [card(5, 1)])
sim.press("F"); sim.run(0.8)
check("F sem destino e recusado",
      sim.var("_illegal") == 1 and sim.var("_waste_n") == 1)

# fundo -> coluna com penalidade de 15
clear_table(sim, cursor=3, score=20)
set_found(sim, 0, [card(1, 1)])
set_tab(sim, 0, [card(2, 0)])
sim.press("\n"); sim.run(0.6)
sim.press("A"); sim.run(0.6)            # coluna 3
sim.press("O"); sim.run(0.5)
sim.press("O"); sim.run(0.5)
sim.press("O"); sim.run(0.6)            # coluna 0
sim.press("\n"); sim.run(0.8)
check("fundo p/ coluna perde 15",
      sim.var_idx("_tab_n", 0) == 2
      and sim.var_idx("_found_n", 0) == 0
      and sim.var("_score") == 5)

# reciclagem: monte vazio, descarte volta e a ordem se repete
clear_table(sim, cursor=0, score=30)
set_waste(sim, [card(3, 3), card(4, 3), card(5, 3)])
sim.press("D"); sim.run(0.8)
check("D recicla o descarte (-20)",
      sim.var("_stock_n") == 3 and sim.var("_waste_n") == 0
      and sim.var("_redeals") == 1 and sim.var("_score") == 10)
sim.press("D"); sim.run(0.8)
check("ordem se repete apos reciclar",
      sim.var("_waste_n") == 1
      and sim.var_idx("_waste", 0) == card(3, 3))

# vitoria montada: fundos A-D de cada naipe, reis nas colunas
clear_table(sim, cursor=7)
for suit in range(4):
    set_found(sim, suit, [card(r, suit) for r in range(1, 13)])
    set_tab(sim, suit, [card(13, suit)])
for i in range(4):
    sim.press("F"); sim.run(0.8)
    if i < 3:
        sim.press("P"); sim.run(0.6)
check("vitoria: 52 cartas no fundo",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and found_total(sim) == 52 and sim.var("_score") == 40
      and sim.var("_games") == 1,
      "fundos=%d pts=%d" % (found_total(sim), sim.var("_score")))
sim.press("M"); sim.run(1.0)
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca e vira do monte; depois, com a mesa
# arranjada, fogo pega o descarte e solta na coluna
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(2.0)
check("inicio por fogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_stock_n") == 24 and sim.var("_cursor") == 0)
sim.press("9"); sim.run(1.0)            # fogo no monte: vira
check("fogo no monte vira carta",
      sim.var("_stock_n") == 23 and sim.var("_waste_n") == 1)
clear_table(sim, cursor=1)
set_waste(sim, [card(7, 1)])
set_tab(sim, 0, [card(8, 0)])
sim.press("9"); sim.run(0.8)            # fogo pega o descarte
check("fogo pega o descarte", sim.var("_sel_pile") == 1)
sim.press("Q"); sim.run(0.6)            # joystick desce
sim.press("Y"); sim.run(0.6)            # joystick esquerda
check("joystick navega", sim.var("_cursor") == 7)
sim.press("9"); sim.run(1.0)            # fogo solta na coluna
check("fogo solta na coluna",
      sim.var_idx("_tab_n", 0) == 2 and sim.var("_waste_n") == 0
      and sim.var("_score") == 5)
sim.press("I"); sim.run(0.6)            # joystick sobe
check("joystick sobe p/ fileira de cima",
      sim.var("_cursor") == 0)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
