#!/usr/bin/env python3
r"""

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(bar-billiards-zx81, porta 0x98), fiel monocromatica RG6/HGR
256x192 (bar-billiards-zx81-mono, porta 0x9E) e blocos SG6 64x48
elementos (bar-billiards-zx81-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\]^_ ([ = ENTER, \ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro jogado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, 8 tacadas, partida de 1 jogador com
tacada de abertura encaçapando a vermelha no 50 (100 pontos,
serie continua), troca para a vermelha do deposito e volta,
tacada de contato sem ponto guardando a serie, pino preto
zerando o total, falta sem contato e o resto das tacadas ate
o fim com vencedor e recorde; partida de 2 jogadores com a
vez passando apos tacada sem ponto e abandono com T; em
maquina fresca, joystick (fogo comeca, Y/1 miram, fogo taca
e derruba o pino preto).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bar-billiards-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bar-billiards-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/bar-billiards-zx81-mono-screen.ppm" if MONO else
    "/tmp/bar-billiards-zx81-screen.ppm")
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
for name in ("_game_state", "_players", "_strikes_total",
             "_score", "_strikes_left", "_current_player",
             "_break_score", "_shot_points", "_last_points",
             "_foul_code", "_phase", "_aim_angle", "_power",
             "_cue_x", "_cue_idx", "_cue_red",
             "_contact_made", "_balls_on", "_potted_total",
             "_hi_score", "_games", "_winner", "_paused", "_bx", "_by",
             "_bactive", "_bred",
             "_control_joystick_mode", "_ticks",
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

    def press(self, ch, sec=0.60):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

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


def hold(sim, ch):
    for line in sim.pressed:
        sim.pressed[line] = 0
    if ch:
        line, mask = KEY_POS[ch]
        sim.pressed[line] = mask


def tap_until(sim, ch, cond, tries=8):
    """Toca a tecla ate a condicao valer (o redesenho da
    mesa pode engolir um toque curto)."""
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.25)
        sim.run(0.4)
    return cond()


def set_cue_x(sim, target):
    taps = 0
    while sim.var("_cue_x") != target and taps < 60:
        sim.press("X" if sim.var("_cue_x") < target else "Z",
                  0.25)
        sim.run(0.4)
        taps += 1


def set_power(sim, target):
    taps = 0
    while sim.var("_power") != target and taps < 40:
        sim.press("Q" if sim.var("_power") < target else "A",
                  0.25)
        sim.run(0.4)
        taps += 1


def set_angle(sim, target, joy=False):
    t = 0.0
    while sim.var("_aim_angle") != target and t < 25.0:
        if sim.var("_aim_angle") < target:
            hold(sim, "1" if joy else "P")
        else:
            hold(sim, "Y" if joy else "O")
        sim.run(0.08)
        t += 0.08
    hold(sim, None)
    sim.run(0.3)


def wait_phase(sim, phases, max_sec=30.0):
    t = 0.0
    while sim.var("_phase") not in phases and t < max_sec:
        if sim.var("_game_state") != 2:
            break
        sim.run(0.25)
        t += 0.25
    return t


def shoot(sim, cuex, angle, power, joy=False):
    """Mira pelas teclas e taca; espera a resolucao."""
    set_cue_x(sim, cuex)
    set_power(sim, power)
    set_angle(sim, angle, joy)
    print("  mira: bola=%d angulo=%d forca=%d" %
          (sim.var("_cue_x"), sim.var("_aim_angle"),
           sim.var("_power")))
    for _ in range(6):
        if sim.var("_phase") == 1:
            break
        sim.press("9" if joy else "M", 0.35)
        sim.run(0.4)
    t = wait_phase(sim, (2, 0))
    return t


def next_aim(sim):
    wait_phase(sim, (0,))


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo 1 jogador 12 tacadas",
      sim.var("_game_state") == 0
      and sim.var("_players") == 1
      and sim.var("_strikes_total") == 12
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.4); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
tap_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
# 12 -> 16 -> 8 tacadas
tap_until(sim, "V", lambda: sim.var("_strikes_total") == 16)
tap_until(sim, "V", lambda: sim.var("_strikes_total") == 8)
check("escolhe 8 tacadas", sim.var("_strikes_total") == 8)
tap_until(sim, "M", lambda: sim.var("_game_state") == 2)
sim.run(1.0)
check("inicio teclado vermelha no ponto",
      sim.var("_game_state") == 2 and sim.var("_phase") == 0
      and sim.var("_balls_on") == 2
      and sim.var_idx("_bx", 0) == 64
      and sim.var_idx("_by", 0) == 150
      and sim.var_idx("_bred", 0) == 1
      and sim.var("_control_joystick_mode") == 0
      and sim.var_idx("_strikes_left", 0) == 8)

# abertura: bola em 67, forca 6, mira reta encaçapa a
# vermelha no buraco de 50 (dobrado: 100)
set_cue_x(sim, 67)
set_power(sim, 6)
save_images(sim, PPM, PREVIEW)
t = shoot(sim, 67, 0, 6)
check("abertura encaçapa vermelha no 50",
      sim.var("_shot_points") == 100
      and sim.var("_foul_code") == 0
      and sim.var("_contact_made") == 1
      and sim.var("_potted_total") == 1
      and sim.var("_break_score") == 100,
      "t=%.0fs pontos=%d falta=%d" % (t, sim.var("_shot_points"),
                                      sim.var("_foul_code")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0124] == 0)
next_aim(sim)
check("serie continua com o mesmo jogador",
      sim.var("_phase") == 0
      and sim.var("_current_player") == 0
      and sim.var_idx("_strikes_left", 0) == 7)
# vermelha no deposito: R troca a bola da tacada
tap_until(sim, "R", lambda: sim.var("_cue_red") == 1)
check("R escolhe a vermelha do deposito",
      sim.var("_cue_red") == 1
      and sim.var_idx("_bred", sim.var("_cue_idx")) == 1)
tap_until(sim, "R", lambda: sim.var("_cue_red") == 0)
check("R volta para a branca", sim.var("_cue_red") == 0)

# contato suave sem ponto guarda a serie no total
t = shoot(sim, 76, 20, 2)
check("contato sem ponto guarda a serie",
      sim.var("_shot_points") == 0
      and sim.var("_foul_code") == 0
      and sim.var("_contact_made") == 1
      and sim.var_idx("_score", 0) == 100
      and sim.var("_break_score") == 0,
      "t=%.0fs falta=%d" % (t, sim.var("_foul_code")))
next_aim(sim)

# tacada reta no pino preto zera o total
t = shoot(sim, 64, 0, 5)
check("pino preto zera o total",
      sim.var("_foul_code") == 3
      and sim.var_idx("_score", 0) == 0
      and sim.var("_break_score") == 0,
      "t=%.0fs falta=%d" % (t, sim.var("_foul_code")))
next_aim(sim)

# tacada fraca para o canto sem contato e falta
t = shoot(sim, 52, -24, 1)
check("falta sem contato",
      sim.var("_foul_code") == 1
      and sim.var("_contact_made") == 0,
      "t=%.0fs falta=%d" % (t, sim.var("_foul_code")))
next_aim(sim)

# resto das tacadas ate o fim da partida
shots = 0
while sim.var("_game_state") == 2 and shots < 8:
    if sim.var("_phase") == 0:
        shoot(sim, 52 if shots % 2 == 0 else 76,
              -24 if shots % 2 == 0 else 24, 1)
        shots += 1
    next_aim(sim)
    sim.run(0.5)
check("partida completa termina",
      sim.var("_game_state") == 3
      and sim.var("_winner") == 0
      and sim.var("_games") == 1
      and sim.var_idx("_strikes_left", 0) == 0,
      "tacadas finais=%d placar=%d" % (shots,
                                       sim.var_idx("_score", 0)))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
sim.run(2.0)  # fanfarra do fim termina
tap_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# 2 jogadores: tacada sem ponto passa a vez
tap_until(sim, "2", lambda: sim.var("_players") == 2)
tap_until(sim, "M", lambda: sim.var("_game_state") == 2)
sim.run(1.0)
t = shoot(sim, 67, 0, 4)
check("2 jogadores sem ponto na abertura",
      sim.var("_shot_points") == 0
      and sim.var("_foul_code") == 0
      and sim.var("_contact_made") == 1,
      "t=%.0fs falta=%d" % (t, sim.var("_foul_code")))
next_aim(sim)
check("vez passa para o jogador 2",
      sim.var("_current_player") == 1
      and sim.var_idx("_strikes_left", 0) == 7
      and sim.var_idx("_strikes_left", 1) == 8)
# pausa durante a rolagem e abandono
for _ in range(6):
    if sim.var("_phase") == 1:
        break
    sim.press("M", 0.35)
    sim.run(0.4)
tap_until(sim, "\n", lambda: sim.var("_paused") == 1)
check("ENTER pausa a rolagem", sim.var("_paused") == 1)
tap_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
wait_phase(sim, (2, 0))
next_aim(sim)
tap_until(sim, "T", lambda: sim.var("_game_state") == 0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca, Y/1 miram, fogo taca no pino preto
sim = Sim()
sim.run(3.0)
tap_until(sim, "9", lambda: sim.var("_game_state") == 2)
sim.run(1.0)
check("inicio por fogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_phase") == 0)
set_angle(sim, -6, joy=True)
check("joystick esquerda mira", sim.var("_aim_angle") == -6)
set_angle(sim, 0, joy=True)
check("joystick direita volta a mira",
      sim.var("_aim_angle") == 0)
t = shoot(sim, 64, 0, 5, joy=True)
check("fogo taca e derruba o pino preto",
      sim.var("_contact_made") == 1
      and sim.var("_foul_code") == 3,
      "t=%.0fs falta=%d" % (t, sim.var("_foul_code")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
