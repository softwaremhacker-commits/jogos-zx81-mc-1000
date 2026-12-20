#!/usr/bin/env python3
"""Smoke test do AIR TRAFFIC CONTROL (ZX81 16K; catalogos:
Air Traffic Controll, Hama Systems, 1984; anuncio de 1982
com radar de aeroporto e pouso de avioes) num emulador
Z80. Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta 0x80
simulados, interrupt de 368 Hz, VRAM conferida. Tres
variantes: CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado aqui pois o EMU1000 nao renderiza SG6).
Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, partida pelo teclado (aviao na
aproximacao em altitude 2), rumo 7/8, subir/descer com
fogo, trocar de aviao, pouso na pista com subida de
nivel, intruso incontrolavel e nao selecionavel,
colisao na mesma altitude, altitudes diferentes nao
colidem, falta de combustivel, aviao perdido saindo do
radar, pausa, abandono T, fim de jogo e, em maquina
fresca, joystick (fogo comeca, I/Q/Y/1 dao rumo,
fogo+Q desce, fogo+1 troca, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "atc"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/atc-sg6-screen.ppm" if SG6 else
    "/tmp/atc-mono-screen.ppm" if MONO else
    "/tmp/atc-screen.ppm")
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
             "_level", "_lives", "_landed", "_lost",
             "_crashes", "_selected", "_spawn_timer",
             "_plane_active", "_plane_x", "_plane_y",
             "_plane_dir", "_plane_alt", "_plane_fuel",
             "_plane_wait", "_plane_speed",
             "_plane_rogue", "_paused", "_frame_no",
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


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v



def arr(sim, name, idx):
    return var_arr(sim, name, idx)


def set_plane(sim, i, x, y, direction, alt, fuel=90,
              rogue=0, wait=10000, speed=26):
    poke_arr(sim, "_plane_active", i, 1)
    poke_arr(sim, "_plane_x", i, x)
    poke_arr(sim, "_plane_y", i, y)
    poke_arr(sim, "_plane_dir", i, direction)
    poke_arr(sim, "_plane_alt", i, alt)
    poke_arr(sim, "_plane_fuel", i, fuel)
    poke_arr(sim, "_plane_rogue", i, rogue)
    poke_arr(sim, "_plane_wait", i, wait)
    poke_arr(sim, "_plane_speed", i, speed)


def freeze(sim):
    sim.poke("_spawn_timer", 30000)
    for i in range(8):
        if arr(sim, "_plane_active", i):
            poke_arr(sim, "_plane_wait", i, 10000)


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
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca: nivel 1, 3 vidas, aviao A na aproximacao alt 2",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_selected") == 0
      and arr(sim, "_plane_active", 0) == 1
      and arr(sim, "_plane_y", 0) == 10
      and arr(sim, "_plane_dir", 0) == 3
      and arr(sim, "_plane_alt", 0) == 2,
      "x=%d alt=%d" % (arr(sim, "_plane_x", 0),
                       arr(sim, "_plane_alt", 0)))
freeze(sim)
set_plane(sim, 0, 1, 10, 3, 2)
sim.poke("_landed", 4)
hold(sim, "7", 0.9)
check("7 da rumo norte ao aviao selecionado",
      arr(sim, "_plane_dir", 0) == 0)
hold(sim, "5", 0.9)
check("5 da rumo oeste", arr(sim, "_plane_dir", 0) == 1)
hold(sim, "6", 0.9)
check("6 da rumo sul", arr(sim, "_plane_dir", 0) == 2)
hold(sim, "8", 0.9)
check("8 da rumo leste (pista)", arr(sim, "_plane_dir", 0) == 3)
hold2(sim, "M", "7", 0.9)
check("fogo+7 sobe para altitude 3",
      arr(sim, "_plane_alt", 0) == 3)
hold2(sim, "M", "7", 0.9)
check("altitude nao passa de 3", arr(sim, "_plane_alt", 0) == 3)
hold2(sim, "M", "6", 0.9)
hold2(sim, "M", "6", 0.9)
check("fogo+6 desce ate altitude 1 (pouso)",
      arr(sim, "_plane_alt", 0) == 1)
hold2(sim, "M", "6", 0.9)
check("altitude nao desce de 1", arr(sim, "_plane_alt", 0) == 1)
set_plane(sim, 1, 15, 0, 1, 3)
hold2(sim, "M", "8", 0.9)
check("fogo+8 seleciona o proximo aviao",
      sim.var("_selected") == 1, "sel=%d" % sim.var("_selected"))
sim.run(0.5)
hold2(sim, "M", "5", 0.9)
check("fogo+5 volta ao aviao anterior",
      sim.var("_selected") == 0)
sim.run(0.6)
hold(sim, "M", 0.9)
check("fogo sozinho tambem troca de aviao",
      sim.var("_selected") == 1)
sim.run(0.5)
hold2(sim, "M", "5", 0.9)
sim.run(0.5)
set_plane(sim, 0, 2, 10, 3, 1, fuel=80, wait=1, speed=10)
sim.run(1.2)
save_images(sim, PPM, PREVIEW)
for _ in range(40):
    if sim.var("_landed") >= 5:
        break
    sim.run(0.5)
check("pouso na pista vindo do oeste em altitude 1 pontua e sobe nivel",
      sim.var("_landed") == 5 and sim.var("_level") == 2
      and sim.var("_score") > 100
      and arr(sim, "_plane_active", 0) == 0,
      "landed=%d level=%d score=%d" % (sim.var("_landed"),
          sim.var("_level"), sim.var("_score")))
freeze(sim)
set_plane(sim, 0, 5, 10, 3, 2, wait=1, speed=10)
sim.poke("_selected", 0)
sim.run(2.0)
check("sobrevoar a pista em altitude 2 nao pousa",
      sim.var("_landed") == 5 and arr(sim, "_plane_active", 0) == 1
      and arr(sim, "_plane_x", 0) > 6,
      "x=%d" % arr(sim, "_plane_x", 0))
freeze(sim)
set_plane(sim, 2, 0, 3, 3, 2, rogue=1, wait=1, speed=10)
sim.poke("_selected", 0)
hold(sim, "7", 0.9)
check("rumo vai ao selecionado, nao ao intruso",
      arr(sim, "_plane_dir", 0) == 0
      and arr(sim, "_plane_dir", 2) == 3)
for _ in range(6):
    hold2(sim, "M", "8", 0.8)
    if sim.var("_selected") == 2:
        break
check("intruso nunca e selecionado",
      sim.var("_selected") != 2, "sel=%d" % sim.var("_selected"))
freeze(sim)
lives0 = sim.var("_lives")
set_plane(sim, 3, 8, 5, 3, 1)
set_plane(sim, 4, 8, 5, 1, 3)
sim.run(1.0)
check("mesma casa em altitudes diferentes nao colide",
      sim.var("_lives") == lives0
      and arr(sim, "_plane_active", 3) == 1
      and arr(sim, "_plane_active", 4) == 1)
set_plane(sim, 4, 8, 5, 1, 1)
sim.run(3.0)
check("colisao na mesma casa e altitude custa uma vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_crashes") >= 1
      and arr(sim, "_plane_active", 3) == 0
      and arr(sim, "_plane_active", 4) == 0,
      "lives=%d crashes=%d" % (sim.var("_lives"),
                               sim.var("_crashes")))
freeze(sim)
lives0 = sim.var("_lives")
set_plane(sim, 3, 4, 4, 3, 2, fuel=1, wait=1, speed=10)
sim.run(3.0)
check("sem combustivel o aviao cai e custa uma vida",
      sim.var("_lives") == lives0 - 1
      and arr(sim, "_plane_active", 3) == 0)
freeze(sim)
sim.poke("_lives", 3)
lives0 = 3
lost0 = sim.var("_lost")
set_plane(sim, 3, 15, 6, 3, 2, wait=1, speed=10)
sim.run(3.0)
check("sair do radar perde o aviao e uma vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_lost") == lost0 + 1
      and arr(sim, "_plane_active", 3) == 0)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("nova partida restaura nivel e vidas",
      sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_landed") == 0)
freeze(sim)
sim.poke("_lives", 1)
set_plane(sim, 0, 15, 10, 3, 2, wait=1, speed=10)
sim.run(2.5)
check("perder a ultima vida encerra o jogo",
      sim.var("_game_state") == 3 and sim.var("_lives") <= 0,
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.run(2.5)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_lives") == 3)
freeze(sim2)
set_plane(sim2, 0, 1, 10, 3, 2)
sim2.poke("_selected", 0)
hold(sim2, "I", 0.9)
check("joystick cima da rumo norte",
      arr(sim2, "_plane_dir", 0) == 0)
hold(sim2, "Y", 0.9)
check("joystick esquerda da rumo oeste",
      arr(sim2, "_plane_dir", 0) == 1)
hold(sim2, "Q", 0.9)
check("joystick baixo (Q) da rumo sul",
      arr(sim2, "_plane_dir", 0) == 2)
hold(sim2, "1", 0.9)
check("joystick direita da rumo leste",
      arr(sim2, "_plane_dir", 0) == 3)
hold2(sim2, "9", "Q", 0.9)
check("joystick fogo+baixo desce a altitude",
      arr(sim2, "_plane_alt", 0) == 1)
set_plane(sim2, 1, 15, 0, 1, 3)
sim2.run(0.6)
hold2(sim2, "9", "1", 0.9)
check("joystick fogo+direita troca de aviao",
      sim2.var("_selected") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick", sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0, str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
