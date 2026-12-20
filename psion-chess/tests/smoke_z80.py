#!/usr/bin/env python3
"""Smoke test do binario do CHESS (PSION) num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra
em 0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e
confere a VRAM (0x8000). Roda nas tres variantes: CG6
colorida 128x192 (psion-chess, porta 0x98), fiel
monocromatica RG6/HGR 256x192 (psion-chess-mono, 0x9E) e
blocos SG6 64x48 elementos (psion-chess-sg6, 0x60;
detectadas pelo nome). O SG6 e renderizado aqui pelo
datasheet do MC6847, pois o EMU1000 nao renderiza SG6.
Variaveis lidas pelos enderecos do .map. A simulacao do AY
impoe a direcao do registrador 7 (comeca errado de
proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz: linha r pelo latch ~(1<<r), colunas
@ABCDEFG / HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER,
\\ = espaco, ] = DEL) / 01234567 / 89:;,-./

Tabuleiro 0x88: casa = fileira*16+coluna (fileira 0 = 1,
coluna 0 = A); pecas 1 peao 2 cavalo 3 bispo 4 torre 5 dama
6 rei, positivo brancas, negativo pretas.

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, nivel facil, inicio contra a CPU, lance
ilegal E2E5 recusado, E2E4 digitado e resposta da CPU,
desistencia; em 2 jogadores, en passant real (E4 A6 E5 D5
EXD6), roque dos dois lados digitado e mate do pastor
(F3 E5 G4 DH4); posicoes montadas na memoria para promocao
a cavalo com escolha da peca e afogamento; montagem de
posicao pelo cursor (limpar, por reis, trocar a cor, sair
jogando); jogador de pretas com a CPU abrindo; em maquina
fresca, inicio por fogo (joystick) com cursor selecionando
E2-E4 e resposta da CPU no nivel normal.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "psion-chess"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/psion-chess-sg6-screen.ppm" if SG6 else
    "/tmp/psion-chess-mono-screen.ppm" if MONO else
    "/tmp/psion-chess-screen.ppm")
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
for name in ("_game_state", "_mode", "_level", "_human_color",
             "_board", "_turn", "_cursor", "_selected",
             "_moves_done", "_illegal", "_games", "_winner",
             "_end_reason", "_castling", "_ep_square",
             "_halfmove", "_last_from", "_last_to", "_in_check",
             "_promo_pending", "_setup_color", "_score",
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


def sq(name):
    """'E4' -> casa 0x88."""
    return (int(name[1]) - 1) * 16 + (ord(name[0]) - ord("A"))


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

    def type_move(self, move):
        for ch in move:
            self.press(ch)
        self.run(1.5)   # redesenho da cena apos o lance

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def piece(self, name):
        v = self.m.memory[symbols["_board"] + sq(name)]
        return v - 256 if v >= 128 else v

    def count_pieces(self):
        base = symbols["_board"]
        return sum(1 for i in range(128)
                   if not i & 0x88 and self.m.memory[base + i])

    def poke_board(self, pieces):
        base = symbols["_board"]
        for i in range(128):
            self.m.memory[base + i] = 0
        for name, p in pieces.items():
            self.m.memory[base + sq(name)] = p & 0xFF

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


def wait_moves(sim, target, cap_sec=240):
    waited = 0
    while waited < cap_sec:
        if sim.var("_moves_done") >= target \
                and sim.var("_game_state") in (2, 3):
            sim.run(1.0)    # deixa o do_move terminar
            return waited
        sim.run(1.0)
        waited += 1
    return None


def cursor_to(sim, name, right="P"):
    target = sq(name)
    for _ in range(24):
        cur = sim.var("_cursor")
        if cur == target:
            return True
        if (cur >> 4) < (target >> 4):
            sim.press("W")
        elif (cur >> 4) > (target >> 4):
            sim.press("Z")
        elif (cur & 7) > (target & 7):
            sim.press("O")
        else:
            sim.press(right)
    return sim.var("_cursor") == target


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(2.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo modo1 nivel2 brancas", sim.var("_game_state") == 0
      and sim.var("_mode") == 1 and sim.var("_level") == 2
      and sim.var("_human_color") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("D"); sim.press("D")
check("nivel cicla ate facil", sim.var("_level") == 1)
sim.press("M"); sim.run(1.0)
check("posicao inicial, brancas comecam",
      sim.var("_game_state") == 2 and sim.var("_turn") == 0
      and sim.count_pieces() == 32
      and sim.piece("E1") == 6 and sim.piece("E8") == -6
      and sim.piece("D1") == 5 and sim.piece("A2") == 1
      and sim.piece("H7") == -1 and sim.var("_castling") == 15
      and sim.var("_cursor") == sq("E2"))
sim.type_move("E2E5")
check("lance ilegal recusado", sim.var("_illegal") == 1
      and sim.var("_turn") == 0 and sim.var("_moves_done") == 0
      and sim.piece("E2") == 1)
sim.type_move("E2E4")
check("E2E4 digitado", sim.piece("E4") == 1
      and sim.piece("E2") == 0 and sim.var("_moves_done") >= 1)
waited = wait_moves(sim, 2)
check("CPU responde (nivel facil)", waited is not None
      and sim.var("_moves_done") == 2 and sim.var("_turn") == 0
      and sim.count_pieces() in (31, 32)
      and sim.var("_last_from") >> 4 >= 4,
      "espera=%ss ultimo=%s-%s pecas=%d lances=%d vez=%d estado=%d"
      % (waited, sim.var("_last_from"), sim.var("_last_to"),
         sim.count_pieces(), sim.var("_moves_done"),
         sim.var("_turn"), sim.var("_game_state")))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
# captura digitada se houver peao preto em D5/F5; senao desiste
sim.press("R"); sim.run(1.0)
check("desistencia encerra", sim.var("_game_state") == 3
      and sim.var("_winner") == 1 and sim.var("_end_reason") == 3
      and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# 2 jogadores: en passant real
sim.press("2"); sim.press("M"); sim.run(1.0)
check("modo 2 jogadores", sim.var("_mode") == 2
      and sim.var("_game_state") == 2)
for mv in ("E2E4", "A7A6", "E4E5", "D7D5"):
    sim.type_move(mv)
check("avanco duplo arma en passant",
      sim.var("_ep_square") == sq("D6")
      and sim.piece("D5") == -1 and sim.piece("E5") == 1)
sim.type_move("E5D6")
check("en passant captura", sim.piece("D6") == 1
      and sim.piece("D5") == 0 and sim.piece("E5") == 0
      and sim.count_pieces() == 31 and sim.var("_turn") == 1)

# roque dos dois lados digitado
sim.press("T"); sim.run(1.0)
sim.press("M"); sim.run(1.0)
for mv in ("E2E4", "E7E5", "G1F3", "G8F6", "F1C4", "F8C5",
           "E1G1", "E8G8"):
    sim.type_move(mv)
check("roque pequeno dos dois lados",
      sim.piece("G1") == 6 and sim.piece("F1") == 4
      and sim.piece("G8") == -6 and sim.piece("F8") == -4
      and sim.piece("E1") == 0 and sim.piece("H1") == 0
      and sim.var("_castling") == 0
      and sim.var("_moves_done") == 8,
      "G1=%d F1=%d G8=%d F8=%d E1=%d H1=%d roque=%d lances=%d ile=%d vez=%d"
      % (sim.piece("G1"), sim.piece("F1"), sim.piece("G8"),
         sim.piece("F8"), sim.piece("E1"), sim.piece("H1"),
         sim.var("_castling"), sim.var("_moves_done"),
         sim.var("_illegal"), sim.var("_turn")))

# mate do pastor: xeque-mate digitado
sim.press("T"); sim.run(1.0)
sim.press("M"); sim.run(1.0)
for mv in ("F2F3", "E7E5", "G2G4"):
    sim.type_move(mv)
sim.type_move("D8H4")
check("xeque-mate (mate do pastor)",
      sim.var("_game_state") == 3 and sim.var("_winner") == 1
      and sim.var("_end_reason") == 1
      and sim.var("_in_check") == 1
      and sim.piece("H4") == -5,
      "estado=%d vencedor=%d motivo=%d xeque=%d H4=%d lances=%d ile=%d"
      % (sim.var("_game_state"), sim.var("_winner"),
         sim.var("_end_reason"), sim.var("_in_check"),
         sim.piece("H4"), sim.var("_moves_done"),
         sim.var("_illegal")))
sim.run(1.0)
sim.press("M"); sim.run(1.0)


def setup_position(pieces, turn):
    sim.press("2"); sim.press("M"); sim.run(1.0)
    sim.poke_board(pieces)
    sim.poke("_turn", turn)
    sim.poke("_castling", 0)
    sim.poke("_ep_square", -1)
    sim.poke("_halfmove", 0)
    sim.poke("_selected", -1)
    sim.poke("_promo_pending", 0)
    sim.poke("_winner", -1)
    sim.poke("_game_state", 2)


# promocao a cavalo com escolha da peca
setup_position({"E1": 6, "E8": -6, "A7": 1, "H2": -1}, 0)
sim.type_move("A7A8")
check("promocao aguarda escolha",
      sim.var("_promo_pending") == 1
      and sim.piece("A7") == 1 and sim.var("_turn") == 0)
sim.press("N"); sim.run(0.5)
check("promocao a cavalo", sim.piece("A8") == 2
      and sim.piece("A7") == 0 and sim.var("_turn") == 1
      and sim.var("_game_state") == 2)

# afogamento: Db5-b6 fecha o rei preto em A8
setup_position({"E1": 6, "A8": -6, "B5": 5}, 0)
sim.type_move("B5B6")
check("afogamento empata", sim.var("_game_state") == 3
      and sim.var("_winner") == 2 and sim.var("_end_reason") == 2
      and sim.var("_in_check") == 0)
sim.run(1.0)
sim.press("M"); sim.run(1.0)

# montagem de posicao pelo cursor
sim.press("2")
sim.press("S"); sim.run(1.0)
check("montagem abre com cursor", sim.var("_game_state") == 4
      and sim.var("_cursor") == sq("E4")
      and sim.count_pieces() == 32)
sim.press("X"); sim.run(0.5)
check("montagem limpa o tabuleiro", sim.count_pieces() == 0)
sim.press("K")                      # rei branco em E4
cursor_to(sim, "D6", right="L")
sim.press("C")                      # troca p/ pretas
sim.press("K")                      # rei preto em D6
cursor_to(sim, "D4", right="L")
sim.press("C")                      # volta p/ brancas
sim.press("Q")                      # dama branca em D4
check("pecas postas na montagem",
      sim.piece("E4") == 6 and sim.piece("D6") == -6
      and sim.piece("D4") == 5 and sim.count_pieces() == 3
      and sim.var("_setup_color") == 0)
sim.press("\n"); sim.run(1.0)
check("sai da montagem jogando", sim.var("_game_state") == 2
      and sim.var("_turn") == 0 and sim.var("_castling") == 0
      and sim.count_pieces() == 3)
sim.type_move("D4D6")               # tentar capturar o rei
check("capturar o rei e ilegal", sim.var("_illegal") >= 1
      and sim.piece("D6") == -6 and sim.var("_turn") == 0)
sim.type_move("D4H8")
check("dama move apos montagem", sim.piece("H8") == 5
      and sim.var("_turn") == 1)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# jogador de pretas: CPU (brancas) abre
sim = Sim()
sim.run(2.0)
sim.press("C"); sim.press("D"); sim.press("D")
sim.press("M"); sim.run(0.5)
check("pretas: tabuleiro vira e CPU abre",
      sim.var("_human_color") == 1 and sim.var("_game_state") == 2)
waited = wait_moves(sim, 1)
check("CPU de brancas joga primeiro", waited is not None
      and sim.var("_moves_done") == 1 and sim.var("_turn") == 1,
      "espera=%ss lances=%d vez=%d estado=%d"
      % (waited, sim.var("_moves_done"), sim.var("_turn"),
         sim.var("_game_state")))

# joystick: fogo comeca, cursor seleciona E2-E4, CPU normal
sim = Sim()
sim.run(2.0)
sim.press("9"); sim.run(1.0)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_cursor") == sq("E2")
      and sim.var("_level") == 2)
sim.press("9"); sim.run(0.5)        # fogo seleciona E2
check("fogo seleciona o peao", sim.var("_selected") == sq("E2"))
sim.press("I"); sim.press("I")      # joystick cima x2 -> E4
check("cursor do joystick sobe", sim.var("_cursor") == sq("E4"))
sim.press("9"); sim.run(0.5)        # fogo joga
check("fogo joga E2E4", sim.piece("E4") == 1
      and sim.var("_moves_done") >= 1)
waited = wait_moves(sim, 2, cap_sec=300)
check("CPU responde (nivel normal)", waited is not None
      and sim.var("_moves_done") == 2 and sim.var("_turn") == 0
      and sim.count_pieces() in (31, 32),
      "espera=%ss pecas=%d lances=%d vez=%d estado=%d"
      % (waited, sim.count_pieces(), sim.var("_moves_done"),
         sim.var("_turn"), sim.var("_game_state")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)
check("lances espelhados no modo de jogo",
      sim.m.memory[0x0123] == sim.var("_score"))

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
