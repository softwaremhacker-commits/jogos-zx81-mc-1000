#!/usr/bin/env python3
"""Smoke test do ANT ATTACK num emulador Z80 (mesmo harness
do conjunto): binario em 0x0100, entrada 0x0200, AY e porta
0x80 simulados, interrupt 368 Hz, VRAM conferida. CG6
(0x98), mono RG6 (0x9E) e SG6 (0x60; EMU1000 nao renderiza
SG6, decodificado aqui). Roteiro na matriz, mesmo nas tres
versoes: titulo, escolha menina/menino, ajuda, inicio pelo
teclado no portao (relogio 1001, saude 100, 20 granadas),
movimentos, bloco bloqueia, parceiro segue ao chegar
perto, fuga pelo portao pontuando tempo x resgate, granada
mata formiga (+50) e fere humano perto, sem granadas,
mordida -25, morte volta ao portao com relogio correndo,
relogio zerou encerra, pausa, T, e joystick em maquina
fresca (fogo comeca/move/granada, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ant-attack"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ant-attack-sg6-screen.ppm" if SG6 else
    "/tmp/ant-attack-mono-screen.ppm" if MONO else
    "/tmp/ant-attack-screen.ppm")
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
for name in ("_game_state", "_level", "_health", "_score",
             "_hi_score", "_px", "_py", "_cap_x", "_cap_y",
             "_has_cap", "_grenades", "_time_left", "_kills",
             "_rescues", "_deaths", "_throws", "_blast_kills",
             "_completed", "_paused", "_frame_no",
             "_ant_count", "_ai_timer", "_msg_code",
             "_gx", "_gy", "_gstun", "_grid",
             "_player_girl", "_face_dx", "_face_dy",
             "_invuln", "_medal",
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
    sim.poke_idx("_grid", 15 * GW + 1, 3)   # portao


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
    sim.poke("_ant_count", 1)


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
sim.press("G"); sim.run(1.0)
check("G escolhe a menina", sim.var("_player_girl") == 1)
sim.press("B"); sim.run(1.0)
check("B escolhe o menino", sim.var("_player_girl") == 0)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca no portao, relogio/saude/granadas",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_health") == 100
      and sim.var("_grenades") == 20
      and sim.var("_px") == 1 and sim.var("_py") == 15
      and sim.var("_has_cap") == 0
      and sim.var("_ant_count") == 2
      and 900 < sim.var("_time_left") <= 1001,
      "relogio=%d formigas=%d" % (sim.var("_time_left"),
                                  sim.var("_ant_count")))
sim.run(2.0)
save_images(sim, PPM, PREVIEW)
for ch, axis, delta, nome in (("8", "_px", 1, "8 direita"),
                              ("5", "_px", -1, "5 esquerda"),
                              ("7", "_py", -1, "7 sobe"),
                              ("6", "_py", 1, "6 desce")):
    clear_grid(sim); freeze(sim)
    sim.poke("_has_cap", 0)
    sim.poke("_cap_x", 26); sim.poke("_cap_y", 1)
    sim.poke("_invuln", 9999)
    place(sim, 10, 8)
    hold(sim, ch, 0.4)
    v = sim.var(axis)
    check(nome, (v > 10 if delta > 0 and axis == "_px" else
                 v < 10 if axis == "_px" else
                 v > 8 if delta > 0 else v < 8),
          "%s=%d" % (axis, v))
clear_grid(sim); freeze(sim)
set_cell(sim, 11, 8, 1)
place(sim, 10, 8)
hold(sim, "8", 0.5)
check("bloco bloqueia o passo", sim.var("_px") == 10,
      "px=%d" % sim.var("_px"))
# parceiro segue ao chegar a 3 celulas, sem precisar encostar
clear_grid(sim); freeze(sim)
place(sim, 10, 8)
sim.poke("_cap_x", 14); sim.poke("_cap_y", 8)
sim.poke("_has_cap", 0)
hold(sim, "8", 0.5)
check("perto do parceiro ele segue voce",
      sim.var("_has_cap") == 1 and sim.var("_px") >= 11,
      "px=%d cap=%d" % (sim.var("_px"), sim.var("_cap_x")))
place(sim, 10, 8)
sim.poke("_cap_x", 11); sim.poke("_cap_y", 8)
sim.poke("_has_cap", 1)
hold(sim, "5", 0.5)
check("parceiro segue celula a celula",
      sim.var("_px") < 10
      and sim.var("_cap_x") == sim.var("_px") + 1
      and sim.var("_cap_y") == 8,
      "px=%d cap=%d,%d" % (sim.var("_px"), sim.var("_cap_x"),
                           sim.var("_cap_y")))
# fuga pelo portao: pontos = relogio restante x resgate
clear_grid(sim); freeze(sim)
place(sim, 2, 15)
sim.poke("_cap_x", 3); sim.poke("_cap_y", 15)
sim.poke("_has_cap", 1)
sim.poke("_time_left", 500)
score0 = sim.var("_score"); level0 = sim.var("_level")
resc0 = sim.var("_rescues")
hold(sim, "5", 0.6)
sim.run(3.5); wait_game(sim)
check("sair pelo portao pontua tempo x resgate e avanca",
      sim.var("_rescues") == resc0 + 1
      and sim.var("_level") == level0 + 1
      and sim.var("_score") >= score0 + 400
      and sim.var("_game_state") == 2
      and sim.var("_has_cap") == 0
      and sim.var("_time_left") > 900,
      "score=%d/%d level=%d relogio=%d"
      % (sim.var("_score"), score0, sim.var("_level"),
         sim.var("_time_left")))
# granada na direcao encarada mata formiga: +50, gasta 1
clear_grid(sim); freeze(sim)
place(sim, 10, 8, 13, 8)
poke_arr(sim, "_gstun", 0, 0)
sim.poke("_face_dx", 1); sim.poke("_face_dy", 0)
sim.poke("_grenades", 20); sim.poke("_health", 100)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
hold(sim, "M", 0.3)
check("granada mata formiga e vale 50",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 50
      and sim.var("_grenades") == 19
      and sim.var("_health") == 100,
      "score=%d/%d gran=%d" % (sim.var("_score"), score0,
                               sim.var("_grenades")))
# granada perto fere o humano (-50)
clear_grid(sim); freeze(sim)
place(sim, 10, 8, 26, 1)
sim.poke("_face_dx", 1); sim.poke("_face_dy", 0)
set_cell(sim, 11, 8, 1)     # explosao encostada no jogador
sim.poke("_health", 100); sim.poke("_grenades", 5)
sim.run(1.5)
hold(sim, "M", 0.3); sim.run(3.0)
check("granada tambem fere humano perto",
      sim.var("_health") == 50 and sim.var("_grenades") == 4,
      "saude=%d gran=%d face=%d,%d px=%d,%d cell=%d" % (sim.var("_health"),sim.var("_grenades"),sim.var("_face_dx"),sim.var("_face_dy"),sim.var("_px"),sim.var("_py"),sim.var_idx("_grid",8*28+11)))
# sem granadas nao joga
sim.poke("_grenades", 0)
throws0 = sim.var("_throws")
sim.run(1.5)
hold(sim, "M", 0.3)
check("sem granadas nao joga",
      sim.var("_throws") == throws0
      and sim.var("_grenades") == 0)
# mordida: -25 de saude, formiga recua
clear_grid(sim)
place(sim, 10, 8, 11, 8)
poke_arr(sim, "_gstun", 0, 0)
sim.poke("_ai_timer", 1)
sim.poke("_health", 100); sim.poke("_invuln", 0)
sim.poke("_has_cap", 0)
sim.run(2.0)
check("mordida tira 25 de saude",
      sim.var("_health") == 75
      and sim.var("_game_state") == 2,
      "saude=%d gran=%d face=%d,%d px=%d,%d cell=%d" % (sim.var("_health"),sim.var("_grenades"),sim.var("_face_dx"),sim.var("_face_dy"),sim.var("_px"),sim.var("_py"),sim.var_idx("_grid",8*28+11)))
# morte: volta ao portao, saude/granadas cheias, relogio corre
clear_grid(sim); freeze(sim)
place(sim, 10, 8, 26, 1)
sim.poke("_health", 50); sim.poke("_grenades", 3)
sim.poke("_time_left", 400)
set_cell(sim, 11, 8, 1)
sim.poke("_face_dx", 1); sim.poke("_face_dy", 0)
deaths0 = sim.var("_deaths")
sim.run(1.5)
hold(sim, "M", 0.4)
sim.run(3.0); wait_game(sim)
check("morrer volta ao portao e o relogio continua",
      sim.var("_deaths") == deaths0 + 1
      and sim.var("_px") == 1 and sim.var("_py") == 15
      and sim.var("_health") == 100
      and sim.var("_grenades") == 20
      and 300 < sim.var("_time_left") < 400
      and sim.var("_game_state") == 2,
      "relogio=%d px=%d" % (sim.var("_time_left"),
                            sim.var("_px")))
# relogio zerou: fim de jogo
freeze(sim)
sim.poke("_time_left", 2)
sim.run(3.0)
check("relogio zerou encerra o jogo",
      sim.var("_game_state") == 3
      and sim.var("_time_left") == 0)
sim.run(2.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0, "state=%d" % sim.var("_game_state"))
# nova partida p/ pausa e abandono
sim.press("M"); sim.run(1.0); wait_game(sim)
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
    sim2.poke("_has_cap", 0)
    sim2.poke("_cap_x", 26); sim2.poke("_cap_y", 1)
    sim2.poke("_invuln", 9999)
    place(sim2, 10, 8, 26, 15)
    hold(sim2, ch, 0.4)
    check(nome, cond(sim2.var(axis)),
          "%s=%d" % (axis, sim2.var(axis)))
clear_grid(sim2); freeze(sim2)
place(sim2, 10, 8, 13, 8)
poke_arr(sim2, "_gstun", 0, 0)
sim2.poke("_face_dx", 1); sim2.poke("_face_dy", 0)
kills0 = sim2.var("_kills")
hold(sim2, "9", 0.3)
check("fogo do joystick joga granada e mata",
      sim2.var("_kills") == kills0 + 1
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
