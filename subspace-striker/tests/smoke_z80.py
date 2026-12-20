#!/usr/bin/env python3
"""Smoke test do SUBSPACE STRIKER (troca declarada:
1942 nao tem edicao ZX81 confirmada, e do ZX Spectrum
48K/C64/CPC/NES/MSX; entrou o classico ZX81 16K da
Pixel Productions, 1982). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta 0x80 simulados, interrupt
de 368 Hz, VRAM conferida. Tres variantes: CG6 (0x98),
RG6/HGR mono (0x9E) e SG6 (0x60, renderizado aqui pois
o EMU1000 nao renderiza SG6). Roteiro digitado de
verdade na matriz, mesmo nas tres versoes: titulo,
ajuda, partida pelo teclado, mira nas quatro direcoes,
tiro mergulhado recusado, emergir/mergulhar com S,
mirar com realimentacao da RAM e abater o primeiro
navio, mergulhar para escapar do fogo inimigo,
ficar na superficie e levar o tiro no casco, pausa,
fim de jogo ao acabar os torpedos (estoque ajustado
por poke so para encurtar o roteiro), recomeco,
abandono A e, em maquina fresca, joystick (fogo
comeca, I/Q/Y/1 miram, direcao+fogo emerge/mergulha,
fogo sozinho atira, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "subspace-striker"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/subspace-striker-sg6-screen.ppm" if SG6 else
    "/tmp/subspace-striker-mono-screen.ppm" if MONO else
    "/tmp/subspace-striker-screen.ppm")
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
             "_level", "_hull", "_paused", "_frame_no",
             "_cross_x", "_cross_y", "_surfaced",
             "_torpedoes", "_kills", "_shots_fired",
             "_hits_taken", "_escapes", "_dives_saved",
             "_enemy_type", "_enemy_x", "_enemy_y",
             "_enemy_w", "_enemy_h", "_enemy_dir",
             "_enemy_alive", "_bolt_active",
             "_torp_active", "_substate",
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

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0


def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] = 0
    sim.pressed[l2] = 0


def wait_game(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def tap(sim, ch):
    hold(sim, ch, 0.35)
    sim.run(0.35)



def move_to(sim, tx, ty, limit=120):
    for _ in range(limit):
        cx = sim.var("_cross_x")
        cy = sim.var("_cross_y")
        if abs(cx - tx) <= 3 and abs(cy - ty) <= 3:
            return True
        if cx < tx - 3:
            hold(sim, "8", 0.08)
        elif cx > tx + 3:
            hold(sim, "5", 0.08)
        elif cy < ty - 3:
            hold(sim, "6", 0.08)
        elif cy > ty + 3:
            hold(sim, "7", 0.08)
    return False


def aim_enemy(sim):
    for _ in range(60):
        if not sim.var("_enemy_alive"):
            sim.run(0.3)
            continue
        tx = (sim.var("_enemy_x") + sim.var("_enemy_w") // 2
              + sim.var("_enemy_dir") * 6)
        ty = sim.var("_enemy_y") + sim.var("_enemy_h") // 2
        cx = sim.var("_cross_x")
        cy = sim.var("_cross_y")
        if (sim.var("_enemy_x") <= cx
                < sim.var("_enemy_x") + sim.var("_enemy_w")
                and abs(cy - ty) <= 3):
            return True
        if cx < tx - 3:
            hold(sim, "8", 0.08)
        elif cx > tx + 3:
            hold(sim, "5", 0.08)
        elif cy < ty - 3:
            hold(sim, "6", 0.08)
        elif cy > ty + 3:
            hold(sim, "7", 0.08)
        else:
            sim.run(0.1)
    return False


def wait_until(sim, name, value, timeout=8.0):
    t = 0.0
    while t < timeout:
        if sim.var(name) == value:
            return True
        sim.run(0.2)
        t += 0.2
    return sim.var(name) == value


def far_corner(sim):
    ex = sim.var("_enemy_x") + sim.var("_enemy_w") // 2
    tx = 10 if ex > 64 else 118
    ty = 150 if sim.var("_enemy_y") < 90 else 36
    move_to(sim, tx, ty)


def wait_bolt(sim, timeout=20.0):
    t = 0.0
    while t < timeout:
        if sim.var("_bolt_active"):
            return True
        sim.run(0.1)
        t += 0.1
    return bool(sim.var("_bolt_active"))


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

tap(sim, "H")
sim.run(1.5)
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
sim.run(1.5)
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
wait_game(sim)
check("partida teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_torpedoes") == 10
      and sim.var("_hull") == 3
      and sim.var("_surfaced") == 0
      and sim.var("_enemy_alive") == 1
      and sim.var("_enemy_type") == 0,
      "torp=%d casco=%d tipo=%d" % (sim.var("_torpedoes"),
                                    sim.var("_hull"),
                                    sim.var("_enemy_type")))

x0 = sim.var("_cross_x")
hold(sim, "5", 0.4)
check("mira esquerda", sim.var("_cross_x") < x0)
hold(sim, "8", 0.8)
check("mira direita", sim.var("_cross_x") > x0)
y0 = sim.var("_cross_y")
hold(sim, "7", 0.4)
check("mira cima", sim.var("_cross_y") < y0)
hold(sim, "6", 0.8)
check("mira baixo", sim.var("_cross_y") > y0)

tap(sim, "M")
check("tiro mergulhado recusado",
      sim.var("_shots_fired") == 0
      and sim.var("_torpedoes") == 10)

tap(sim, "S")
check("emerge com S", sim.var("_surfaced") == 1)
tap(sim, "S")
check("mergulha com S", sim.var("_surfaced") == 0)
tap(sim, "S")
check("emerge de novo", sim.var("_surfaced") == 1)

for _ in range(3):
    if sim.var("_kills") >= 1:
        break
    aim_enemy(sim)
    tap(sim, "M")
    wait_until(sim, "_torp_active", 0, 3.0)
    sim.run(0.5)
check("abateu navio", sim.var("_kills") >= 1
      and sim.var("_score") >= 100
      and sim.var("_torpedoes") < 10,
      "abates=%d pts=%d torp=%d" % (sim.var("_kills"),
                                    sim.var("_score"),
                                    sim.var("_torpedoes")))
wait_until(sim, "_enemy_alive", 1, 5.0)
wait_until(sim, "_substate", 0, 5.0)
check("proximo navio", sim.var("_enemy_alive") == 1)

aim_enemy(sim)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)

far_corner(sim)
wait_until(sim, "_bolt_active", 0, 8.0)
hull0 = sim.var("_hull")
got_bolt = wait_bolt(sim)
tap(sim, "S")
wait_until(sim, "_bolt_active", 0, 5.0)
check("mergulho escapa do fogo", got_bolt
      and sim.var("_surfaced") == 0
      and sim.var("_hull") == hull0
      and sim.var("_dives_saved") >= 1,
      "casco=%d salvos=%d" % (sim.var("_hull"),
                              sim.var("_dives_saved")))

tap(sim, "S")
far_corner(sim)
wait_until(sim, "_bolt_active", 0, 8.0)
hull0 = sim.var("_hull")
got_bolt = wait_bolt(sim)
wait_until(sim, "_bolt_active", 0, 5.0)
check("fogo acerta casco na superficie", got_bolt
      and hull0 > 1
      and sim.var("_hull") == hull0 - 1
      and sim.var("_hits_taken") >= 1,
      "casco %d->%d" % (hull0, sim.var("_hull")))

sim.run(1.0)   # assenta som/HUD apos o impacto
tap(sim, "\n")
frozen = sim.var("_frame_no")
sim.run(1.0)
check("pausa congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frozen,
      "estado=%d pausa=%d frame=%d/%d" % (
          sim.var("_game_state"), sim.var("_paused"),
          sim.var("_frame_no"), frozen))
tap(sim, "\n")
sim.run(0.5)
check("retoma", sim.var("_paused") == 0
      and sim.var("_frame_no") > frozen)

# estoque ajustado por poke so para encurtar o roteiro
sim.poke("_torpedoes", 1)
if not sim.var("_surfaced"):
    tap(sim, "S")
move_to(sim, 10 if sim.var("_enemy_x") > 64 else 118, 154)
tap(sim, "M")
wait_until(sim, "_game_state", 3, 5.0)
check("fim ao acabar torpedos",
      sim.var("_game_state") == 3
      and sim.var("_torpedoes") == 0)

sim.run(2.5)
tap(sim, "M")
sim.run(1.5)
check("volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M")
wait_game(sim)
check("recomeco limpo", sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_torpedoes") == 10
      and sim.var("_hull") == 3
      and sim.var("_kills") == 0)
tap(sim, "A")
sim.run(1.5)
check("abandona com A", sim.var("_game_state") == 0)
check("reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
wait_game(sim2)
check("partida joystick", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
x0 = sim2.var("_cross_x")
y0 = sim2.var("_cross_y")
hold(sim2, "Y", 0.4)
check("joy esquerda", sim2.var("_cross_x") < x0)
hold(sim2, "1", 0.8)
check("joy direita", sim2.var("_cross_x") > x0)
hold(sim2, "I", 0.4)
check("joy cima", sim2.var("_cross_y") < y0)
hold(sim2, "Q", 0.8)
check("joy baixo (Q)", sim2.var("_cross_y") > y0)

hold2(sim2, "1", "9", 0.4)
sim2.run(0.3)
check("joy direcao+fogo emerge", sim2.var("_surfaced") == 1)
hold2(sim2, "1", "9", 0.4)
sim2.run(0.3)
check("joy direcao+fogo mergulha", sim2.var("_surfaced") == 0)
hold2(sim2, "1", "9", 0.4)
sim2.run(0.3)
hold(sim2, "9", 0.3)
sim2.run(0.5)
check("joy fogo atira", sim2.var("_surfaced") == 1
      and sim2.var("_shots_fired") >= 1
      and sim2.var("_torpedoes") == 9,
      "tiros=%d torp=%d" % (sim2.var("_shots_fired"),
                            sim2.var("_torpedoes")))
tap(sim2, "\n")
check("joy pausa", sim2.var("_paused") == 1)
tap(sim2, "\n")
check("joy retoma", sim2.var("_paused") == 0)
tap(sim2, "A")
check("joy abandona", sim2.var("_game_state") == 0)
check("joy reg7 sem violacao",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

ok = sum(checks)
print("SMOKE TEST: %d/%d verificacoes" % (ok, len(checks)))
sys.exit(0 if ok == len(checks) else 1)
