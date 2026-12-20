#!/usr/bin/env python3
"""Smoke test do TENNIS ZX81 (troca declarada: Ms.
Pac-Man nao tem edicao ZX81 confirmada, e do ZX
Spectrum 48K; Tennis 1984 Loriciels ZX81 16K, clone
de Pong com pontos do tenis, 2 jogadores no teclado,
velocidade e 3/5 sets). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta 0x80 simulados, interrupt
de 368 Hz, VRAM conferida. Tres variantes: CG6
(0x98), RG6/HGR mono (0x9E) e SG6 (0x60, renderizado
aqui pois o EMU1000 nao renderiza SG6). Roteiro
digitado de verdade na matriz, mesmo nas tres
versoes: titulo, opcoes T/B/V, ajuda, partida pelo
teclado, P1 nas quatro direcoes, saque, CPU rebate,
P1 devolve seguindo a bola, ponto, deuce/vantagem/
game com saque trocando (placar ajustado por poke
so para encurtar), CPU saca sozinha, set e partida,
recomeco, 2P com O/P, pausa, abandono A e, em
maquina fresca, joystick (fogo comeca e saca,
Y/1/I/Q movem, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tennis-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tennis-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/tennis-zx81-mono-screen.ppm" if MONO else
    "/tmp/tennis-zx81-screen.ppm")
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
for name in ("_game_state", "_score", "_paused",
             "_frame_no", "_players", "_sets_to_win",
             "_speed_opt", "_p1_x", "_p1_y", "_p2_x",
             "_p2_y", "_ball_x", "_ball_y", "_ball_vx",
             "_ball_vy", "_serving", "_server", "_pts1",
             "_pts2", "_games1", "_games2", "_sets1",
             "_sets2", "_hits", "_points_played",
             "_winner", "_substate", "_serve_timer",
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



def wait_until(sim, name, value, timeout=8.0):
    t = 0.0
    while t < timeout:
        if sim.var(name) == value:
            return True
        sim.run(0.2)
        t += 0.2
    return sim.var(name) == value


def force_point_p1(sim):
    """Poke so para encurtar: bola ja passando pelo P2."""
    before = sim.var("_points_played")
    sim.poke("_substate", 0)
    sim.poke("_serving", 0)
    sim.poke("_p2_x", 16)
    sim.poke("_ball_x", 100)
    sim.poke("_ball_y", 40)
    sim.poke("_ball_vx", 0)
    sim.poke("_ball_vy", -3)
    for _ in range(40):
        if sim.var("_points_played") > before:
            return True
        sim.run(0.1)
    return sim.var("_points_played") > before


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

tap(sim, "T")
check("opcao 2P", sim.var("_players") == 2)
tap(sim, "T")
check("opcao 1P CPU", sim.var("_players") == 1)
tap(sim, "B")
check("opcao melhor de 5", sim.var("_sets_to_win") == 3)
tap(sim, "B")
check("opcao melhor de 3", sim.var("_sets_to_win") == 2)
tap(sim, "V")
check("opcao velocidade 3", sim.var("_speed_opt") == 3)
tap(sim, "V")
tap(sim, "V")
check("opcao velocidade 2", sim.var("_speed_opt") == 2)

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
      and sim.var("_players") == 1
      and sim.var("_serving") == 1
      and sim.var("_server") == 1
      and sim.var("_pts1") == 0 and sim.var("_pts2") == 0,
      "saque=%d servidor=%d" % (sim.var("_serving"),
                                sim.var("_server")))

x0 = sim.var("_p1_x")
hold(sim, "5", 0.4)
check("P1 esquerda", sim.var("_p1_x") < x0)
hold(sim, "8", 0.8)
check("P1 direita", sim.var("_p1_x") > x0)
y0 = sim.var("_p1_y")
hold(sim, "7", 0.4)
check("P1 sobe a rede", sim.var("_p1_y") < y0)
hold(sim, "6", 0.8)
check("P1 volta ao fundo", sim.var("_p1_y") > y0)

# recentra o P1 com realimentacao da RAM e saca reto
hold(sim, "6", 0.5)
for _ in range(40):
    if abs(sim.var("_p1_x") - 52) <= 3:
        break
    hold(sim, "5" if sim.var("_p1_x") > 52 else "8", 0.06)
tap(sim, "M")
check("saque P1", sim.var("_serving") == 0
      and sim.var("_ball_vy") < 0,
      "vy=%d" % sim.var("_ball_vy"))

# CPU rebate o saque e o P1 devolve seguindo a bola
for _ in range(100):
    if sim.var("_hits") >= 1:
        break
    sim.run(0.1)
check("CPU rebateu", sim.var("_hits") >= 1
      and sim.var("_ball_vy") > 0,
      "rebatidas=%d" % sim.var("_hits"))
for _ in range(60):
    if 80 <= sim.var("_ball_y") <= 120:
        break
    sim.run(0.05)
for _ in range(60):   # espera um quadro completo p/ a foto
    if SG6 and sim.colors()[3] > 0:
        break
    if MONO and sim.pixel(sim.var("_p1_x") + 4,
                          sim.var("_p1_y") + 1) == 0:
        break
    if not SG6 and not MONO and sim.colors()[3] > 0:
        break
    sim.run(0.02)
save_images(sim, PPM, PREVIEW)
for _ in range(300):
    if sim.var("_hits") >= 2 or sim.var("_points_played") >= 1:
        break
    bx = sim.var("_ball_x")
    px = sim.var("_p1_x") + 12
    if px < bx - 2:
        hold(sim, "8", 0.05)
    elif px > bx + 6:
        hold(sim, "5", 0.05)
    else:
        sim.run(0.05)
check("P1 devolveu", sim.var("_hits") >= 2,
      "rebatidas=%d pontos=%d" % (sim.var("_hits"),
                                  sim.var("_points_played")))

check("ponto P1 15", force_point_p1(sim)
      and sim.var("_pts1") == 1,
      "pts=%d-%d" % (sim.var("_pts1"), sim.var("_pts2")))
wait_until(sim, "_serving", 1, 6.0)

# deuce -> vantagem -> game (placar ajustado por poke)
sim.poke("_pts1", 3)
sim.poke("_pts2", 3)
tap(sim, "M")
force_point_p1(sim)
check("vantagem P1 sem fechar game",
      sim.var("_pts1") == 4 and sim.var("_pts2") == 3
      and sim.var("_games1") == 0,
      "pts=%d-%d games=%d" % (sim.var("_pts1"),
                              sim.var("_pts2"),
                              sim.var("_games1")))
wait_until(sim, "_serving", 1, 6.0)
tap(sim, "M")
force_point_p1(sim)
check("game P1 e saque troca",
      sim.var("_games1") == 1 and sim.var("_pts1") == 0
      and sim.var("_server") == 2,
      "games=%d servidor=%d" % (sim.var("_games1"),
                                sim.var("_server")))
wait_until(sim, "_serving", 1, 6.0)
_cpu_serve = False
for _ in range(160):
    if sim.var("_serving") == 0 and sim.var("_ball_vy") > 0:
        _cpu_serve = True
        break
    sim.run(0.05)
check("CPU saca sozinha",
      _cpu_serve,
      "serving=%d server=%d timer=%d vy=%d sub=%d players=%d"
      % (sim.var("_serving"), sim.var("_server"),
         sim.var("_serve_timer"), sim.var("_ball_vy"),
         sim.var("_substate"), sim.var("_players")))

# match point ajustado por poke: set e partida
sim.poke("_pts1", 3)
sim.poke("_pts2", 0)
sim.poke("_games1", 5)
sim.poke("_games2", 0)
sim.poke("_sets1", 1)
sim.poke("_sets2", 0)
force_point_p1(sim)
wait_until(sim, "_game_state", 3, 5.0)
check("set e partida P1", sim.var("_game_state") == 3
      and sim.var("_winner") == 1
      and sim.var("_sets1") == 2,
      "sets=%d-%d vencedor=%d" % (sim.var("_sets1"),
                                 sim.var("_sets2"),
                                 sim.var("_winner")))

sim.run(2.0)
tap(sim, "M")
sim.run(1.5)
check("volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M")
wait_game(sim)
check("recomeco limpo", sim.var("_game_state") == 2
      and sim.var("_pts1") == 0 and sim.var("_games1") == 0
      and sim.var("_sets1") == 0
      and sim.var("_points_played") == 0)
tap(sim, "A")
sim.run(1.5)
check("abandona com A", sim.var("_game_state") == 0)

# 2 jogadores no mesmo teclado: P2 com O/P
tap(sim, "T")
tap(sim, "M")
wait_game(sim)
check("partida 2P", sim.var("_players") == 2
      and sim.var("_game_state") == 2)
tap(sim, "M")
x0 = sim.var("_p2_x")
hold(sim, "O", 0.4)
check("P2 esquerda O", sim.var("_p2_x") < x0)
hold(sim, "P", 0.8)
check("P2 direita P", sim.var("_p2_x") > x0)

sim.run(0.5)
tap(sim, "\n")
frozen = sim.var("_frame_no")
sim.run(1.0)
check("pausa congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frozen)
tap(sim, "\n")
sim.run(0.5)
check("retoma", sim.var("_paused") == 0
      and sim.var("_frame_no") > frozen)
tap(sim, "A")
sim.run(1.0)
check("2P abandona", sim.var("_game_state") == 0)
check("reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
wait_game(sim2)
check("partida joystick", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_serving") == 1)
x0 = sim2.var("_p1_x")
y0 = sim2.var("_p1_y")
hold(sim2, "Y", 0.4)
check("joy esquerda", sim2.var("_p1_x") < x0)
hold(sim2, "1", 0.8)
check("joy direita", sim2.var("_p1_x") > x0)
hold(sim2, "I", 0.4)
check("joy cima", sim2.var("_p1_y") < y0)
hold(sim2, "Q", 0.8)
check("joy baixo (Q)", sim2.var("_p1_y") > y0)
hold(sim2, "9", 0.3)
sim2.run(0.3)
check("joy fogo saca", sim2.var("_serving") == 0
      and sim2.var("_ball_vy") < 0)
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
