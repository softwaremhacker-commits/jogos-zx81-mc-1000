#!/usr/bin/env python3
"""Smoke test do Traffic ZX81 (troca declarada: Bruce
Lee nao tem edicao ZX81 confirmada, saiu para ZX
Spectrum e outros; Traffic 1984 ZX81, atravessar
faixas de veiculos subindo pelos vaos, ser atingido
encerra, descer tira pontos, 3 niveis, velocidade
1 mais rapida). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta 0x80 simulados, interrupt
de 368 Hz, VRAM conferida. Tres variantes: CG6
(0x98), RG6/HGR mono (0x9E) e SG6 (0x60, renderizado
aqui pois o EMU1000 nao renderiza SG6). Roteiro
digitado de verdade na matriz, mesmo nas tres
versoes: titulo, V nivel, B velocidade, ajuda,
partida pelo teclado, lados, subir pontuando, descer
tirando pontos, veiculos andando, pausa, travessia
para a tela 2 (fileira ajustada por poke so para
encurtar), atropelamento e fim de jogo, recomeco,
abandono A e, em maquina fresca, joystick (fogo
comeca, Y/1 lados, I sobe, Q desce, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "traffic"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/traffic-sg6-screen.ppm" if SG6 else
    "/tmp/traffic-mono-screen.ppm" if MONO else
    "/tmp/traffic-screen.ppm")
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
             "_paused", "_frame_no", "_skill",
             "_speed_no", "_player_x", "_player_row",
             "_screen_no", "_crossings", "_veh_x",
             "_veh_count", "_control_joystick_mode",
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
    # segura mais que nas sequencias de acao: a vista
    # 3D redesenha a cada passo e a tecla precisa
    # continuar apertada ate a proxima varredura (a
    # SG6 desenha mais devagar, segura um pouco mais)
    hold(sim, ch, 1.0 if SG6 else 0.8)
    sim.run(0.5)





def veh0(sim):
    v = sim.var_idx("_veh_x", 0) | (sim.var_idx("_veh_x", 1) << 8)
    return v - 0x10000 if v & 0x8000 else v


def tap_short(sim, ch):
    # toque curto: segurar sobe/desce varias faixas
    hold(sim, ch, 0.45 if SG6 else 0.35)
    sim.run(0.4)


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

tap(sim, "V")
check("V nivel 2", sim.var("_skill") == 2)
tap(sim, "V"); tap(sim, "V")
check("V volta ao nivel 1", sim.var("_skill") == 1)
tap(sim, "B")
check("B velocidade 4", sim.var("_speed_no") == 4)
for _ in range(6):
    tap(sim, "B")
check("B volta a velocidade 1", sim.var("_speed_no") == 1)
tap(sim, "B"); tap(sim, "B")
check("B velocidade 3", sim.var("_speed_no") == 3)

tap(sim, "H")
sim.run(1.0)
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
sim.run(1.0)
check("volta da ajuda", sim.var("_game_state") == 0)

tap(sim, "M")
wait_game(sim)
check("partida pelo teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_player_row") == 0
      and sim.var("_score") == 0
      and sim.var("_screen_no") == 1
      and sim.var("_veh_count") >= 16,
      "veiculos=%d" % sim.var("_veh_count"))

x0 = sim.var("_player_x")
hold(sim, "5", 1.2); sim.run(0.3)
check("5 anda para a esquerda", sim.var("_player_x") < x0,
      "%d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold(sim, "8", 1.2); sim.run(0.3)
check("8 anda para a direita", sim.var("_player_x") > x1,
      "%d->%d" % (x1, sim.var("_player_x")))

# sobe para a primeira faixa num vao: espera o veiculo
# da faixa de baixo sair de cima do jogador
for _ in range(40):
    vx = veh0(sim)
    px = sim.var("_player_x")
    if vx > px + 30 or vx + 30 < px:
        break
    sim.run(0.5)
tap_short(sim, "7")
check("7 sobe e pontua", sim.var("_player_row") == 1
      and sim.var("_score") == 10,
      "fileira=%d pontos=%d" % (sim.var("_player_row"),
                                sim.var("_score")))
save_images(sim, PPM, PREVIEW)
tap_short(sim, "6")
check("6 desce e tira pontos", sim.var("_player_row") == 0
      and sim.var("_score") == 0,
      "fileira=%d pontos=%d" % (sim.var("_player_row"),
                                sim.var("_score")))

v_before = veh0(sim)
sim.run(2.0)
check("veiculos andam", veh0(sim) != v_before,
      "%d->%d" % (v_before, veh0(sim)))
check("sem violacao de direcao AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

tap(sim, "\n")
frozen = sim.var("_frame_no")
sim.run(1.5)
check("ENTER pausa", sim.var("_paused") == 1
      and sim.var("_frame_no") == frozen)
tap(sim, "\n")
sim.run(1.0)
check("ENTER retoma", sim.var("_paused") == 0
      and sim.var("_frame_no") > frozen)

# travessia: poke na ultima faixa so para encurtar,
# a subida final e pela tecla de verdade
sim.poke("_player_row", 8)
sim.poke("_player_x", 4)
tap_short(sim, "7")
check("travessia para a tela 2", sim.var("_screen_no") == 2
      and sim.var("_crossings") == 1
      and sim.var("_player_row") == 0
      and sim.var("_score") >= 100,
      "tela=%d pontos=%d" % (sim.var("_screen_no"),
                             sim.var("_score")))

# atropelamento: entra na faixa de baixo sobre um veiculo
sim.poke("_player_row", 1)
sim.poke("_player_x", max(0, min(120, veh0(sim) + 4)))
for _ in range(20):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
check("atropelamento encerra o jogo",
      sim.var("_game_state") == 3
      and sim.var("_hi_score") >= 100,
      "estado=%d recorde=%d" % (sim.var("_game_state"),
                                sim.var("_hi_score")))

sim.run(2.0)
tap(sim, "M")
sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M")
wait_game(sim)
check("recomeco limpo", sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_screen_no") == 1
      and sim.var("_player_row") == 0)
tap(sim, "A")
sim.run(1.0)
check("A abandona", sim.var("_game_state") == 0)

# joystick em maquina fresca: fogo comeca
sim = Sim()
sim.run(3.0)
tap(sim, "9")
wait_game(sim)
check("fogo comeca no joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
x0 = sim.var("_player_x")
hold(sim, "Y", 1.2); sim.run(0.3)
check("joystick esquerda (Y)", sim.var("_player_x") < x0)
x1 = sim.var("_player_x")
hold(sim, "1", 1.2); sim.run(0.3)
check("joystick direita (1)", sim.var("_player_x") > x1)
for _ in range(40):
    vx = veh0(sim)
    px = sim.var("_player_x")
    if vx > px + 30 or vx + 30 < px:
        break
    sim.run(0.5)
tap_short(sim, "I")
check("joystick cima (I) sobe e pontua",
      sim.var("_player_row") == 1 and sim.var("_score") == 10)
tap_short(sim, "Q")
check("joystick baixo (Q) desce e tira pontos",
      sim.var("_player_row") == 0 and sim.var("_score") == 0)
tap(sim, "\n")
check("ENTER pausa no joystick", sim.var("_paused") == 1)
tap(sim, "\n")
check("ENTER retoma no joystick", sim.var("_paused") == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
