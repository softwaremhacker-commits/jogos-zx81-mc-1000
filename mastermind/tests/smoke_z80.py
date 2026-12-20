#!/usr/bin/env python3
"""Smoke test do binario do MASTERMIND num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (mastermind, porta 0x98), fiel monocromatica RG6/HGR
256x192 (mastermind-mono, porta 0x9E) e blocos SG6 64x48
(mastermind-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado,
confirmacao incompleta recusada, pinos com DEL, palpite
com retorno preto/branco conferido contra o codigo,
pausa, vitoria acertando o codigo, derrota em 10
tentativas, abandono com 0 e, em maquina fresca, inicio
pelo fogo com cursor do joystick na paleta, pinos pelo
fogo, DEL e OK pelo fogo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mastermind"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mastermind-sg6-screen.ppm" if SG6 else
    "/tmp/mastermind-mono-screen.ppm" if MONO else
    "/tmp/mastermind-screen.ppm")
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
             "_round_no", "_wins", "_losses", "_attempts",
             "_cursor", "_cur_len", "_last_black",
             "_last_white", "_secret", "_guess",
             "_hist_guess", "_hist_black", "_hist_white",
             "_paused", "_message_code",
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


def secret_of(sim):
    return [sim.var_idx("_secret", i) for i in range(4)]


def feedback(secret, guess):
    black = sum(1 for a, b in zip(secret, guess) if a == b)
    from collections import Counter
    common = sum((Counter(secret) & Counter(guess)).values())
    return black, common - black


def type_guess(sim, guess):
    for c in guess:
        sim.press(str(c), 0.45)
    sim.press("\n", 0.45)
    sim.run(0.6)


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
sec1 = secret_of(sim)
check("inicio teclado rodada 1",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 1
      and sim.var("_score") == 0 and sim.var("_attempts") == 0
      and sim.var("_cur_len") == 0
      and all(1 <= c <= 6 for c in sec1)
      and sim.var("_control_joystick_mode") == 0,
      "codigo=%s" % sec1)
# confirmar incompleto e recusado
sim.press("1", 0.45); sim.press("2", 0.45)
sim.press("\n", 0.45); sim.run(0.5)
check("confirmar incompleto recusado",
      sim.var("_attempts") == 0 and sim.var("_cur_len") == 2
      and sim.var("_message_code") == 1)
# DEL apaga o ultimo pino
sim.press("\b", 0.45); sim.run(0.5)
check("DEL apaga ultimo pino", sim.var("_cur_len") == 1)
# completa um palpite conhecido e confere o retorno
guess1 = [1, 2, 3, 4]
# ja ha um '1' digitado; digita o resto
for c in guess1[1:]:
    sim.press(str(c), 0.45)
check("quatro pinos montados", sim.var("_cur_len") == 4)
# quinto pino recusado
sim.press("5", 0.45); sim.run(0.5)
check("quinto pino recusado", sim.var("_cur_len") == 4
      and sim.var("_message_code") == 3)
sim.press("\n", 0.45); sim.run(0.8)
exp_b, exp_w = feedback(sec1, guess1)
check("retorno preto/branco confere",
      sim.var("_attempts") == 1 and sim.var("_cur_len") == 0
      and sim.var("_last_black") == exp_b
      and sim.var("_last_white") == exp_w
      and sim.var_idx("_hist_black", 0) == exp_b
      and sim.var_idx("_hist_white", 0) == exp_w
      and [sim.var_idx("_hist_guess", i) for i in range(4)]
          == guess1
      and sim.var("_score") == 10 * exp_b + 5 * exp_w,
      "palpite=%s preto=%d branco=%d score=%d"
      % (guess1, exp_b, exp_w, sim.var("_score")))
save_images(sim, PPM, PREVIEW)
# pausa congela a entrada
sim.press("P"); sim.run(0.5)
check("P pausa", sim.var("_paused") == 1)
sim.press("3", 0.45); sim.run(0.5)
check("pausa ignora pino", sim.var("_cur_len") == 0)
sim.press("P"); sim.run(0.5)
check("P retoma", sim.var("_paused") == 0)
# vence acertando o codigo (se guess1 ja era o codigo, a
# rodada ja teria acabado; nesse caso o roteiro segue do
# fim de rodada)
if sim.var("_game_state") == 2:
    type_guess(sim, sec1)
    sim.run(2.0)
check("acertar o codigo vence",
      sim.var("_game_state") == 3 and sim.var("_last_won") == 1
      and sim.var("_wins") == 1
      and sim.var("_last_black") == 4
      and sim.var("_hi_score") == sim.var("_score"),
      "tentativas=%d score=%d" % (sim.var("_attempts"),
                                  sim.var("_score")))
# proxima rodada: perde com 10 palpites que nao fecham
sim.press("M"); sim.run(2.0)
sec2 = secret_of(sim)
check("segunda rodada comeca",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 2
      and sim.var("_attempts") == 0,
      "codigo=%s" % sec2)
wrong = [sec2[0] % 6 + 1] + sec2[1:]
for _ in range(10):
    type_guess(sim, wrong)
sim.run(2.0)
check("dez tentativas perdem",
      sim.var("_game_state") == 3 and sim.var("_last_won") == 0
      and sim.var("_losses") == 1 and sim.var("_attempts") == 10
      and secret_of(sim) == sec2,
      "palpite=%s" % wrong)
sim.press("M"); sim.run(2.0)
check("terceira rodada comeca",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 3)
sim.press("0"); sim.run(1.0)
check("0 abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, cursor na paleta
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_cursor") == 0)
COLS = 8 if SG6 else 4
exp = 0
for key, name in (("1", "direita"), ("Q", "baixo"),
                  ("Y", "esquerda"), ("I", "cima")):
    if key == "1":
        exp = exp - (COLS - 1) if exp % COLS == COLS - 1 else exp + 1
    elif key == "Y":
        exp = exp + (COLS - 1) if exp % COLS == 0 else exp - 1
    elif key == "Q":
        exp = exp if exp + COLS > 7 else exp + COLS
    else:
        exp = exp if exp - COLS < 0 else exp - COLS
    sim2.press(key, 0.4)
    check("joystick %s move cursor" % name,
          sim2.var("_cursor") == exp,
          "cursor=%d esperado=%d" % (sim2.var("_cursor"), exp))
# fogo poe a cor 1 quatro vezes, DEL apaga uma, repoe e OK
for _ in range(4):
    sim2.press("9", 0.4); sim2.run(0.45)
check("fogo poe quatro pinos", sim2.var("_cur_len") == 4)
for key in (("1",) * 6 if SG6 else ("Q", "1", "1")):  # ->6 (DEL)
    sim2.press(key, 0.4)
check("cursor no DEL", sim2.var("_cursor") == 6)
sim2.press("9", 0.4); sim2.run(0.4)
check("fogo no DEL apaga", sim2.var("_cur_len") == 3)
for key in (("Y",) * 6 if SG6 else ("I", "Y", "Y")):  # ->0
    sim2.press(key, 0.4)
sim2.press("9", 0.4); sim2.run(0.4)
check("fogo repoe o pino", sim2.var("_cur_len") == 4)
for key in (("1",) * 7 if SG6 else ("Q", "1", "1", "1")):  # ->7 (OK)
    sim2.press(key, 0.4)
check("cursor no OK", sim2.var("_cursor") == 7)
sim2.press("9", 0.4); sim2.run(0.8)
sec3 = secret_of(sim2)
exp_b, exp_w = feedback(sec3, [1, 1, 1, 1])
check("fogo no OK confirma o palpite",
      sim2.var("_attempts") == 1
      and sim2.var("_last_black") == exp_b
      and sim2.var("_last_white") == exp_w,
      "codigo=%s preto=%d branco=%d" % (sec3, exp_b, exp_w))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
