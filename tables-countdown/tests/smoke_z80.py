#!/usr/bin/env python3
"""Smoke TABLES COUNTDOWN (ZX81, AVC Software; troca do Countdown de TV nao confirmado no ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, filtro de operacoes, pergunta conferida a partir de q_a/q_op/q_b, contagem regressiva, ENTER vazio, digitar/apagar/acertar, errar, pausa, partida completa 9x1, novo jogo, reiniciar e joystick 1 no nivel 3 (seletor, fogo digita, Q apaga, cima confirma, estouro de tempo) jogando tambem ate o fim."""

import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "tables-countdown"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tables-countdown-sg6-screen.ppm" if SG6 else
    "/tmp/tables-countdown-mono-screen.ppm" if MONO else
    "/tmp/tables-countdown-screen.ppm")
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
             "_ticks", "_q_a", "_q_b", "_q_op",
             "_q_answer", "_ans_value", "_ans_len",
             "_question_no", "_correct_no",
             "_wrong_no", "_streak_no",
             "_best_streak", "_last_result",
             "_last_answer", "_last_points",
             "_selector_no", "_reward_no",
             "_level_opt", "_ops_opt", "_total_opt",
             "_errors_no", "_ev_char",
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
    hold(sim, ch, 0.9)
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


def expected_answer(sim):
    a = sim.var("_q_a")
    b = sim.var("_q_b")
    op = sim.var("_q_op")
    if op == 0:
        return a + b
    if op == 1:
        return a - b
    if op == 2:
        return a * b
    return a // b if b else -1


def question_ok(sim):
    a = sim.var("_q_a")
    b = sim.var("_q_b")
    op = sim.var("_q_op")
    if op not in (0, 1, 2, 3):
        return False
    if sim.var("_q_answer") != expected_answer(sim):
        return False
    if op == 1 and a < b:
        return False
    if op == 3 and (b == 0 or a % b != 0):
        return False
    return True


def wait_phase(sim, phase):
    for _ in range(40):
        if sim.var("_phase_no") == phase:
            return True
        if sim.var("_game_state") == 4:
            return phase == 1
        sim.run(0.4)
    return sim.var("_phase_no") == phase


def type_number(sim, n):
    for ch in str(n):
        hold(sim, ch, 0.9)
        sim.run(0.6)


def answer_correct(sim):
    sim.run(1.2)
    ans = expected_answer(sim)
    type_number(sim, ans)
    hold(sim, "\n", 0.9); sim.run(0.6)
    return ans


def joy_goto_digit(sim, d):
    for _ in range(24):
        if sim.var("_selector_no") == d:
            return True
        fwd = (d - sim.var("_selector_no")) % 10
        hold(sim, "1" if fwd <= 5 else "Y", 0.16)
        sim.run(0.3)
    return sim.var("_selector_no") == d


def joy_type_number(sim, n):
    ok = True
    for ch in str(n):
        if not joy_goto_digit(sim, int(ch)):
            ok = False
        hold(sim, "9", 0.45); sim.run(0.4)
    return ok


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
wait_drawn(sim, range(0, 7))
sim.run(1.5)
save_images(sim, "/tmp/tables-countdown-title.ppm",
            PREVIEW_TITLE)

# opcoes: nivel 1->2->3->4->1, ops
# TODAS->+-->X/->TODAS, perguntas 10->20->10
for _ in range(4):
    tap_fast(sim, "A")
check("A volta ao nivel 1",
      sim.var("_level_no") == 1
      and sim.var("_level_opt") == 0)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z ops X e /", sim.var("_skill_mode") == 2
      and sim.var("_ops_opt") == 2)
tap_fast(sim, "2")
check("2 vinte perguntas",
      sim.var("_quota_no") == 20
      and sim.var("_total_opt") == 1)
tap_fast(sim, "2")
check("2 volta a dez perguntas",
      sim.var("_quota_no") == 10)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

# filtro de operacoes X/ vale no jogo
tap(sim, "M"); sim.run(1.5)
check("teclado comeca (ops X/)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("pergunta so X ou / e confere",
      sim.var("_q_op") in (2, 3) and question_ok(sim),
      "a=%d op=%d b=%d resp=%d" % (
          sim.var("_q_a"), sim.var("_q_op"),
          sim.var("_q_b"), sim.var("_q_answer")))
tap_fast(sim, " ")
sim.run(0.5)
check("espaco pausa", sim.var("_game_state") == 3)
tap_fast(sim, "T"); sim.run(1.0)
check("T da pausa volta ao titulo",
      sim.var("_game_state") == 0)
tap_fast(sim, "Z")
check("Z volta a TODAS", sim.var("_ops_opt") == 0)

tap(sim, "M"); sim.run(1.5)
check("jogo nivel 1 comeca",
      sim.var("_game_state") == 2
      and sim.var("_question_no") == 1
      and sim.var("_correct_no") == 0)
check("pergunta 1 confere com a conta",
      question_ok(sim),
      "a=%d op=%d b=%d resp=%d" % (
          sim.var("_q_a"), sim.var("_q_op"),
          sim.var("_q_b"), sim.var("_q_answer")))
check("tempo inicial do nivel 1",
      25 <= sim.var("_time_left") <= 30,
      "t=%d" % sim.var("_time_left"))
wait_drawn(sim, list(range(0, 3)) + list(range(44, 48)), 130)
sim.run(2.0)
_t = sim.var("_time_left")
for _ in range(30):
    if sim.var("_time_left") != _t:
        break
    sim.run(0.1)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)

t0 = sim.var("_time_left")
sim.run(2.5)
check("contagem regressiva andando",
      sim.var("_time_left") < t0,
      "t=%d->%d" % (t0, sim.var("_time_left")))

# ENTER sem resposta: erro sem avancar
err0 = sim.var("_errors_no")
q0 = sim.var("_question_no")
hold(sim, "\n", 0.9); sim.run(0.6)
check("ENTER vazio recusado",
      sim.var("_errors_no") == err0 + 1
      and sim.var("_question_no") == q0
      and sim.var("_phase_no") == 0)

# digitar, apagar com ] e acertar
ans = expected_answer(sim)
type_number(sim, ans)
check("digitos digitados conferem",
      sim.var("_ans_value") == ans
      and sim.var("_ans_len") == len(str(ans)),
      "digitado=%d esperado=%d" % (
          sim.var("_ans_value"), ans))
hold(sim, "\b", 1.5); sim.run(0.6)
check("] apaga um digito",
      sim.var("_ans_len") == len(str(ans)) - 1
      and sim.var("_ans_value") == ans // 10,
      "len=%d val=%d ev=%d" % (sim.var("_ans_len"),
          sim.var("_ans_value"), sim.var("_ev_char")))
hold(sim, str(ans % 10), 0.9); sim.run(0.6)
hold(sim, "\n", 0.9); sim.run(0.6)
check("acerto pontua e da estrela",
      sim.var("_correct_no") == 1
      and sim.var("_last_result") == 1
      and sim.var("_reward_no") == 1
      and sim.var("_score") == sim.var("_last_points")
      and sim.var("_last_points") > 0,
      "pts=%d" % sim.var("_score"))
check("feedback avanca para pergunta 2",
      wait_phase(sim, 0)
      and sim.var("_question_no") == 2
      and question_ok(sim))

# errar de proposito
sim.run(1.2)
ans = expected_answer(sim)
type_number(sim, ans + 1)
hold(sim, "\n", 0.9); sim.run(0.6)
check("erro conta e zera sequencia",
      sim.var("_wrong_no") == 1
      and sim.var("_last_result") == 2
      and sim.var("_streak_no") == 0
      and sim.var("_last_answer") == ans + 1,
      "ans=%d digitado=%d last=%d q=%d fase=%d ac=%d er=%d" % (
          ans, sim.var("_ans_value"),
          sim.var("_last_answer"),
          sim.var("_question_no"), sim.var("_phase_no"),
          sim.var("_correct_no"), sim.var("_wrong_no")))
wait_phase(sim, 0)

# pausa e volta sem perder a pergunta
sim.run(1.2)
q0 = sim.var("_question_no")
hold(sim, " ", 0.45); sim.run(0.6)
paused = sim.var("_game_state") == 3
hold(sim, "\n", 0.9); sim.run(0.8)
check("pausa e volta na mesma pergunta",
      paused and sim.var("_game_state") == 2
      and sim.var("_question_no") == q0)

# completar acertando o resto (lendo a
# conta das variaveis, sem pokes)
ops_seen = set()
all_ok = True
for _ in range(14):
    if sim.var("_game_state") == 4:
        break
    if not question_ok(sim):
        all_ok = False
    ops_seen.add(sim.var("_q_op"))
    answer_correct(sim)
    wait_phase(sim, 0)
check("todas as perguntas conferem", all_ok,
      "ops vistas=%s" % sorted(ops_seen))
check("partida termina estado 4",
      sim.var("_game_state") == 4,
      "acertos=%d erros=%d" % (
          sim.var("_correct_no"),
          sim.var("_wrong_no")))
check("placar final 9 acertos 1 erro",
      sim.var("_correct_no") == 9
      and sim.var("_wrong_no") == 1
      and sim.var("_reward_no") == 9)
check("nota excelente com 90%",
      sim.var("_end_reason") == 2)
check("recorde guardado",
      sim.var("_hi_score") >= sim.var("_score")
      and sim.var("_score") > 0,
      "pts=%d rec=%d" % (sim.var("_score"),
                         sim.var("_hi_score")))
check("melhor sequencia registrada",
      sim.var("_best_streak") >= 7,
      "seq=%d" % sim.var("_best_streak"))

sim.run(1.0); tap(sim, "M"); sim.run(1.5)
check("M novo jogo apos fim",
      sim.var("_game_state") == 2
      and sim.var("_question_no") == 1
      and sim.var("_correct_no") == 0
      and sim.var("_score") == 0)
tap_fast(sim, "5")
hold(sim, "R", 0.9); sim.run(1.0)
check("R reinicia a partida",
      sim.var("_game_state") == 2
      and sim.var("_question_no") == 1
      and sim.var("_ans_len") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick 1, nivel 3: seletor de digitos,
# fogo digita, Q apaga, cima confirma,
# estouro de tempo e partida ate o fim
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "A"); tap_fast(sim2, "A")
check("A nivel 3 (joy)",
      sim2.var("_level_no") == 3)
tap(sim2, "9"); sim2.run(1.5)
check("joystick comeca nivel 3",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and question_ok(sim2))
check("tempo inicial do nivel 3",
      15 <= sim2.var("_time_left") <= 20,
      "t=%d" % sim2.var("_time_left"))
sel0 = sim2.var("_selector_no")
hold(sim2, "1", 0.16); sim2.run(0.8)
check("1 move seletor (joy)",
      sim2.var("_selector_no") == (sel0 + 1) % 10,
      "sel=%d->%d" % (sel0, sim2.var("_selector_no")))
hold(sim2, "Y", 0.16); sim2.run(0.8)
check("Y volta seletor (joy)",
      sim2.var("_selector_no") == sel0)
ans = expected_answer(sim2)
ok_type = joy_type_number(sim2, ans)
check("fogo digita a resposta (joy)",
      ok_type and sim2.var("_ans_value") == ans,
      "digitado=%d esperado=%d" % (
          sim2.var("_ans_value"), ans))
hold(sim2, "Q", 0.9); sim2.run(0.6)
check("Q apaga digito (joy)",
      sim2.var("_ans_len") == len(str(ans)) - 1)
joy_goto_digit(sim2, ans % 10)
hold(sim2, "9", 0.45); sim2.run(0.4)
sim2.run(0.8)
hold(sim2, "I", 0.45); sim2.run(0.2)
check("cima confirma acerto (joy)",
      sim2.var("_correct_no") == 1
      and (sim2.var("_last_result") == 1
           or sim2.var("_question_no") == 2),
      "ans=%d digitado=%d len=%d sel=%d fase=%d ac=%d er=%d q=%d last=%d" % (
          ans, sim2.var("_ans_value"),
          sim2.var("_ans_len"), sim2.var("_selector_no"),
          sim2.var("_phase_no"), sim2.var("_correct_no"),
          sim2.var("_wrong_no"), sim2.var("_question_no"),
          sim2.var("_last_result")))
wait_phase(sim2, 0)

# deixar o tempo estourar na pergunta 2
wrong0 = sim2.var("_wrong_no")
for _ in range(60):
    if sim2.var("_last_result") == 3:
        break
    sim2.run(0.5)
check("tempo esgotado conta erro",
      sim2.var("_last_result") == 3
      and sim2.var("_wrong_no") == wrong0 + 1,
      "t=%d" % sim2.var("_time_left"))
wait_phase(sim2, 0)

all_ok2 = True
for _ in range(14):
    if sim2.var("_game_state") == 4:
        break
    if not question_ok(sim2):
        all_ok2 = False
    joy_type_number(sim2, expected_answer(sim2))
    sim2.run(0.8)
    hold(sim2, "I", 0.45); sim2.run(0.4)
    wait_phase(sim2, 0)
check("perguntas nivel 3 conferem (joy)", all_ok2)
check("joystick joga ate o fim",
      sim2.var("_game_state") == 4
      and sim2.var("_correct_no") == 9
      and sim2.var("_wrong_no") == 1,
      "acertos=%d erros=%d" % (
          sim2.var("_correct_no"),
          sim2.var("_wrong_no")))
sim2.run(1.0); tap(sim2, "9"); sim2.run(1.5)
check("fogo novo jogo apos fim (joy)",
      sim2.var("_game_state") == 2
      and sim2.var("_question_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
