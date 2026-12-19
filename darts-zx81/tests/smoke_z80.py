#!/usr/bin/env python3
"""Smoke test do binario do DARTS num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(darts-zx81, porta 0x98), fiel monocromatica RG6/HGR
256x192 (darts-zx81-mono, porta 0x9E) e blocos SG6 64x48
elementos (darts-zx81-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece.

Roteiro, mesmo nas tres versoes: titulo, ajuda e volta,
inicio V (301/501/701) e nivel D, partida solo completa de
501 digitada de verdade (mira movida pelas teclas e depois
posicionada na memoria compensando o balanco da mao lido
da memoria: 180 + 180 + T20/T19/D12 fechando em duplo),
bust montado em 2 jogadores (40, T20 estoura e a visita
volta), fechamento D16 do jogador 2, visita automatica do
computador no modo 3, abandono com T e, em maquina fresca,
inicio/mira/lancamento por fogo do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "darts-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/darts-sg6-screen.ppm" if SG6 else
    "/tmp/darts-mono-screen.ppm" if MONO else
    "/tmp/darts-screen.ppm")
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
for name in ("_game_state", "_mode", "_start_score", "_level",
             "_remaining", "_cur_player", "_visit_dart",
             "_visit_score", "_visit_start_rem",
             "_last_dart_score", "_last_dart_seg",
             "_last_dart_ring", "_last_bust", "_last_checkout",
             "_winner", "_legs", "_visits", "_darts_thrown",
             "_total_scored", "_aim_x", "_aim_y", "_sway_x",
             "_sway_y", "_games", "_control_joystick_mode",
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


def throw_at(sim, dx, dy, wait=1.6):
    """posiciona a mira compensando o balanco e lanca com M"""
    sim.poke("_aim_x", dx - sim.var("_sway_x"))
    sim.poke("_aim_y", dy - sim.var("_sway_y"))
    sim.press("M", sec=0.35)
    sim.run(wait)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(4.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo modo CPU 501 nivel 2",
      sim.var("_game_state") == 0 and sim.var("_mode") == 3
      and sim.var("_start_score") == 501
      and sim.var("_level") == 2
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", sec=0.8); sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", sec=0.8); sim.run(2.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("V", sec=0.8); sim.run(2.5)
check("V muda inicio p/ 701", sim.var("_start_score") == 701)
sim.press("V", sec=0.8); sim.run(2.5)
sim.press("V", sec=0.8); sim.run(2.5)
check("V volta a 501", sim.var("_start_score") == 501)
sim.press("D", sec=0.8); sim.run(2.5)
check("D sobe nivel p/ 3", sim.var("_level") == 3)
sim.press("D", sec=0.8); sim.run(2.5)
sim.press("D", sec=0.8); sim.run(2.5)
check("D volta ao nivel 2", sim.var("_level") == 2)

# partida solo completa: 180 + 180 + 141 (T20 T19 D12)
sim.press("1", sec=0.8); sim.run(2.5)
sim.press("M", sec=0.8); sim.run(3.0)
check("solo comeca em 501",
      sim.var("_game_state") == 2 and sim.var("_mode") == 1
      and sim.var_idx("_remaining", 0) == 501
      and sim.var("_cur_player") == 0
      and sim.var("_control_joystick_mode") == 0)
sim.press("O", sec=0.8); sim.run(0.5)
moved_l = sim.var("_aim_x") < -5
sim.press("P", sec=0.8); sim.run(0.5)
moved_r = sim.var("_aim_x") > -5
sim.press("Q", sec=0.8); sim.run(0.5)
check("mira O/P/Q move a cruz", moved_l and moved_r
      and sim.var("_aim_y") < -5,
      "aim=(%d,%d)" % (sim.var("_aim_x"), sim.var("_aim_y")))
throw_at(sim, 0, -31)                    # T20
check("dardo 1: T20 = 60",
      sim.var("_last_dart_score") == 60
      and sim.var("_last_dart_seg") == 20
      and sim.var("_last_dart_ring") == 3
      and sim.var_idx("_remaining", 0) == 441
      and sim.var("_visit_dart") == 1,
      "last=%d seg=%d ring=%d" % (sim.var("_last_dart_score"),
      sim.var("_last_dart_seg"), sim.var("_last_dart_ring")))
throw_at(sim, 0, -31)                    # T20
save_images(sim, PPM, PREVIEW)
throw_at(sim, 0, -31, wait=4.5)          # T20: 180
check("visita de 180, restam 321",
      sim.var_idx("_remaining", 0) == 321
      and sim.var_idx("_visits", 0) == 1
      and sim.var("_visit_dart") == 0
      and sim.var_idx("_darts_thrown", 0) == 3)
for _ in range(3):
    throw_at(sim, 0, -31, wait=4.5)
check("segunda visita de 180, restam 141",
      sim.var_idx("_remaining", 0) == 141
      and sim.var_idx("_visits", 0) == 2)
throw_at(sim, 0, -31)                    # T20 -> 81
throw_at(sim, -10, 29)                   # T19 -> 24
check("T19 deixa 24", sim.var("_last_dart_score") == 57
      and sim.var_idx("_remaining", 0) == 24,
      "last=%d seg=%d ring=%d" % (sim.var("_last_dart_score"),
      sim.var("_last_dart_seg"), sim.var("_last_dart_ring")))
throw_at(sim, -29, -40, wait=4.5)        # D12 fecha
check("D12 fecha o leg solo em 9 dardos",
      sim.var("_game_state") == 3 and sim.var("_winner") == 0
      and sim.var("_last_checkout") == 1
      and sim.var_idx("_remaining", 0) == 0
      and sim.var_idx("_legs", 0) == 1
      and sim.var_idx("_darts_thrown", 0) == 9
      and sim.var_idx("_visits", 0) == 3
      and sim.var_idx("_total_scored", 0) == 501
      and sim.var("_games") == 1)
check("restante espelhado no modo de jogo",
      sim.m.memory[0x0123] == 0 and sim.m.memory[0x0124] == 1)
sim.press("M", sec=0.8); sim.run(2.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# 2 jogadores: bust montado e fechamento do jogador 2
sim.press("2", sec=0.8); sim.run(2.5)
sim.press("M", sec=0.8); sim.run(3.0)
sim.poke("_remaining", 40)
sim.poke("_visit_start_rem", 40)
throw_at(sim, 0, -31, wait=4.5)          # T20 estoura os 40
check("bust devolve a visita e passa a vez",
      sim.var("_last_bust") == 1
      and sim.var_idx("_remaining", 0) == 40
      and sim.var("_cur_player") == 1
      and sim.var_idx("_visits", 0) == 1)
sim.poke("_remaining", 501)              # nao mexe no J1
addr = symbols["_remaining"] + 2
sim.m.memory[addr] = 32
sim.m.memory[addr + 1] = 0
sim.poke("_visit_start_rem", 32)
throw_at(sim, -40, 29, wait=4.5)         # D16 fecha p/ J2
check("J2 fecha com D16 e leva o leg",
      sim.var("_game_state") == 3 and sim.var("_winner") == 1
      and sim.var_idx("_legs", 1) == 1
      and sim.var_idx("_remaining", 1) == 0)
sim.press("M", sec=0.8); sim.run(2.5)

# modo CPU: humano erra os 3, computador joga a visita dele
sim.press("3", sec=0.8); sim.run(2.5)
sim.press("M", sec=0.8); sim.run(3.0)
for _ in range(3):
    throw_at(sim, 0, -60, wait=2.0)      # fora do alvo
sim.run(10.0)
check("computador joga a visita e devolve a vez",
      sim.var("_game_state") == 2 and sim.var("_cur_player") == 0
      and sim.var_idx("_visits", 1) == 1
      and sim.var_idx("_darts_thrown", 1) >= 1
      and sim.var_idx("_remaining", 1) < 501,
      "cpu restam=%d dardos=%d" % (sim.var_idx("_remaining", 1),
      sim.var_idx("_darts_thrown", 1)))
sim.press("T", sec=0.8); sim.run(2.5)
check("T abandona e volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, direcoes miram, fogo lanca
sim = Sim()
sim.run(4.0)
sim.press("9", sec=0.8); sim.run(3.0)
check("inicio por fogo", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var_idx("_remaining", 0) == 501)
sim.press("1", sec=0.8); sim.run(0.5)    # joystick direita
right = sim.var("_aim_x") > 5
sim.press("Y", sec=0.8); sim.run(0.5)    # joystick esquerda
left = sim.var("_aim_x") < 5
sim.press("I", sec=0.8); sim.run(0.5)    # joystick sobe
up = sim.var("_aim_y") < -5
sim.press("Q", sec=0.8); sim.run(0.5)    # joystick desce
check("joystick mira nas 4 direcoes", right and left and up
      and sim.var("_aim_y") > -5,
      "aim=(%d,%d)" % (sim.var("_aim_x"), sim.var("_aim_y")))
sim.press("9", sec=0.8); sim.run(2.0)    # fogo lanca
check("fogo lanca o dardo",
      sim.var_idx("_darts_thrown", 0) == 1
      and sim.var("_visit_dart") == 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
