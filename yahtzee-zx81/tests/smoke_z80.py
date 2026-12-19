#!/usr/bin/env python3
"""Smoke test do binario do YAHTZEE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(yahtzee, porta 0x98), fiel monocromatica RG6/HGR
256x192 (yahtzee-mono, porta 0x9E) e blocos SG6 64x48
elementos (yahtzee-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, escolha de 2 jogadores,
inicio por teclado, segurar dado, duas reroladas (dado
segurado nao muda), terceira rerolada recusada, e a
partida completa dos 2 jogadores digitada turno a turno
(13 rodadas, categorias A-M na ordem; um turno pelo
cursor O/P+ENTER), com os pontos de cada marca conferidos
contra os dados lidos da memoria e os totais finais
(incl. bonus superior e yahtzee extra) recalculados em
Python; volta ao titulo; em maquina fresca, inicio por
fogo (joystick) com cursor, segurar dado e marcar pelo
fogo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "yahtzee"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/yahtzee-sg6-screen.ppm" if SG6 else
    "/tmp/yahtzee-mono-screen.ppm" if MONO else
    "/tmp/yahtzee-screen.ppm")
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
for name in ("_game_state", "_players", "_cur_player",
             "_round_no", "_rolls_used", "_cursor", "_dice",
             "_held", "_scores", "_ybonus", "_totals",
             "_last_score", "_last_cat", "_last_player",
             "_illegal", "_games", "_winner", "_score",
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


def dice_of(sim):
    return [sim.var_idx("_dice", i) for i in range(5)]


def cat_points(dice, c):
    counts = [0] * 7
    for d in dice:
        counts[d] += 1
    total = sum(dice)
    if c < 6:
        return counts[c + 1] * (c + 1)
    if c == 12:
        return total
    if c == 11:
        return 50 if 5 in counts else 0
    if c == 6:
        return total if max(counts) >= 3 else 0
    if c == 7:
        return total if max(counts) >= 4 else 0
    if c == 8:
        return 25 if 3 in counts and 2 in counts else 0
    if c == 9:
        for run in ((1, 2, 3, 4), (2, 3, 4, 5), (3, 4, 5, 6)):
            if all(counts[v] for v in run):
                return 30
        return 0
    for run in ((1, 2, 3, 4, 5), (2, 3, 4, 5, 6)):
        if all(counts[v] for v in run):
            return 40
    return 0


# BSS abaixo de $4000 (limite 16 KB)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo 1 jogador", sim.var("_game_state") == 0
      and sim.var("_players") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("2"); sim.run(0.5)
check("escolhe 2 jogadores", sim.var("_players") == 2)
sim.press("M"); sim.run(1.5)
d0 = dice_of(sim)
check("inicio jog1 rodada1 1a rolada",
      sim.var("_game_state") == 2 and sim.var("_cur_player") == 0
      and sim.var("_round_no") == 1 and sim.var("_rolls_used") == 1
      and all(1 <= d <= 6 for d in d0)
      and sim.var("_control_joystick_mode") == 0, str(d0))

# segurar dado 1 e rerolar duas vezes
sim.press("1"); sim.run(0.5)
check("segura dado 1", sim.var_idx("_held", 0) == 1)
held_val = dice_of(sim)[0]
sim.press("R"); sim.run(0.8)
check("2a rolada mantem segurado", sim.var("_rolls_used") == 2
      and dice_of(sim)[0] == held_val)
sim.press(" "); sim.run(0.8)
check("3a rolada pelo espaco", sim.var("_rolls_used") == 3
      and dice_of(sim)[0] == held_val)
sim.press("R"); sim.run(0.8)
check("4a rolada recusada", sim.var("_illegal") == 1
      and sim.var("_rolls_used") == 3)

# partida completa digitada: 2 jogadores x 13 rodadas,
# categorias A-M na ordem; pontos conferidos contra os dados
expected = [[None] * 13, [None] * 13]
ybonus = [0, 0]
preview_done = False
for rnd in range(1, 14):
    for p in range(2):
        cat = rnd - 1
        dice = dice_of(sim)
        pts = cat_points(dice, cat)
        if len(set(dice)) == 1 and expected[p][11] == 50:
            ybonus[p] += 100
        if rnd == 2 and p == 0:
            # turno pelo cursor: O/P passeia e ENTER marca B
            cur0 = sim.var("_cursor")
            sim.press("P", sec=0.60); sim.run(0.4)
            moved = sim.var("_cursor") == cur0 + 1
            sim.press("O", sec=0.60); sim.run(0.4)
            back = sim.var("_cursor") == cur0
            check("cursor O/P passeia", moved and back,
                  "cursor=%d" % cur0)
            sim.press("\n", sec=0.60); sim.run(1.0)
        else:
            sim.press(chr(ord("A") + cat), sec=0.60)
            sim.run(1.0)
        expected[p][cat] = pts
        ok = (sim.var("_last_score") == pts
              and sim.var("_last_cat") == cat
              and sim.var("_last_player") == p
              and sim.var_idx("_scores", p * 13 + cat) == pts)
        if not (rnd == 13 and p == 1):
            nxt_p = 1 - p
            nxt_r = rnd if p == 0 else rnd + 1
            ok = ok and sim.var("_game_state") == 2 \
                and sim.var("_cur_player") == nxt_p \
                and sim.var("_round_no") == nxt_r \
                and sim.var("_rolls_used") == 1
        check("rodada %d jog%d marca %s=%d" % (rnd, p + 1,
              chr(ord("A") + cat), pts), ok,
              "dados=%s last=%d" % (dice, sim.var("_last_score")))
        if not preview_done and rnd == 3 and p == 0:
            sim.run(2.0)
            save_images(sim, PPM, PREVIEW)
            preview_done = True

totals = []
for p in range(2):
    upper = sum(expected[p][:6])
    totals.append(sum(expected[p]) + ybonus[p]
                  + (35 if upper >= 63 else 0))
winner = -1
if totals[0] != totals[1]:
    winner = 0 if totals[0] > totals[1] else 1
check("fim de jogo com totais conferidos",
      sim.var("_game_state") == 3 and sim.var("_games") == 1
      and sim.var_idx("_totals", 0) == totals[0]
      and sim.var_idx("_totals", 1) == totals[1]
      and sim.var_idx("_ybonus", 0) == ybonus[0]
      and sim.var_idx("_ybonus", 1) == ybonus[1]
      and sim.var("_winner") == winner,
      "totais=%s esperado=%s vencedor=%d"
      % ([sim.var_idx("_totals", i) for i in range(2)],
         totals, winner))
check("total espelhado no modo de jogo",
      sim.m.memory[0x0123] == min(255, totals[sim.var("_cur_player")]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca (1 jogador), cursor, segurar e marcar
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.5)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_players") == 1
      and sim.var("_cursor") == 6)
sim.press("1", sec=0.60); sim.run(0.8)          # joystick direita
check("cursor para B", sim.var("_cursor") == 7)
sim.press("Y", sec=0.60); sim.run(0.8)          # joystick esquerda
check("cursor volta a A", sim.var("_cursor") == 6)
sim.press("I", sec=0.60); sim.run(0.8)          # joystick sobe
check("cursor sobe ao dado 1", sim.var("_cursor") == 0)
sim.press("9", sec=0.60); sim.run(0.8)          # fogo segura
check("fogo segura dado 1", sim.var_idx("_held", 0) == 1)
sim.press("Q", sec=0.60); sim.run(0.8)          # joystick desce
check("cursor desce a folha", sim.var("_cursor") == 6)
dice = dice_of(sim)
pts = cat_points(dice, 0)
sim.press("9", sec=0.60); sim.run(1.2)          # fogo marca A
check("fogo marca A e passa a rodada",
      sim.var("_last_score") == pts and sim.var("_last_cat") == 0
      and sim.var("_round_no") == 2 and sim.var("_rolls_used") == 1,
      "dados=%s pts=%d" % (dice, pts))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
