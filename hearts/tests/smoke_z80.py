#!/usr/bin/env python3
"""Smoke test do binario do HEARTS num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(hearts, porta 0x98), fiel monocromatica RG6/HGR 256x192
(hearts-mono, porta 0x9E) e blocos SG6 64x48 elementos
(hearts-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes,
partida completa: titulo, ajuda e volta, inicio por teclado;
mao 1 com passagem p/ esquerda (confirmar com 2 recusado,
quarta carta recusada), 2 de paus do jogador abrindo e jogada
ilegal recusada, as 13 vazas jogadas carta a carta pela matriz
(o harness le a mao/vaza da memoria e escolhe a carta legal,
como quem ve a tela; o baralho e arranjado antes de distribuir,
declarado), soma dos pontos da mao = 26 e placar conferido;
mao 2 com passagem p/ direita e placar adiantado pelo harness
(70 a 100/100/100, declarado) fechando a partida com vitoria
do jogador (menor placar); volta ao titulo e, em maquina
fresca, inicio por fogo (joystick) com distribuicao, passagem
pelo cursor/fogo ate a posicao de confirmar e carta jogada
pelo fogo. Precisa do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hearts"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hearts-sg6-screen.ppm" if SG6 else
    "/tmp/hearts-mono-screen.ppm" if MONO else
    "/tmp/hearts-screen.ppm")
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
for name in ("_game_state", "_scores", "_hand_pts",
             "_hand_no", "_pass_dir", "_turn", "_leader",
             "_trick_no", "_trick_count", "_hearts_broken",
             "_trick_cards", "_last_winner",
             "_last_trick_pts", "_hands", "_hand_count",
             "_marked", "_wins", "_losses", "_games",
             "_illegal", "_cursor", "_winner", "_moon",
             "_game_over", "_trick_done", "_deck",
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
        sim.m.memory[symbols["_deck"] + i] = c


def byte_idx(sim, name, idx):
    v = sim.m.memory[symbols[name] + idx]
    return v - 0x100 if v & 0x80 else v



# BSS abaixo de $4000 (limite 16 KB)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

KEYS = "1234567890ABC"


def suit(c):
    return c // 13


def rank_hi(c):
    r = c % 13 + 1
    return 14 if r == 1 else r


def points(c):
    if suit(c) == 1:
        return 1
    return 13 if c == 11 else 0


def player_hand(sim):
    return [byte_idx(sim, "_hands", i)
            for i in range(byte_idx(sim, "_hand_count", 0))]


def legal_indices(sim):
    hand = player_hand(sim)
    trick = [byte_idx(sim, "_trick_cards", p) for p in range(4)]
    leader = sim.var("_leader")
    out = []
    for i, c in enumerate(hand):
        if sim.var("_trick_count") == 0:
            if sim.var("_trick_no") == 0:
                ok = c == 40
            elif suit(c) == 1 and not sim.var("_hearts_broken"):
                ok = all(suit(x) == 1 for x in hand)
            else:
                ok = True
        else:
            led = suit(trick[leader])
            if any(suit(x) == led for x in hand):
                ok = suit(c) == led
            elif sim.var("_trick_no") == 0 and points(c):
                ok = all(points(x) for x in hand)
            else:
                ok = True
        if ok:
            out.append(i)
    return out


def choose_player_card(sim):
    hand = player_hand(sim)
    legal = legal_indices(sim)
    trick = [byte_idx(sim, "_trick_cards", p) for p in range(4)]
    if sim.var("_trick_count") == 0:
        return min(legal, key=lambda i: (
            suit(hand[i]) == 1, rank_hi(hand[i])))
    led = suit(trick[sim.var("_leader")])
    if not any(suit(hand[i]) == led for i in legal):
        # sem o naipe: descarta dama, as/rei de espadas, copas
        return max(legal, key=lambda i: (
            hand[i] == 11,
            suit(hand[i]) == 0 and rank_hi(hand[i]) > 12,
            suit(hand[i]) == 1, rank_hi(hand[i])))
    win = max(rank_hi(c) for c in trick
              if c >= 0 and suit(c) == led)
    under = [i for i in legal if rank_hi(hand[i]) < win]
    if under:
        return max(under, key=lambda i: rank_hi(hand[i]))
    return min(legal, key=lambda i: rank_hi(hand[i]))


def play_full_hand(sim, preview=False):
    """Joga as 13 vazas pela matriz ate o fim da mao."""
    saved = False
    for _ in range(400):
        if sim.var("_game_state") == 5:
            return saved
        if (sim.var("_game_state") == 4
                and sim.var("_turn") == 0
                and not sim.var("_trick_done")):
            if (preview and not saved
                    and sim.var("_trick_no") >= 2
                    and sim.var("_trick_count") > 0):
                sim.run(2.5)    # deixa o redesenho terminar
                save_images(sim, PPM, PREVIEW)
                saved = True
            idx = choose_player_card(sim)
            sim.press(KEYS[idx], sec=0.25)
            sim.run(0.4)
        else:
            sim.run(0.5)
    return saved


# mao arranjada: jogador com 2 de paus, dama/as/rei de
# espadas e as de copas; o resto do baralho completa as CPUs
PLAYER = [card(2, 3), card(3, 3), card(4, 3), card(2, 2),
          card(3, 2), card(12), card(13), card(1), card(2),
          card(1, 1), card(13, 1), card(2, 1), card(3, 1)]
REST = [c for c in range(52) if c not in PLAYER]
assert len(PLAYER) == 13 and len(REST) == 39
DECK = PLAYER + REST


def arrange(sim):
    arrange_deck(sim, DECK)


def mark_cards(sim, wanted):
    """Marca as cartas do jogador pelos valores, via matriz."""
    hand = player_hand(sim)
    for c in wanted:
        sim.press(KEYS[hand.index(c)], sec=0.25)
        sim.run(0.3)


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
check("inicio por teclado: distribuir, mao 1, passe esq",
      sim.var("_game_state") == 2 and sim.var("_hand_no") == 1
      and sim.var("_pass_dir") == 0
      and sim.var_idx("_scores", 0) == 0
      and sim.var("_control_joystick_mode") == 0)

arrange(sim)
sim.press("\n"); sim.run(1.5)
check("distribuidas 13 cartas, passagem",
      sim.var("_game_state") == 3
      and byte_idx(sim, "_hand_count", 0) == 13
      and card(2, 3) in player_hand(sim)
      and card(12) in player_hand(sim))
mark_cards(sim, [card(1), card(13)])
sim.press("\n"); sim.run(0.6)
check("confirmar com 2 passadas recusado",
      sim.var("_game_state") == 3 and sim.var("_illegal") == 1)
mark_cards(sim, [card(1, 1)])
mark_cards(sim, [card(13, 1)])
check("quarta carta de passagem recusada",
      sim.var("_illegal") == 2
      and sum(byte_idx(sim, "_marked", i) for i in range(13)) == 3)
sim.press("\n"); sim.run(1.0)
hand = player_hand(sim)
west = [byte_idx(sim, "_hands", 13 + i) for i in range(13)]
check("passagem esq: as/rei espadas e as copas foram p/ oeste",
      sim.var("_game_state") == 4 and len(hand) == 13
      and card(1) not in hand and card(13) not in hand
      and card(1, 1) not in hand
      and card(1) in west and card(13) in west
      and card(1, 1) in west)
check("2 de paus do jogador abre a primeira vaza",
      sim.var("_leader") == 0 and sim.var("_turn") == 0
      and sim.var("_trick_no") == 0
      and card(2, 3) in hand)
illegal_before = sim.var("_illegal")
bad = next(i for i, c in enumerate(hand) if c != card(2, 3))
sim.press(KEYS[bad], sec=0.25); sim.run(0.5)
check("sair sem o 2 de paus e recusado",
      sim.var("_illegal") == illegal_before + 1
      and sim.var("_trick_count") == 0)
saved = play_full_hand(sim, preview=True)
check("preview de jogo salvo", saved)
check("mao 1 completa: 13 vazas, fim da mao",
      sim.var("_game_state") == 5 and sim.var("_trick_no") == 13
      and byte_idx(sim, "_hand_count", 0) == 0)
pts = [byte_idx(sim, "_hand_pts", p) for p in range(4)]
check("pontos da mao somam 26", sum(pts) == 26, str(pts))
moon = sim.var("_moon")
expected = [(-26 if p == moon else 0) if moon >= 0 else pts[p]
            for p in range(4)]
check("placar da mao 1 conferido (lua=%d)" % moon,
      [sim.var_idx("_scores", p) for p in range(4)] == expected,
      str([sim.var_idx("_scores", p) for p in range(4)]))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == (expected[0] & 0xFF)
      and sim.m.memory[0x0124] == (expected[2] & 0xFF))
check("sem fim de partida na mao 1",
      sim.var("_game_over") == 0)

sim.run(2.0)
sim.press("\n"); sim.run(1.5)
check("mao 2: distribuir, passe p/ direita",
      sim.var("_game_state") == 2 and sim.var("_hand_no") == 2
      and sim.var("_pass_dir") == 1,
      "estado=%d mao=%d passe=%d" % (sim.var("_game_state"),
      sim.var("_hand_no"), sim.var("_pass_dir")))
# placar adiantado pelo harness p/ fechar a partida (declarado)
for p, v in enumerate([70, 100, 100, 100]):
    addr = symbols["_scores"] + p * 2
    sim.m.memory[addr] = v & 0xFF
    sim.m.memory[addr + 1] = (v >> 8) & 0xFF
arrange(sim)
sim.press("\n"); sim.run(1.5)
mark_cards(sim, [card(1), card(13), card(1, 1)])
sim.press("\n"); sim.run(1.0)
east = [byte_idx(sim, "_hands", 39 + i) for i in range(13)]
check("passagem dir: cartas foram p/ leste, vaza comecou",
      sim.var("_game_state") == 4
      and card(1) in east and card(13) in east
      and card(1, 1) in east)
play_full_hand(sim)
pts2 = [byte_idx(sim, "_hand_pts", p) for p in range(4)]
check("mao 2 completa, pontos somam 26",
      sim.var("_game_state") == 5 and sum(pts2) == 26,
      str(pts2))
check("alguem bateu 100: fim de partida, jogador menor",
      sim.var("_game_over") == 1 and sim.var("_winner") == 0,
      str([sim.var_idx("_scores", p) for p in range(4)]))
sim.run(2.0)
sim.press("\n"); sim.run(1.5)
check("fim de partida: vitoria do jogador",
      sim.var("_game_state") == 6 and sim.var("_wins") == 1
      and sim.var("_losses") == 0 and sim.var("_games") == 1)
sim.run(1.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, distribui, marca 3 pelo cursor,
# confirma na posicao extra e joga uma carta pelo fogo
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.2)
check("inicio por fogo: distribuir",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sim.press("9", sec=0.60); sim.run(1.2)
check("fogo distribui: passagem", sim.var("_game_state") == 3)
for k in range(3):
    sim.press("9", sec=0.60); sim.run(0.5)
    check("fogo marca carta %d" % (k + 1),
          byte_idx(sim, "_marked", k) == 1)
    sim.press("1", sec=0.60); sim.run(0.4)
check("cursor na carta 4", sim.var("_cursor") == 3)
for _ in range(10):
    sim.press("1", sec=0.60); sim.run(0.3)
check("cursor na posicao de confirmar",
      sim.var("_cursor") == 13)
sim.press("9", sec=0.60); sim.run(1.5)
check("fogo confirma a passagem: vazas",
      sim.var("_game_state") == 4
      and byte_idx(sim, "_hand_count", 0) == 13)
for _ in range(60):
    if sim.var("_turn") == 0 and not sim.var("_trick_done"):
        break
    sim.run(0.5)
check("vez do jogador no joystick", sim.var("_turn") == 0)
idx = choose_player_card(sim)
for _ in range(idx):
    sim.press("1", sec=0.60); sim.run(0.3)
check("cursor na carta legal", sim.var("_cursor") == idx)
before = byte_idx(sim, "_hand_count", 0)
sim.press("9", sec=0.60); sim.run(1.0)
check("fogo joga a carta do cursor",
      byte_idx(sim, "_hand_count", 0) == before - 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
