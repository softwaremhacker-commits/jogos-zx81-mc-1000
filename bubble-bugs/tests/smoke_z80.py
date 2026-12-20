#!/usr/bin/env python3
"""Smoke test do BUBBLE BUGS (troca declarada: W*H*B nao e ZX81,
so Spectrum 48K; substituto Bubble Bugs, Romik, ZX81 16K, 1983)
num emulador Z80. Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta
0x80 simulados, interrupt de 368 Hz, VRAM conferida. Tres
variantes: CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado aqui pois o EMU1000 nao renderiza SG6).
Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda, velocidade 1..10 com travas, partida (onda 1,
4 bolhas, tanque 10), correr 5/8 e bordas, missil gastando
combustivel e estourando bolha (50 pts, estilhacos), bomba
ferindo veiculo e resgate reparando, bomba ferindo a nave-mae,
sem combustivel com resgate abastecendo, voltar a mae e
reabastecer, onda limpa avancando, velocidade 10 mais rapida,
pausa ENTER, abandono T, fim por dano total e, em maquina
fresca, joystick (fogo comeca, direita sobe a velocidade,
esquerda/direita, fogo atira e estoura, ENTER pausa/retoma).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bubble-bugs"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bubble-bugs-sg6-screen.ppm" if SG6 else
    "/tmp/bubble-bugs-mono-screen.ppm" if MONO else
    "/tmp/bubble-bugs-screen.ppm")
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
for name in ("_game_state", "_diff_sel", "_difficulty",
             "_wave", "_score", "_hi_score", "_px", "_py",
             "_fuel", "_damage", "_base_damage", "_bugs_left",
             "_kills", "_deaths", "_shots", "_rescues",
             "_refuels", "_bullet_active", "_paused",
             "_frame_no", "_bomb_timer", "_bug_timer",
             "_invuln", "_rescue_state", "_rescue_x",
             "_bug_x", "_bug_y", "_bug_on", "_bug_vx",
             "_bomb_x", "_bomb_y", "_bomb_on",
             "_debris_x", "_debris_y", "_debris_on",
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


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def freeze(sim):
    sim.poke("_bug_timer", 9999)
    sim.poke("_bomb_timer", 9999)
    sim.poke("_invuln", 9999)


def place(sim, x):
    sim.poke("_px", x)
    sim.poke("_py", 166)


def only_first_bug(sim):
    for i in range(6):
        poke16(sim, "_bug_on", i, 1 if i == 0 else 0)
    sim.poke("_bugs_left", 1)


def pop_first(sim, fire="M"):
    # veiculo sob a primeira bolha, missil de verdade
    freeze(sim)
    poke16(sim, "_bug_x", 0, 60)
    poke16(sim, "_bug_y", 0, 60)
    place(sim, 58)
    hold(sim, fire, 0.3)
    sim.run(1.0)


def wait_game(sim):
    for _ in range(80):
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
sim.press("M"); sim.run(1.0)
check("teclado comeca: escolha da velocidade",
      sim.var("_game_state") == 5
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_diff_sel") == 1)
sim.press("5"); sim.run(0.5)
check("velocidade trava no 1", sim.var("_diff_sel") == 1)
for _ in range(9):
    sim.press("8"); sim.run(0.3)
check("8 sobe a velocidade ate 10", sim.var("_diff_sel") == 10,
      "vel=%d" % sim.var("_diff_sel"))
sim.press("8"); sim.run(0.5)
check("velocidade trava no 10", sim.var("_diff_sel") == 10)
for _ in range(9):
    sim.press("5"); sim.run(0.3)
check("5 volta a velocidade 1", sim.var("_diff_sel") == 1)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("partida: onda 1, 4 bolhas, tanque 10, sem dano",
      sim.var("_game_state") == 2 and sim.var("_wave") == 1
      and sim.var("_bugs_left") == 4
      and sim.var("_fuel") == 10
      and sim.var("_damage") == 0
      and sim.var("_base_damage") == 0
      and sim.var("_score") == 0
      and sim.var("_difficulty") == 1,
      "bolhas=%d" % sim.var("_bugs_left"))
# previa com missil no ar rumo as bolhas
freeze(sim); place(sim, 58)
hold(sim, "M", 0.6)
save_images(sim, PPM, PREVIEW)
sim.run(1.0)
# correr pela base 8/5 e bordas
freeze(sim); place(sim, 58)
hold(sim, "8", 0.4)
check("8 corre para a direita", sim.var("_px") > 58,
      "px=%d" % sim.var("_px"))
freeze(sim); place(sim, 58)
hold(sim, "5", 0.4)
check("5 corre para a esquerda", sim.var("_px") < 58,
      "px=%d" % sim.var("_px"))
freeze(sim); place(sim, 114)
hold(sim, "8", 0.5)
check("borda direita segura o veiculo", sim.var("_px") == 114,
      "px=%d" % sim.var("_px"))
# missil gasta 1 de combustivel e estoura bolha: 50 pts
freeze(sim)
sim.poke("_fuel", 10)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
left0 = sim.var("_bugs_left"); shots0 = sim.var("_shots")
pop_first(sim)
debris = sum(1 for i in range(4)
             if sim.m.memory[symbols["_debris_on"] + i * 2])
check("missil estoura bolha, vale 50 e gasta combustivel",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 50
      and sim.var("_bugs_left") == left0 - 1
      and sim.var("_shots") > shots0
      and sim.var("_fuel") == 9,
      "score=%d fuel=%d" % (sim.var("_score"), sim.var("_fuel")))
check("bolha estourada solta estilhacos", debris >= 1,
      "estilhacos=%d" % debris)
# bomba fere o veiculo: resgate vem e repara 1 dos 2
freeze(sim); place(sim, 58)
sim.poke("_invuln", 0)
sim.poke("_damage", 0)
poke16(sim, "_bomb_on", 0, 1)
poke16(sim, "_bomb_x", 0, 62)
poke16(sim, "_bomb_y", 0, 164)
resc0 = sim.var("_rescues")
sim.run(1.0)
check("bomba fere o veiculo e chama o resgate",
      sim.var("_damage") == 2
      and sim.var("_rescues") == resc0 + 1
      and sim.var("_rescue_state") != 0,
      "dano=%d resgate=%d" % (sim.var("_damage"),
                              sim.var("_rescue_state")))
sim.run(4.0)
check("resgate repara 1 ponto e volta a mae",
      sim.var("_damage") == 1
      and sim.var("_rescue_state") == 0,
      "dano=%d resgate=%d" % (sim.var("_damage"),
                              sim.var("_rescue_state")))
# bomba fere a nave-mae
freeze(sim); place(sim, 70)
bd0 = sim.var("_base_damage")
poke16(sim, "_bomb_on", 0, 1)
poke16(sim, "_bomb_x", 0, 8)
poke16(sim, "_bomb_y", 0, 160)
sim.run(1.5)
check("bomba fere a nave-mae",
      sim.var("_base_damage") == bd0 + 1,
      "mae=%d" % sim.var("_base_damage"))
# sem combustivel longe da mae: resgate abastece
freeze(sim); place(sim, 70)
sim.poke("_fuel", 0)
sim.poke("_damage", 0)
resc0 = sim.var("_rescues")
sim.run(5.0)
check("tanque seco chama resgate que abastece",
      sim.var("_rescues") == resc0 + 1
      and sim.var("_fuel") == 5
      and sim.var("_rescue_state") == 0,
      "fuel=%d" % sim.var("_fuel"))
# voltar a mae reabastece ate 10
freeze(sim); place(sim, 30)
sim.poke("_fuel", 3)
ref0 = sim.var("_refuels")
hold(sim, "5", 0.8)
sim.run(0.5)
check("encostar na mae reabastece ate 10",
      sim.var("_fuel") == 10
      and sim.var("_refuels") == ref0 + 1
      and sim.var("_px") == 20,
      "fuel=%d px=%d" % (sim.var("_fuel"), sim.var("_px")))
# velocidade 10: bolhas andam mais rapido (periodo menor)
freeze(sim); place(sim, 58)
sim.poke("_difficulty", 1)
sim.poke("_bug_timer", 1)
sim.run(0.5)
period1 = sim.var("_bug_timer")
sim.poke("_difficulty", 10)
sim.poke("_bug_timer", 1)
sim.run(0.5)
check("velocidade 10 move as bolhas mais rapido",
      sim.var("_bug_timer") < period1,
      "periodo %d -> %d" % (period1, sim.var("_bug_timer")))
sim.poke("_difficulty", 1)
# limpar a onda avanca com bonus
freeze(sim)
sim.poke("_wave", 1)
sim.poke("_fuel", 10)
only_first_bug(sim)
score0 = sim.var("_score")
pop_first(sim); wait_game(sim)
check("onda limpa avanca: onda 2 com 5 bolhas e bonus",
      sim.var("_wave") == 2
      and sim.var("_bugs_left") == 5
      and sim.var("_score") == score0 + 50 + 100
      and sim.var("_game_state") == 2,
      "onda=%d bolhas=%d score=%d/%d"
      % (sim.var("_wave"), sim.var("_bugs_left"),
         sim.var("_score"), score0))
# pausa, retomada e abandono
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
# fim de jogo: dano total no veiculo
sim.press("M"); sim.run(0.8)
sim.press("M"); sim.run(1.0); wait_game(sim)
freeze(sim); place(sim, 58)
sim.poke("_damage", 5)
sim.poke("_invuln", 0)
poke16(sim, "_bomb_on", 0, 1)
poke16(sim, "_bomb_x", 0, 62)
poke16(sim, "_bomb_y", 0, 164)
sim.run(3.0)
check("dano total destroi o veiculo e encerra",
      sim.var("_game_state") == 3
      and sim.var("_damage") >= 6,
      "state=%d dano=%d" % (sim.var("_game_state"),
                            sim.var("_damage")))
sim.run(2.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca, velocidade, corre, atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 5
      and sim2.var("_control_joystick_mode") == 1)
sim2.press("1"); sim2.run(0.5)
check("joystick direita sobe a velocidade",
      sim2.var("_diff_sel") == 2)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("partida pelo joystick na velocidade 2",
      sim2.var("_game_state") == 2
      and sim2.var("_difficulty") == 2
      and sim2.var("_bugs_left") == 4
      and sim2.var("_fuel") == 10)
freeze(sim2); place(sim2, 58)
hold(sim2, "Y", 0.4)
check("joystick esquerda corre", sim2.var("_px") < 58,
      "px=%d" % sim2.var("_px"))
freeze(sim2); place(sim2, 58)
hold(sim2, "1", 0.4)
check("joystick direita corre", sim2.var("_px") > 58,
      "px=%d" % sim2.var("_px"))
score0 = sim2.var("_score"); kills0 = sim2.var("_kills")
pop_first(sim2, fire="9")
check("fogo do joystick atira e estoura bolha",
      sim2.var("_kills") == kills0 + 1
      and sim2.var("_score") == score0 + 50
      and sim2.var("_fuel") == 9)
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
