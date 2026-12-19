#!/usr/bin/env python3
r"""

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(snooker-zx81, porta 0x98), fiel monocromatica RG6/HGR
256x192 (snooker-zx81-mono, porta 0x9E) e blocos SG6 64x48
elementos (snooker-zx81-sg6, porta 0x60; detectadas pelo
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
titulo, ajuda e volta, 15 vermelhas, nivel, solo, tacada sem
contato (falta), posicoes montadas na memoria para encaçapar
vermelha e azul (recolocada), falta de primeiro contato,
preta da sequencia final encerrando o frame; modo computador
com tacada do CPU apos falta do jogador; em maquina fresca,
inicio, mira e tacada por fogo/joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "snooker-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/snooker-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/snooker-zx81-mono-screen.ppm" if MONO else
    "/tmp/snooker-zx81-screen.ppm")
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
for name in ("_game_state", "_mode_sel", "_reds_total",
             "_level", "_turn", "_score1", "_score2",
             "_break_pts", "_target_kind", "_final_idx",
             "_reds_left", "_aim_angle", "_power", "_winner",
             "_foul_last", "_shots", "_first_hit",
             "_bx", "_by", "_bval", "_bactive",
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

def tap(sim, ch, sec=0.18):
    hold(sim, ch); sim.run(sec); hold(sim, None); sim.run(0.12)

def wait_state(sim, states, max_sec=90.0):
    t = 0.0
    while sim.var("_game_state") not in states and t < max_sec:
        sim.run(0.25); t += 0.25
    return t

def poke_byte(sim, name, idx, value):
    sim.m.memory[symbols[name] + idx] = value & 0xFF

def byte_idx(sim, name, idx):
    return sim.m.memory[symbols[name] + idx]

def place(sim, idx, x, y):
    addr = symbols["_bx"] + idx * 2
    sim.m.memory[addr] = (x * 16) & 0xFF
    sim.m.memory[addr + 1] = (x * 16) >> 8
    addr = symbols["_by"] + idx * 2
    sim.m.memory[addr] = (y * 16) & 0xFF
    sim.m.memory[addr + 1] = (y * 16) >> 8
    poke_byte(sim, "_bactive", idx, 1)

def only(sim, keep):
    for i in range(22):
        poke_byte(sim, "_bactive", i, 1 if i in keep else 0)

def shoot_setup(sim, angle, power):
    sim.poke("_aim_angle", angle)
    sim.poke("_power", power)
    tap(sim, "M", 0.45)
    wait_state(sim, (2, 4, 5), 90.0)
    sim.run(0.5)

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo CPU 10 vermelhas nivel 2",
      sim.var("_game_state") == 0 and sim.var("_mode_sel") == 2
      and sim.var("_reds_total") == 10 and sim.var("_level") == 2
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("V"); sim.run(0.5)
check("15 vermelhas", sim.var("_reds_total") == 15)
sim.press("D"); sim.run(0.5)
check("nivel 3", sim.var("_level") == 3)
sim.press("1"); sim.run(0.5)
check("modo solo", sim.var("_mode_sel") == 0)
sim.press("M"); sim.run(1.5)
check("inicio solo mesa cheia",
      sim.var("_game_state") == 2 and sim.var("_reds_left") == 15
      and sim.var("_target_kind") == 0
      and sim.var("_score1") == 0
      and sim.var("_control_joystick_mode") == 0
      and sum(byte_idx(sim, "_bactive", i) for i in range(22)) == 22)
sim.run(3.0)
save_images(sim, PPM, PREVIEW)
# mira com O/P e forca com Q/A pela matriz
a0 = sim.var("_aim_angle")
tap(sim, "P", 0.35)
check("P gira a mira", sim.var("_aim_angle") != a0,
      "%d->%d" % (a0, sim.var("_aim_angle")))
p0 = sim.var("_power")
tap(sim, "Q", 0.4)
check("Q aumenta forca", sim.var("_power") == p0 + 1)
tap(sim, "A", 0.4)
check("A reduz forca", sim.var("_power") == p0)
# tacada para leste sem contato: falta de 4 no solo (placar nao
# fica negativo) e a vez continua
shoot_setup(sim, 0, 3)
check("sem contato e falta",
      sim.var("_shots") == 1 and sim.var("_foul_last") == 4
      and sim.var("_first_hit") == 0
      and sim.var("_score1") == 0
      and sim.var("_game_state") in (2, 5),
      "estado=%d tacadas=%d vez=%d" % (sim.var("_game_state"), sim.var("_shots"), sim.var("_turn")))
if sim.var("_game_state") == 5:
    tap(sim, "M"); sim.run(0.5)
# encaçapa vermelha montada perto da cacapa do canto
only(sim, (0, 1, 19))
place(sim, 0, 47, 51); place(sim, 1, 36, 40); place(sim, 19, 63, 104)
sim.poke("_target_kind", 0); sim.poke("_reds_left", 1)
shoot_setup(sim, 40, 6)
check("vermelha encaçapada vale 1 e pede cor",
      sim.var("_score1") == 1 and sim.var("_break_pts") == 1
      and sim.var("_target_kind") == 1
      and byte_idx(sim, "_bactive", 1) == 0
      and sim.var("_foul_last") == 0,
      "placar=%d alvo=%d" % (sim.var("_score1"),
                             sim.var("_target_kind")))
# encaçapa azul: vale 5 e volta ao ponto
place(sim, 0, 47, 51); place(sim, 19, 36, 40)
shoot_setup(sim, 40, 6)
check("azul vale 5 e e recolocada",
      sim.var("_score1") == 6 and sim.var("_break_pts") == 6
      and sim.var("_target_kind") == 2
      and byte_idx(sim, "_bactive", 19) == 1
      and sim.var_idx("_bx", 19) == 63 * 16
      and sim.var_idx("_by", 19) == 104 * 16,
      "placar=%d alvo=%d" % (sim.var("_score1"),
                             sim.var("_target_kind")))
# falta: primeiro contato em cor quando a sequencia pede amarela
sim.poke("_target_kind", 0)
place(sim, 0, 63, 130); place(sim, 19, 63, 110)
only(sim, (0, 19))
shoot_setup(sim, 48, 5)
check("primeiro contato ilegal e falta de 5",
      sim.var("_foul_last") == 5 and sim.var("_score1") == 1
      and sim.var("_break_pts") == 0,
      "placar=%d falta=%d" % (sim.var("_score1"),
                              sim.var("_foul_last")))
# preta da sequencia final encerra o frame
only(sim, (0, 21))
place(sim, 0, 47, 51); place(sim, 21, 36, 40)
sim.poke("_target_kind", 2); sim.poke("_final_idx", 5)
shoot_setup(sim, 40, 6)
check("preta final encerra e J1 vence",
      sim.var("_game_state") == 4 and sim.var("_winner") == 0
      and sim.var("_score1") == 8,
      "placar=%d estado=%d" % (sim.var("_score1"),
                               sim.var("_game_state")))
sim.run(3.0)
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == 8 and sim.m.memory[0x0124] == 0,
      "%d %d" % (sim.m.memory[0x0123], sim.m.memory[0x0124]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
sim.run(2.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# modo computador: falta do jogador da 4 ao CPU, que joga sozinho
sim.press("3"); sim.run(0.5)
sim.press("V"); sim.run(0.5)   # 15 -> 6 vermelhas
check("CPU com 6 vermelhas",
      sim.var("_mode_sel") == 2 and sim.var("_reds_total") == 6)
sim.press("M"); sim.run(1.5)
shoot_setup(sim, 0, 3)         # leste, sem contato
check("falta da 4 pontos ao CPU e passa a vez",
      sim.var("_score2") >= 4 and sim.var("_turn") == 1,
      "J2=%d vez=%d" % (sim.var("_score2"), sim.var("_turn")))
shots0 = sim.var("_shots")
t = 0.0
while sim.var("_shots") == shots0 and t < 120.0:
    sim.run(0.5); t += 0.5
check("computador tacou sozinho",
      sim.var("_shots") > shots0,
      "t=%.0fs tacadas=%d" % (t, sim.var("_shots")))
wait_state(sim, (2, 4, 5), 120.0)
check("jogo segue apos tacada do CPU",
      sim.var("_game_state") in (2, 4, 5))
sim.press("T"); sim.run(1.0)
# T so vale na mira do jogador; se for vez do CPU, espera a vez
t = 0.0
while sim.var("_game_state") != 0 and t < 180.0:
    if sim.var("_game_state") == 2 and sim.var("_turn") == 0:
        tap(sim, "T")
    elif sim.var("_game_state") == 5:
        tap(sim, "M")
    else:
        sim.run(0.5)
    t += 0.5
check("T abandona para o titulo", sim.var("_game_state") == 0,
      "t=%.0fs" % t)

# joystick: fogo comeca, Y/1 miram, fogo taca
sim = Sim()
sim.run(3.0)
sim.press("9"); sim.run(1.5)
check("inicio por fogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
a0 = sim.var("_aim_angle")
hold(sim, "1"); sim.run(0.4); hold(sim, None); sim.run(0.2)
check("joystick gira a mira", sim.var("_aim_angle") != a0,
      "%d->%d" % (a0, sim.var("_aim_angle")))
sim.poke("_aim_angle", 0); sim.poke("_power", 3)
tap(sim, "9", 0.5)
wait_state(sim, (2, 4, 5), 90.0)
check("fogo taca e resolve",
      sim.var("_shots") >= 1 and sim.var("_game_state") in (2, 3, 5),
      "estado=%d tacadas=%d vez=%d" % (sim.var("_game_state"), sim.var("_shots"), sim.var("_turn")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
