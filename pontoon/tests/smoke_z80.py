#!/usr/bin/env python3
"""Smoke test do binario do PONTOON num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(pontoon, porta 0x98), fiel monocromatica RG6/HGR 256x192
(pontoon-mono, porta 0x9E) e blocos SG6 64x48 elementos
(pontoon-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado, aposta O/P, e maos
com o baralho arranjado pelo harness (poke em _deck antes de
confirmar a aposta; todo o jogo e pela matriz) cobrindo pontoon
natural pagando o dobro, estouro, banca comprando ate 15+,
five-card trick pagando o dobro, split + buy, pontoon da banca
cobrando o dobro, empate da banca, split ilegal recusado e fim
de sessao; volta ao titulo e, em maquina fresca, inicio por
fogo (joystick) com aposta, cursor de acao e twist/stick pelo
fogo. Precisa do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pontoon"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pontoon-sg6-screen.ppm" if SG6 else
    "/tmp/pontoon-mono-screen.ppm" if MONO else
    "/tmp/pontoon-screen.ppm")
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
for name in ("_game_state", "_bankroll", "_bet", "_hand_no",
             "_wins", "_losses", "_illegal", "_games",
             "_cursor", "_cur_hand", "_num_hands",
             "_player_cards", "_player_n", "_hand_bet",
             "_hand_result", "_player_total", "_bank_cards",
             "_bank_n", "_bank_total", "_bank_hidden",
             "_deck", "_deck_pos", "_last_payout",
             "_last_result", "_control_joystick_mode",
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


def arrange_deck(sim, cards):
    """Arranja o topo do baralho; o resto fica como esta."""
    for i, c in enumerate(cards):
        addr = symbols["_deck"] + i * 2
        sim.m.memory[addr] = c & 0xFF
        sim.m.memory[addr + 1] = (c >> 8) & 0xFF
    sim.poke("_deck_pos", 0)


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
sim.press("M"); sim.run(1.5)
check("inicio por teclado: aposta",
      sim.var("_game_state") == 2 and sim.var("_bankroll") == 100
      and sim.var("_bet") == 10 and sim.var("_hand_no") == 1
      and sim.var("_control_joystick_mode") == 0)
sim.press("P"); sim.run(0.5)
check("P sobe aposta p/ 25", sim.var("_bet") == 25)
sim.press("O"); sim.run(0.5)
check("O desce aposta p/ 10", sim.var("_bet") == 10)

# mao 1: pontoon natural (A+K) contra banca 16, paga o dobro
arrange_deck(sim, [card(1), card(9, 1), card(13, 1), card(7, 2)])
sim.press("\n"); sim.run(1.5)
check("pontoon natural paga dobro",
      sim.var("_game_state") == 4
      and sim.var_idx("_player_total", 0) == 21
      and sim.var("_bank_total") == 16
      and sim.var_idx("_hand_result", 0) == 2
      and sim.var("_last_payout") == 20
      and sim.var("_bankroll") == 120,
      "saldo=%d payout=%d" % (sim.var("_bankroll"),
                              sim.var("_last_payout")))
check("saldo espelhado no modo de jogo",
      sim.m.memory[0x0123] == 120)
sim.press("\n"); sim.run(2.0)
check("proxima mao: aposta", sim.var("_game_state") == 2
      and sim.var("_hand_no") == 2)

# mao 2: estouro no twist (10+6, compra K)
arrange_deck(sim, [card(10), card(9, 1), card(6, 1), card(7, 2),
                   card(13, 2)])
sim.press("\n"); sim.run(2.0)
check("mao 2 em jogo, banca oculta",
      sim.var("_game_state") == 3
      and sim.var_idx("_player_total", 0) == 16
      and sim.var("_bank_hidden") == 1)
sim.press("T"); sim.run(1.2)
check("estouro perde a aposta",
      sim.var("_game_state") == 4
      and sim.var_idx("_player_total", 0) == 26
      and sim.var_idx("_hand_result", 0) == -2
      and sim.var("_bank_n") == 2
      and sim.var("_bankroll") == 110)
sim.press("\n"); sim.run(2.0)

# mao 3: stick com 19, banca 11 compra 5 e para em 16
arrange_deck(sim, [card(10), card(5, 1), card(9, 1), card(6, 2),
                   card(5, 2)])
sim.press("\n"); sim.run(2.0)
sim.press("S"); sim.run(1.5)
check("banca compra ate 15+ e perde p/ 19",
      sim.var("_game_state") == 4
      and sim.var("_bank_n") == 3
      and sim.var("_bank_total") == 16
      and sim.var_idx("_hand_result", 0) == 1
      and sim.var("_bankroll") == 120)
sim.press("\n"); sim.run(2.0)

# mao 4: five-card trick (2+3+4+5+6=20) paga o dobro
arrange_deck(sim, [card(2), card(10, 1), card(3, 1), card(7, 2),
                   card(4, 2), card(5, 3), card(6, 3)])
sim.press("\n"); sim.run(2.0)
sim.press("T"); sim.run(0.8)
sim.press("T"); sim.run(0.8)
check("quatro cartas, ainda em jogo",
      sim.var("_game_state") == 3
      and sim.var_idx("_player_n", 0) == 4)
sim.press("T"); sim.run(1.5)
check("five-card trick paga dobro",
      sim.var("_game_state") == 4
      and sim.var_idx("_player_n", 0) == 5
      and sim.var_idx("_player_total", 0) == 20
      and sim.var_idx("_hand_result", 0) == 2
      and sim.var("_bankroll") == 140)
sim.press("\n"); sim.run(2.0)

# mao 5: split de 8s + buy na mao 1 (8+3, buy K = 21, aposta 20);
# mao 2 fica 8+2=10 e para; banca 17
arrange_deck(sim, [card(8), card(10, 1), card(8, 1), card(7, 2),
                   card(3, 2), card(2, 3), card(13, 3)])
sim.press("\n"); sim.run(2.0)
sim.press("D"); sim.run(1.0)
check("split divide em duas maos",
      sim.var("_num_hands") == 2
      and sim.var_idx("_player_total", 0) == 11
      and sim.var_idx("_player_total", 1) == 10
      and sim.var("_bankroll") == 120)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
sim.press("B"); sim.run(1.2)
check("buy dobra aposta da mao e faz 21",
      sim.var_idx("_hand_bet", 0) == 20
      and sim.var_idx("_player_total", 0) == 21
      and sim.var("_cur_hand") == 1
      and sim.var("_bankroll") == 110)
sim.press("S"); sim.run(1.5)
check("split+buy: mao1 vence, mao2 perde",
      sim.var("_game_state") == 4
      and sim.var_idx("_hand_result", 0) == 1
      and sim.var_idx("_hand_result", 1) == -1
      and sim.var("_bank_total") == 17
      and sim.var("_bankroll") == 150,
      "saldo=%d" % sim.var("_bankroll"))
sim.press("\n"); sim.run(2.0)

# mao 6: pontoon da banca cobra o dobro
arrange_deck(sim, [card(10), card(1, 1), card(9, 1), card(13, 2)])
sim.press("\n"); sim.run(2.0)
sim.press("S"); sim.run(1.5)
check("pontoon da banca cobra dobro",
      sim.var("_game_state") == 4
      and sim.var("_bank_total") == 21
      and sim.var("_last_payout") == -20
      and sim.var("_bankroll") == 130)
sim.press("\n"); sim.run(2.0)

# mao 7: empate 19x19 e da banca
arrange_deck(sim, [card(10), card(10, 1), card(9, 1), card(9, 2)])
sim.press("\n"); sim.run(2.0)
sim.press("S"); sim.run(1.5)
check("empate e da banca",
      sim.var("_game_state") == 4
      and sim.var_idx("_hand_result", 0) == -1
      and sim.var("_bankroll") == 120)
sim.press("\n"); sim.run(2.0)

# mao 8: split sem par e recusado; depois encerra a sessao
arrange_deck(sim, [card(10), card(9, 1), card(6, 1), card(7, 2)])
sim.press("\n"); sim.run(2.0)
sim.press("D"); sim.run(0.8)
check("split sem par recusado",
      sim.var("_illegal") == 1 and sim.var("_num_hands") == 1
      and sim.var("_game_state") == 3)
sim.press("S"); sim.run(1.5)
check("mao 8 fecha: 16 perde p/ 16 da banca",
      sim.var("_game_state") == 4 and sim.var("_bankroll") == 110
      and sim.var("_wins") == 4 and sim.var("_losses") == 5,
      "v=%d d=%d" % (sim.var("_wins"), sim.var("_losses")))
sim.press("Q"); sim.run(1.0)
check("Q encerra a sessao", sim.var("_game_state") == 5
      and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, aposta com esquerda/direita, fogo da as
# cartas, cursor de acao e twist/stick pelo fogo
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.5)
check("inicio por fogo: aposta",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_bankroll") == 100 and sim.var("_bet") == 10)
sim.press("1", sec=0.60); sim.run(0.8)          # joystick direita
check("joystick sobe aposta", sim.var("_bet") == 25)
sim.press("Y", sec=0.60); sim.run(0.8)          # joystick esquerda
check("joystick desce aposta", sim.var("_bet") == 10)
sim.press("9", sec=0.60); sim.run(1.2)          # fogo da as cartas
in_play = sim.var("_game_state") in (3, 4)
check("fogo da as cartas", in_play
      and sim.var_idx("_player_n", 0) == 2
      and sim.var("_bankroll") == 90)
if sim.var("_game_state") == 3:
    sim.press("1", sec=0.60); sim.run(0.8)      # cursor p/ stick
    check("cursor vai p/ stick", sim.var("_cursor") == 1)
    sim.press("Y", sec=0.60); sim.run(0.8)      # cursor p/ twist
    check("cursor volta p/ twist", sim.var("_cursor") == 0)
    sim.press("9", sec=0.60); sim.run(1.2)      # fogo = twist
    check("fogo compra carta",
          sim.var_idx("_player_n", 0) == 3)
    if sim.var("_game_state") == 3:
        sim.press("1", sec=0.60); sim.run(0.8)
        sim.press("9", sec=0.60); sim.run(1.5)  # fogo = stick
    check("mao do joystick fecha",
          sim.var("_game_state") == 4)
else:
    check("cursor vai p/ stick", True, "pontoon natural")
    check("cursor volta p/ twist", True, "pontoon natural")
    check("fogo compra carta", True, "pontoon natural")
    check("mao do joystick fecha", sim.var("_game_state") == 4)
sim.press("9", sec=0.60); sim.run(1.2)          # fogo: proxima
check("fogo vai p/ proxima aposta",
      sim.var("_game_state") == 2 and sim.var("_hand_no") == 2)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
