#!/usr/bin/env python3
r"""
Smoke test do Pinball (ZX81) para CCE MC-1000, sequencia 17.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(pinball-zx81, porta 0x98), fiel monocromatica RG6/HGR 256x192
(pinball-zx81-mono, porta 0x9E) e blocos SG6 64x48 elementos
(pinball-zx81-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847 (D7:D6 cor, pares de
elementos, apagado = preto), pois o EMU1000 nao renderiza SG6.
Variaveis lidas pelos enderecos do .map. A simulacao do AY impoe
a direcao do registrador 7 (comeca errado de proposito): sem
reescrever o reg7 a cada varredura, nenhuma tecla aparece.
Matriz completa: linha r pelo latch ~(1<<r), colunas @ABCDEFG /
HIJKLMNO / PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) /
01234567 / 89:;,-./

Roteiro jogado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, ciclo de velocidade, inicio por teclado,
lancamento pela pista da direita entrando na mesa, pausa e
retomada, flippers automaticos O/P rebatendo a bola e somando
pontos; posicoes montadas na memoria para bumper (10 pontos e
medidor A-Z), letra TIMEX, TIMEX completo (500 e bumpers
acesos valendo 20), pista interna de bonus (25), pista externa
perdendo a bola e dreno central com a ultima bola encerrando a
partida com placar espelhado; em maquina fresca, inicio e
lancamento por fogo e flippers pelo joystick (Y/1).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pinball-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pinball-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/pinball-zx81-mono-screen.ppm" if MONO else
    "/tmp/pinball-zx81-screen.ppm")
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
for name in ("_game_state", "_speed_sel", "_score", "_hi_score",
             "_balls", "_games", "_ball_x", "_ball_y", "_ball_vx",
             "_ball_vy", "_ball_stuck", "_ball_x16", "_ball_y16",
             "_paused", "_flip_l", "_flip_r", "_flipper_hits",
             "_timex_lit", "_bumpers_lit", "_bumper_hits",
             "_lane_bonus", "_drains", "_gauge_letter",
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


def place_ball(sim, cx, cy, vx, vy):
    """Monta uma posicao de teste na memoria (centro da bola)."""
    hold(sim, None)
    sim.poke("_ball_x", cx - 1)
    sim.poke("_ball_y", cy - 1)
    sim.poke("_ball_x16", (cx - 1) * 16)
    sim.poke("_ball_y16", (cy - 1) * 16)
    sim.poke("_ball_vx", vx)
    sim.poke("_ball_vy", vy)
    sim.poke("_ball_stuck", 0)
    sim.poke("_paused", 0)


def autoplay(sim, joy, max_sec):
    """Joga de verdade pela matriz: lanca com espaco/fogo e
    aciona o flipper do lado da bola (O/P ou Y/1) quando ela
    desce para a zona dos flippers."""
    t = 0.0
    preview_done = False
    while t < max_sec:
        if sim.var("_game_state") != 2:
            break
        if (not preview_done and sim.var("_score") > 0
                and 76 < sim.var("_ball_y") < 124
                and not sim.var("_ball_stuck")):
            hold(sim, None)
            sim.run(0.05)
            save_images(sim, PPM, PREVIEW)
            preview_done = True
        if sim.var("_ball_stuck"):
            hold(sim, "9" if joy else " ")
            sim.run(0.15)
            hold(sim, None)
            sim.run(0.05)
            t += 0.20
            continue
        cx = sim.var("_ball_x") + 1
        cy = sim.var("_ball_y") + 1
        if cy > 150 and sim.var("_ball_vy") > 0 and cx < 60:
            hold(sim, "Y" if joy else "O")
        elif cy > 150 and sim.var("_ball_vy") > 0 and cx >= 60:
            hold(sim, "1" if joy else "P")
        else:
            hold(sim, None)
        sim.run(0.04)
        t += 0.04
    hold(sim, None)
    return t, preview_done


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo 5 bolas velocidade normal",
      sim.var("_game_state") == 0
      and sim.var("_balls") == 5
      and sim.var("_speed_sel") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("V"); sim.run(0.5)
check("velocidade rapida", sim.var("_speed_sel") == 2)
sim.press("V"); sim.run(0.5)
sim.press("V"); sim.run(0.5)
check("velocidade volta a normal", sim.var("_speed_sel") == 1)
sim.press("M"); sim.run(1.5)
check("inicio teclado 5 bolas na pista de lancamento",
      sim.var("_game_state") == 2 and sim.var("_balls") == 5
      and sim.var("_score") == 0 and sim.var("_ball_stuck") == 1
      and sim.var("_ball_x") > 108
      and sim.var("_timex_lit") == 0
      and sim.var("_control_joystick_mode") == 0)
hold(sim, " "); sim.run(0.15); hold(sim, None); sim.run(0.05)
check("espaco lanca a bola", sim.var("_ball_stuck") == 0)
t = 0.0
entered = False
while t < 20.0 and not entered:
    if sim.var("_ball_stuck"):
        hold(sim, " "); sim.run(0.15)
        hold(sim, None); sim.run(0.05)
        t += 0.2
        continue
    sim.run(0.05)
    t += 0.05
    if sim.var("_ball_x") < 100 and sim.var("_ball_y") < 80:
        entered = True
check("lancamento entra na mesa pelo topo", entered,
      "t=%.1fs x=%d y=%d" % (t, sim.var("_ball_x"),
                             sim.var("_ball_y")))
if sim.var("_ball_stuck"):
    hold(sim, " "); sim.run(0.15)
    hold(sim, None); sim.run(0.3)
sim.press("\n"); sim.run(0.8)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n"); sim.run(0.8)
check("ENTER retoma", sim.var("_paused") == 0)

# jogo de verdade com flippers automaticos O/P
t, preview_done = autoplay(sim, False, 90.0)
check("previa do jogo gerada", preview_done)
check("flippers rebatem e a mesa soma pontos",
      sim.var("_flipper_hits") > 0 and sim.var("_score") > 0,
      "t=%.0fs rebatidas=%d pontos=%d bolas=%d"
      % (t, sim.var("_flipper_hits"), sim.var("_score"),
         sim.var("_balls")))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# posicoes montadas: bumper, medidor A-Z, TIMEX, pistas, dreno
sim.poke("_balls", 5)
sim.poke("_score", 1200)
place_ball(sim, 60, 36, 0, 40)      # cai no bumper central
sim.run(0.8)
check("bumper soma 10 e medidor A-Z sobe",
      sim.var("_bumper_hits") >= 1
      and sim.var("_score") >= 1210
      and sim.var("_gauge_letter") >= 12,
      "pontos=%d letra=%d" % (sim.var("_score"),
                              sim.var("_gauge_letter")))
sim.poke("_timex_lit", 0)
sim.poke("_bumpers_lit", 0)
place_ball(sim, 24, 42, 0, -64)     # sobe na letra T
sim.run(2.0)
check("letra T acende e soma 50",
      sim.var("_timex_lit") & 1
      and sim.var("_score") >= 1260,
      "mascara=%d pontos=%d" % (sim.var("_timex_lit"),
                                sim.var("_score")))
sim.poke("_timex_lit", 30)          # falta so o T
before = sim.var("_score")
place_ball(sim, 24, 42, 0, -64)
sim.run(2.5)  # espera o cooldown da letra passar
check("TIMEX completo soma 500 e acende bumpers",
      sim.var("_timex_lit") == 31
      and sim.var("_bumpers_lit") == 1
      and sim.var("_score") >= before + 550,
      "pontos=%d" % sim.var("_score"))
before = sim.var("_score")
hits_before = sim.var("_bumper_hits")
place_ball(sim, 60, 36, 0, 40)
sim.run(0.8)
check("bumper aceso vale 20",
      sim.var("_bumper_hits") > hits_before
      and sim.var("_score") >= before + 20,
      "pontos=%d" % sim.var("_score"))
sim.poke("_balls", 5)
place_ball(sim, 60, 90, 0, 0)       # rearma a pista de bonus
sim.run(0.5)
before = sim.var("_score")
lane_before = sim.var("_lane_bonus")
place_ball(sim, 28, 100, 0, 48)     # desce pela pista interna
sim.run(1.5)
check("pista interna da bonus de 25",
      sim.var("_lane_bonus") > lane_before
      and sim.var("_score") >= before + 25,
      "pontos=%d" % sim.var("_score"))
balls_before = sim.var("_balls")
drains_before = sim.var("_drains")
place_ball(sim, 15, 150, 0, 64)     # pista externa esquerda
sim.run(1.5)
check("pista externa perde a bola e reposiciona",
      sim.var("_balls") == balls_before - 1
      and sim.var("_drains") == drains_before + 1
      and sim.var("_ball_stuck") == 1
      and sim.var("_timex_lit") == 0
      and sim.var("_game_state") == 2,
      "bolas=%d" % sim.var("_balls"))
sim.poke("_balls", 1)
place_ball(sim, 60, 178, 0, 80)     # dreno central, ultima bola
sim.run(2.0)
check("ultima bola encerra a partida",
      sim.var("_game_state") == 3 and sim.var("_balls") == 0
      and sim.var("_games") == 1
      and sim.var("_hi_score") >= sim.var("_score"),
      "pontos=%d recorde=%d" % (sim.var("_score"),
                                sim.var("_hi_score")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == min(sim.var("_score"), 255)
      and sim.m.memory[0x0124] == sim.var("_score") >> 8)
sim.run(2.0)  # som do fim termina
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.5)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca e lanca, Y/1 sao os flippers
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(1.5)
check("inicio por fogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_ball_stuck") == 1
      and sim.var("_balls") == 5)
sim.press("9"); sim.run(0.8)
check("fogo lanca", sim.var("_ball_stuck") == 0)
t, _ = autoplay(sim, True, 90.0)
check("joystick rebate com os flippers e soma",
      sim.var("_flipper_hits") > 0 and sim.var("_score") > 0,
      "t=%.0fs rebatidas=%d pontos=%d bolas=%d"
      % (t, sim.var("_flipper_hits"), sim.var("_score"),
         sim.var("_balls")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
