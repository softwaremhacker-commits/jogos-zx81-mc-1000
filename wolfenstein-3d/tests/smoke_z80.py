#!/usr/bin/env python3
"""Smoke test do WOLFENSTEIN 3D num emulador Z80.
Edicao ZX81 confirmada em descricao publica: demo/
missao recente para ZX81 16K WRX + AY externo.
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
$80 simulados, IRQ 368 Hz, matriz digitada de
verdade, mesmo roteiro nas tres versoes (CG6, RG6,
SG6 pelo datasheet; EMU1000 nao renderiza SG6).
Roteiro: titulo, ajuda, inicio pelo teclado, tiro
no guarda a frente, andar/virar/voltar, trocar de
arma (Z/X), pegar municao do guarda, parede
secreta e tesouro, chave/elevador (posicao e chave
forcadas por poke), andar 2, vitoria forcando o
3o andar; joystick em maquina fresca (fogo comeca,
I sobe, Q e o baixo do joystick 1 e volta, Y/1
viram, fogo atira).
Requer z80 e Pillow:
python3 -m venv /tmp/z80venv && pip install z80 pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "wolfenstein-3d"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/wolfenstein-3d-sg6-screen.ppm" if SG6 else
    "/tmp/wolfenstein-3d-mono-screen.ppm" if MONO else
    "/tmp/wolfenstein-3d-screen.ppm")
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
             "_games", "_floor_no", "_health", "_ammo",
             "_lives", "_weapon", "_gold_key", "_px",
             "_py", "_pdir", "_kills",
             "_total_enemies", "_treasures",
             "_total_treasures", "_secrets",
             "_total_secrets", "_floor_bonus",
             "_shots", "_hits", "_damage_taken",
             "_end_reason", "_frame_no",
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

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


def tap(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(1.2)
    sim.pressed[line] &= ~mask
    sim.run(4.0)


def tap_long(sim, ch):
    # transicoes de painel desenham a tela toda
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(1.2)
    sim.pressed[line] &= ~mask
    sim.run(4.0)


sim = Sim()
sim.run(4.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/wolfenstein-3d-title.ppm", PREVIEW_TITLE)
tap_long(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_long(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_long(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_floor_no") == 1
      and sim.var("_health") <= 100
      and sim.var("_ammo") == 8
      and sim.var("_px") == 1 and sim.var("_py") == 10
      and sim.var("_pdir") == 0
      and sim.var("_total_enemies") == 5
      and sim.var("_total_treasures") == 2
      and sim.var("_total_secrets") == 1,
      "px=%d py=%d inimigos=%d" % (sim.var("_px"),
      sim.var("_py"), sim.var("_total_enemies")))
save_images(sim, PPM, PREVIEW)
tap(sim, "M")                       # atira no guarda a frente
check("tiro mata o guarda",
      sim.var("_shots") == 1 and sim.var("_hits") == 1
      and sim.var("_kills") == 1
      and sim.var("_ammo") == 7
      and sim.var("_score") == 100,
      "ammo=%d score=%d" % (sim.var("_ammo"),
                            sim.var("_score")))
tap(sim, "I")
tap(sim, "I")
check("anda para frente (I)", sim.var("_py") == 8,
      "py=%d" % sim.var("_py"))
tap(sim, "P")
check("vira a direita (P)", sim.var("_pdir") == 1)
tap(sim, "O")
check("vira a esquerda (O)", sim.var("_pdir") == 0)
tap(sim, "A")
check("anda para tras (A)", sim.var("_py") == 9,
      "py=%d" % sim.var("_py"))
tap(sim, "X")
check("X troca para a faca", sim.var("_weapon") == 0)
tap(sim, "X")
check("X volta a pistola", sim.var("_weapon") == 1)
tap(sim, "I")
tap(sim, "I")
check("pega municao do guarda",
      sim.var("_py") == 7 and sim.var("_ammo") == 15,
      "py=%d ammo=%d" % (sim.var("_py"), sim.var("_ammo")))
# parede secreta e tesouro (posicao forcada)
sim.poke("_px", 11)
sim.poke("_py", 3)
sim.poke("_pdir", 1)
tap(sim, "I")
tap(sim, "I")                       # empurra a parede secreta
check("parede secreta abre",
      sim.var("_secrets") == 1 and sim.var("_px") == 12,
      "secrets=%d px=%d" % (sim.var("_secrets"),
                            sim.var("_px")))
tap(sim, "I")
tap(sim, "I")
check("tesouro do nicho",
      sim.var("_px") == 14 and sim.var("_treasures") == 1
      and sim.var("_score") == 600,
      "px=%d score=%d" % (sim.var("_px"), sim.var("_score")))
# chave e elevador (chave e posicao forcadas)
sim.poke("_gold_key", 1)
sim.poke("_px", 12)
sim.poke("_py", 3)
sim.poke("_pdir", 0)
tap(sim, "I")
tap(sim, "I")                       # porta trancada abre
check("chave abre a porta trancada",
      sim.var("_px") == 12 and sim.var("_py") == 1,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
tap(sim, "P")
tap_long(sim, "I")                  # elevador
check("elevador limpa o andar",
      sim.var("_game_state") == 3,
      "state=%d bonus=%d" % (sim.var("_game_state"),
                             sim.var("_floor_bonus")))
tap_long(sim, "M")
check("andar 2 com municao e saude",
      sim.var("_game_state") == 2
      and sim.var("_floor_no") == 2
      and sim.var("_ammo") == 15
      and sim.var("_px") == 14 and sim.var("_py") == 10,
      "floor=%d ammo=%d" % (sim.var("_floor_no"),
                            sim.var("_ammo")))
# vitoria: forca o 3o andar e o elevador do mapa atual
sim.poke("_floor_no", 3)
sim.poke("_gold_key", 1)
sim.poke("_px", 3)
sim.poke("_py", 3)
sim.poke("_pdir", 0)
tap(sim, "I")
tap(sim, "I")
tap(sim, "O")
tap_long(sim, "I")
check("elevador do 3o andar",
      sim.var("_game_state") == 3,
      "state=%d" % sim.var("_game_state"))
tap_long(sim, "M")
check("fuga completa vence",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1,
      "state=%d reason=%d" % (sim.var("_game_state"),
                              sim.var("_end_reason")))
check("recorde espelhado",
      sim.var("_hi_score") >= sim.var("_score"))
tap_long(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca e atira
sim = Sim()
sim.run(4.0)
tap_long(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_py") == 10)
tap(sim, "I")                       # cima
check("joystick cima anda", sim.var("_py") == 9)
tap(sim, "Q")                       # baixo do joystick 1
check("joystick baixo (Q) volta", sim.var("_py") == 10)
tap(sim, "Y")                       # esquerda
check("joystick esquerda vira", sim.var("_pdir") == 3)
tap(sim, "1")                       # direita
check("joystick direita vira", sim.var("_pdir") == 0)
tap(sim, "9")                       # fogo atira
check("fogo atira e mata o guarda",
      sim.var("_kills") == 1 and sim.var("_ammo") == 7)
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
