#!/usr/bin/env python3
"""Smoke test do binario do POKER num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(poker, porta 0x98), fiel monocromatica RG6/HGR 256x192
(poker-mono, porta 0x9E) e blocos SG6 64x48 elementos
(poker-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado, aposta O/P, e seis
maos com o baralho arranjado pelo harness (poke em _deck antes
de confirmar a aposta; todo o jogo e pela matriz) cobrindo
troca de 3 formando trinca contra par da banca (que tambem
troca 3), royal flush pagando o triplo, roda perdendo para
flush, empate de dois pares devolvendo a aposta, quarta troca
recusada e full house pagando o dobro, quadra da banca, e fim
de sessao; volta ao titulo e, em maquina fresca, inicio por
fogo (joystick) com aposta, cursor, marcacao e troca pelo
fogo. Precisa do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "poker"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/poker-sg6-screen.ppm" if SG6 else
    "/tmp/poker-mono-screen.ppm" if MONO else
    "/tmp/poker-screen.ppm")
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
             "_cursor", "_player_cards", "_bank_cards",
             "_discard", "_bank_discard", "_player_cat",
             "_bank_cat", "_bank_hidden", "_exchanged",
             "_bank_exchanged", "_deck", "_deck_pos",
             "_last_payout", "_last_result",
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


def arrange_deck(sim, cards):
    """Arranja o topo do baralho; o resto fica como esta."""
    for i, c in enumerate(cards):
        addr = symbols["_deck"] + i * 2
        sim.m.memory[addr] = c & 0xFF
        sim.m.memory[addr + 1] = (c >> 8) & 0xFF
    sim.poke("_deck_pos", 0)



def arrange_hand(sim, player, bank, draws):
    """Distribuicao alternada jogador/banca + cartas de troca."""
    cards = []
    for i in range(5):
        cards.append(player[i])
        cards.append(bank[i])
    arrange_deck(sim, cards + draws)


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

# mao 1: par de ases, troca 3 e faz trinca; banca tem par de
# reis e tambem troca 3, sem melhorar
arrange_hand(sim,
             [card(1), card(1, 1), card(2, 3), card(3, 2),
              card(4)],
             [card(13), card(13, 1), card(12, 2), card(11, 3),
              card(9)],
             [card(1, 2), card(5, 3), card(6, 2),
              card(2, 1), card(3, 3), card(4, 2)])
sim.press("\n"); sim.run(2.0)
check("mao 1: par de ases, banca oculta",
      sim.var("_game_state") == 3
      and sim.var("_player_cat") == 1
      and sim.var("_bank_hidden") == 1
      and sim.var("_bankroll") == 90)
sim.press("3"); sim.run(0.5)
sim.press("4"); sim.run(0.5)
sim.press("5"); sim.run(0.8)
check("tres cartas marcadas p/ troca",
      sim.var_idx("_discard", 2) == 1
      and sim.var_idx("_discard", 3) == 1
      and sim.var_idx("_discard", 4) == 1
      and sim.var_idx("_discard", 0) == 0)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.press("\n"); sim.run(1.8)
check("trinca de ases vence par de reis",
      sim.var("_game_state") == 4
      and sim.var("_player_cat") == 3
      and sim.var("_bank_cat") == 1
      and sim.var("_exchanged") == 3
      and sim.var("_bank_exchanged") == 3
      and sim.var("_last_payout") == 10
      and sim.var("_bankroll") == 110,
      "saldo=%d payout=%d" % (sim.var("_bankroll"),
                              sim.var("_last_payout")))
check("saldo espelhado no modo de jogo",
      sim.m.memory[0x0123] == 110)
sim.press("\n"); sim.run(2.0)
check("proxima mao: aposta", sim.var("_game_state") == 2
      and sim.var("_hand_no") == 2)

# mao 2: royal flush de copas, sem trocar, paga o triplo
arrange_hand(sim,
             [card(10, 1), card(11, 1), card(12, 1), card(13, 1),
              card(1, 1)],
             [card(9), card(9, 2), card(5, 3), card(6, 2),
              card(7)],
             [card(2, 3), card(3), card(4, 3)])
sim.press("\n"); sim.run(2.0)
check("royal flush na mao", sim.var("_player_cat") == 9
      and sim.var("_game_state") == 3)
sim.press("\n"); sim.run(1.8)
check("royal paga o triplo do lucro",
      sim.var("_game_state") == 4
      and sim.var("_exchanged") == 0
      and sim.var("_bank_cat") == 1
      and sim.var("_last_payout") == 30
      and sim.var("_bankroll") == 140)
sim.press("\n"); sim.run(2.0)

# mao 3: roda A-2-3-4-5 (sequencia) perde p/ flush da banca
arrange_hand(sim,
             [card(1), card(2, 1), card(3, 3), card(4, 2),
              card(5)],
             [card(3, 1), card(5, 1), card(7, 1), card(9, 1),
              card(13, 1)],
             [])
sim.press("\n"); sim.run(2.0)
check("roda e sequencia de 5", sim.var("_player_cat") == 4)
sim.press("\n"); sim.run(1.8)
check("flush da banca vence a roda",
      sim.var("_game_state") == 4
      and sim.var("_bank_cat") == 5
      and sim.var("_bank_exchanged") == 0
      and sim.var("_last_payout") == -10
      and sim.var("_bankroll") == 130)
sim.press("\n"); sim.run(2.0)

# mao 4: dois pares iguais, empate devolve a aposta
arrange_hand(sim,
             [card(1), card(1, 1), card(13), card(13, 1),
              card(12)],
             [card(1, 2), card(1, 3), card(13, 2), card(13, 3),
              card(12, 1)],
             [])
sim.press("\n"); sim.run(2.0)
sim.press("\n"); sim.run(1.8)
check("empate devolve a aposta",
      sim.var("_game_state") == 4
      and sim.var("_player_cat") == 2
      and sim.var("_bank_cat") == 2
      and sim.var("_last_result") == 0
      and sim.var("_last_payout") == 0
      and sim.var("_bankroll") == 130)
sim.press("\n"); sim.run(2.0)

# mao 5: full house; quarta marcacao e recusada, desmarca tudo
# e segura a mao, que paga o dobro contra a sequencia da banca
arrange_hand(sim,
             [card(8), card(8, 1), card(8, 2), card(13),
              card(13, 1)],
             [card(9, 3), card(10, 2), card(11), card(12, 1),
              card(13, 2)],
             [])
sim.press("\n"); sim.run(2.0)
check("full house na mao", sim.var("_player_cat") == 6)
sim.press("1"); sim.run(0.4)
sim.press("2"); sim.run(0.4)
sim.press("3"); sim.run(0.4)
sim.press("4"); sim.run(0.6)
check("quarta troca recusada",
      sim.var("_illegal") == 1
      and sim.var_idx("_discard", 3) == 0
      and sim.var("_game_state") == 3)
sim.press("1"); sim.run(0.4)
sim.press("2"); sim.run(0.4)
sim.press("3"); sim.run(0.6)
check("desmarcar libera as trocas",
      sim.var_idx("_discard", 0) == 0
      and sim.var_idx("_discard", 1) == 0
      and sim.var_idx("_discard", 2) == 0)
sim.press("\n"); sim.run(1.8)
check("full house paga o dobro do lucro",
      sim.var("_game_state") == 4
      and sim.var("_bank_cat") == 4
      and sim.var("_last_payout") == 20
      and sim.var("_bankroll") == 150)
sim.press("\n"); sim.run(2.0)

# mao 6: flush do jogador perde p/ quadra da banca; encerra
arrange_hand(sim,
             [card(1, 1), card(13, 1), card(9, 1), card(6, 1),
              card(3, 1)],
             [card(7), card(7, 1), card(7, 2), card(7, 3),
              card(2)],
             [])
sim.press("\n"); sim.run(2.0)
sim.press("\n"); sim.run(1.8)
check("quadra da banca vence o flush",
      sim.var("_game_state") == 4
      and sim.var("_player_cat") == 5
      and sim.var("_bank_cat") == 7
      and sim.var("_bankroll") == 140
      and sim.var("_wins") == 3 and sim.var("_losses") == 2,
      "v=%d d=%d" % (sim.var("_wins"), sim.var("_losses")))
sim.press("Q"); sim.run(1.0)
check("Q encerra a sessao", sim.var("_game_state") == 5
      and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, aposta com esquerda/direita, fogo da as
# cartas, cursor marca uma carta e confirma a troca em TROCA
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
check("fogo da as cartas", sim.var("_game_state") == 3
      and sim.var("_bankroll") == 90)
sim.press("1", sec=0.60); sim.run(0.8)          # cursor p/ carta 2
check("cursor vai p/ carta 2", sim.var("_cursor") == 1)
sim.press("9", sec=0.60); sim.run(0.8)          # fogo marca
check("fogo marca a carta", sim.var_idx("_discard", 1) == 1)
for _ in range(4):
    sim.press("1", sec=0.60); sim.run(0.5)
check("cursor chega em TROCA", sim.var("_cursor") == 5)
sim.press("9", sec=0.60); sim.run(1.5)          # fogo troca
check("fogo confirma a troca e fecha a mao",
      sim.var("_game_state") == 4
      and sim.var("_exchanged") == 1)
sim.press("9", sec=0.60); sim.run(1.2)          # fogo: proxima
check("fogo vai p/ proxima aposta",
      sim.var("_game_state") == 2 and sim.var("_hand_no") == 2)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
