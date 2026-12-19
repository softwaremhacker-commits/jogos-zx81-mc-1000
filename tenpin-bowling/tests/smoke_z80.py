#!/usr/bin/env python3
"""Smoke test do binario do TENPIN BOWLING num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(tenpin-bowling, porta 0x98), fiel monocromatica RG6/HGR
256x192 (tenpin-bowling-mono, porta 0x9E) e blocos SG6 64x48
elementos (tenpin-bowling-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, partida de 1 jogador com
entrega mirada e forca travada no medidor, canaleta
mirando para fora da pista, partida completa de 10 frames
ate o fim com total conferido por motor de pontuacao em
Python a partir das bolas registradas; posicao montada no
decimo frame de 2 jogadores (terceira bola apos dois
strikes, vez passando e fim com totais conferidos); em
maquina fresca, inicio por fogo (joystick) com mira e
entrega pelo fogo.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tenpin-bowling"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tenpin-bowling-sg6-screen.ppm" if SG6 else
    "/tmp/tenpin-bowling-mono-screen.ppm" if MONO else
    "/tmp/tenpin-bowling-screen.ppm")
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
for name in ("_game_state", "_mode", "_cur_player",
             "_frame_no", "_ball_no", "_pins_mask", "_rolls",
             "_roll_count", "_total_score", "_ball_pins",
             "_last_knocked", "_games", "_winner", "_aim_x",
             "_strength", "_control_joystick_mode", "_ticks",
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

    def rolls(self, player):
        base = symbols["_rolls"] + player * 21
        return [self.m.memory[base + i]
                for i in range(self.var_idx("_roll_count", player))]

    def poke_roll(self, player, idx, value):
        self.m.memory[symbols["_rolls"] + player * 21 + idx] = value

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


def score_py(rolls):
    """Motor de pontuacao em Python (tenpin) p/ conferir."""
    total, idx = 0, 0
    for _ in range(9):
        if rolls[idx] == 10:
            total += 10 + rolls[idx + 1] + rolls[idx + 2]
            idx += 1
        elif rolls[idx] + rolls[idx + 1] == 10:
            total += 10 + rolls[idx + 2]
            idx += 2
        else:
            total += rolls[idx] + rolls[idx + 1]
            idx += 2
    return total + sum(rolls[idx:idx + 3])


def wait_state(sim, states, cap=60):
    waited = 0.0
    while sim.var("_game_state") not in states and waited < cap:
        sim.run(0.25)
        waited += 0.25
    return sim.var("_game_state") in states


def bowl(sim, want_strength=(7, 9)):
    """Entrega completa pelo teclado: trava mira, espera o
    medidor na faixa de forca e solta; espera a proxima
    mira ou o fim. Devolve os pinos da bola registrada."""
    player = sim.var("_cur_player")
    before = sim.var_idx("_roll_count", player)
    assert wait_state(sim, (2,)), "sem mira"
    sim.run(1.2)                # cena da mira termina
    for _ in range(4):
        sim.press("M", 0.4)
        if wait_state(sim, (3,), 3):
            break
    assert sim.var("_game_state") == 3, "sem medidor de forca"
    for _ in range(200):
        if want_strength[0] <= sim.var("_strength") <= want_strength[1]:
            break
        sim.run(0.05)
    for _ in range(4):
        sim.press("M", 0.4)
        if sim.var("_game_state") != 3:
            break
    ok = wait_state(sim, (2, 7), 60)
    assert ok, "bola nao resolveu"
    rolls = sim.rolls(player)
    assert len(rolls) == before + 1, "bola nao registrada"
    return rolls[-1]


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo 1 jogador", sim.var("_game_state") == 0
      and sim.var("_mode") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(2.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
check("partida comeca na mira", sim.var("_game_state") == 2
      and sim.var("_frame_no") == 0 and sim.var("_ball_no") == 0
      and sim.var("_pins_mask") == 0x3FF
      and sim.var("_aim_x") == 64
      and sim.var("_control_joystick_mode") == 0)

# mira no bolso direito e entrega forte
sim.press("P", 0.8); sim.press("P", 0.8)
check("mira move com P", sim.var("_aim_x") == 68)
knocked = bowl(sim)
standing = bin(sim.var("_pins_mask")).count("1")
check("primeira bola registrada e pinos coerentes",
      knocked == sim.var("_last_knocked")
      and 0 <= knocked <= 10
      and (standing == 10 - knocked
           or (knocked == 10 and standing == 10)),
      "pinos=%d de pe=%d frame=%d bola=%d"
      % (knocked, standing, sim.var("_frame_no"),
         sim.var("_ball_no")))
sim.run(4.0)                    # cena termina (SG6 e lenta)
save_images(sim, PPM, PREVIEW)

# canaleta: mira bem para fora da pista
for _ in range(16):
    sim.press("O", 0.5)
check("mira na canaleta", sim.var("_aim_x") == 34)
knocked = bowl(sim, want_strength=(1, 3))
check("canaleta vale zero", knocked == 0,
      "frame=%d bola=%d" % (sim.var("_frame_no"),
                            sim.var("_ball_no")))

# partida completa de 1 jogador ate o fim
balls = 2
while sim.var("_game_state") != 7 and balls < 30:
    bowl(sim)
    balls += 1
rolls = sim.rolls(0)
check("partida completa de 10 frames",
      sim.var("_game_state") == 7 and sim.var("_games") == 1
      and sim.var("_winner") == 0
      and 12 <= len(rolls) <= 21,
      "bolas=%d rolls=%s" % (len(rolls), rolls))
check("total confere com o motor Python",
      sim.var_idx("_total_score", 0) == score_py(rolls),
      "total=%d python=%d" % (sim.var_idx("_total_score", 0),
                              score_py(rolls)))
check("total espelhado no modo de jogo",
      sim.m.memory[0x0123] == (sim.var_idx("_total_score", 0) & 0xFF))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
sim.run(2.0)
sim.press("M"); sim.run(2.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# decimo frame de 2 jogadores, posicao montada: os dois na
# terceira bola apos strike+strike, pinos repostos
sim.press("2"); sim.run(0.5)
sim.press("M"); sim.run(2.0)
check("modo 2 jogadores comeca", sim.var("_mode") == 2
      and sim.var("_game_state") == 2
      and sim.var("_cur_player") == 0)
for player in (0, 1):
    for i in range(18):
        sim.poke_roll(player, i, 0)
    sim.poke_roll(player, 18, 10)
    sim.poke_roll(player, 19, 10)
# roll_count e vetor de int: escreve os dois
addr = symbols["_roll_count"]
for player in (0, 1):
    sim.m.memory[addr + player * 2] = 20
    sim.m.memory[addr + player * 2 + 1] = 0
sim.poke("_frame_no", 9)
sim.poke("_ball_no", 2)
sim.poke("_cur_player", 0)
sim.poke("_pins_mask", 0x3FF)
addr = symbols["_ball_pins"]
for i, v in enumerate((10, 10, 0)):
    sim.m.memory[addr + i * 2] = v
    sim.m.memory[addr + i * 2 + 1] = 0
sim.poke("_game_state", 2)
third0 = bowl(sim)
check("terceira bola do J1 e vez passa ao J2 no frame 10",
      sim.var("_cur_player") == 1 and sim.var("_frame_no") == 9
      and sim.var("_ball_no") == 0
      and sim.var("_pins_mask") == 0x3FF
      and len(sim.rolls(0)) == 21,
      "terceira=%d" % third0)
# J2 tambem na terceira bola
sim.poke("_ball_no", 2)
sim.poke("_pins_mask", 0x3FF)
for i, v in enumerate((10, 10, 0)):
    sim.m.memory[addr + i * 2] = v
    sim.m.memory[addr + i * 2 + 1] = 0
third1 = bowl(sim)
rolls0, rolls1 = sim.rolls(0), sim.rolls(1)
expect_winner = (0 if score_py(rolls0) > score_py(rolls1)
                 else 1 if score_py(rolls1) > score_py(rolls0)
                 else 2)
check("fim dos 2 jogadores com totais conferidos",
      sim.var("_game_state") == 7
      and sim.var_idx("_total_score", 0) == score_py(rolls0)
      and sim.var_idx("_total_score", 1) == score_py(rolls1)
      and sim.var("_winner") == expect_winner,
      "J1=%d J2=%d vencedor=%d"
      % (score_py(rolls0), score_py(rolls1), sim.var("_winner")))

# joystick: fogo comeca, direita mira, fogo trava e solta
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(2.0)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_aim_x") == 64)
sim.press("1", 0.4)             # joystick direita
aim_after = sim.var("_aim_x")
check("joystick mira p/ direita", aim_after > 64,
      "aim=%d" % aim_after)
sim.press("9", 0.4)            # fogo trava a mira
check("fogo trava a mira", wait_state(sim, (3,), 10))
for _ in range(200):
    if 7 <= sim.var("_strength") <= 9:
        break
    sim.run(0.05)
sim.press("9", 0.4)            # fogo solta a bola
check("fogo solta e a bola resolve",
      wait_state(sim, (2, 7), 60)
      and len(sim.rolls(0)) == 1,
      "rolls=%s" % sim.rolls(0))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
