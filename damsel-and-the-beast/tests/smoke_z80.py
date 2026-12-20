#!/usr/bin/env python3
"""Smoke test do THE DAMSEL AND THE BEAST (troca
declarada: Popeye nao tem edicao ZX81 confirmada, e
do ZX Spectrum 48K; entrou o classico ZX81 16K da
Bug-Byte, 1981, Don Priestley). Mesmo harness das
sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta 0x80 simulados,
interrupt de 368 Hz, VRAM conferida. Tres variantes:
CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado aqui pois o EMU1000 nao renderiza SG6).
Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, partida pelo teclado, andar
nas quatro direcoes, tocha T revelando a linha, clava
C derrubando parede e matando a fera, donzela achada
antes da morte da fera nao segue, depois segue com
passos contados, buraco custando estoque, resgate na
saida subindo de nivel, fera pegando e custando vida,
pausa, abandono A, fim de jogo e, em maquina fresca,
joystick (fogo comeca, 1/Y/I/Q andam, fogo sozinho e
clava, direcao+fogo e tocha, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "damsel-and-the-beast"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/damsel-and-the-beast-sg6-screen.ppm" if SG6 else
    "/tmp/damsel-and-the-beast-mono-screen.ppm" if MONO else
    "/tmp/damsel-and-the-beast-screen.ppm")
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
             "_level", "_lives", "_paused", "_frame_no",
             "_player_gx", "_player_gy", "_facing_dir",
             "_beast_gx", "_beast_gy", "_beast_alive",
             "_damsel_gx", "_damsel_gy", "_damsel_found",
             "_damsel_following", "_torches", "_clubs",
             "_moves_left", "_rescued", "_beast_kills",
             "_holes_hit", "_walls_broken",
             "_torches_used", "_clubs_used",
             "_substate", "_sub_timer", "_msg_code",
             "_beast_near", "_grid_wall", "_grid_seen",
             "_grid_hole", "_control_joystick_mode",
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


def idx(gx, gy):
    return gy * 29 + gx


def set_bit(sim, name, gx, gy, val):
    i = idx(gx, gy)
    addr = symbols[name] + (i >> 3)
    if val:
        sim.m.memory[addr] |= (1 << (i & 7))
    else:
        sim.m.memory[addr] &= ~(1 << (i & 7)) & 0xFF


def get_bit(sim, name, gx, gy):
    i = idx(gx, gy)
    return (sim.m.memory[symbols[name] + (i >> 3)] >> (i & 7)) & 1


def clear_area(sim, x0, y0, x1, y1):
    for gy in range(y0, y1 + 1):
        for gx in range(x0, x1 + 1):
            set_bit(sim, "_grid_wall", gx, gy, 0)
            set_bit(sim, "_grid_hole", gx, gy, 0)
            set_bit(sim, "_grid_seen", gx, gy, 1)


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
check("teclado comeca: nivel 1, 3 vidas, estoque cheio",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_torches") == 14 and sim.var("_clubs") == 9
      and sim.var("_beast_alive") == 1
      and sim.var("_damsel_following") == 0
      and sim.var("_player_gx") == 2
      and sim.var("_player_gy") == 18,
      "tochas=%d clavas=%d" % (sim.var("_torches"),
                               sim.var("_clubs")))
# area limpa e fera longe para os testes de movimento
sim.poke("_beast_gx", 26); sim.poke("_beast_gy", 2)
sim.poke("_damsel_gx", 26); sim.poke("_damsel_gy", 6)
clear_area(sim, 5, 5, 20, 15)
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
x0 = sim.var("_player_gx")
hold(sim, "8", 0.35); sim.run(0.4)
check("8 anda para a direita",
      sim.var("_player_gx") > x0 and sim.var("_facing_dir") == 0,
      "x %d->%d" % (x0, sim.var("_player_gx")))
x0 = sim.var("_player_gx")
hold(sim, "5", 0.35); sim.run(0.4)
check("5 anda para a esquerda",
      sim.var("_player_gx") < x0 and sim.var("_facing_dir") == 1,
      "x %d->%d" % (x0, sim.var("_player_gx")))
y0 = sim.var("_player_gy")
hold(sim, "7", 0.35); sim.run(0.4)
check("7 anda para cima",
      sim.var("_player_gy") < y0 and sim.var("_facing_dir") == 3,
      "y %d->%d" % (y0, sim.var("_player_gy")))
y0 = sim.var("_player_gy")
hold(sim, "6", 0.35); sim.run(0.4)
check("6 anda para baixo",
      sim.var("_player_gy") > y0 and sim.var("_facing_dir") == 2,
      "y %d->%d" % (y0, sim.var("_player_gy")))
# parede bloqueia
clear_area(sim, 5, 5, 20, 15)
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_facing_dir", 0)
set_bit(sim, "_grid_wall", 11, 10, 1)
hold(sim, "8", 0.5); sim.run(0.4)
check("parede bloqueia o passo",
      sim.var("_player_gx") == 10,
      "x=%d" % sim.var("_player_gx"))
# tocha revela a linha ate a parede
set_bit(sim, "_grid_seen", 11, 10, 0)
t0 = sim.var("_torches")
tap(sim, "T")
check("T usa tocha e revela a linha",
      sim.var("_torches") == t0 - 1
      and sim.var("_torches_used") == 1
      and get_bit(sim, "_grid_seen", 11, 10) == 1,
      "tochas=%d" % sim.var("_torches"))
# clava derruba a parede da frente
c0 = sim.var("_clubs"); w0 = sim.var("_walls_broken")
tap(sim, "C")
check("C joga clava e derruba a parede",
      sim.var("_clubs") == c0 - 1
      and sim.var("_walls_broken") == w0 + 1
      and get_bit(sim, "_grid_wall", 11, 10) == 0,
      "clavas=%d" % sim.var("_clubs"))
# preview de jogo: mapa revelado, heroi, donzela e fera
clear_area(sim, 0, 0, 20, 20)
for gy in range(21):
    for gx in range(29):
        if gx % 4 == 0 or gy % 4 == 0:
            set_bit(sim, "_grid_wall", gx, gy, 1)
clear_area(sim, 5, 5, 20, 15)
sim.poke("_player_gx", 9); sim.poke("_player_gy", 10)
sim.poke("_damsel_gx", 13); sim.poke("_damsel_gy", 10)
sim.poke("_damsel_found", 1)
sim.poke("_msg_code", 0)
sim.poke("_beast_gx", 11); sim.poke("_beast_gy", 10)
sim.poke("_beast_alive", 1); sim.poke("_beast_near", 1)
sim.press("\n"); sim.run(0.8)
sim.press("\n"); sim.run(1.5)
sim.poke("_paused", 1); sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.poke("_paused", 0)
# clava mata a fera a distancia
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_facing_dir", 0)
sim.poke("_beast_gx", 14); sim.poke("_beast_gy", 10)
sim.poke("_beast_alive", 1)
clear_area(sim, 10, 10, 15, 10)
k0 = sim.var("_beast_kills"); score0 = sim.var("_score")
tap(sim, "C")
check("clava mata a fera e pontua",
      sim.var("_beast_alive") == 0
      and sim.var("_beast_kills") == k0 + 1
      and sim.var("_score") >= score0 + 500,
      "kills=%d score=%d" % (sim.var("_beast_kills"),
                             sim.var("_score")))
# donzela achada com a fera viva nao segue
sim.poke("_beast_alive", 1)
sim.poke("_beast_gx", 26); sim.poke("_beast_gy", 2)
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_damsel_gx", 11); sim.poke("_damsel_gy", 10)
sim.poke("_damsel_found", 0); sim.poke("_damsel_following", 0)
clear_area(sim, 9, 9, 13, 11)
hold(sim, "8", 0.6); sim.run(0.4)
check("achar a donzela com a fera viva nao a faz seguir",
      sim.var("_damsel_found") == 1
      and sim.var("_damsel_following") == 0,
      "found=%d follow=%d px=%d py=%d dx=%d" % (
          sim.var("_damsel_found"), sim.var("_damsel_following"),
          sim.var("_player_gx"), sim.var("_player_gy"),
          sim.var("_damsel_gx")))
# fera morta: voltar a ela faz seguir com passos
sim.poke("_beast_alive", 0)
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_damsel_gx", 11); sim.poke("_damsel_gy", 10)
hold(sim, "8", 0.6); sim.run(0.4)
check("com a fera morta ela segue e os passos contam",
      sim.var("_damsel_following") == 1
      and sim.var("_moves_left") > 100,
      "passos=%d" % sim.var("_moves_left"))
# buraco custa estoque
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_damsel_gx", 9); sim.poke("_damsel_gy", 10)
clear_area(sim, 9, 9, 13, 11)
set_bit(sim, "_grid_hole", 11, 10, 1)
h0 = sim.var("_holes_hit")
t0 = sim.var("_torches"); c0 = sim.var("_clubs")
hold(sim, "8", 0.6); sim.run(0.4)
check("buraco custa tocha e clava",
      sim.var("_holes_hit") == h0 + 1
      and sim.var("_torches") == t0 - 1
      and sim.var("_clubs") == c0 - 1,
      "buracos=%d" % sim.var("_holes_hit"))
# resgate na saida sobe de nivel
sim.poke("_player_gx", 25); sim.poke("_player_gy", 20)
sim.poke("_damsel_gx", 24); sim.poke("_damsel_gy", 20)
sim.poke("_damsel_following", 1); sim.poke("_moves_left", 100)
clear_area(sim, 23, 19, 27, 20)
set_bit(sim, "_grid_wall", 26, 20, 0)
r0 = sim.var("_rescued"); score0 = sim.var("_score")
hold(sim, "8", 0.4); sim.run(2.0)
check("guiar ate a saida resgata e sobe de nivel",
      sim.var("_rescued") == r0 + 1
      and sim.var("_level") == 2
      and sim.var("_score") > score0
      and sim.var("_damsel_following") == 0,
      "nivel=%d score=%d rescued=%d follow=%d px=%d" % (
          sim.var("_level"), sim.var("_score"),
          sim.var("_rescued"), sim.var("_damsel_following"),
          sim.var("_player_gx")))
# fera pegando custa vida
lives0 = sim.var("_lives")
clear_area(sim, 8, 8, 14, 12)
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_beast_gx", 11); sim.poke("_beast_gy", 10)
sim.poke("_beast_alive", 1); sim.poke("_damsel_following", 0)
for _ in range(40):
    if sim.var("_substate") == 1 or sim.var("_lives") < lives0:
        break
    sim.run(0.5)
check("fera encostando derruba o heroi",
      sim.var("_substate") == 1 or sim.var("_lives") < lives0,
      "substate=%d px=%d bx=%d by=%d alive=%d state=%d" % (
          sim.var("_substate"), sim.var("_player_gx"),
          sim.var("_beast_gx"), sim.var("_beast_gy"),
          sim.var("_beast_alive"), sim.var("_game_state")))
for _ in range(40):
    if sim.var("_lives") == lives0 - 1 and sim.var("_substate") == 0:
        break
    sim.run(0.5)
check("queda custa uma vida e recomeca o nivel",
      sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 2
      and sim.var("_player_gx") == 2,
      "vidas=%d" % sim.var("_lives"))
sim.run(2.0)
sim.press("\n"); sim.run(1.0)
frame0 = sim.var("_frame_no")
sim.run(1.2)
check("ENTER pausa e congela o quadro",
      sim.var("_paused") == 1 and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(1.0)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("A"); sim.run(1.0)
check("A abandona para o titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("nova partida restaura nivel e vidas",
      sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_score") == 0)
sim.poke("_lives", 1)
clear_area(sim, 8, 8, 14, 12)
sim.poke("_player_gx", 10); sim.poke("_player_gy", 10)
sim.poke("_beast_gx", 11); sim.poke("_beast_gy", 10)
sim.poke("_beast_alive", 1)
for _ in range(60):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
check("perder a ultima vida encerra o jogo",
      sim.var("_game_state") == 3 and sim.var("_lives") <= 0,
      "state=%d vidas=%d" % (sim.var("_game_state"),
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
sim2.poke("_beast_gx", 26); sim2.poke("_beast_gy", 2)
clear_area(sim2, 5, 5, 20, 15)
sim2.poke("_player_gx", 10); sim2.poke("_player_gy", 10)
x0 = sim2.var("_player_gx")
hold(sim2, "1", 0.35); sim2.run(0.4)
check("joystick direita anda", sim2.var("_player_gx") > x0)
x0 = sim2.var("_player_gx")
hold(sim2, "Y", 0.35); sim2.run(0.4)
check("joystick esquerda anda", sim2.var("_player_gx") < x0)
y0 = sim2.var("_player_gy")
hold(sim2, "I", 0.35); sim2.run(0.4)
check("joystick cima anda", sim2.var("_player_gy") < y0)
y0 = sim2.var("_player_gy")
hold(sim2, "Q", 0.35); sim2.run(0.4)
check("joystick baixo (Q) anda", sim2.var("_player_gy") > y0)
# fogo sozinho: clava na direcao encarada
clear_area(sim2, 5, 5, 20, 15)
sim2.poke("_player_gx", 10); sim2.poke("_player_gy", 10)
sim2.poke("_facing_dir", 0)
set_bit(sim2, "_grid_wall", 12, 10, 1)
c0 = sim2.var("_clubs")
tap(sim2, "9")
check("joystick fogo sozinho joga clava",
      sim2.var("_clubs") == c0 - 1
      and get_bit(sim2, "_grid_wall", 12, 10) == 0,
      "clavas=%d" % sim2.var("_clubs"))
# direcao + fogo: tocha
sim2.poke("_player_gx", 10); sim2.poke("_player_gy", 10)
set_bit(sim2, "_grid_seen", 15, 10, 0)
t0 = sim2.var("_torches")
hold2(sim2, "1", "9", 0.4); sim2.run(0.5)
check("joystick direcao+fogo acende tocha",
      sim2.var("_torches") == t0 - 1
      and get_bit(sim2, "_grid_seen", 15, 10) == 1,
      "tochas=%d" % sim2.var("_torches"))
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick", sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0, str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
