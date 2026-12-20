#!/usr/bin/env python3
"""Smoke BOGGLE (ZX81, type-in Big K ago/1984; Sinclair Library ZX81 16K). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, pausa, palavra curta/inexistente/repetida/sem caminho recusadas, palavra plantada lida das variaveis (cur_word + grade) digitada e aceita com pontos, apagar/limpar, fim pelo tempo e joystick 1 (cursor, selecao nao vizinha recusada, caminho da palavra plantada selecionado celula a celula e confirmado com fogo na ultima)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "boggle"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/boggle-sg6-screen.ppm" if SG6 else
    "/tmp/boggle-mono-screen.ppm" if MONO else
    "/tmp/boggle-screen.ppm")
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
             "_deaths", "_hits_no", "_quota_no",
             "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_errors_no", "_speed_opt",
             "_bet_no", "_result_no", "_insurance_no",
             "_doubled_no", "_player_n", "_dealer_n",
             "_wins_no", "_player_cards",
             "_dealer_cards", "_ticks",
             "_cur_word", "_scr_word", "_ans_word",
             "_word_len", "_ans_len", "_time_left",
             "_attempts_no", "_hint_used",
             "_picker_no", "_grid_cells", "_grid_n",
             "_sel_len", "_min_len",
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




def word_of(sim, name):
    base = symbols[name]
    out = ""
    for i in range(12):
        b = sim.m.memory[base + i]
        if b == 0:
            break
        out += chr(b)
    return out


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def tap_joy(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(0.35)


def type_word(sim, word):
    # repete a tecla se o quadro de redesenho
    # engoliu o toque (como um humano faria);
    # o resultado continua conferido nas checks
    for i, ch in enumerate(word):
        for _ in range(4):
            if word_of(sim, "_ans_word") == word[:i + 1]:
                break
            tap_med(sim, ch)


def submit(sim):
    before = (sim.var("_errors_no"),
              sim.var("_game_state"),
              sim.var("_hits_no"))
    for _ in range(4):
        tap_med(sim, "\n"); sim.run(0.4)
        now = (sim.var("_errors_no"),
               sim.var("_game_state"),
               sim.var("_hits_no"))
        if now != before:
            break


def wrong_word(cur):
    w = "A" * len(cur)
    if w == cur:
        w = "B" * len(cur)
    return w


def grid_of(sim):
    base = symbols["_grid_cells"]
    n = sim.var("_grid_n")
    return "".join(chr(sim.m.memory[base + i])
                   for i in range(n * n)), n


def find_path(grid, n, word):
    def dfs(pos, idx, used):
        if idx == len(word):
            return []
        r, c = divmod(pos, n)
        for dr in (-1, 0, 1):
            for dc in (-1, 0, 1):
                if dr == 0 and dc == 0:
                    continue
                nr, nc = r + dr, c + dc
                if not (0 <= nr < n and 0 <= nc < n):
                    continue
                np_ = nr * n + nc
                if np_ in used or grid[np_] != word[idx]:
                    continue
                rest = dfs(np_, idx + 1, used | {np_})
                if rest is not None:
                    return [np_] + rest
        return None
    for i, ch in enumerate(grid):
        if ch == word[0]:
            rest = dfs(i, 1, {i})
            if rest is not None:
                return [i] + rest
    return None


def points_for(length):
    return {3: 1, 4: 1, 5: 2, 6: 3, 7: 5}.get(length, 11)


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/boggle-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

tap_fast(sim, "A")
check("A tempo 120", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A tempo 30", sim.var("_skill_mode") == 0)
tap_fast(sim, "A")
check("A tempo 60", sim.var("_skill_mode") == 1)
tap_fast(sim, "Z")
check("Z grade 5x5", sim.var("_players_mode") == 1)
tap_fast(sim, "Z")
check("Z grade 4x4", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 minimo 4", sim.var("_speed_opt") == 1
      and sim.var("_min_len") == 4)
tap_fast(sim, "2")
check("2 minimo 3", sim.var("_speed_opt") == 0
      and sim.var("_min_len") == 3)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
grid, gn = grid_of(sim)
cur = word_of(sim, "_cur_word")
check("grade 4x4 cheia", gn == 4 and len(grid) == 16
      and grid.isalpha(), grid)
check("plantada tem caminho na grade",
      find_path(grid, gn, cur) is not None,
      cur + " em " + grid)
check("tempo correndo", 40 < sim.var("_time_left") <= 60,
      str(sim.var("_time_left")))

for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.3)
    tap_fast(sim, ":")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    sim.run(0.3)
    tap_fast(sim, ":")
sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

type_word(sim, "ZZ")
submit(sim)
check("curta recusada", sim.var("_result_no") == 2
      and sim.var("_errors_no") == 1
      and sim.var("_ans_len") == 0
      and sim.var("_score") == 0)
type_word(sim, "ZXQW")
submit(sim)
check("inexistente recusada",
      sim.var("_result_no") == 4
      and sim.var("_errors_no") == 2
      and sim.var("_hits_no") == 0)

# palavra da lista sem caminho nesta grade
grid, gn = grid_of(sim)
sem_caminho = None
for cand in ("CASA", "BOLA", "GATO", "PATO", "MESA",
             "FOGO", "VELA", "RODA", "DADO", "SAPO",
             "BOLO", "FACA", "MAPA", "NAVE", "FLOR",
             "LIVRO", "PEIXE", "ZEBRA", "PRAIA",
             "CAMPO", "PORTA", "BANCO", "CARRO"):
    if cand != cur and find_path(grid, gn, cand) is None:
        sem_caminho = cand
        break
check("achei palavra sem caminho p/ testar",
      sem_caminho is not None, str(sem_caminho))
if sem_caminho:
    type_word(sim, sem_caminho)
    submit(sim)
    check("sem caminho recusada",
          sim.var("_result_no") == 5
          and sim.var("_hits_no") == 0,
          sem_caminho)

type_word(sim, "X")
check("letra digitada", sim.var("_ans_len") == 1
      and word_of(sim, "_ans_word") == "X")
for _ in range(4):
    if sim.var("_ans_len") == 0:
        break
    tap_med(sim, "\b")
check("apaga ultima", sim.var("_ans_len") == 0)
type_word(sim, "AB")
for _ in range(4):
    if sim.var("_ans_len") == 0:
        break
    tap_med(sim, " ")
check("espaco limpa", sim.var("_ans_len") == 0)

cur = word_of(sim, "_cur_word")
type_word(sim, cur)
check("resposta digitada",
      word_of(sim, "_ans_word") == cur)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
submit(sim)
check("plantada aceita", sim.var("_hits_no") == 1
      and sim.var("_result_no") == 1
      and sim.var("_ans_len") == 0, cur)
check("pontos classicos",
      sim.var("_score") == points_for(len(cur))
      and sim.var("_bet_no") == points_for(len(cur)),
      "score=%d pts=%d" % (sim.var("_score"),
                           sim.var("_bet_no")))
antes = sim.var("_score")
type_word(sim, cur)
submit(sim)
check("repetida recusada",
      sim.var("_result_no") == 3
      and sim.var("_hits_no") == 1
      and sim.var("_score") == antes)

# fim pelo tempo: volta ao titulo, tempo curto
for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.3)
    tap_fast(sim, ":")
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "T"); sim.run(0.6)
check("titulo apos pausa", sim.var("_game_state") == 0)
tap_fast(sim, "A"); tap_fast(sim, "A")
check("tempo curto p/ fim", sim.var("_skill_mode") == 0)
tap(sim, "M"); sim.run(1.0)
check("rodada curta comeca",
      sim.var("_game_state") == 2
      and sim.var("_time_left") <= 30)
for _ in range(40):
    if sim.var("_game_state") == 5:
        break
    sim.run(1.0)
check("tempo esgota fim de jogo",
      sim.var("_game_state") == 5
      and sim.var("_end_reason") == 1)
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "M"); sim.run(0.6)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_joy(sim2, "1")
check("joy cursor direita",
      sim2.var("_player_x") == 1
      and sim2.var("_player_y") == 0)
tap_joy(sim2, "Y")
check("joy cursor esquerda", sim2.var("_player_x") == 0)
tap_joy(sim2, "Q")
check("joy cursor baixo (Q)",
      sim2.var("_player_y") == 1)
tap_joy(sim2, "I")
check("joy cursor cima", sim2.var("_player_y") == 0)


def joy_to(sim, tx, ty):
    for _ in range(12):
        x, y = sim.var("_player_x"), sim.var("_player_y")
        if x == tx and y == ty:
            return
        if x < tx:
            tap_joy(sim, "1")
        elif x > tx:
            tap_joy(sim, "Y")
        elif y < ty:
            tap_joy(sim, "Q")
        else:
            tap_joy(sim, "I")


def joy_fire(sim, want_len=None):
    for _ in range(4):
        before = (sim.var("_sel_len"),
                  sim.var("_hits_no"),
                  sim.var("_errors_no"),
                  sim.var("_result_no"))
        tap_joy(sim, "9")
        now = (sim.var("_sel_len"),
               sim.var("_hits_no"),
               sim.var("_errors_no"),
               sim.var("_result_no"))
        if want_len is not None:
            if sim.var("_sel_len") == want_len:
                return
        elif now != before:
            return


grid, gn = grid_of(sim2)
cur = word_of(sim2, "_cur_word")
path = find_path(grid, gn, cur)
check("joy plantada tem caminho", path is not None,
      cur + " em " + grid)
# seleciona a primeira celula e tenta uma longe
r0, c0 = divmod(path[0], gn)
joy_to(sim2, c0, r0)
joy_fire(sim2, want_len=1)
check("joy seleciona primeira",
      sim2.var("_sel_len") == 1
      and word_of(sim2, "_ans_word") == cur[0])
far = None
for i in range(gn * gn):
    r, c = divmod(i, gn)
    if max(abs(r - r0), abs(c - c0)) > 1:
        far = i
        break
rf, cf = divmod(far, gn)
joy_to(sim2, cf, rf)
joy_fire(sim2)
check("joy nao vizinha recusada",
      sim2.var("_sel_len") == 1
      and sim2.var("_result_no") == 6)
# desfaz voltando a primeira e seguindo o caminho
joy_to(sim2, c0, r0)
# fogo na ultima = confirma (curta, limpa)
joy_fire(sim2)
check("joy fogo na ultima confirma curta",
      sim2.var("_sel_len") == 0
      and sim2.var("_result_no") == 2)
for k, pos in enumerate(path):
    r, c = divmod(pos, gn)
    joy_to(sim2, c, r)
    joy_fire(sim2, want_len=k + 1)
check("joy caminho selecionado",
      word_of(sim2, "_ans_word") == cur
      and sim2.var("_sel_len") == len(cur),
      cur + "/" + word_of(sim2, "_ans_word"))
joy_fire(sim2)
check("joy confirma aceita",
      sim2.var("_hits_no") == 1
      and sim2.var("_result_no") == 1
      and sim2.var("_score") == points_for(len(cur)))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
