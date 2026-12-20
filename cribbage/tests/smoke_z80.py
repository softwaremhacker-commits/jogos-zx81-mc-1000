#!/usr/bin/env python3
"""Smoke test do binario do CRIBBAGE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(cribbage, porta 0x98), fiel monocromatica RG6/HGR 256x192
(cribbage-mono, porta 0x9E) e blocos SG6 64x48 elementos
(cribbage-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes,
partida completa ate 121: titulo, ajuda e volta, inicio por
teclado; mao 1 com descarte recusado (1 carta, terceira carta),
pegging completo com par, "go" e sequencia da CPU, contagem
8 (CPU) / 29 (jogador, a mao maxima) / 8 (crib); mao 2 com
dealer trocado, "his heels" da CPU, jogada ilegal no pegging,
31 exato, quinze e ultima carta, contagem 2 / 28 / 9; mao 3
com o placar adiantado pelo harness (100 a 100, declarado) e
o baralho arranjado como na mao 1, fechando a partida na
contagem do dealer sem contar o crib; volta ao titulo e, em
maquina fresca, inicio por fogo (joystick) com distribuicao,
descarte pelo cursor/fogo e carta jogada pelo fogo. O baralho
e arranjado pelo harness antes de distribuir cada mao (poke em
_deck); todo o jogo e pela matriz. Precisa do pacote Python
z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cribbage"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cribbage-sg6-screen.ppm" if SG6 else
    "/tmp/cribbage-mono-screen.ppm" if MONO else
    "/tmp/cribbage-screen.ppm")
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
for name in ("_game_state", "_peg_p", "_peg_c", "_dealer",
             "_hand_no", "_starter", "_turn", "_wins",
             "_losses", "_games", "_illegal", "_cursor",
             "_player_hand", "_cpu_hand", "_player_cards",
             "_cpu_cards", "_crib", "_discard", "_played_p",
             "_played_c", "_peg_total", "_peg_len",
             "_show_step", "_show_points", "_show_owner",
             "_last_points", "_heels", "_pending_end",
             "_deck", "_deck_pos",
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




def arrange_hand(sim, player, cpu, starter):
    """Jogador recebe deck[0..5], CPU deck[6..11], vira deck[12]."""
    arrange_deck(sim, player + cpu + [starter])


HAND1_P = [card(5), card(5, 2), card(5, 3), card(11, 1),
           card(2), card(3, 2)]
HAND1_C = [card(7), card(8, 1), card(9, 2), card(10, 3),
           card(13), card(12, 1)]


def play_hand1_pegging(sim, preview=False):
    """Pegging da mao 1 (CPU sai): 7,5,8,5,5(par),go,9,J,10."""
    sim.run(1.5)
    check("CPU sai no pegging (7)",
          sim.var("_game_state") == 4 and sim.var("_turn") == 0
          and sim.var("_peg_total") == 7,
          "total=%d vez=%d" % (sim.var("_peg_total"),
                               sim.var("_turn")))
    sim.press("1"); sim.run(1.2)        # jogador 5, CPU 8
    check("5 e 8: total 20", sim.var("_peg_total") == 20
          and sim.var("_turn") == 0)
    sim.press("2"); sim.run(1.2)        # jogador 5, CPU sem jogada
    check("total 25, CPU da go e a vez fica",
          sim.var("_peg_total") == 25 and sim.var("_turn") == 0)
    sim.press("4"); sim.run(0.6)        # J nao cabe
    check("jogada ilegal recusada",
          sim.var("_illegal") >= 1
          and sim.var_idx("_played_p", 3) == 0
          and sim.var("_peg_total") == 25)
    sim.press("3"); sim.run(1.2)        # 5: par +2, go +1, CPU sai 9
    check("par de 5 e go: jogador +3, CPU sai de novo",
          sim.var("_peg_p") >= 3 and sim.var("_peg_total") == 9
          and sim.var("_turn") == 0,
          "peg_p=%d total=%d" % (sim.var("_peg_p"),
                                 sim.var("_peg_total")))
    if preview:
        save_images(sim, PPM, PREVIEW)
    sim.press("4"); sim.run(1.5)        # J, CPU 10: seq 3 + ultima
    check("pegging fecha: contagem da CPU",
          sim.var("_game_state") == 5 and sim.var("_show_step") == 0)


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
check("inicio por teclado: distribuir, jogador da",
      sim.var("_game_state") == 2 and sim.var("_peg_p") == 0
      and sim.var("_peg_c") == 0 and sim.var("_dealer") == 0
      and sim.var("_hand_no") == 1
      and sim.var("_control_joystick_mode") == 0)

# mao 1: jogador guarda 5,5,5,J e descarta 2,3; vira 5 de copas
arrange_hand(sim, HAND1_P, HAND1_C, card(5, 1))
sim.press("\n"); sim.run(1.5)
check("distribuidas 6 cartas, descarte",
      sim.var("_game_state") == 3
      and sim.var_idx("_player_hand", 0) == card(5)
      and sim.var_idx("_player_hand", 3) == card(11, 1))
sim.press("5"); sim.run(0.5)
sim.press("\n"); sim.run(0.6)
check("confirmar com 1 descarte recusado",
      sim.var("_game_state") == 3 and sim.var("_illegal") == 1)
sim.press("6"); sim.run(0.5)
sim.press("1"); sim.run(0.6)
check("terceiro descarte recusado",
      sim.var("_illegal") == 2
      and sim.var_idx("_discard", 0) == 0
      and sim.var_idx("_discard", 4) == 1
      and sim.var_idx("_discard", 5) == 1)
sim.press("\n"); sim.run(0.8)
check("vira 5 de copas, sem heels, crib montado",
      sim.var("_game_state") == 4
      and sim.var("_starter") == card(5, 1)
      and sim.var("_heels") == 0
      and sim.var_idx("_crib", 0) == card(2)
      and sim.var_idx("_crib", 2) == card(13)
      and sim.var_idx("_cpu_cards", 0) == card(7)
      and sim.var_idx("_cpu_cards", 3) == card(10, 3))
play_hand1_pegging(sim, preview=True)
check("pegging mao 1: jogador 3, CPU 4+8 da contagem",
      sim.var("_peg_p") == 3 and sim.var("_peg_c") == 12,
      "p=%d c=%d" % (sim.var("_peg_p"), sim.var("_peg_c")))
check("contagem nao-dealer: CPU 8",
      sim.var_idx("_show_points", 0) == 8
      and sim.var("_show_owner") == 1 and sim.var("_peg_c") == 12)
sim.press("\n"); sim.run(1.0)
check("contagem dealer: mao de 29 do jogador",
      sim.var("_show_step") == 1
      and sim.var_idx("_show_points", 1) == 29
      and sim.var("_peg_p") == 32)
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == 32 and sim.m.memory[0x0124] == 12)
sim.press("\n"); sim.run(1.0)
check("contagem crib do jogador: 8",
      sim.var("_show_step") == 2
      and sim.var_idx("_show_points", 2) == 8
      and sim.var("_peg_p") == 40 and sim.var("_peg_c") == 12)
sim.press("\n"); sim.run(1.5)
check("mao 2: dealer trocou p/ CPU",
      sim.var("_game_state") == 2 and sim.var("_hand_no") == 2
      and sim.var("_dealer") == 1)

# mao 2: CPU guarda quatro 5 e descarta K,Q; vira J (heels)
arrange_hand(sim,
             [card(7), card(8, 1), card(10, 2), card(1, 3),
              card(2, 1), card(3, 3)],
             [card(5), card(5, 1), card(5, 2), card(5, 3),
              card(13, 2), card(12, 3)],
             card(11))
sim.press("\n"); sim.run(1.5)
sim.press("5"); sim.run(0.5)
sim.press("6"); sim.run(0.5)
sim.press("\n"); sim.run(1.0)
check("his heels: vira J da +2 p/ dealer CPU",
      sim.var("_game_state") == 4 and sim.var("_heels") == 2
      and sim.var("_peg_c") == 14 and sim.var("_turn") == 0
      and sim.var_idx("_cpu_cards", 3) == card(5, 3))
sim.press("1"); sim.run(1.2)            # 7, CPU 5
check("jogador sai 7, CPU 5: total 12",
      sim.var("_peg_total") == 12 and sim.var("_turn") == 0)
sim.press("2"); sim.run(1.2)            # 8, CPU 5
check("8 e 5: total 25", sim.var("_peg_total") == 25)
illegal_before = sim.var("_illegal")
sim.press("3"); sim.run(0.6)            # 10 nao cabe
check("10 ilegal com total 25",
      sim.var("_illegal") == illegal_before + 1
      and sim.var("_peg_total") == 25)
sim.press("4"); sim.run(1.5)            # A, CPU 5 fecha 31
check("31 exato da CPU (+2) e zera a soma",
      sim.var("_peg_total") == 0 and sim.var("_peg_len") == 0
      and sim.var("_peg_c") == 16 and sim.var("_turn") == 0,
      "c=%d total=%d" % (sim.var("_peg_c"), sim.var("_peg_total")))
sim.press("3"); sim.run(1.5)            # 10, CPU 5: quinze+ultima
check("quinze e ultima carta da CPU fecham o pegging",
      sim.var("_game_state") == 5 and sim.var("_peg_c") == 19)
check("contagem nao-dealer: jogador 2",
      sim.var_idx("_show_points", 0) == 2
      and sim.var("_show_owner") == 0 and sim.var("_peg_p") == 42)
sim.press("\n"); sim.run(1.0)
check("contagem dealer: quatro 5 da CPU valem 28",
      sim.var_idx("_show_points", 1) == 28
      and sim.var("_peg_c") == 47)
sim.press("\n"); sim.run(1.0)
check("contagem crib da CPU: 9",
      sim.var_idx("_show_points", 2) == 9
      and sim.var("_peg_c") == 56 and sim.var("_peg_p") == 42)
sim.press("\n"); sim.run(1.5)
check("mao 3: dealer volta ao jogador",
      sim.var("_game_state") == 2 and sim.var("_hand_no") == 3
      and sim.var("_dealer") == 0)

# mao 3: placar adiantado pelo harness p/ fechar a partida
sim.poke("_peg_p", 100)
sim.poke("_peg_c", 100)
arrange_hand(sim, HAND1_P, HAND1_C, card(5, 1))
sim.press("\n"); sim.run(1.5)
sim.press("5"); sim.run(0.5)
sim.press("6"); sim.run(0.5)
sim.press("\n"); sim.run(0.8)
play_hand1_pegging(sim)
check("pegging mao 3: 103 a 104+8 da contagem",
      sim.var("_peg_p") == 103 and sim.var("_peg_c") == 112,
      "p=%d c=%d" % (sim.var("_peg_p"), sim.var("_peg_c")))
check("CPU conta 8 e nao fecha (112)",
      sim.var_idx("_show_points", 0) == 8
      and sim.var("_peg_c") == 112 and sim.var("_pending_end") == 0)
sim.press("\n"); sim.run(1.0)
check("29 do jogador bate 121 e para a contagem",
      sim.var("_show_step") == 1 and sim.var("_peg_p") == 132
      and sim.var("_pending_end") == 1)
sim.press("\n"); sim.run(1.0)
check("fim de partida: vitoria do jogador, crib nao contado",
      sim.var("_game_state") == 6 and sim.var("_wins") == 1
      and sim.var("_losses") == 0 and sim.var("_games") == 1
      and sim.var("_peg_c") == 112)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, distribui, descarta pelo cursor e
# joga uma carta no pegging pelo fogo
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.2)
check("inicio por fogo: distribuir",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sim.press("9", sec=0.60); sim.run(1.2)
check("fogo distribui: descarte", sim.var("_game_state") == 3)
for _ in range(4):
    sim.press("1", sec=0.60); sim.run(0.4)
check("cursor na carta 5", sim.var("_cursor") == 4)
sim.press("9", sec=0.60); sim.run(0.6)
check("fogo marca descarte", sim.var_idx("_discard", 4) == 1)
sim.press("1", sec=0.60); sim.run(0.4)
sim.press("9", sec=0.60); sim.run(0.6)
check("fogo marca o segundo descarte",
      sim.var_idx("_discard", 5) == 1)
sim.press("1", sec=0.60); sim.run(0.4)
check("cursor em confirmar", sim.var("_cursor") == 6)
sim.press("9", sec=0.60); sim.run(2.0)
check("fogo confirma: pegging, CPU ja saiu",
      sim.var("_game_state") == 4 and sim.var("_peg_total") > 0
      and sim.var("_turn") == 0,
      "total=%d" % sim.var("_peg_total"))
check("cursor na carta 1", sim.var("_cursor") == 0)
sim.press("9", sec=0.60); sim.run(1.5)
check("fogo joga a carta 1 no pegging",
      sim.var_idx("_played_p", 0) == 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
