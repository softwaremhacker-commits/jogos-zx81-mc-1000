#!/usr/bin/env python3
"""Smoke SCRABBLE (ZX81: Scrabble Scorer 16K e ZXrabble/Wordplay 2; edicao completa e do Spectrum 48K). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis; dicionario lido do fonte): opcoes A/Z/2, ajuda, teclado O/P/A/Z, pausa, jogada invalida, jogada valida pelo centro com resposta da CPU, desfazer, trocar, passar, fim por 8 erros e joystick 1 (Q=baixo, fogo seletor do suporte, esquerda desfaz, direita confirma)."""

import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "scrabble"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/scrabble-sg6-screen.ppm" if SG6 else
    "/tmp/scrabble-mono-screen.ppm" if MONO else
    "/tmp/scrabble-screen.ppm")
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
             "_kills_no", "_quota_no", "_exit_x",
             "_exit_y", "_enemy_no", "_errors_no",
             "_max_errors", "_dir_mode", "_edit_mode",
             "_facing_no", "_guard_no", "_cross_no",
             "_treasure_left", "_diff_opt",
             "_words_opt", "_tempo_opt",
             "_grid_cells", "_player_cells",
             "_rack", "_cpu_rack", "_cpu_score",
             "_pending_no", "_board_no",
             "_last_gain", "_cpu_gain", "_sel_idx",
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



def arr(sim, name, i):
    addr = symbols[name] + 2 * i
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def word_text(sim, i):
    addr = arr(sim, "_w_text", i) & 0xFFFF
    out = ""
    while sim.m.memory[addr]:
        out += chr(sim.m.memory[addr])
        addr += 1
    return out


def word_pos(sim, i):
    x, y = arr(sim, "_w_x", i), arr(sim, "_w_y", i)
    dx, dy = arr(sim, "_w_dx", i), arr(sim, "_w_dy", i)
    ln = arr(sim, "_w_len", i)
    return x, y, x + dx * (ln - 1), y + dy * (ln - 1), ln


KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q"}


def move_to(sim, tx, ty, keys):
    for _ in range(300):
        cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
        if cx == tx and cy == ty:
            return True
        if cx < tx:
            ch = keys["R"]
        elif cx > tx:
            ch = keys["L"]
        elif cy < ty:
            ch = keys["D"]
        else:
            ch = keys["U"]
        set_key(sim, ch, True)
        for _ in range(60):
            sim.run(0.03)
            if (sim.var("_cell_x"), sim.var("_cell_y")) != (cx, cy):
                break
        set_key(sim, ch, False)
        sim.run(0.12)
    return sim.var("_cell_x") == tx and sim.var("_cell_y") == ty


KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q"}

# dicionario lido do fonte (sem pokes)
_src = open("src/scrabble.c").read()
_m = re.search(r"dict_packed =\n(.*?);", _src, re.S)
DICT = [w for w in "".join(
    re.findall(r'"([^"]*)"', _m.group(1))).split(".") if w]


def rack_of(sim):
    a = symbols["_rack"]
    return "".join(chr(sim.m.memory[a + i])
                   for i in range(7))


def board_of(sim):
    a = symbols["_grid_cells"]
    return [chr(sim.m.memory[a + i])
            if sim.m.memory[a + i] else ""
            for i in range(81)]


def formable(sim):
    rk = list(rack_of(sim))
    for w in sorted(DICT, key=len, reverse=True):
        av = list(rk)
        ok = True
        for ch in w:
            if ch in av:
                av.remove(ch)
            else:
                ok = False
                break
        if ok:
            return w
    return None


def bad_pair(sim):
    rk = rack_of(sim)
    for i, a in enumerate(rk):
        for j, b in enumerate(rk):
            if i != j and a + b not in DICT:
                return a + b
    return None


def toggle_edit(sim, want):
    for _ in range(8):
        if sim.var("_edit_mode") == want:
            break
        set_key(sim, " ", True)
        for _ in range(40):
            sim.run(0.05)
            if sim.var("_edit_mode") == want:
                break
        set_key(sim, " ", False)
        sim.run(0.6)
    return sim.var("_edit_mode") == want


def type_letters(sim, letters):
    """Digita letras no modo DIGITAR, uma a
    uma, conferindo pending_no."""
    ok = True
    for ch in letters:
        before = sim.var("_pending_no")
        done = False
        for _ in range(6):
            set_key(sim, ch, True)
            for _ in range(30):
                sim.run(0.05)
                if sim.var("_pending_no") > before:
                    break
            set_key(sim, ch, False)
            sim.run(0.35)
            if sim.var("_pending_no") > before:
                done = True
                break
        ok = done and ok
    return ok


def press(sim, ch, cond=None):
    for _ in range(8):
        if cond and cond():
            break
        set_key(sim, ch, True)
        for _ in range(40):
            sim.run(0.05)
            if cond and cond():
                break
        set_key(sim, ch, False)
        sim.run(0.5)
        if cond and cond():
            break
    return cond() if cond else True


def goto_hor(sim, tx, ty):
    """Move ate (tx,ty) terminando com passo
    horizontal (direcao HOR)."""
    ok = move_to(sim, tx, ty, KEYS_KB)
    if sim.var("_facing_no") != 0:
        # passo a esquerda e volta a direita
        if tx > 0:
            move_to(sim, tx - 1, ty, KEYS_KB)
            ok = move_to(sim, tx, ty, KEYS_KB) and ok
        else:
            move_to(sim, tx + 1, ty, KEYS_KB)
            ok = move_to(sim, tx, ty, KEYS_KB) and ok
            # volta da direita p/ esquerda tambem
            # e horizontal
    return ok and sim.var("_facing_no") == 0


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/scrabble-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A dificil", sim.var("_diff_opt") == 2)
tap_fast(sim, "A")
check("A facil", sim.var("_diff_opt") == 0)
tap_fast(sim, "A")
check("A normal", sim.var("_diff_opt") == 1)
tap_fast(sim, "Z")
check("Z rodadas 14", sim.var("_words_opt") == 2)
tap_fast(sim, "Z")
check("Z rodadas 6", sim.var("_words_opt") == 0)
tap_fast(sim, "Z")
check("Z rodadas 10", sim.var("_words_opt") == 1)
tap_fast(sim, "2")
check("2 premio sem", sim.var("_tempo_opt") == 0)
tap_fast(sim, "2")
check("2 premio com", sim.var("_tempo_opt") == 1)

tap(sim, "H"); sim.run(2.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(2.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(2.0)
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("rodada 1 de 10", sim.var("_level_no") == 1
      and sim.var("_quota_no") == 10)
rk = rack_of(sim)
check("suporte 7 letras",
      len(rk) == 7 and all("A" <= c <= "Z" for c in rk),
      rk)
check("tabuleiro vazio", sim.var("_board_no") == 0
      and all(not c for c in board_of(sim)))
check("cursor no centro",
      (sim.var("_cell_x"), sim.var("_cell_y")) == (4, 4))
check("palavra formavel no suporte",
      formable(sim) is not None, str(formable(sim)))

check("P direita", move_to(sim, 5, 4, KEYS_KB))
check("O esquerda", move_to(sim, 4, 4, KEYS_KB))
check("Z desce", move_to(sim, 4, 5, KEYS_KB)
      and sim.var("_facing_no") == 1)
check("A sobe", move_to(sim, 4, 4, KEYS_KB))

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

# jogada invalida: par fora do dicionario
pair = bad_pair(sim)
goto_hor(sim, 4, 4)
toggle_edit(sim, 1)
check("espaco digita", sim.var("_edit_mode") == 1)
check("digita par invalido", type_letters(sim, pair),
      pair)
press(sim, "\n", lambda: sim.var("_errors_no") == 1)
sim.run(1.0)
check("invalida recusada",
      sim.var("_errors_no") == 1
      and sim.var("_pending_no") == 0
      and sim.var("_board_no") == 0
      and sim.var("_score") == 0
      and sim.var("_lives") == 7,
      "err=%d pend=%d tab=%d pts=%d vidas=%d rack=%s"
      % (sim.var("_errors_no"), sim.var("_pending_no"),
         sim.var("_board_no"), sim.var("_score"),
         sim.var("_lives"), rack_of(sim)))
toggle_edit(sim, 0)

# jogada valida pelo centro + resposta da CPU
word = formable(sim)
sx = 4 - len(word) // 2
goto_hor(sim, sx, 4)
toggle_edit(sim, 1)
check("digita palavra valida",
      type_letters(sim, word), word)
press(sim, "\n", lambda: sim.var("_hits_no") == 1)
sim.run(15.0)          # CPU pensa e joga
check("jogada valeu pontos",
      sim.var("_hits_no") == 1
      and sim.var("_score") > 0
      and sim.var("_last_gain") > 0,
      "%s +%d" % (word, sim.var("_last_gain")))
bd = board_of(sim)
check("palavra no tabuleiro",
      all(bd[4 * 9 + sx + i] == word[i]
          for i in range(len(word))))
check("CPU respondeu e rodada avancou",
      sim.var("_level_no") == 2
      and sim.var("_board_no") >= len(word),
      "cpu=%d tab=%d" % (sim.var("_cpu_score"),
                         sim.var("_board_no")))
sim.run(1.3)
save_images(sim, PPM, PREVIEW)

# desfazer letra pendente
goto_hor(sim, 0, 0)
toggle_edit(sim, 1)
type_letters(sim, rack_of(sim)[0])
check("letra pendente", sim.var("_pending_no") == 1)
press(sim, "\b", lambda: sim.var("_pending_no") == 0)
check("apaga desfaz", sim.var("_pending_no") == 0)
toggle_edit(sim, 0)

# trocar letras (T) e passar (V): CPU joga
lvl = sim.var("_level_no")
press(sim, "T", lambda: sim.var("_level_no") > lvl)
sim.run(15.0)
check("T troca e CPU joga",
      sim.var("_level_no") == lvl + 1,
      "rodada=%d" % sim.var("_level_no"))
lvl = sim.var("_level_no")
press(sim, "V", lambda: sim.var("_level_no") > lvl)
sim.run(15.0)
check("V passa e CPU joga",
      sim.var("_level_no") == lvl + 1,
      "rodada=%d" % sim.var("_level_no"))

# erros ate o fim: pares invalidos longe
for _ in range(10):
    if sim.var("_game_state") == 5:
        break
    pair = bad_pair(sim)
    goto_hor(sim, 0, 0)
    toggle_edit(sim, 1)
    type_letters(sim, pair)
    err = sim.var("_errors_no")
    press(sim, "\n",
          lambda: sim.var("_errors_no") > err
          or sim.var("_game_state") == 5)
    sim.run(0.8)
    if sim.var("_game_state") == 2:
        toggle_edit(sim, 0)
check("fim por 8 erros", sim.var("_game_state") == 5
      and sim.var("_errors_no") == 8
      and sim.var("_lives") == 0
      and sim.var("_end_reason") == 1,
      "erros=%d" % sim.var("_errors_no"))
check("recorde guardado", sim.var("_hi_score") > 0)
sim.run(1.0)
press(sim, "M", lambda: sim.var("_game_state") == 0)
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick 1: quem comeca pelo fogo escolhe
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(2.0)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
jx, jy = sim2.var("_cell_x"), sim2.var("_cell_y")
check("Q desce (joy)", move_to(sim2, jx, jy + 1, KEYS_JOY))
check("I sobe (joy)", move_to(sim2, jx, jy, KEYS_JOY))
check("1 direita (joy)", move_to(sim2, jx + 1, jy, KEYS_JOY))
check("Y esquerda (joy)", move_to(sim2, jx, jy, KEYS_JOY))

press(sim2, "9", lambda: sim2.var("_edit_mode") == 1)
check("fogo abre seletor", sim2.var("_edit_mode") == 1
      and sim2.var("_sel_idx") == 0)
press(sim2, "I", lambda: sim2.var("_sel_idx") == 1)
check("cima gira seletor", sim2.var("_sel_idx") == 1)
press(sim2, "Q", lambda: sim2.var("_sel_idx") == 0)
check("baixo gira seletor", sim2.var("_sel_idx") == 0)
press(sim2, "9", lambda: sim2.var("_pending_no") == 1)
check("fogo coloca letra",
      sim2.var("_pending_no") == 1)
press(sim2, "Y", lambda: sim2.var("_pending_no") == 0)
check("esquerda desfaz (joy)",
      sim2.var("_pending_no") == 0)
press(sim2, "9", lambda: sim2.var("_pending_no") == 1)
press(sim2, "1", lambda: sim2.var("_errors_no") == 1)
sim2.run(1.0)
check("direita confirma e recusa curta",
      sim2.var("_errors_no") == 1
      and sim2.var("_pending_no") == 0)
# girar ate SAIR e fogo volta a mover
for _ in range(8):
    if sim2.var("_sel_idx") == 7:
        break
    cur = sim2.var("_sel_idx")
    press(sim2, "I",
          lambda: sim2.var("_sel_idx") != cur)
press(sim2, "9", lambda: sim2.var("_edit_mode") == 0)
check("SAIR volta a mover",
      sim2.var("_edit_mode") == 0)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
