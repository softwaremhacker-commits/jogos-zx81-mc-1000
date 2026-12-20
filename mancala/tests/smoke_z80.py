#!/usr/bin/env python3
"""Smoke MANCALA (ZX81, pacote Toddy Forth/RWAP; troca do Klondike nao confirmado). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, distribuicao inicial sem repeticao/perda (48 sementes), cursor O/P e 1-6, vez extra, cova vazia recusada, captura, desfazer com resposta da CPU, partida completa contra CPU facil com conservacao das 48 sementes a cada jogada, fim/varredura/vencedor/pontos, pausa, reiniciar e joystick 1 (fogo semeia, Q desfaz) jogando tambem ate o fim."""

import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "mancala"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mancala-sg6-screen.ppm" if SG6 else
    "/tmp/mancala-mono-screen.ppm" if MONO else
    "/tmp/mancala-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_exit_x", "_exit_y", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ticks", "_pits", "_cursor_pit",
             "_cur_player", "_moves_no", "_cpu_moves",
             "_captures_no", "_cpu_captures",
             "_extra_no", "_last_pit", "_last_capture",
             "_last_extra", "_animating", "_winner_no",
             "_total_seeds", "_undo_ok", "_errors_no",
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
        self.ay_regs[7] = 0xFF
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask



def wait_drawn(sim, rows, thresh=60):
    # na SG6 o redesenho do painel e lento:
    # espera a faixa de texto estar desenhada
    # antes de salvar o preview
    if not SG6:
        return
    for _ in range(60):
        n = 0
        for ey in rows:
            for ex in range(64):
                if sim.pixel(ex, ey) != 4:
                    n += 1
        if n > thresh:
            return
        sim.run(0.2)


def pit(sim, i):
    addr = symbols["_pits"] + 2 * i
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def board(sim):
    return [pit(sim, i) for i in range(14)]


def wait_idle(sim):
    for _ in range(80):
        if sim.var("_animating") == 0:
            return True
        sim.run(0.3)
    return False


def tap_m(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(0.6)
    wait_idle(sim)
    sim.run(0.4)


# espelho das regras em Python, so para o
# roteiro escolher jogadas lendo o estado
def sow(b, player, p):
    cap = 0
    store = 6 if player == 0 else 13
    seeds = b[p]
    b[p] = 0
    pos = p
    while seeds:
        pos = (pos + 1) % 14
        if player == 0 and pos == 13:
            continue
        if player == 1 and pos == 6:
            continue
        b[pos] += 1
        seeds -= 1
    if pos == store:
        return True, 0
    if player == 0 and pos < 6 and b[pos] == 1 \
            and b[12 - pos] > 0:
        cap = b[12 - pos] + 1
        b[store] += cap
        b[pos] = 0
        b[12 - pos] = 0
    if player == 1 and 6 < pos < 13 and b[pos] == 1 \
            and b[12 - pos] > 0:
        cap = b[12 - pos] + 1
        b[store] += cap
        b[pos] = 0
        b[12 - pos] = 0
    return False, cap


def ended(b):
    return sum(b[:6]) == 0 or sum(b[7:13]) == 0


def eval_cpu(b):
    t = b[:]
    if ended(t):
        t[6] += sum(t[:6])
        t[13] += sum(t[7:13])
        return (t[13] - t[6]) * 20
    return (b[13] - b[6]) * 12 \
        + (sum(b[7:13]) - sum(b[:6])) * 2


def greedy_pit(b):
    best = None
    for p in range(6):
        if not b[p]:
            continue
        t = b[:]
        extra, cap = sow(t, 0, p)
        val = -eval_cpu(t) + cap * 3 \
            + (8 if extra else 0)
        if best is None or val > best[1]:
            best = (p, val)
    return best[0]


def play_to_end(sim, joy=False):
    """joga com realimentacao ate o fim,
    conferindo a conservacao das sementes"""
    conserved = True
    for _ in range(120):
        if sim.var("_game_state") == 4:
            break
        b = board(sim)
        if sum(b) != sim.var("_total_seeds"):
            conserved = False
        p = greedy_pit(b)
        if joy:
            goto_pit_joy(sim, p)
            for _try in range(4):
                before = sim.var("_moves_no")
                tap_m(sim, "9")
                if sim.var("_moves_no") != before \
                        or sim.var("_game_state") == 4:
                    break
        else:
            tap_m(sim, str(p + 1))
            tap_m(sim, "M")
        if sum(board(sim)) != sim.var("_total_seeds"):
            conserved = False
    return conserved


def goto_pit_joy(sim, p):
    for _ in range(10):
        if sim.var("_cursor_pit") == p:
            break
        if sim.var("_cursor_pit") < p:
            hold(sim, "1", 0.3)
        else:
            hold(sim, "Y", 0.3)
        sim.run(0.3)


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
wait_drawn(sim, range(0, 7))
save_images(sim, "/tmp/mancala-title.ppm",
            PREVIEW_TITLE)

# opcoes: sementes 4->5->6->3->4, nivel
# normal->dificil->facil, desfazer off/on
for _ in range(4):
    tap(sim, "A")
check("A volta a 4 sementes",
      sim.var("_skill_mode") == 1
      and sim.var("_total_seeds") == 48)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z nivel facil", sim.var("_level_no") == 0)
tap_fast(sim, "2")
check("2 desfazer desligado",
      sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 desfazer ligado",
      sim.var("_players_mode") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(2.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("distribuicao 4 por cova, armazens vazios",
      board(sim) == [4] * 6 + [0] + [4] * 6 + [0],
      str(board(sim)))
check("48 sementes no total",
      sum(board(sim)) == 48
      and sim.var("_total_seeds") == 48)
wait_drawn(sim, list(range(0, 3)) + list(range(44, 48)), 130)
save_images(sim, PPM, PREVIEW)

t0 = sim.var("_time_left")
sim.run(2.5)
check("timer andando", sim.var("_time_left") > t0,
      "t=%d->%d" % (t0, sim.var("_time_left")))

hold(sim, "P", 0.35)
check("P cursor direita", sim.var("_cursor_pit") == 1)
sim.run(0.8)
hold(sim, "O", 0.35)
check("O cursor esquerda", sim.var("_cursor_pit") == 0)
tap_m(sim, "6")
check("6 vai direto a cova 6",
      sim.var("_cursor_pit") == 5)
tap_m(sim, "3")
check("3 vai direto a cova 3",
      sim.var("_cursor_pit") == 2)

# cova 3 com 4 sementes: ultima cai no
# armazem (vez extra), CPU nao joga
before_cpu = sim.var("_cpu_moves")
tap_m(sim, "M")
check("vez extra no armazem",
      pit(sim, 6) == 1 and sim.var("_extra_no") == 1
      and sim.var("_last_extra") == 1
      and sim.var("_cpu_moves") == before_cpu
      and sim.var("_moves_no") == 1,
      str(board(sim)))
check("conservacao apos vez extra",
      sum(board(sim)) == 48)

# cova 3 ficou vazia: recusada sem mudar nada
snap = board(sim)
err0 = sim.var("_errors_no")
tap_m(sim, "M")
check("cova vazia recusada",
      sim.var("_errors_no") == err0 + 1
      and board(sim) == snap
      and sim.var("_moves_no") == 1)

# jogada normal com resposta da CPU e
# desfazer restaurando o tabuleiro exato
snap = board(sim)
moves0 = sim.var("_moves_no")
p = greedy_pit(snap)
tap_m(sim, str(p + 1)); tap_m(sim, "M")
check("jogada e resposta da CPU",
      sim.var("_moves_no") == moves0 + 1
      and sum(board(sim)) == 48,
      str(board(sim)))
tap_m(sim, "U")
check("U desfaz jogada e resposta",
      board(sim) == snap
      and sim.var("_moves_no") == moves0
      and sim.var("_undo_ok") == 0,
      str(board(sim)))
tap_m(sim, "U")
check("U sem nada a desfazer erra",
      board(sim) == snap)

# partida completa contra a CPU facil
conserved = play_to_end(sim)
check("conservacao em toda a partida", conserved)
check("partida termina estado 4",
      sim.var("_game_state") == 4,
      "mov=%d tab=%s" % (sim.var("_moves_no"),
                         board(sim)))
b = board(sim)
check("varredura final: covas vazias",
      sum(b[:6]) == 0 and sum(b[7:13]) == 0
      and b[6] + b[13] == 48, str(b))
winner = 0 if b[6] > b[13] else 1 if b[13] > b[6] else 2
check("vencedor confere com armazens",
      sim.var("_winner_no") == winner,
      "voce=%d cpu=%d vencedor=%d"
      % (b[6], b[13], sim.var("_winner_no")))
check("houve captura do jogador",
      sim.var("_captures_no") > 0,
      "capt=%d" % sim.var("_captures_no"))
check("houve vez extra na partida",
      sim.var("_extra_no") > 0)
expect_score = b[6] * 10 \
    + sim.var("_captures_no") * 5 \
    + (100 if winner == 0 else 50 if winner == 2 else 0)
check("pontos conferem",
      sim.var("_score") == expect_score,
      "pts=%d esperado=%d"
      % (sim.var("_score"), expect_score))
check("recorde guardado",
      sim.var("_hi_score") >= sim.var("_score"),
      "rec=%d pts=%d" % (sim.var("_hi_score"),
                         sim.var("_score")))

# novo jogo, pausa e reiniciar
sim.run(1.0); tap(sim, "M"); sim.run(2.0)
check("M novo jogo apos fim",
      sim.var("_game_state") == 2
      and board(sim) == [4] * 6 + [0] + [4] * 6 + [0])
for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    sim.run(0.5)
    tap_fast(sim, "\n")
sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)
p = greedy_pit(board(sim))
tap_m(sim, str(p + 1)); tap_m(sim, "M")
tap_m(sim, "R")
check("R reinicia o tabuleiro",
      sim.var("_moves_no") == 0
      and board(sim) == [4] * 6 + [0] + [4] * 6 + [0])
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick 1: mesma partida ate o fim
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "Z"); tap_fast(sim2, "Z")
tap(sim2, "9"); sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and board(sim2) == [4] * 6 + [0] + [4] * 6 + [0])
hold(sim2, "1", 0.35)
check("1 direita (joy)", sim2.var("_cursor_pit") == 1)
sim2.run(0.8)
hold(sim2, "Y", 0.35)
check("Y esquerda (joy)", sim2.var("_cursor_pit") == 0)
goto_pit_joy(sim2, 2)
tap_m(sim2, "9")
check("fogo semeia com vez extra (joy)",
      pit(sim2, 6) == 1
      and sim2.var("_moves_no") == 1)
tap_m(sim2, "Q")
check("Q desfaz (joy)",
      board(sim2) == [4] * 6 + [0] + [4] * 6 + [0]
      and sim2.var("_moves_no") == 0)
conserved2 = play_to_end(sim2, joy=True)
check("joystick conservacao", conserved2)
check("joystick joga ate o fim",
      sim2.var("_game_state") == 4
      and pit(sim2, 6) + pit(sim2, 13) == 48,
      "mov=%d tab=%s" % (sim2.var("_moves_no"),
                         board(sim2)))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
