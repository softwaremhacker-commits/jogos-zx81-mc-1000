#!/usr/bin/env python3
"""Smoke test do binario do RUMMY num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(rummy, porta 0x98), fiel monocromatica RG6/HGR 256x192
(rummy-mono, porta 0x9E) e blocos SG6 64x48 elementos
(rummy-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes: titulo, ajuda e volta, inicio por teclado e quatro rodadas com maos/monte arranjados pelo harness apos a distribuicao (poke nas maos, no descarte e no topo do monte; todo o jogo e pela matriz) cobrindo compra do descarte, bater ilegal recusado, bater com 1 ponto solto, undercut da CPU, vez da CPU comprando do monte e batendo, e gin fechando a partida acima de 100; volta ao titulo e, em maquina fresca, inicio por fogo (joystick) com cursor de compra, compra, cursor de descarte, armar/desarmar o bater e descarte pelo fogo. Precisa do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "rummy"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/rummy-sg6-screen.ppm" if SG6 else
    "/tmp/rummy-mono-screen.ppm" if MONO else
    "/tmp/rummy-screen.ppm")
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
for name in ("_game_state", "_score", "_cpu_score",
             "_round_no", "_wins", "_losses", "_illegal",
             "_games", "_cursor", "_knock_armed", "_turns",
             "_player_cards", "_cpu_cards", "_player_n",
             "_cpu_n", "_discard_top", "_player_dead",
             "_cpu_dead", "_cpu_last_draw",
             "_cpu_last_discard", "_last_points",
             "_last_result", "_deck", "_deck_pos",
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


def arrange(sim, player, cpu, discard_top, stock):
    """Arranja maos (ja ordenadas), descarte e topo do monte."""
    for name, cards in (("_player_cards", player),
                        ("_cpu_cards", cpu)):
        for i, c in enumerate(cards):
            addr = symbols[name] + i * 2
            sim.m.memory[addr] = c & 0xFF
            sim.m.memory[addr + 1] = (c >> 8) & 0xFF
    sim.poke("_player_n", len(player))
    sim.poke("_cpu_n", len(cpu))
    sim.poke("_discard_top", discard_top)
    pos = sim.var("_deck_pos")
    for i, c in enumerate(stock):
        addr = symbols["_deck"] + (pos + i) * 2
        sim.m.memory[addr] = c & 0xFF
        sim.m.memory[addr + 1] = (c >> 8) & 0xFF


# BSS abaixo de $4000 (limite 16 KB)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(9.7)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(7.1)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(7.1)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(9.7)
check("inicio por teclado: comprar",
      sim.var("_game_state") == 2 and sim.var("_score") == 0
      and sim.var("_cpu_score") == 0
      and sim.var("_round_no") == 1
      and sim.var("_player_n") == 7
      and sim.var("_control_joystick_mode") == 0)

# rodada 1: sequencia + trinca + K solto (10); compra o as do
# descarte, bater descartando o 3 e ilegal (20 soltas), depois
# bate descartando o K com 1 solta contra 41 da CPU: +40
arrange(sim,
        [card(3), card(4), card(5), card(8, 1), card(8, 2),
         card(8, 3), card(13, 2)],
        [card(2, 1), card(4, 2), card(7, 3), card(9),
         card(11, 1), card(3, 2), card(6, 3)],
        card(1), [card(6)])
sim.press("D"); sim.run(7.1)
check("compra do descarte: 8 cartas, soltas 11",
      sim.var("_game_state") == 3 and sim.var("_player_n") == 8
      and sim.var("_player_dead") == 11
      and sim.var("_discard_top") == -1)
sim.press("K"); sim.run(4.6)
check("K arma o bater", sim.var("_knock_armed") == 1)
sim.press("2"); sim.run(5.8)
check("bater com 20 soltas recusado",
      sim.var("_illegal") == 1 and sim.var("_knock_armed") == 0
      and sim.var("_game_state") == 3
      and sim.var("_player_n") == 8)
sim.run(7.1)
save_images(sim, PPM, PREVIEW)
sim.press("K"); sim.run(4.6)
sim.press("8"); sim.run(8.3)
check("bate com 1 solta: +40",
      sim.var("_game_state") == 4 and sim.var("_player_dead") == 1
      and sim.var("_cpu_dead") == 41
      and sim.var("_last_points") == 40
      and sim.var("_last_result") == 1
      and sim.var("_score") == 40 and sim.var("_wins") == 1,
      "placar=%d x %d" % (sim.var("_score"),
                          sim.var("_cpu_score")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == 40)
sim.press("\n"); sim.run(9.7)
check("proxima rodada: comprar", sim.var("_game_state") == 2
      and sim.var("_round_no") == 2)

# rodada 2: compra o K do monte e bate com 10 soltas, mas a
# CPU tem so 4: undercut, CPU leva 10-4+10 = 16
arrange(sim,
        [card(2, 2), card(3), card(4), card(5), card(8, 1),
         card(8, 2), card(8, 3)],
        [card(3, 1), card(3, 2), card(3, 3), card(4, 3),
         card(9), card(9, 1), card(9, 2)],
        card(6), [card(13, 2)])
sim.press("S"); sim.run(7.1)
check("compra do monte: soltas 12",
      sim.var("_game_state") == 3 and sim.var("_player_n") == 8
      and sim.var("_player_dead") == 12)
sim.press("K"); sim.run(4.6)
sim.press("1"); sim.run(8.3)
check("undercut: CPU +16",
      sim.var("_game_state") == 4 and sim.var("_player_dead") == 10
      and sim.var("_cpu_dead") == 4
      and sim.var("_last_points") == 16
      and sim.var("_last_result") == -1
      and sim.var("_cpu_score") == 16
      and sim.var("_losses") == 1)
sim.press("\n"); sim.run(9.7)

# rodada 3: jogador compra o as e o descarta sem bater; a CPU
# pega o as do descarte, descarta o 2 e bate com 1
# solta contra 10: CPU +9
arrange(sim,
        [card(3), card(4), card(5), card(8, 1), card(8, 2),
         card(8, 3), card(13, 2)],
        [card(2, 3), card(3, 1), card(3, 2), card(3, 3),
         card(9), card(9, 1), card(9, 2)],
        card(12, 2), [card(1), card(4, 3)])
sim.press("S"); sim.run(7.1)
sim.press("1"); sim.run(11.2)
check("CPU pega o descarte e bate: +9",
      sim.var("_game_state") == 4
      and sim.var("_cpu_last_draw") == 1
      and sim.var("_cpu_last_discard") == card(2, 3)
      and sim.var("_cpu_dead") == 1
      and sim.var("_player_dead") == 10
      and sim.var("_last_points") == 9
      and sim.var("_cpu_score") == 25
      and sim.var("_turns") == 1,
      "cpu_draw=%d desc=%d" % (sim.var("_cpu_last_draw"),
                               sim.var("_cpu_last_discard")))
sim.press("\n"); sim.run(9.7)

# rodada 4: mao toda em jogos; compra o K do descarte e o
# descarta: gin, 41 da CPU + 25 = 66, fecha acima de 100
arrange(sim,
        [card(3), card(4), card(5), card(6), card(8, 1),
         card(8, 2), card(8, 3)],
        [card(2, 1), card(4, 2), card(7, 3), card(9),
         card(11, 1), card(3, 2), card(6, 3)],
        card(13, 2), [card(10)])
check("rodada do gin arranjada",
      sim.var("_discard_top") == card(13, 2))
sim.press("D"); sim.run(7.1)
check("compra o K do descarte",
      sim.var("_game_state") == 3 and sim.var("_player_n") == 8
      and sim.var("_player_dead") == 10)
sim.press("8"); sim.run(9.7)
check("gin: +66 e partida acima de 100",
      sim.var("_game_state") == 4 and sim.var("_player_dead") == 0
      and sim.var("_last_points") == 66
      and sim.var("_score") == 106 and sim.var("_wins") == 2
      and sim.var("_losses") == 2,
      "placar=%d x %d" % (sim.var("_score"),
                          sim.var("_cpu_score")))
sim.press("\n"); sim.run(8.3)
check("fim da partida", sim.var("_game_state") == 5
      and sim.var("_games") == 1)
sim.press("M"); sim.run(7.1)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, cursor escolhe monte/descarte, fogo
# compra, cursor anda, cima arma/desarma o bater, fogo descarta
sim = Sim()
sim.run(9.7)
sim.press("9", sec=0.60); sim.run(9.7)
check("inicio por fogo: comprar",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cursor") == 0)
sim.press("1", sec=0.60); sim.run(5.8)          # joystick direita
check("cursor no descarte", sim.var("_cursor") == 1)
sim.press("Y", sec=0.60); sim.run(5.8)          # joystick esquerda
check("cursor no monte", sim.var("_cursor") == 0)
sim.press("9", sec=0.60); sim.run(8.3)          # fogo compra
check("fogo compra do monte", sim.var("_game_state") == 3
      and sim.var("_player_n") == 8)
sim.press("1", sec=0.60); sim.run(5.8)
check("cursor vai p/ carta 2", sim.var("_cursor") == 1)
sim.press("I", sec=0.60); sim.run(5.8)          # joystick cima
check("cima arma o bater", sim.var("_knock_armed") == 1)
sim.press("I", sec=0.60); sim.run(5.8)
check("cima desarma o bater", sim.var("_knock_armed") == 0)
sim.press("9", sec=0.60); sim.run(11.2)          # fogo descarta
check("fogo descarta e a vez anda",
      sim.var("_player_n") == 7
      and sim.var("_game_state") in (2, 4),
      "estado=%d" % sim.var("_game_state"))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
