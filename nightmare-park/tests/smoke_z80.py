#!/usr/bin/env python3
"""Smoke test do binario do NIGHTMARE PARK num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(nightmare-park, porta 0x98), fiel monocromatica RG6/HGR
256x192 (nightmare-park-mono, porta 0x9E) e blocos SG6 64x48
elementos (nightmare-park-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio no S, passos pelo caminho e os
oito minijogos forcados um a um (conta, memoria, adivinha com
palpite errado antes, dados, portas, zumbis nas teclas 1-8,
granizo desviando, nome do ogro), cada um vencido e voltando
ao parque; em maquinas frescas: cair no abismo saindo do
caminho, falhar nas portas (tigre) e sair do parque pelo F.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "nightmare-park"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/nightmare-park-sg6-screen.ppm" if SG6 else
    "/tmp/nightmare-park-mono-screen.ppm" if MONO else
    "/tmp/nightmare-park-screen.ppm")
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
for name in ("_game_state", "_player_x", "_player_y", "_steps",
             "_encounters", "_mini_wins", "_score", "_end_kind",
             "_mini_kind", "_mini_phase", "_mini_answer",
             "_mini_secret", "_mini_timer", "_next_encounter",
             "_mini_force", "_hail_lane", "_zombie_lane",
             "_zombie_alive", "_hail_on", "_hail_col", "_hail_row",
             "_mini_a", "_seq_buf", "_control_joystick_mode",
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

    def press(self, ch, sec=0.20):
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

    def seq(self):
        addr = symbols["_seq_buf"]
        out = ""
        for i in range(8):
            b = self.m.memory[addr + i]
            if b == 0:
                break
            out += chr(b)
        return out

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


def start_game(sim):
    sim.press("\n")
    sim.run(1.6)


def force_mini(sim, kind):
    """Forca o proximo encontro e da um passo no caminho de cima."""
    sim.poke("_mini_force", kind)
    sim.poke("_next_encounter", sim.var("_steps") + 1)
    # anda de ida e volta na fileira 0 (caminho livre x=0..4)
    if sim.var("_player_x") >= 2:
        sim.press("O")
    else:
        sim.press("P")
    sim.run(1.0)


def solve_mini(sim, kind):
    if kind == 0:                       # conta
        sim.type_text(str(sim.var("_mini_answer")) + "\n")
    elif kind == 1:                     # memoria
        seq = sim.seq()
        for _ in range(20):
            if sim.var("_mini_phase") == 1:
                break
            sim.run(0.5)
        sim.run(1.2)
        sim.type_text(seq)
    elif kind == 2:                     # adivinha
        secret = sim.var("_mini_secret")
        wrong = 10 if secret != 10 else 11
        sim.type_text(str(wrong) + "\n")
        check("adivinha: palpite errado nao encerra",
              sim.var("_game_state") == 2)
        sim.type_text(str(secret) + "\n")
    elif kind == 3:                     # dados (1: maior nao perde)
        for _ in range(12):
            if sim.var("_game_state") != 2:
                break
            sim.poke("_mini_a", 1)
            sim.press("2")
            sim.run(0.3)
    elif kind == 4:                     # portas: porta sem tigre
        safe = (sim.var("_mini_secret") + 1) % 3 + 1
        sim.press(str(safe))
    elif kind == 5:                     # zumbis nas teclas 1-8
        lanes = [sim.var_idx("_zombie_lane", i) for i in range(3)]
        for lane in lanes:
            sim.press(str(lane + 1))
            sim.run(0.2)
    elif kind == 6:                     # granizo desviando
        sim.poke("_mini_timer", 120)
        for _ in range(120):
            if sim.var("_game_state") != 2:
                break
            lane = sim.var("_hail_lane")
            danger = set()
            for i in range(6):
                if (sim.var_idx("_hail_on", i)
                        and sim.var_idx("_hail_row", i) >= 2):
                    danger.add(sim.var_idx("_hail_col", i))
            if lane in danger:
                # fileira segura mais perto
                target = min((c for c in range(8)
                              if c not in danger),
                             key=lambda c: abs(c - lane),
                             default=lane)
                if target < lane:
                    sim.press("O", sec=0.12)
                elif target > lane:
                    sim.press("P", sec=0.12)
                else:
                    sim.run(0.10)
            else:
                sim.run(0.10)
    elif kind == 7:                     # ogro
        name = sim.seq()
        for _ in range(20):
            if sim.var("_mini_phase") == 1:
                break
            sim.run(0.5)
        sim.run(1.2)
        sim.type_text(name + "\n")
    sim.run(1.0)


# BSS abaixo de $4000 (limite 16 KB)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H")
sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 4)
sim.press("\n")
sim.run(1.2)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
start_game(sim)
check("inicio no S", sim.var("_game_state") == 1
      and sim.var("_player_x") == 0 and sim.var("_player_y") == 0)
sim.press("P")
sim.press("P")
sim.run(0.8)
check("passos pelo caminho", sim.var("_steps") == 2
      and sim.var("_player_x") == 2)
save_images(sim, PPM, PREVIEW)

for kind in range(8):
    force_mini(sim, kind)
    check("encontro %d comeca" % kind,
          sim.var("_game_state") == 2
          and sim.var("_mini_kind") == kind,
          "estado=%d tipo=%d" % (sim.var("_game_state"),
                                 sim.var("_mini_kind")))
    solve_mini(sim, kind)
    check("minijogo %d vencido" % kind,
          sim.var("_game_state") == 5
          and sim.var("_mini_wins") == kind + 1,
          "estado=%d vitorias=%d" % (sim.var("_game_state"),
                                     sim.var("_mini_wins")))
    sim.run(4.0)
    check("volta ao parque apos %d" % kind,
          sim.var("_game_state") == 1)
check("placar espelhado", sim.m.memory[0x0123] > 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# abismo: sair do caminho
sim = Sim()
sim.run(3.0)
start_game(sim)
sim.press("A")                          # abaixo do S e cerca viva
sim.run(1.6)
check("abismo encerra", sim.var("_game_state") == 3
      and sim.var("_end_kind") == 2)
sim.run(2.5)                            # som de morte termina
sim.press("\n")
sim.run(2.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# falha no minijogo: tigre atras da porta
sim = Sim()
sim.run(3.0)
start_game(sim)
force_mini(sim, 4)
sim.press(str(sim.var("_mini_secret") + 1))
sim.run(1.6)
check("tigre encerra", sim.var("_game_state") == 3
      and sim.var("_end_kind") == 3)

# sair do parque pelo F
sim = Sim()
sim.run(3.0)
start_game(sim)
sim.poke("_player_x", 13)
sim.poke("_player_y", 10)
sim.press("P")
sim.run(1.6)
check("saiu pelo F", sim.var("_game_state") == 3
      and sim.var("_end_kind") == 1 and sim.var("_score") > 0,
      "pontos=%d" % sim.var("_score"))

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
