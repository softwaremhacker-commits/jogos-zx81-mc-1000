#!/usr/bin/env python3
r"""

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(breakout-zx81, porta 0x98), fiel monocromatica RG6/HGR
256x192 (breakout-zx81-mono, porta 0x9E) e blocos SG6 64x48
elementos (breakout-zx81-sg6, porta 0x60; detectadas pelo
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
titulo, ajuda e volta, escolha de 1 parede e velocidade
rapida, inicio por teclado, saque, pausa e retomada, e a
partida completa de 1 parede com jogador automatico seguindo
a bola pela matriz (O/P) ate limpar os 35 tijolos libra/dolar
e vencer com o bonus conferido; partida de 3 paredes limpando
a 1a e abrindo a 2a (xadrez, 21 tijolos, raquete menor), T
abandona; em maquina fresca, inicio e saque por fogo,
rebatidas pelo joystick (Y/1) acertando tijolos e bola
perdida de proposito descontando das dez.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "breakout-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/breakout-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/breakout-zx81-mono-screen.ppm" if MONO else
    "/tmp/breakout-zx81-screen.ppm")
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
for name in ("_game_state", "_walls_total", "_wall_no",
             "_speed_sel", "_score", "_hi_score", "_balls",
             "_games", "_winner", "_bricks", "_bricks_left",
             "_bricks_hit", "_paddle_x", "_paddle_w",
             "_ball_x", "_ball_y", "_ball_vy", "_ball_stuck",
             "_paused", "_control_joystick_mode", "_ticks",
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


def bricks_of(sim):
    return [sim.var_idx("_bricks", i) for i in range(35)]


def hold(sim, ch):
    for line in sim.pressed:
        sim.pressed[line] = 0
    if ch:
        line, mask = KEY_POS[ch]
        sim.pressed[line] = mask


def autoplay(sim, joy, until_states, max_sec):
    """Joga de verdade pela matriz: segue a bola com a
    raquete (O/P ou Y/1 do joystick), variando o ponto
    de rebatida a cada volta para varrer a parede, e
    saca com espaco/fogo quando a bola esta presa."""
    offsets = [-6, -3, 0, 3, 6, 3, 0, -3]
    oi = 0
    prev_vy = 0
    saw_dolar = False
    preview_done = False
    t = 0.0
    while t < max_sec:
        if sim.var("_game_state") in until_states:
            break
        if 1 in bricks_of(sim):
            saw_dolar = True
        if (not preview_done and sim.var("_bricks_hit") >= 12
                and sim.var("_game_state") == 2
                and sim.var("_ball_y") > 90):
            hold(sim, None)
            sim.run(0.2)
            save_images(sim, PPM, PREVIEW)
            preview_done = True
        vy = sim.var("_ball_vy")
        if prev_vy > 0 and vy < 0 and sim.var("_ball_y") > 140:
            oi = (oi + 1) % len(offsets)
        prev_vy = vy
        if sim.var("_ball_stuck"):
            hold(sim, "9" if joy else " ")
            sim.run(0.15)
            hold(sim, None)
            sim.run(0.05)
            t += 0.20
            continue
        # preve onde a bola cruza a raquete (com reflexao
        # nas paredes) e mira nesse ponto mais o desvio
        bx = sim.var("_ball_x") + 1
        by = sim.var("_ball_y")
        vx = sim.var("_ball_vx")
        if vy > 0:
            frames = max(0, (173 - by) * 16 // vy)
            px = bx + vx * frames // 16
            span = 118 - 7
            px = 7 + (px - 7) % (2 * span)
            if px > 118:
                px = 118 - (px - 118)
            target = px + offsets[oi]
        else:
            target = bx + offsets[oi]
        center = sim.var("_paddle_x") + sim.var("_paddle_w") // 2
        if target < center - 2:
            hold(sim, "Y" if joy else "O")
        elif target > center + 2:
            hold(sim, "1" if joy else "P")
        else:
            hold(sim, None)
        sim.run(0.04)
        t += 0.04
    hold(sim, None)
    return t, saw_dolar, preview_done


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo 3 paredes velocidade normal",
      sim.var("_game_state") == 0
      and sim.var("_walls_total") == 3
      and sim.var("_speed_sel") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("1"); sim.run(0.5)
check("escolhe 1 parede", sim.var("_walls_total") == 1)
sim.press("V"); sim.run(0.5)
check("velocidade rapida", sim.var("_speed_sel") == 2)
sim.press("M"); sim.run(1.5)
check("inicio teclado parede cheia 10 bolas",
      sim.var("_game_state") == 2 and sim.var("_balls") == 10
      and sim.var("_bricks_left") == 35
      and sim.var("_score") == 0 and sim.var("_ball_stuck") == 1
      and sim.var("_control_joystick_mode") == 0
      and all(b == 2 for b in bricks_of(sim)))
sim.press(" "); sim.run(1.0)
check("saque solta a bola", sim.var("_ball_stuck") == 0)
sim.press("\n"); sim.run(0.8)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n"); sim.run(0.8)
check("ENTER retoma", sim.var("_paused") == 0)

# partida completa de 1 parede jogada pela matriz ate vencer
t, saw_dolar, preview_done = autoplay(sim, False, (3,), 300.0)
check("tijolo libra virou dolar no caminho", saw_dolar)
check("previa do jogo gerada", preview_done)
check("vitoria limpando a parede",
      sim.var("_game_state") == 3 and sim.var("_winner") == 1
      and sim.var("_bricks_left") == 0
      and sim.var("_score") == 35 * 15 + 1000
      and sim.var("_hi_score") == 35 * 15 + 1000
      and sim.var("_games") == 1,
      "t=%.0fs bolas=%d pontos=%d" % (t, sim.var("_balls"),
                                      sim.var("_score")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == 255
      and sim.m.memory[0x0124] == (35 * 15 + 1000) >> 8)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
sim.run(2.0)  # fanfarra do fim termina
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# partida de 3 paredes: limpa a 1a e abre a 2a (xadrez, 21)
sim.press("2"); sim.run(0.5)
sim.press("M"); sim.run(1.5)
t, _, _ = autoplay(sim, False, (4, 3), 300.0)
check("parede 1 de 3 limpa com bonus",
      sim.var("_game_state") == 4 and sim.var("_wall_no") == 1
      and sim.var("_score") == 35 * 15 + 1000,
      "t=%.0fs bolas=%d" % (t, sim.var("_balls")))
sim.run(2.0)  # fanfarra da parede limpa termina
sim.press("M"); sim.run(1.5)
check("parede 2 xadrez raquete menor",
      sim.var("_game_state") == 2 and sim.var("_wall_no") == 2
      and sim.var("_bricks_left") == 21
      and sim.var("_paddle_w") == 20
      and sim.var("_ball_stuck") == 1,
      "tijolos=%d" % sim.var("_bricks_left"))
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca e saca, Y/1 movem, bola cai sem raquete
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(1.5)
check("inicio por fogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_ball_stuck") == 1)
sim.press("9"); sim.run(0.8)
check("fogo saca", sim.var("_ball_stuck") == 0)
t, saw_dolar, _ = autoplay(sim, True, (3, 4), 25.0)
check("joystick rebate e acerta tijolos",
      sim.var("_bricks_hit") > 0 and sim.var("_score") > 0,
      "acertos=%d pontos=%d" % (sim.var("_bricks_hit"),
                                sim.var("_score")))
# foge da bola ate perde-la
t = 0.0
while sim.var("_balls") == 10 and t < 60.0:
    if sim.var("_ball_stuck"):
        hold(sim, "9"); sim.run(0.15); hold(sim, None)
        sim.run(0.05); t += 0.20
        continue
    hold(sim, "Y" if sim.var("_ball_x") > 64 else "1")
    sim.run(0.05)
    t += 0.05
hold(sim, None)
sim.run(0.5)
check("bola perdida desconta e reposiciona",
      sim.var("_balls") == 9 and sim.var("_ball_stuck") == 1
      and sim.var("_game_state") == 2,
      "t=%.0fs" % t)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
