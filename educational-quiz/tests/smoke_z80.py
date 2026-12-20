"""Smoke EDUCATIONAL QUIZ (ZX81 16K, Rose Cassettes; troca por Blockbusters sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "educational-quiz"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/educational-quiz-sg6-screen.ppm" if SG6 else
    "/tmp/educational-quiz-mono-screen.ppm" if MONO else
    "/tmp/educational-quiz-screen.ppm")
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
             "_games", "_frame_no", "_diff_opt",
             "_mode_opt", "_first_opt", "_quiz_q",
             "_quiz_total", "_quiz_subject",
             "_quiz_index", "_quiz_correct_pos",
             "_quiz_chosen", "_phase_no", "_hits_no",
             "_errors_no", "_streak_no",
             "_best_streak", "_time_left", "_sel_y",
             "_end_reason", "_control_joystick_mode",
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def goto_opt(sim, pos, joy=False):
    for _ in range(6):
        if sim.var("_sel_y") == pos:
            return True
        tap_fast(sim, "Q" if joy else "Z")
    return sim.var("_sel_y") == pos


def answer_pos(sim, pos, joy=False):
    goto_opt(sim, pos, joy)
    for _ in range(4):
        if sim.var("_phase_no") == 1:
            break
        tap_fast(sim, "9" if joy else "M")
        sim.run(0.3)


def advance(sim, joy=False):
    # so confirma se ainda esta no feedback;
    # se avancou sozinho, nao aperta (apertar
    # responderia a pergunta seguinte)
    for _ in range(4):
        if sim.var("_phase_no") == 0:
            break
        if sim.var("_game_state") != 2:
            break
        tap_fast(sim, "9" if joy else "M")
        sim.run(0.3)


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/educational-quiz-title.ppm",
            PREVIEW_TITLE)

tap_fast(sim, "A")
check("A materia geral", sim.var("_mode_opt") == 0)
tap_fast(sim, "Z")
check("Z tempo 12s", sim.var("_diff_opt") == 2)
tap_fast(sim, "Z")
check("Z tempo 30s", sim.var("_diff_opt") == 0)
tap_fast(sim, "Z")
check("Z tempo 20s", sim.var("_diff_opt") == 1)
tap_fast(sim, "2")
check("2 15 perguntas", sim.var("_first_opt") == 2)
tap_fast(sim, "2")
check("2 5 perguntas", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(0.3)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("pergunta 1 de 5 geral",
      sim.var("_quiz_q") == 1
      and sim.var("_quiz_total") == 5
      and sim.var("_quiz_subject") == 0
      and sim.var("_phase_no") == 0)
check("resposta valida e relogio andando",
      0 <= sim.var("_quiz_correct_pos") <= 3
      and sim.var("_time_left") > 0,
      "certa=%d t=%d" % (sim.var("_quiz_correct_pos"),
                         sim.var("_time_left")))
sim.run(2.5)
save_images(sim, PPM, PREVIEW)

sel0 = sim.var("_sel_y")
tap_fast(sim, "Q")
check("Q inerte no teclado", sim.var("_sel_y") == sel0)
tap_fast(sim, "Z")
check("Z desce cursor", sim.var("_sel_y") == 1)
tap_fast(sim, "A")
check("A sobe cursor", sim.var("_sel_y") == 0)
tap_fast(sim, "A")
check("cursor gira p/ ultima", sim.var("_sel_y") == 3)
tap_fast(sim, "Z")
check("cursor gira p/ primeira", sim.var("_sel_y") == 0)

# acerta lendo a posicao certa das variaveis
answer_pos(sim, sim.var("_quiz_correct_pos"))
check("acerto marcado",
      sim.var("_phase_no") == 1
      and sim.var("_hits_no") == 1
      and sim.var("_quiz_chosen")
      == sim.var("_quiz_correct_pos"))
check("pontos do acerto", sim.var("_score") >= 100,
      str(sim.var("_score")))
advance(sim)
check("pergunta 2", sim.var("_quiz_q") == 2
      and sim.var("_phase_no") == 0)

# erra de proposito: penalidade de 25
score_before = sim.var("_score")
wrong = (sim.var("_quiz_correct_pos") + 1) % 4
answer_pos(sim, wrong)
check("erro marcado", sim.var("_phase_no") == 1
      and sim.var("_errors_no") == 1
      and sim.var("_streak_no") == 0)
check("penalidade de 25",
      sim.var("_score") == score_before - 25,
      "%d->%d" % (score_before, sim.var("_score")))
advance(sim)
check("pergunta 3", sim.var("_quiz_q") == 3
      and sim.var("_phase_no") == 0)

# pausa e volta
for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    tap(sim, "T"); sim.run(0.5)
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

# deixa o tempo esgotar na pergunta 3
for _ in range(60):
    if sim.var("_phase_no") == 1:
        break
    sim.run(0.5)
check("tempo esgotado conta erro",
      sim.var("_phase_no") == 1
      and sim.var("_errors_no") == 2
      and sim.var("_quiz_chosen") == -1
      and sim.var("_end_reason") == 2)
advance(sim)
check("pergunta 4", sim.var("_quiz_q") == 4)

answer_pos(sim, sim.var("_quiz_correct_pos"))
advance(sim)
check("pergunta 5", sim.var("_quiz_q") == 5)
answer_pos(sim, sim.var("_quiz_correct_pos"))
check("3 acertos 2 erros",
      sim.var("_hits_no") == 3
      and sim.var("_errors_no") == 2)
advance(sim)
check("fim do quiz estado 5",
      sim.var("_game_state") == 5,
      "estado=%d pts=%d" % (sim.var("_game_state"),
                            sim.var("_score")))
check("recorde atualizado",
      sim.var("_hi_score") >= sim.var("_score") > 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "M"); sim.run(0.5)
check("titulo apos fim", sim.var("_game_state") == 0)

# joystick 1: Q e o baixo
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9"); sim2.run(0.3)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
for _ in range(4):
    if sim2.var("_sel_y") == 1:
        break
    tap_fast(sim2, "Q")
check("joy baixo (Q) move", sim2.var("_sel_y") == 1)
for _ in range(4):
    if sim2.var("_sel_y") == 0:
        break
    tap_fast(sim2, "I")
check("joy cima move", sim2.var("_sel_y") == 0)
answer_pos(sim2, sim2.var("_quiz_correct_pos"),
           joy=True)
check("joy acerta com fogo",
      sim2.var("_phase_no") == 1
      and sim2.var("_hits_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
