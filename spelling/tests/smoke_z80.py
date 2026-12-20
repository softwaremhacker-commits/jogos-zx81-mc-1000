#!/usr/bin/env python3
"""Smoke SPELLING (ZX81, Sinclair Cassette 2 Junior Education 1981; troca declarada: Charades sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A (5 niveis)/Z/2, ajuda, fase de memorizar (palavra aparece e some), pausa, olhar de novo -10, apagar, envio incompleto, palavra certa digitada de memoria, errada com penalidade, 3 erros revelando e joystick 1 (setas escolhem, fogo poe, cima apaga, baixo confirma)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "spelling"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/spelling-sg6-screen.ppm" if SG6 else
    "/tmp/spelling-mono-screen.ppm" if MONO else
    "/tmp/spelling-screen.ppm")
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
             "_picker_no",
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
    before = (sim.var("_attempts_no"),
              sim.var("_game_state"),
              sim.var("_hits_no"))
    for _ in range(4):
        tap_med(sim, "\n"); sim.run(0.4)
        now = (sim.var("_attempts_no"),
               sim.var("_game_state"),
               sim.var("_hits_no"))
        if now != before:
            break


def wait_state(sim, st, secs=14.0):
    t = 0.0
    while sim.var("_game_state") != st and t < secs:
        sim.run(0.5)
        t += 0.5
    return sim.var("_game_state") == st


def wrong_word(cur):
    w = "A" * len(cur)
    if w == cur:
        w = "B" * len(cur)
    return w


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/spelling-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

tap_fast(sim, "A")
check("A nivel 2", sim.var("_skill_mode") == 1)
tap_fast(sim, "A")
check("A nivel 3", sim.var("_skill_mode") == 2)
tap_fast(sim, "A"); tap_fast(sim, "A"); tap_fast(sim, "A")
check("A volta nivel 1", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z")
check("Z olhar curto", sim.var("_players_mode") == 1)
tap_fast(sim, "Z")
check("Z olhar longo", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 olhar nao", sim.var("_speed_opt") == 0)
tap_fast(sim, "2")
check("2 olhar sim", sim.var("_speed_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca memorizando",
      sim.var("_game_state") == 6
      and sim.var("_phase_no") == 2
      and sim.var("_control_joystick_mode") == 0)
cur = word_of(sim, "_cur_word")
scr = word_of(sim, "_scr_word")
check("facil 4 letras palavra 1/10",
      sim.var("_word_len") == 4
      and sim.var("_level_no") == 1
      and sim.var("_quota_no") == 10,
      cur + "/" + scr)
check("palavra mostrada igual a secreta",
      scr == cur, cur + "/" + scr)
check("tempo de olhar", 0 < sim.var("_time_left") <= 6,
      str(sim.var("_time_left")))
check("palavra some e digita",
      wait_state(sim, 2)
      and sim.var("_phase_no") == 0)
check("tempo de resposta correndo",
      30 < sim.var("_time_left") <= 44,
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

for _ in range(4):
    if sim.var("_hint_used") == 1:
        break
    tap_med(sim, " ")
check("olhar de novo usado",
      sim.var("_hint_used") == 1
      and sim.var("_insurance_no") == 10
      and sim.var("_game_state") == 6)
check("some de novo", wait_state(sim, 2))
type_word(sim, "X")
check("letra digitada", sim.var("_ans_len") == 1
      and word_of(sim, "_ans_word") == "X")
for _ in range(4):
    if sim.var("_ans_len") == 0:
        break
    tap_med(sim, "\b")
check("apaga ultima", sim.var("_ans_len") == 0)
tap_med(sim, "\n")
check("envio incompleto sem erro",
      sim.var("_game_state") == 2
      and sim.var("_attempts_no") == 0
      and sim.var("_errors_no") == 0)

cur = word_of(sim, "_cur_word")
type_word(sim, cur)
check("resposta digitada",
      word_of(sim, "_ans_word") == cur)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
submit(sim)
check("acertou palavra 1",
      sim.var("_game_state") == 4
      and sim.var("_hits_no") == 1
      and sim.var("_result_no") == 1)
check("pontos do acerto",
      sim.var("_score") == sim.var("_bet_no")
      and sim.var("_bet_no") >= 40,
      "score=%d pts=%d" % (sim.var("_score"),
                           sim.var("_bet_no")))

for _ in range(4):
    if sim.var("_level_no") == 2:
        break
    tap(sim, "M"); sim.run(0.6)
check("avanca palavra 2 memorizando",
      sim.var("_game_state") == 6
      and sim.var("_level_no") == 2)
check("palavra 2 some", wait_state(sim, 2))
cur = word_of(sim, "_cur_word")
before = sim.var("_score")
type_word(sim, wrong_word(cur))
submit(sim)
check("errada penaliza 5",
      sim.var("_game_state") == 2
      and sim.var("_attempts_no") == 1
      and sim.var("_errors_no") == 1
      and sim.var("_score") == before - 5
      and sim.var("_ans_len") == 0,
      "antes=%d depois=%d" % (before,
                              sim.var("_score")))
type_word(sim, cur)
submit(sim)
check("acertou palavra 2",
      sim.var("_game_state") == 4
      and sim.var("_hits_no") == 2)

tap(sim, "M"); sim.run(0.8)
check("palavra 3 memorizando e some",
      sim.var("_game_state") == 6
      and wait_state(sim, 2))
cur = word_of(sim, "_cur_word")
for _ in range(3):
    type_word(sim, wrong_word(cur))
    submit(sim)
check("3 erros revelam",
      sim.var("_game_state") == 4
      and sim.var("_result_no") == 2
      and sim.var("_deaths") == 1
      and word_of(sim, "_ans_word") == cur,
      cur)

for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "T"); sim.run(0.6)
check("titulo apos palavras",
      sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca memorizando",
      sim2.var("_game_state") == 6
      and sim2.var("_control_joystick_mode") == 1)
check("joy palavra some", wait_state(sim2, 2))
for _ in range(4):
    if sim2.var("_picker_no") == 1:
        break
    tap_joy(sim2, "1")
check("joy direita letra B",
      sim2.var("_picker_no") == 1, str(sim2.var("_picker_no")))
for _ in range(4):
    if sim2.var("_picker_no") == 0:
        break
    tap_joy(sim2, "Y")
check("joy esquerda letra A",
      sim2.var("_picker_no") == 0, str(sim2.var("_picker_no")))

cur = word_of(sim2, "_cur_word")
for ch in cur:
    target = ord(ch) - 65
    for _ in range(30):
        picker = sim2.var("_picker_no")
        if picker == target:
            break
        right = (target - picker) % 26
        if right <= 13:
            tap_joy(sim2, "1")
        else:
            tap_joy(sim2, "Y")
    for _ in range(4):
        before_len = sim2.var("_ans_len")
        tap_joy(sim2, "9")
        if sim2.var("_ans_len") > before_len:
            break
check("joy poe as letras",
      word_of(sim2, "_ans_word") == cur,
      cur + "/" + word_of(sim2, "_ans_word"))
for _ in range(4):
    if sim2.var("_ans_len") == len(cur) - 1:
        break
    tap_joy(sim2, "I")
check("joy cima apaga",
      sim2.var("_ans_len") == len(cur) - 1)
for _ in range(4):
    if word_of(sim2, "_ans_word") == cur:
        break
    tap_joy(sim2, "9")
check("joy repoe letra",
      word_of(sim2, "_ans_word") == cur)
for _ in range(4):
    if sim2.var("_game_state") == 4:
        break
    tap_joy(sim2, "Q"); sim2.run(0.4)
check("joy baixo confirma acerto",
      sim2.var("_game_state") == 4
      and sim2.var("_hits_no") == 1
      and sim2.var("_score") > 0)
for _ in range(4):
    if sim2.var("_game_state") == 6:
        break
    tap(sim2, "9"); sim2.run(0.6)
check("fogo proxima palavra",
      sim2.var("_game_state") == 6
      and sim2.var("_level_no") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
