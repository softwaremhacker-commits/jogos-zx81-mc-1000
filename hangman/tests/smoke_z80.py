#!/usr/bin/env python3
"""Smoke test do binario do HANGMAN num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (hangman, porta 0x98), fiel monocromatica RG6/HGR
256x192 (hangman-mono, porta 0x9E) e blocos SG6 64x48
(hangman-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado,
letra certa, letra errada, repetida, dica, pausa,
vitoria completando a palavra, derrota com 6 erros,
abandono com 0 e, em maquina fresca, inicio pelo fogo
com cursor do joystick nas quatro direcoes e confirmacao.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hangman"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hangman-sg6-screen.ppm" if SG6 else
    "/tmp/hangman-mono-screen.ppm" if MONO else
    "/tmp/hangman-screen.ppm")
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
             "_round_no", "_wins", "_losses", "_errors",
             "_revealed", "_word_len", "_word_idx",
             "_cursor", "_guessed", "_word_chars",
             "_hint_used", "_paused", "_message_code",
             "_last_won", "_control_joystick_mode",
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


    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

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


def word_of(sim):
    n = sim.var("_word_len")
    return "".join(chr(sim.var_idx("_word_chars", i))
                   for i in range(n))


def wrong_letters(sim, count):
    w = set(word_of(sim))
    return [c for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            if c not in w][:count]


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
w1 = word_of(sim)
check("inicio teclado rodada 1",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 1
      and sim.var("_score") == 0 and sim.var("_errors") == 0
      and sim.var("_revealed") == 0
      and 5 <= sim.var("_word_len") <= 10
      and sim.var("_control_joystick_mode") == 0,
      "palavra=%s" % w1)
# letra certa revela todas as ocorrencias e pontua
good = w1[0]
occ = w1.count(good)
sim.press(good, 0.4); sim.run(0.5)
check("letra certa revela e pontua",
      sim.var("_revealed") == occ
      and sim.var("_score") == 10 * occ
      and sim.var("_errors") == 0
      and sim.var_idx("_guessed", ord(good) - 65) == 1,
      "letra=%s occ=%d score=%d" % (good, occ, sim.var("_score")))
# letra errada desenha uma parte
bad = wrong_letters(sim, 1)[0]
sim.press(bad, 0.4); sim.run(0.5)
check("letra errada conta erro",
      sim.var("_errors") == 1
      and sim.var_idx("_guessed", ord(bad) - 65) == 2)
save_images(sim, PPM, PREVIEW)
# repetida nao pune
sim.press(bad, 0.4); sim.run(0.5)
check("repetida nao pune", sim.var("_errors") == 1
      and sim.var("_message_code") == 3)
# dica com espaco revela letra e custa 30
rev0, score0 = sim.var("_revealed"), sim.var("_score")
sim.press(" ", 0.4); sim.run(0.5)
check("dica revela e custa 30",
      sim.var("_hint_used") == 1
      and sim.var("_revealed") > rev0
      and sim.var("_score") == max(0, score0 - 30),
      "rev %d->%d score %d->%d" % (rev0, sim.var("_revealed"),
                                   score0, sim.var("_score")))
sim.press(" ", 0.4); sim.run(0.5)
check("segunda dica recusada", sim.var("_message_code") == 5)
# pausa congela chutes
sim.press("\n"); sim.run(0.5)
check("ENTER pausa", sim.var("_paused") == 1)
err0 = sim.var("_errors")
sim.press(wrong_letters(sim, 2)[1], 0.4); sim.run(0.5)
check("pausa ignora chute", sim.var("_errors") == err0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# vence a rodada chutando as letras que faltam
for c in sorted(set(w1)):
    if sim.var_idx("_guessed", ord(c) - 65) == 0:
        sim.press(c, 0.35); sim.run(0.4)
sim.run(3.0)
check("completar a palavra vence",
      sim.var("_game_state") == 3 and sim.var("_last_won") == 1
      and sim.var("_wins") == 1
      and sim.var("_revealed") == sim.var("_word_len")
      and sim.var("_hi_score") == sim.var("_score"),
      "score=%d" % sim.var("_score"))
# proxima rodada e perde com 6 erros
sim.press("M"); sim.run(2.0)
w2 = word_of(sim)
check("segunda rodada comeca",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 2
      and sim.var("_errors") == 0 and w2 != w1,
      "palavra=%s" % w2)
for c in wrong_letters(sim, 6):
    sim.press(c, 0.35); sim.run(0.4)
sim.run(3.0)
check("seis erros enforcam",
      sim.var("_game_state") == 3 and sim.var("_last_won") == 0
      and sim.var("_losses") == 1 and sim.var("_errors") == 6)
sim.press("M"); sim.run(2.0)
check("terceira rodada comeca",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 3)
sim.press("0"); sim.run(1.0)
check("0 abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, cursor e confirma
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_cursor") == 13)
COLS = 13 if SG6 else 9
exp = 13
for key, name in (("1", "direita"), ("Q", "baixo"),
                  ("Y", "esquerda"), ("I", "cima")):
    if key == "1":
        exp = exp - (COLS - 1) if exp % COLS == COLS - 1 else exp + 1
    elif key == "Y":
        exp = exp + (COLS - 1) if exp % COLS == 0 else exp - 1
    elif key == "Q":
        exp = exp - COLS if exp + COLS > 26 else exp + COLS
    else:
        exp = exp + COLS if exp - COLS < 0 else exp - COLS
    sim2.press(key, 0.25)
    check("joystick %s move cursor" % name,
          sim2.var("_cursor") == exp,
          "cursor=%d esperado=%d" % (sim2.var("_cursor"), exp))
w3 = word_of(sim2)
letter = chr(65 + exp)
sim2.press("9", 0.3); sim2.run(0.8)
check("fogo confirma a letra do cursor (%s)" % letter,
      sim2.var_idx("_guessed", exp) != 0
      and (sim2.var("_revealed") > 0 if letter in w3
           else sim2.var("_errors") == 1),
      "palavra=%s guessed=%d" % (w3, sim2.var_idx("_guessed", exp)))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
