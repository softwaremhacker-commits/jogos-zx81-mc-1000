#!/usr/bin/env python3
"""Smoke REACTION (ZX81, out/1982, Timex/Sinclair Computers; troca declarada por Senso sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, pausa, ler o digito-alvo das variaveis e responder certo/errado/tempo esgotado, rodada perfeita sobe de nivel, rodada com erro desce, nivel 10 vence, nivel 0 encerra, joystick escolhe digito com setas/Q e confirma no fogo."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "reaction"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/reaction-sg6-screen.ppm" if SG6 else
    "/tmp/reaction-mono-screen.ppm" if MONO else
    "/tmp/reaction-screen.ppm")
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
             "_level_no", "_start_opt", "_speed_opt",
             "_sound_opt", "_cycle_no", "_correct_no",
             "_hits_no", "_errors_no", "_attempts_no",
             "_result_no", "_end_reason",
             "_number_value", "_digit_target",
             "_digit_sel", "_phase_no", "_time_left",
             "_quota_no", "_skill_mode",
             "_control_joystick_mode", "_ticks",
             "_wins_no", "_deaths", "_last_answer",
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


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2); t += 0.2
    return fn()


def tap_joy(sim, ch):
    # quadro lento no simulador: segura mais
    # para a varredura nao perder a tecla
    hold(sim, ch, 0.25)
    sim.run(0.25)


def wait_state(sim, st, sec=30.0):
    return wait_until(sim, lambda: sim.var("_game_state") == st, sec)


def answer_key(sim, correct=True):
    # le o digito-alvo das variaveis (sem pokes)
    if not wait_state(sim, 3, 30.0):
        return False
    d = sim.var("_digit_target")
    if not correct:
        d = (d + 1) % 10
    before = sim.var("_attempts_no")
    for _ in range(8):
        if sim.var("_attempts_no") > before:
            break
        hold(sim, str(d), 0.35)
        sim.run(0.35)
    return sim.var("_attempts_no") > before


def joy_select(sim, target):
    # caminho mais curto com +-1 e +-5
    for _ in range(10):
        sel = sim.var("_digit_sel")
        if sel == target:
            return True
        best = None
        for key, d in (("1", 1), ("Y", -1),
                       ("I", 5), ("Q", -5)):
            ns = (sel + d) % 10
            dist = min((target - ns) % 10,
                       (ns - target) % 10)
            if best is None or dist < best[0]:
                best = (dist, key)
        tap_joy(sim, best[1])
    return sim.var("_digit_sel") == target


def answer_joy(sim):
    if not wait_state(sim, 3, 30.0):
        return False
    joy_select(sim, sim.var("_digit_target"))
    before = sim.var("_attempts_no")
    for _ in range(8):
        if sim.var("_attempts_no") > before:
            break
        tap_joy(sim, "9")          # fogo confirma
    return sim.var("_attempts_no") > before


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/re-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A nivel 7", sim.var("_start_opt") == 1)
tap_med(sim, "A"); check("A nivel 9", sim.var("_start_opt") == 2)
tap_med(sim, "A"); check("A nivel 3", sim.var("_start_opt") == 3)
tap_med(sim, "Z"); check("Z rapida", sim.var("_speed_opt") == 2)
tap_med(sim, "Z"); check("Z lenta", sim.var("_speed_opt") == 0)
tap_med(sim, "Z"); check("Z normal", sim.var("_speed_opt") == 1)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
for _ in range(6):
    if sim.var("_game_state") == 2: break
    tap_med(sim, "M")
check("teclado comeca nivel 3",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level_no") == 3
      and sim.var("_cycle_no") == 1)
check("numero de 5 digitos",
      10000 <= sim.var("_number_value") <= 99999
      and 0 <= sim.var("_digit_target") <= 9,
      "n=%d alvo=%d" % (sim.var("_number_value"),
                        sim.var("_digit_target")))
# pausa durante a exibicao congela o relogio
for _ in range(8):
    if sim.var("_game_state") == 6: break
    tap_fast(sim, ":")
check("pausa estado 6", sim.var("_game_state") == 6)
tl = sim.var("_time_left"); sim.run(2.0)
check("pausa congela", sim.var("_time_left") == tl)
for _ in range(8):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, ":")
check("pausa volta a exibir", sim.var("_game_state") == 2)
# ciclo 1 certo (alvo lido das variaveis)
check("ciclo 1 certo", answer_key(sim, True)
      and sim.var("_result_no") == 1
      and sim.var("_hits_no") == 1
      and sim.var("_score") > 0,
      "score=%d" % sim.var("_score"))
# preview com o numero do ciclo 2 na tela
wait_state(sim, 2, 20.0)
sim.run(1.6)
save_images(sim, PPM, PREVIEW)
check("ciclo 2 errado", answer_key(sim, False)
      and sim.var("_result_no") == 2
      and sim.var("_errors_no") == 1)
# ciclo 3: deixa o tempo esgotar
wait_state(sim, 3, 30.0)
ok = wait_state(sim, 4, 30.0)
check("ciclo 3 tempo esgotado", ok
      and sim.var("_result_no") == 3
      and sim.var("_errors_no") == 2)
check("ciclo 4 certo", answer_key(sim, True))
check("ciclo 5 certo", answer_key(sim, True)
      and sim.var("_correct_no") == 3)
# rodada com erro desce: 3 -> 2
ok = wait_until(sim, lambda: sim.var("_level_no") == 2, 30.0)
check("rodada com erro desce", ok)
# rodada perfeita sobe: 2 -> 3
for i in range(5):
    answer_key(sim, True)
ok = wait_until(sim, lambda: sim.var("_level_no") == 3, 30.0)
check("rodada perfeita sobe", ok
      and sim.var("_correct_no") == 5,
      "level=%d correct=%d" % (sim.var("_level_no"),
                               sim.var("_correct_no")))
check("recorde guardado", sim.var("_hi_score") > 0
      and sim.var("_hi_score") >= sim.var("_score"))
# tres rodadas errando tudo: 3 -> 0, fim de jogo
for r in range(3):
    for i in range(5):
        answer_key(sim, False)
ok = wait_state(sim, 5, 40.0)
check("nivel 0 encerra", ok
      and sim.var("_end_reason") == 2
      and sim.var("_level_no") == 0
      and sim.var("_deaths") == 1)
for _ in range(4):
    if sim.var("_game_state") == 0: break
    tap_med(sim, "T")
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: nivel 9, rodada perfeita vence no 10
sim2 = Sim(); sim2.run(2.0)
tap_med(sim2, "A"); tap_med(sim2, "A")
check("joy titulo nivel 9", sim2.var("_start_opt") == 2)
tap_joy(sim2, "9")
check("joystick comeca", sim2.var("_game_state") in (2, 3)
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level_no") == 9)
check("joy ciclo 1 certo", answer_joy(sim2)
      and sim2.var("_result_no") == 1)
# fogo pausa na exibicao do ciclo 2 e volta
wait_state(sim2, 2, 30.0)
for _ in range(4):
    if sim2.var("_game_state") == 6: break
    tap_joy(sim2, "9")
check("joy fogo pausa", sim2.var("_game_state") == 6)
for _ in range(4):
    if sim2.var("_game_state") == 2: break
    tap_joy(sim2, "9")
check("joy fogo volta", sim2.var("_game_state") == 2)
# Q = baixo do joystick: digito -5 (0 -> 5)
wait_state(sim2, 3, 30.0)
for _ in range(4):
    if sim2.var("_digit_sel") == 5:
        break
    tap_joy(sim2, "Q")
check("joy Q desce digito", sim2.var("_digit_sel") == 5,
      "sel=%d" % sim2.var("_digit_sel"))
joy_select(sim2, sim2.var("_digit_target"))
before = sim2.var("_attempts_no")
for _ in range(8):
    if sim2.var("_attempts_no") > before:
        break
    tap_joy(sim2, "9")
check("joy ciclo 2 certo", sim2.var("_result_no") == 1)
for i in range(3):
    answer_joy(sim2)
ok = wait_state(sim2, 5, 40.0)
check("nivel 10 vence", ok
      and sim2.var("_end_reason") == 1
      and sim2.var("_level_no") == 10
      and sim2.var("_wins_no") == 1
      and sim2.var("_correct_no") == 5)
for _ in range(6):
    if sim2.var("_game_state") in (2, 3):
        break
    tap_med(sim2, "M")
ok = sim2.var("_game_state") in (2, 3)
check("joy recomeca nivel 9", ok
      and sim2.var("_level_no") == 9
      and sim2.var("_control_joystick_mode") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
