#!/usr/bin/env python3
"""Smoke test do binario do BINGO num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (bingo, porta 0x98), fiel monocromatica RG6/HGR
256x192 (bingo-mono, porta 0x9E) e blocos SG6 64x48
(bingo-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado,
cartelas validas, B sem pendencia, pausa, partida
completa sorteando com M e marcando com B (com um numero
perdido de proposito), premios e creditos conferidos,
segunda partida, abandono com 0 e, em maquina fresca,
fogo do joystick sorteando e cima marcando.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bingo"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bingo-sg6-screen.ppm" if SG6 else
    "/tmp/bingo-mono-screen.ppm" if MONO else
    "/tmp/bingo-screen.ppm")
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
             "_round_no", "_wins", "_losses",
             "_balls_drawn", "_last_ball", "_pending_mark",
             "_missed_count", "_player_marked",
             "_full_winner", "_cards", "_marked_cells",
             "_marked_counts", "_line_counts",
             "_prize_winner", "_paused", "_message_code",
             "_control_joystick_mode",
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


def card_nums(sim, card):
    return [sim.var_idx("_cards", card * 27 + i) for i in range(27)]


def card_valid(sim, card):
    nums = card_nums(sim, card)
    if sum(1 for n in nums if n) != 15:
        return False
    if len(set(n for n in nums if n)) != 15:
        return False
    for r in range(3):
        if sum(1 for c in range(9) if nums[r * 9 + c]) != 5:
            return False
    for c in range(9):
        col = [nums[r * 9 + c] for r in range(3) if nums[r * 9 + c]]
        if not 1 <= len(col) <= 3:
            return False
        lo = 1 if c == 0 else c * 10
        hi = 9 if c == 0 else 90 if c == 8 else c * 10 + 9
        if any(n < lo or n > hi for n in col):
            return False
        if col != sorted(col):
            return False
    return True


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
sim.press("M"); sim.run(1.5)
check("inicio teclado partida 1",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 1
      and sim.var("_score") == 90 and sim.var("_balls_drawn") == 0
      and sim.var("_control_joystick_mode") == 0,
      "cred=%d" % sim.var("_score"))
check("4 cartelas validas 3x9/15 por dezena",
      all(card_valid(sim, c) for c in range(4)),
      str([n for n in card_nums(sim, 0) if n]))
# marcar sem bola pendente e recusado
sim.press("B", 0.5); sim.run(0.8)
check("B sem pendencia recusado",
      sim.var("_message_code") == 9
      and sim.var("_player_marked") == 0)
# pausa congela o sorteio
sim.press("\n", 0.5); sim.run(0.8)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("M", 0.5); sim.run(0.8)
check("pausa ignora sorteio", sim.var("_balls_drawn") == 0)
sim.press("\n", 0.5); sim.run(0.8)
check("ENTER retoma", sim.var("_paused") == 0)

# partida completa: sorteia e marca; uma vez, de proposito,
# sorteia sem marcar para perder o numero
drawn = []
missed_tested = False
preview_saved = False
guard = 0
while sim.var("_game_state") == 2 and guard < 320:
    guard += 1
    before_balls = sim.var("_balls_drawn")
    sim.press("M", 0.22); sim.run(0.6)
    if sim.var("_game_state") != 2:
        if sim.var("_balls_drawn") > before_balls:
            drawn.append(sim.var("_last_ball"))
        break
    if sim.var("_balls_drawn") == before_balls:
        continue                # tecla perdida no redesenho
    ball = sim.var("_last_ball")
    drawn.append(ball)
    if sim.var("_pending_mark"):
        if not missed_tested and sim.var("_balls_drawn") > 6:
            missed_tested = True
            continue            # nao marca: perde no proximo
        before = sim.var("_player_marked")
        sim.press("B", 0.22); sim.run(0.6)
        if sim.var("_game_state") == 2 \
                and sim.var("_player_marked") == before:
            sim.press("B", 0.22); sim.run(0.6)
        if sim.var("_game_state") == 2:
            assert sim.var("_player_marked") == before + 1, \
                ("marcacao nao contou state=%d pending=%d "
                 "marked=%d msg=%d ball=%d balls=%d"
                 % (sim.var("_game_state"),
                    sim.var("_pending_mark"),
                    sim.var("_player_marked"),
                    sim.var("_message_code"),
                    sim.var("_last_ball"),
                    sim.var("_balls_drawn")))
    if not preview_saved and sim.var("_balls_drawn") >= 14:
        sim.run(2.5)            # espera o redesenho terminar
        save_images(sim, PPM, PREVIEW)
        preview_saved = True
sim.run(3.0)
if not preview_saved:
    save_images(sim, PPM, PREVIEW)
check("bolas sem reposicao 1..90",
      len(drawn) == len(set(drawn))
      and all(1 <= b <= 90 for b in drawn)
      and sim.var("_balls_drawn") >= len(drawn),
      "sorteadas=%d" % sim.var("_balls_drawn"))
check("numero nao marcado foi perdido",
      missed_tested and sim.var("_missed_count") >= 1,
      "perdidos=%d" % sim.var("_missed_count"))
check("partida completa encerra com vencedor",
      sim.var("_game_state") == 3
      and sim.var("_full_winner") in (0, 1)
      and sim.var("_wins") + sim.var("_losses") == 1,
      "vencedor=%d bolas=%d" % (sim.var("_full_winner"),
                                sim.var("_balls_drawn")))
check("cartela cheia do vencedor",
      (sim.var_idx("_line_counts", 0) == 3
       if sim.var("_full_winner") == 0 else
       max(sim.var_idx("_line_counts", c) for c in (1, 2, 3)) == 3),
      "linhas=%s" % [sim.var_idx("_line_counts", c)
                     for c in range(4)])
prizes = [30, 60, 150]
expected = 90 + sum(prizes[i] for i in range(3)
                    if sim.var_idx("_prize_winner", i) in (0, 2))
check("creditos = 90 + premios do jogador",
      sim.var("_score") == expected,
      "cred=%d esperado=%d premios=%s"
      % (sim.var("_score"), expected,
         [sim.var_idx("_prize_winner", i) for i in range(3)]))
check("premio de cartela cheia pago",
      sim.var_idx("_prize_winner", 2) >= 0)
check("recorde acompanha creditos",
      sim.var("_hi_score") >= sim.var("_score"))
# proxima partida cobra 10 e zera as bolas
cred = sim.var("_score")
sim.press("M"); sim.run(1.5)
if sim.var("_game_state") == 3:
    sim.press("M"); sim.run(1.5)
check("segunda partida comeca",
      sim.var("_game_state") == 2 and sim.var("_round_no") == 2
      and sim.var("_balls_drawn") == 0
      and sim.var("_score") == (100 if cred < 10 else cred) - 10,
      "cred %d->%d" % (cred, sim.var("_score")))
check("cartelas novas validas",
      all(card_valid(sim, c) for c in range(4)))
sim.press("0"); sim.run(1.0)
check("0 abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo sorteia, cima marca
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.5)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_score") == 90)
guard = 0
while not sim2.var("_pending_mark") and guard < 40:
    guard += 1
    sim2.press("9", 0.22); sim2.run(0.6)
check("fogo sorteia ate cair numero seu",
      sim2.var("_balls_drawn") >= 1 and sim2.var("_pending_mark") == 1,
      "bolas=%d bola=%d" % (sim2.var("_balls_drawn"),
                            sim2.var("_last_ball")))
before = sim2.var("_player_marked")
sim2.run(1.0)
sim2.press("I", 0.5); sim2.run(1.0)
check("joystick para cima marca",
      sim2.var("_player_marked") == before + 1
      and sim2.var("_pending_mark") == 0,
      "marked %d->%d pending=%d msg=%d state=%d"
      % (before, sim2.var("_player_marked"),
         sim2.var("_pending_mark"), sim2.var("_message_code"),
         sim2.var("_game_state")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
