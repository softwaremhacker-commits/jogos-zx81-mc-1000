#!/usr/bin/env python3
"""Smoke test do binario do DOMINOES num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(dominoes, porta 0x98), fiel monocromatica RG6/HGR 256x192
(dominoes-mono, porta 0x9E) e blocos SG6 64x48 elementos
(dominoes-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado e partida completa
ate a meta de 50 numa rodada com o monte arranjado pelo
harness antes de distribuir (todo o jogo e pela matriz):
abertura recusada sem a carroca e compra recusada, CPU
comprando 12 pedras, jogador guloso batendo e
somando 59 e o fim da partida; segunda partida com rodada que trava (jogador guloso
lido do estado, compras com D) somando a diferenca de 4 e Q
encerrando; volta ao titulo e, em maquina fresca, inicio por
fogo (joystick) com distribuicao, carroca, cursor, ponta e
jogada ilegal pelo fogo. Precisa do pacote Python z80 no
PYTHONPATH (venv em ~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dominoes"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dominoes-sg6-screen.ppm" if SG6 else
    "/tmp/dominoes-mono-screen.ppm" if MONO else
    "/tmp/dominoes-screen.ppm")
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
for name in ("_game_state", "_player_score", "_cpu_score",
             "_round_no", "_wins", "_losses", "_illegal",
             "_games", "_cursor", "_sel_end",
             "_player_hand", "_cpu_hand", "_player_count",
             "_cpu_count", "_stock", "_stock_pos",
             "_chain_n", "_end_left", "_end_right",
             "_lead_owner", "_lead_idx", "_first_move",
             "_last_result", "_last_points", "_blocked",
             "_player_draws", "_cpu_draws", "_passes",
             "_cpu_passes", "_control_joystick_mode",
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


def tid(a, b):
    return a * 7 + b


# Rodada arranjada (busca com a IA da CPU e jogador guloso):
# jogador abre 6-6, CPU compra 12 pedras no caminho e o
# jogador bate somando 59 da mao da CPU (meta 50).
ROUND1_STOCK = [(0, 2), (3, 5), (0, 6), (0, 3), (4, 6),
                (0, 0), (3, 4), (1, 6), (4, 5), (2, 5),
                (6, 6), (1, 2), (0, 4), (5, 6), (0, 1),
                (5, 5), (0, 5), (1, 1), (1, 3), (1, 5),
                (4, 4), (3, 3), (2, 3), (1, 4), (2, 2),
                (2, 6), (3, 6), (2, 4)]

# Arranjo do joystick: escada do jogador, CPU compra 5
# (0-2, 0-3, 0-4, 1-3 e 4-6) e responde 5-5 ao 5-6.
JOY_PLAYER = [(6, 6), (5, 6), (4, 5), (3, 4), (2, 3), (1, 2),
              (0, 1)]
JOY_CPU = [(5, 5), (4, 4), (3, 3), (2, 2), (1, 1), (0, 0),
           (0, 5)]
JOY_BONEYARD = [(0, 2), (0, 3), (0, 4), (1, 3), (4, 6),
                (0, 6), (1, 6), (2, 6), (3, 6), (1, 4),
                (1, 5), (2, 4), (2, 5), (3, 5)]

# Rodada que trava (busca com a IA da CPU e jogador guloso):
# jogador fica com 0-0, CPU com 4 pontos; diferenca 4.
BLOCKED_STOCK = [(0, 5), (5, 5), (0, 1), (3, 5), (1, 2),
                 (0, 4), (1, 5), (0, 2), (2, 3), (3, 4),
                 (6, 6), (1, 1), (0, 0), (3, 6), (2, 6),
                 (1, 6), (2, 4), (3, 3), (1, 3), (0, 6),
                 (4, 6), (2, 2), (2, 5), (4, 4), (5, 6),
                 (1, 4), (4, 5), (0, 3)]


def arrange_stock(sim, stock):
    assert len(stock) == 28 and len(set(stock)) == 28, stock
    for i, (a, b) in enumerate(stock):
        addr = symbols["_stock"] + i * 2
        sim.m.memory[addr] = tid(a, b) & 0xFF
        sim.m.memory[addr + 1] = (tid(a, b) >> 8) & 0xFF
    sim.poke("_stock_pos", 0)


def arrange_joy(sim):
    stock = []
    for p, c in zip(JOY_PLAYER, JOY_CPU):
        stock.append(p)
        stock.append(c)
    arrange_stock(sim, stock + JOY_BONEYARD)


def play_greedy(sim, preview_at_chain=0):
    """Joga a rodada pela matriz: maior pedra jogavel na
    ponta esquerda se casar, compra/passa com D sem pedra."""
    saved = False
    for _ in range(60):
        if sim.var("_game_state") != 3:
            break
        if (preview_at_chain and not saved
                and sim.var("_chain_n") >= preview_at_chain):
            sim.run(3.0)   # deixa redesenho e som terminarem
            save_images(sim, PPM, PREVIEW)
            saved = True
        count = sim.var("_player_count")
        hand = [sim.var_idx("_player_hand", i)
                for i in range(count)]
        ends = (sim.var("_end_left"), sim.var("_end_right"))
        if sim.var("_first_move"):
            target, end = sim.var("_lead_idx"), 0
        else:
            cand = [i for i, t in enumerate(hand)
                    if t // 7 in ends or t % 7 in ends]
            if not cand:
                sim.press("D", sec=0.25); sim.run(0.5)
                continue
            target = max(cand,
                         key=lambda i: hand[i] // 7
                         + hand[i] % 7)
            end = 0 if (hand[target] // 7 == ends[0]
                        or hand[target] % 7 == ends[0]) else 1
        for _ in range(25):
            cur = sim.var("_cursor")
            if cur == target:
                break
            sim.press("X" if cur < target else "Z", sec=0.25)
            sim.run(0.25)
        sim.press("O" if end == 0 else "P", sec=0.25)
        sim.run(0.25)
        sim.press("\n", sec=0.25); sim.run(0.7)
    return saved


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
sim.press("M"); sim.run(1.0)
check("inicio por teclado: rodada 1",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 1
      and sim.var("_player_score") == 0
      and sim.var("_control_joystick_mode") == 0)
arrange_stock(sim, ROUND1_STOCK)
sim.press("\n"); sim.run(1.5)
check("distribuicao: jogador abre com 6-6",
      sim.var("_game_state") == 3
      and sim.var("_player_count") == 7
      and sim.var("_cpu_count") == 7
      and sim.var("_stock_pos") == 14
      and sim.var("_lead_owner") == 0
      and sim.var("_first_move") == 1)
sim.press("D"); sim.run(0.6)
check("comprar na abertura recusado",
      sim.var("_illegal") == 1 and sim.var("_player_count") == 7)
sim.press("1"); sim.run(0.4)
sim.press("\n"); sim.run(0.8)
check("abrir sem a carroca recusado",
      sim.var("_illegal") == 2 and sim.var("_chain_n") == 0)
saved = play_greedy(sim, preview_at_chain=6)
check("preview de jogo gerado", saved)
check("jogador bate e soma 59 (CPU comprou 12)",
      sim.var("_game_state") == 4
      and sim.var("_player_count") == 0
      and sim.var("_cpu_count") == 13
      and sim.var("_cpu_draws") == 12
      and sim.var("_last_result") == 1
      and sim.var("_last_points") == 59
      and sim.var("_blocked") == 0
      and sim.var("_player_score") == 59
      and sim.var("_wins") == 1 and sim.var("_losses") == 0,
      "pontos=%d placar=%d cpu=%d" % (sim.var("_last_points"),
                                      sim.var("_player_score"),
                                      sim.var("_cpu_count")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == 59)
sim.run(1.5)
sim.press("\n"); sim.run(1.2)
check("meta de 50: fim da partida",
      sim.var("_game_state") == 5 and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# segunda partida: rodada que trava, com compras do jogador
sim.press("M"); sim.run(1.0)
arrange_stock(sim, BLOCKED_STOCK)
sim.press("\n"); sim.run(1.5)
check("rodada do travamento distribuida",
      sim.var("_game_state") == 3
      and sim.var("_lead_owner") == 0)
play_greedy(sim)
check("travou: menor mao soma a diferenca",
      sim.var("_game_state") == 4
      and sim.var("_blocked") == 1
      and sim.var("_last_result") == 1
      and sim.var("_last_points") == 4
      and sim.var("_player_score") == 4
      and sim.var("_player_count") == 1,
      "pontos=%d mao=%d" % (sim.var("_last_points"),
                            sim.var("_player_count")))
check("jogador comprou durante a rodada",
      sim.var("_player_draws") > 0,
      "compras=%d" % sim.var("_player_draws"))
sim.run(1.5)
sim.press("\n"); sim.run(1.0)
check("proxima rodada anunciada", sim.var("_game_state") == 2
      and sim.var("_round_no") == 2)
sim.press("Q"); sim.run(1.0)
check("Q encerra a partida", sim.var("_game_state") == 5)
sim.press("M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca e distribui, fogo joga a carroca,
# cursor/ponta pelo joystick, jogada ilegal recusada
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.0)
check("inicio por fogo: rodada",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
arrange_joy(sim)
sim.press("9", sec=0.60); sim.run(1.2)
check("fogo distribui", sim.var("_game_state") == 3
      and sim.var("_player_count") == 7)
sim.press("9", sec=0.60); sim.run(1.2)
check("fogo joga a carroca, CPU compra 5 e responde",
      sim.var("_chain_n") == 2 and sim.var("_cpu_count") == 11
      and sim.var("_cpu_draws") == 5
      and sim.var("_end_left") == 4
      and sim.var("_end_right") == 6
      and sim.var("_player_count") == 6)
sim.press("1", sec=0.60); sim.run(0.6)          # cursor direita
check("cursor vai p/ segunda pedra", sim.var("_cursor") == 1)
sim.press("Q", sec=0.60); sim.run(0.6)          # joystick desce
check("joystick escolhe ponta direita",
      sim.var("_sel_end") == 1)
sim.press("9", sec=0.60); sim.run(0.8)          # 4-5 nao casa no 6
check("jogada ilegal recusada no joystick",
      sim.var("_illegal") == 1 and sim.var("_chain_n") == 2)
sim.press("Y", sec=0.60); sim.run(0.6)          # cursor esquerda
check("cursor de volta, ponta direita mantida",
      sim.var("_cursor") == 0 and sim.var("_sel_end") == 1)
sim.press("9", sec=0.60); sim.run(1.2)
check("fogo joga 5-6 na direita e CPU responde 5-5",
      sim.var("_chain_n") == 4
      and sim.var("_end_left") == 4
      and sim.var("_end_right") == 5
      and sim.var("_player_count") == 5
      and sim.var("_cpu_count") == 10)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
