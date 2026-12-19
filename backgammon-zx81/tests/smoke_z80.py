#!/usr/bin/env python3
"""Smoke test do binario do BACKGAMMON (ZX81) num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas versoes: CG6 colorida 128x192
(backgammon-zx81-cg6, porta 0x98) e fiel monocromatica RG6/HGR
256x192 (backgammon-zx81-rg6, porta 0x9E; detectada pelo nome).
Variaveis lidas pelos enderecos do .map. A simulacao do AY impoe
a direcao do registrador 7 (comeca errado de proposito): sem
reescrever o reg7 a cada varredura, nenhuma tecla aparece.
Matriz completa: linha r pelo latch ~(1<<r), colunas @ABCDEFG /
HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER, \\ = espaco,
] = DEL) / 01234567 / 89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas duas versoes:
titulo; ajuda com H e volta; comeca no nivel 1; origem invalida
recusada e selecao cancelada com DEL; dobra com D na primeira
pre-rolagem (CPU aceita, cubo vai a 2); depois um jogador
automatico le o tabuleiro da memoria, enumera todas as
sequencias legais dos dados e digita origem+destino (Z barra,
Y retirar) da melhor sequencia pela avaliacao propria --
aceitando as dobras da CPU -- ate retirar as 15 pecas:
VITORIA na partida completa. Em seguida volta ao titulo e
comeca outra partida, conferindo o tabuleiro reiniciado.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "backgammon-zx81-cg6"
MONO = "rg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/backgammon-zx81-rg6-screen.ppm" if MONO
    else "/tmp/backgammon-zx81-cg6-screen.ppm")
PREVIEW = "preview-rg6.png" if MONO else "preview-cg6.png"
PREVIEW_TITLE = ("preview-title-rg6.png" if MONO
                 else "preview-title-cg6.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_board", "_bar_men", "_off_men",
             "_skill", "_cube", "_cube_owner", "_score_p",
             "_score_c", "_winner", "_win_kind", "_win_points",
             "_dice_rem", "_ndice", "_sel_from", "_moves_made",
             "_ticks"):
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
        self.latches_seen = set()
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
                    self.latches_seen.add(value)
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

    def press(self, ch, sec=0.16):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def board(self):
        out = []
        for i in range(24):
            v = self.byte("_board", i)
            out.append(v - 256 if v & 0x80 else v)
        return out

    def bar(self):
        return [self.byte("_bar_men", 0), self.byte("_bar_men", 1)]

    def off(self):
        return [self.byte("_off_men", 0), self.byte("_off_men", 1)]

    def dice(self):
        return [self.byte("_dice_rem", i)
                for i in range(self.var("_ndice"))]

    def colors(self):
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

    def pixel(self, x, y):
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png):
    if MONO:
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
    img = img.resize((512, 384), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


# ---------- regras espelhadas para o jogador automatico (lado 0)
def own(board, side, pt):
    if side == 0:
        return board[pt] if board[pt] > 0 else 0
    return -board[pt] if board[pt] < 0 else 0


def legal(board, bar, side, frm, die):
    if bar[side] > 0 and frm != -1:
        return None
    if frm == -1:
        if bar[side] == 0:
            return None
        dest = die - 1 if side == 0 else 24 - die
    else:
        if own(board, side, frm) == 0:
            return None
        dest = frm + die if side == 0 else frm - die
    if 0 <= dest < 24:
        if own(board, 1 - side, dest) >= 2:
            return None
        return dest
    if bar[side] > 0:
        return None
    for i in range(18):
        pt = i if side == 0 else i + 6
        if own(board, side, pt) > 0:
            return None
    if side == 0:
        for i in range(18, frm):
            if board[i] > 0:
                return None
    else:
        for i in range(frm + 1, 6):
            if board[i] < 0:
                return None
    return 24


def apply_move(board, bar, off, side, frm, to):
    board = board[:]
    bar = bar[:]
    off = off[:]
    sign = 1 if side == 0 else -1
    if frm == -1:
        bar[side] -= 1
    else:
        board[frm] -= sign
    if to == 24:
        off[side] += 1
    else:
        if own(board, 1 - side, to) == 1:
            board[to] = 0
            bar[1 - side] += 1
        board[to] += sign
    return board, bar, off


def pip(board, bar, side):
    total = bar[side] * 25
    for i in range(24):
        if side == 0 and board[i] > 0:
            total += board[i] * (24 - i)
        if side == 1 and board[i] < 0:
            total += -board[i] * (i + 1)
    return total


def evaluate(board, bar, off):
    """Avaliacao do jogador automatico (lado 0)."""
    score = (pip(board, bar, 1) - pip(board, bar, 0)) * 10
    score += (off[0] - off[1]) * 130
    score += (bar[1] - bar[0]) * 90
    prime = 0
    best_prime = 0
    for i in range(24):
        mine = own(board, 0, i)
        theirs = own(board, 1, i)
        if mine >= 2:
            prime += 1
            if prime > best_prime:
                best_prime = prime
            if i >= 18:
                score += 24
            elif i < 6:
                score += 30        # ancora na casa da CPU
            else:
                score += 13
            if mine > 3:
                score -= (mine - 3) * 3
        else:
            prime = 0
            if mine == 1:
                # exposicao: pecas da CPU atras (indice maior)
                # a ate 6 pontos podem atingir; barra entra em
                # 18..23
                shooters = 0
                for j in range(i + 1, min(24, i + 7)):
                    if board[j] < 0:
                        shooters += 1
                if bar[1] > 0 and i >= 18:
                    shooters += 1
                score -= 14 + shooters * 9
        if theirs == 1 and i > 5:
            score += 5
        if theirs >= 2 and i >= 18:
            score -= 16            # ancora da CPU na minha casa
    score += best_prime * 9
    return score


def best_sequence(board, bar, off, dice):
    best = [None, -10 ** 9]

    def search(b, ba, of, ds, seq):
        moved = False
        seen = set()
        for idx, die in enumerate(ds):
            if die in seen:
                continue
            seen.add(die)
            for frm in range(-1, 24):
                to = legal(b, ba, 0, frm, die)
                if to is None:
                    continue
                moved = True
                nb, nba, nof = apply_move(b, ba, of, 0, frm, to)
                rest = ds[:idx] + ds[idx + 1:]
                search(nb, nba, nof, rest, seq + [(frm, to)])
        if not moved and seq:
            score = evaluate(b, ba, of) + len(seq) * 40
            if score > best[1]:
                best[0] = seq
                best[1] = score

    search(board, bar, off, dice, [])
    return best[0]


def press_move(sim, frm, to):
    """Digita origem+destino repetindo se a tecla se perder
    durante o redesenho do tabuleiro."""
    origin = "Z" if frm == -1 else chr(ord("A") + frm)
    dest = "Y" if to == 24 else chr(ord("A") + to)
    before = sim.var("_moves_made")
    for _ in range(8):
        if sim.var("_moves_made") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_moves_made") > before
        if sim.var("_sel_from") == -2:
            sim.press(origin)
            sim.run(0.6)
        if sim.var("_sel_from") == frm:
            sim.press(dest)
            sim.run(0.9)
    return sim.var("_moves_made") > before


def wait_state(sim, states, limit=40):
    for _ in range(limit):
        if sim.var("_game_state") in states:
            return True
        sim.run(0.5)
    return sim.var("_game_state") in states


def totals_ok(sim):
    board = sim.board()
    bar = sim.bar()
    off = sim.off()
    mine = sum(v for v in board if v > 0) + bar[0] + off[0]
    theirs = sum(-v for v in board if v < 0) + bar[1] + off[1]
    return mine == 15 and theirs == 15


# ---------- cenario 1: titulo e ajuda
sim = Sim()
sim.run(2.0)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("estado titulo", sim.var("_game_state") == 0)
check("reg7 configurado (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
check("matriz completa varrida (8 linhas)",
      len(sim.latches_seen) == 8)
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9)
cols = sim.colors()
if MONO:
    check("titulo mono com tinta branca", cols[1] > 500, str(cols))
else:
    check("titulo CG6 com as 4 cores",
          all(c > 20 for c in cols), str(cols))
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)
sim.press("H")
sim.run(1.0)
check("ajuda com H", sim.var("_game_state") == 4)
sim.press("\n")
sim.run(1.0)
check("voltou ao titulo", sim.var("_game_state") == 0)

# ---------- cenario 2: comeco no nivel 1
sim.press("1")
wait_state(sim, (1, 2, 6))
sim.run(0.6)
check("comecou no nivel 1, cubo 64 no centro",
      sim.var("_skill") == 1 and sim.var("_cube") == 1
      and sim.var("_cube_owner") == 0
      and sim.var("_game_state") in (1, 2),
      "estado=%d" % sim.var("_game_state"))
check("15 pecas de cada lado", totals_ok(sim))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: partida completa digitada ate a vitoria
stats = {"double": False, "accept": 0, "hit": False,
         "bar_entry": False, "bearoff": False, "invalid": False,
         "cancel": False, "turns": 0}
for turn in range(500):
    state = sim.var("_game_state")
    if state == 6:
        break
    if state == 3:
        # CPU dobrou: aceita e segue a partida
        for _ in range(8):
            if sim.var("_game_state") != 3:
                break
            sim.press("A")
            sim.run(0.9)
        stats["accept"] += 1
        wait_state(sim, (1, 2, 3, 6))
        continue
    if state == 1:
        if not stats["double"]:
            for _ in range(8):
                if sim.var("_cube") != 1:
                    break
                sim.press("D")
                sim.run(0.9)
            stats["double"] = True
            check("dobra com D: CPU aceita, cubo 2 dela",
                  sim.var("_cube") == 2
                  and sim.var("_cube_owner") == 2,
                  "cubo=%d dono=%d" % (sim.var("_cube"),
                                       sim.var("_cube_owner")))
        for _ in range(8):
            if sim.var("_game_state") != 1:
                break
            sim.press("\n")
            sim.run(0.9)
        wait_state(sim, (1, 2, 3, 6))
        continue
    if state != 2:
        sim.run(0.5)
        continue
    # estado 2: minha jogada com os dados restantes
    if not stats["invalid"]:
        board = sim.board()
        empty = None
        for i in range(24):
            if board[i] == 0:
                empty = i
                break
        if empty is not None and sim.bar()[0] == 0:
            sim.press(chr(ord("A") + empty))
            sim.run(0.6)
            stats["invalid"] = sim.var("_sel_from") == -2
        # seleciona origem valida e cancela com DEL
        board = sim.board()
        origin = None
        if sim.bar()[0] > 0:
            origin = "Z"
        else:
            for i in range(24):
                if board[i] > 0:
                    origin = chr(ord("A") + i)
                    break
        if origin is not None:
            selected = False
            for _ in range(8):
                if sim.var("_sel_from") >= -1:
                    selected = True
                    break
                sim.press(origin)
                sim.run(0.7)
            for _ in range(8):
                if sim.var("_sel_from") == -2:
                    break
                sim.press("\b")
                sim.run(0.7)
            stats["cancel"] = selected and \
                sim.var("_sel_from") == -2
    seq = best_sequence(sim.board(), sim.bar(), sim.off(),
                        sim.dice())
    if not seq:
        sim.run(0.8)
        wait_state(sim, (1, 2, 3, 6))
        continue
    stats["turns"] += 1
    for frm, to in seq:
        if sim.var("_game_state") != 2:
            break
        bar_before = sim.bar()[1]
        press_move(sim, frm, to)
        if sim.bar()[1] > bar_before:
            stats["hit"] = True
        if frm == -1:
            stats["bar_entry"] = True
        if to == 24:
            stats["bearoff"] = True
    wait_state(sim, (1, 2, 3, 6))
    if turn % 20 == 0:
        print("   turno %d: fora V%d C%d barra V%d C%d "
              "cubo %d" % (stats["turns"], sim.off()[0],
                           sim.off()[1], sim.bar()[0],
                           sim.bar()[1], sim.var("_cube")))
check("origem invalida recusada", stats["invalid"])
check("selecao cancelada com DEL", stats["cancel"])
check("VITORIA: 15 pecas retiradas na partida completa",
      sim.var("_game_state") == 6 and sim.var("_winner") == 1
      and sim.off()[0] == 15,
      "estado=%d vencedor=%d fora=%s turnos=%d" % (
          sim.var("_game_state"), sim.var("_winner"),
          sim.off(), stats["turns"]))
check("pontuacao com cubo dobrado",
      sim.var("_win_kind") in (1, 2, 3)
      and sim.var("_win_points") >= 2
      and sim.var("_score_p") == sim.var("_win_points"),
      "tipo=%d pontos=%d placar=%d" % (
          sim.var("_win_kind"), sim.var("_win_points"),
          sim.var("_score_p")))
check("atingiu peca da CPU (barra)", stats["hit"])
check("retirou pecas com destino Y", stats["bearoff"])
print("   estatisticas:", stats)

# ---------- cenario 4: nova partida
sim.run(2.0)
sim.press("\n")
sim.run(1.0)
check("voltou ao titulo apos a vitoria",
      sim.var("_game_state") == 0)
sim.press("\n")          # ENTER = nivel 2
wait_state(sim, (1, 2, 6))
sim.run(0.6)
check("nova partida nivel 2, tabuleiro reiniciado",
      sim.var("_skill") == 2 and sim.var("_cube") == 1
      and totals_ok(sim) and sim.off() == [0, 0],
      "estado=%d fora=%s" % (sim.var("_game_state"), sim.off()))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "RG6 mono" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
