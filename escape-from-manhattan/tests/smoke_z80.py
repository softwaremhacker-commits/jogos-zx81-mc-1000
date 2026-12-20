#!/usr/bin/env python3
"""Smoke test do binario do ESCAPE FROM MANHATTAN num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (escape-from-manhattan, porta 0x98), fiel monocromatica RG6/HGR
256x192 (escape-from-manhattan-mono, porta 0x9E) e blocos SG6 64x48
(escape-from-manhattan-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao
do registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado no
planador, movimentos 5/8/7/6, predio bloqueando, documento
(+100), resgate do presidente (+500) seguindo o agente,
fuga pelo planador com bonus de tempo e nivel seguinte,
tiro atordoando guarda alinhado (+200), sem municao,
guarda encostando (vida), tempo esgotado (vida), pausa
com ENTER, abandono com T e, em maquina fresca, joystick
(fogo comeca, move nas quatro direcoes com Q descendo,
fogo atira e atordoa, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "escape-from-manhattan"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/escape-from-manhattan-sg6-screen.ppm" if SG6 else
    "/tmp/escape-from-manhattan-mono-screen.ppm" if MONO else
    "/tmp/escape-from-manhattan-screen.ppm")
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
for name in ("_game_state", "_level", "_lives", "_score",
             "_hi_score", "_px", "_py", "_pres_x", "_pres_y",
             "_has_pres", "_ammo", "_time_left", "_docs",
             "_rescues", "_deaths", "_shots", "_stuns",
             "_completed", "_paused", "_frame_no",
             "_guard_count", "_ai_timer", "_msg_code",
             "_gx", "_gy", "_gstun", "_grid",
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
    sim.run(0.2)


GW, GH = 28, 17


def clear_grid(sim):
    for i in range(GW * GH):
        sim.poke_idx("_grid", i, 0)
    sim.poke_idx("_grid", 15 * GW + 1, 3)   # planador


def set_cell(sim, x, y, v):
    sim.poke_idx("_grid", y * GW + x, v)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def freeze(sim):
    sim.poke("_ai_timer", 9999)
    for i in range(5):
        poke_arr(sim, "_gstun", i, 9999)


def place(sim, px, py, gx=26, gy=1):
    sim.poke("_px", px); sim.poke("_py", py)
    poke_arr(sim, "_gx", 0, gx); poke_arr(sim, "_gy", 0, gy)
    sim.poke("_guard_count", 1)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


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
check("teclado comeca no planador, 3 vidas, 6 municoes",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_ammo") == 6
      and sim.var("_px") == 1 and sim.var("_py") == 15
      and sim.var("_has_pres") == 0
      and sim.var("_guard_count") == 2
      and sim.var("_time_left") > 100,
      "tempo=%d guardas=%d" % (sim.var("_time_left"),
                               sim.var("_guard_count")))
save_images(sim, PPM, PREVIEW)
# movimentos 5/8/7/6 em grade limpa
for ch, axis, delta, nome in (("8", "_px", 1, "8 direita"),
                              ("5", "_px", -1, "5 esquerda"),
                              ("7", "_py", -1, "7 sobe"),
                              ("6", "_py", 1, "6 desce")):
    clear_grid(sim); freeze(sim)
    sim.poke("_has_pres", 0)
    sim.poke("_pres_x", 26); sim.poke("_pres_y", 1)
    place(sim, 10, 8)
    hold(sim, ch, 0.4)
    v = sim.var(axis)
    check(nome, (v > 10 if delta > 0 and axis == "_px" else
                 v < 10 if axis == "_px" else
                 v > 8 if delta > 0 else v < 8),
          "%s=%d" % (axis, v))
# predio bloqueia
clear_grid(sim); freeze(sim)
set_cell(sim, 11, 8, 1)
place(sim, 10, 8)
hold(sim, "8", 0.5)
check("predio bloqueia o passo", sim.var("_px") == 10,
      "px=%d" % sim.var("_px"))
# documento +100
clear_grid(sim); freeze(sim)
set_cell(sim, 11, 8, 2)
place(sim, 10, 8)
score0 = sim.var("_score"); docs0 = sim.var("_docs")
hold(sim, "8", 0.6)
check("documento vale 100",
      sim.var("_docs") == docs0 + 1
      and sim.var("_score") == score0 + 100,
      "score=%d/%d" % (sim.var("_score"), score0))
# presidente +500 e segue o agente
clear_grid(sim); freeze(sim)
place(sim, 10, 8)
sim.poke("_pres_x", 11); sim.poke("_pres_y", 8)
sim.poke("_has_pres", 0)
score0 = sim.var("_score")
hold(sim, "8", 0.6)
check("resgatar o presidente vale 500",
      sim.var("_has_pres") == 1
      and sim.var("_score") == score0 + 500,
      "score=%d/%d px=%d" % (sim.var("_score"), score0,
                             sim.var("_px")))
place(sim, 10, 8)
sim.poke("_pres_x", 11); sim.poke("_pres_y", 8)
hold(sim, "5", 0.5)
check("presidente segue o agente",
      sim.var("_px") < 10
      and sim.var("_pres_x") == sim.var("_px") + 1
      and sim.var("_pres_y") == 8,
      "px=%d pres=%d,%d" % (sim.var("_px"), sim.var("_pres_x"),
                            sim.var("_pres_y")))
# fuga pelo planador: +1000 e bonus de tempo, nivel seguinte
clear_grid(sim); freeze(sim)
place(sim, 2, 15)
sim.poke("_pres_x", 3); sim.poke("_pres_y", 15)
sim.poke("_has_pres", 1)
sim.poke("_time_left", 100)
score0 = sim.var("_score"); level0 = sim.var("_level")
resc0 = sim.var("_rescues")
hold(sim, "5", 0.6)
sim.run(3.5); wait_game(sim)
check("voltar ao planador escapa e sobe de nivel",
      sim.var("_rescues") == resc0 + 1
      and sim.var("_level") == level0 + 1
      and sim.var("_score") >= score0 + 1400
      and sim.var("_game_state") == 2
      and sim.var("_has_pres") == 0,
      "score=%d/%d level=%d" % (sim.var("_score"), score0,
                                sim.var("_level")))
# tiro atordoa guarda alinhado: +200, gasta municao
clear_grid(sim); freeze(sim)
place(sim, 10, 8, 16, 8)
poke_arr(sim, "_gstun", 0, 0)
sim.poke("_ammo", 6)
score0 = sim.var("_score"); stuns0 = sim.var("_stuns")
hold(sim, "M", 0.3)
check("tiro atordoa guarda alinhado e vale 200",
      sim.var("_stuns") == stuns0 + 1
      and sim.var("_score") == score0 + 200
      and sim.var("_ammo") == 5
      and var_arr(sim, "_gstun", 0) > 0,
      "score=%d/%d mun=%d" % (sim.var("_score"), score0,
                              sim.var("_ammo")))
# sem municao nao atira
sim.poke("_ammo", 0)
shots0 = sim.var("_shots")
sim.run(0.6)
hold(sim, "M", 0.3)
check("sem municao o tiro nao sai",
      sim.var("_shots") == shots0 and sim.var("_ammo") == 0)
# guarda encosta: perde vida e volta ao planador
clear_grid(sim)
sim.poke("_lives", 3)
place(sim, 10, 8, 11, 8)
poke_arr(sim, "_gstun", 0, 0)
sim.poke("_ai_timer", 1)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(2.5); wait_game(sim)
check("guarda encosta: perde vida e recomeca no planador",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_px") == 1 and sim.var("_py") == 15
      and sim.var("_game_state") == 2,
      "lives=%d px=%d" % (sim.var("_lives"), sim.var("_px")))
# tempo esgotado custa vida
freeze(sim)
sim.poke("_time_left", 1)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(3.0); wait_game(sim)
check("tempo esgotado custa uma vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_time_left") > 60,
      "lives=%d tempo=%d" % (sim.var("_lives"),
                             sim.var("_time_left")))
# pausa e retomada com ENTER
freeze(sim)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca, move nas 4 direcoes, atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_px") == 1)
for ch, axis, nome, cond in (
        ("Y", "_px", "joystick esquerda", lambda v: v < 10),
        ("1", "_px", "joystick direita", lambda v: v > 10),
        ("I", "_py", "joystick sobe", lambda v: v < 8),
        ("Q", "_py", "joystick desce (Q)", lambda v: v > 8)):
    clear_grid(sim2); freeze(sim2)
    sim2.poke("_has_pres", 0)
    sim2.poke("_pres_x", 26); sim2.poke("_pres_y", 1)
    place(sim2, 10, 8, 26, 15)
    hold(sim2, ch, 0.4)
    check(nome, cond(sim2.var(axis)),
          "%s=%d" % (axis, sim2.var(axis)))
clear_grid(sim2); freeze(sim2)
place(sim2, 10, 8, 16, 8)
poke_arr(sim2, "_gstun", 0, 0)
stuns0 = sim2.var("_stuns")
hold(sim2, "9", 0.3)
check("fogo do joystick atira e atordoa",
      sim2.var("_stuns") == stuns0 + 1
      and sim2.var("_paused") == 0)
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick",
      sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
