#!/usr/bin/env python3
"""Smoke do ORBIT num emulador Z80.
Troca declarada: World of Warcraft sem edicao ZX81;
substituto confirmado Orbit (Sinclair Research,
Cassette 1 - Games, ZX81, 1981).
Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, dificuldade Z/X, inicio pelo teclado,
aneis I/A/O/P, garra errada, captura acertando a
fase (sem pokes no essencial), proxima carga, fim
de missao e prazo esgotado forcando so o placar;
joystick em maquina fresca (fogo comeca, Y/1/Q/I
mudam de anel e captura). Requer z80 e Pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "orbit-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/orbit-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/orbit-zx81-mono-screen.ppm" if MONO else
    "/tmp/orbit-zx81-screen.ppm")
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
             "_games", "_difficulty", "_cargo_no",
             "_cargos_done", "_days", "_total_days",
             "_days_limit", "_last_days",
             "_last_points", "_ship_ring",
             "_cargo_ring", "_ship_angle",
             "_cargo_angle", "_captures",
             "_ring_changes", "_grapples",
             "_end_reason",
             "_frame_no", "_control_joystick_mode",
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


def tap(sim, ch, hold=1.5, wait=1.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(hold)
    sim.pressed[line] &= ~mask
    sim.run(wait)


def tap_panel(sim, ch):
    tap(sim, ch, hold=3.5, wait=3.5)


def confirm(sim):
    tap(sim, "M", hold=0.6, wait=2.0)


def capture(sim, inner, outer, fire):
    """Acerta a fase num anel vizinho e volta ao anel
    da carga para capturar com a garra. So le as
    variaveis e digita na matriz, sem pokes."""
    for _ in range(600):
        if sim.var("_game_state") != 2:
            return
        ship = sim.var("_ship_ring")
        cargo = sim.var("_cargo_ring")
        d = (sim.var("_cargo_angle")
             - sim.var("_ship_angle")) % 64
        if cargo > 0:
            phase_ring = cargo - 1
            ready = d <= 3
        else:
            phase_ring = 1
            ready = d >= 61
        if ship == cargo:
            if ready or min(d, 64 - d) <= 4:
                # fogo curto, soltando ao capturar para
                # nao avancar a tela de captura
                line, mask = KEY_POS[fire]
                sim.pressed[line] |= mask
                for _ in range(20):
                    sim.run(0.2)
                    if sim.var("_game_state") != 2:
                        break
                sim.pressed[line] &= ~mask
                sim.run(1.0)
                return
            # mesmo anel e fora de fase: sai para o
            # anel de fase
            tap(sim, inner if cargo > 0 else outer)
        elif ship == phase_ring:
            if ready:
                tap(sim, outer if cargo > 0 else inner)
            else:
                sim.run(0.05)
        elif ship > phase_ring:
            tap(sim, inner)
        else:
            tap(sim, outer)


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
save_images(sim, "/tmp/orbit-title.ppm", PREVIEW_TITLE)
tap_panel(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap_panel(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap_panel(sim, "X")
check("X sobe dificuldade", sim.var("_difficulty") == 2)
tap_panel(sim, "Z")
check("Z volta dificuldade", sim.var("_difficulty") == 1)
tap_panel(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_cargo_no") == 1
      and sim.var("_ship_ring") == 4
      and sim.var("_cargo_ring") == 2
      and sim.var("_days") == 0
      and sim.var("_days_limit") == 45,
      "state=%d ship=%d cargo=%d days=%d limit=%d" % (
          sim.var("_game_state"), sim.var("_ship_ring"),
          sim.var("_cargo_ring"), sim.var("_days"),
          sim.var("_days_limit")))
sim.run(1.0)
f0 = sim.var("_frame_no")
while sim.var("_frame_no") == f0:
    sim.run(0.02)
save_images(sim, PPM, PREVIEW)
a0 = sim.var("_ship_angle")
sim.run(1.0)
check("nave orbita", sim.var("_ship_angle") != a0,
      "angle %d -> %d" % (a0, sim.var("_ship_angle")))
tap(sim, "I")
check("I anel interno", sim.var("_ship_ring") == 3,
      "ring=%d" % sim.var("_ship_ring"))
tap(sim, "A")
check("A anel externo", sim.var("_ship_ring") == 4)
tap(sim, "O")
check("O anel interno", sim.var("_ship_ring") == 3)
tap(sim, "P")
check("P anel externo",
      sim.var("_ship_ring") == 4
      and sim.var("_ring_changes") == 4,
      "ring=%d changes=%d" % (sim.var("_ship_ring"),
                              sim.var("_ring_changes")))
# garra longe da carga: erra e custa um dia
confirm(sim)
check("garra erra longe",
      sim.var("_game_state") == 2
      and sim.var("_grapples") == 1
      and sim.var("_days") >= 1,
      "grapples=%d days=%d" % (sim.var("_grapples"),
                               sim.var("_days")))
capture(sim, "I", "A", "M")
check("captura a primeira carga",
      sim.var("_game_state") == 3
      and sim.var("_cargos_done") == 1
      and sim.var("_captures") == 1
      and sim.var("_score") > 0
      and sim.var("_last_points") >= 50,
      "state=%d done=%d score=%d days=%d" % (
          sim.var("_game_state"), sim.var("_cargos_done"),
          sim.var("_score"), sim.var("_last_days")))
confirm(sim)
check("proxima carga",
      sim.var("_game_state") == 2
      and sim.var("_cargo_no") == 2,
      "state=%d cargo=%d ring=%d" % (
          sim.var("_game_state"), sim.var("_cargo_no"),
          sim.var("_cargo_ring")))
# forca o placar da missao (nao o essencial): a
# captura seguinte fecha as 5 cargas
sim.poke("_cargos_done", 4)
capture(sim, "I", "A", "M")
check("captura fecha a missao",
      sim.var("_game_state") == 3
      and sim.var("_cargos_done") == 5
      and sim.var("_captures") == 2,
      "state=%d done=%d captures=%d" % (
          sim.var("_game_state"), sim.var("_cargos_done"),
          sim.var("_captures")))
tap_panel(sim, "M")
check("missao cumprida",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 2,
      "state=%d end=%d" % (sim.var("_game_state"),
                           sim.var("_end_reason")))
tap_panel(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
# prazo esgotado: dias forcados alem do limite
tap_panel(sim, "M")
check("nova missao", sim.var("_game_state") == 2
      and sim.var("_cargo_no") == 1
      and sim.var("_score") == 0)
sim.poke("_days", 100)
sim.run(2.0)
check("prazo esgotado encerra",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1,
      "state=%d end=%d" % (sim.var("_game_state"),
                           sim.var("_end_reason")))
tap_panel(sim, "M")
check("prazo volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca
sim = Sim()
sim.run(4.0)
tap_panel(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_ship_ring") == 4)
tap(sim, "Y")   # esquerda: anel interno
check("joystick esquerda anel interno",
      sim.var("_ship_ring") == 3,
      "ring=%d" % sim.var("_ship_ring"))
tap(sim, "Q")   # Q = baixo do joystick 1: externo
check("joystick baixo (Q) anel externo",
      sim.var("_ship_ring") == 4,
      "ring=%d" % sim.var("_ship_ring"))
tap(sim, "I")   # cima: interno
check("joystick cima anel interno",
      sim.var("_ship_ring") == 3,
      "ring=%d" % sim.var("_ship_ring"))
tap(sim, "1")   # direita: externo
check("joystick direita anel externo",
      sim.var("_ship_ring") == 4,
      "ring=%d" % sim.var("_ship_ring"))
capture(sim, "Y", "1", "9")
check("joystick captura a carga",
      sim.var("_game_state") == 3
      and sim.var("_cargos_done") == 1
      and sim.var("_score") > 0,
      "state=%d done=%d score=%d" % (
          sim.var("_game_state"), sim.var("_cargos_done"),
          sim.var("_score")))
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
