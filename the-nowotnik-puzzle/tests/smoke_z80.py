"""Smoke THE NOWOTNIK PUZZLE (ZX81 16K Phipps; troca declarada por Cyberpunk 2077, sem edicao ZX81): titulo, ajuda, D, embaralhamento, movimentos 1-8 e inversos, desfazer, reembaralhar, vitoria, joystick (seleciona movimento e fogo executa, Q=baixo)."""



import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "the-nowotnik-puzzle"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/the-nowotnik-puzzle-sg6-screen.ppm" if SG6 else
    "/tmp/the-nowotnik-puzzle-mono-screen.ppm" if MONO else
    "/tmp/the-nowotnik-puzzle-screen.ppm")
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
for name in ("_game_state", "_score", "_skill",
             "_start_skill", "_moves", "_sel_move",
             "_won_flag", "_grid_n", "_solved_flag",
             "_shuffle_moves", "_board",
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
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def keys_on(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def keys_off(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] &= ~mask


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def hold_until(sim, ch, cond, tries=40):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.16 if SG6 else 0.14)
    return cond()


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF








check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))


def tap_fast(sim, ch):
    sim.press(ch, 0.45)
    sim.run(0.45)


def board(sim):
    n = sim.var("_grid_n")
    base = symbols["_board"]
    return [sim.m.memory[base + y * n + x]
            for y in range(n) for x in range(n)]


def solved_board(n):
    half = n // 2
    return [(2 if y >= half else 0) + (1 if x >= half else 0)
            for y in range(n) for x in range(n)]


def counts(b):
    return [b.count(c) for c in range(4)]


sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 1 com quatro quadrados",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 2 (8x8, 64 pecas)",
      sim.var("_start_skill") == 2)
for _ in range(3):
    tap(sim, "D")
check("D gira 1-4 de volta ao 1", sim.var("_start_skill") == 1)
tap(sim, "D")
tap(sim, "M")
b0 = board(sim)
check("teclado comeca: nivel2 embaralhado, nao resolvido",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill") == 2
      and sim.var("_grid_n") == 8
      and sim.var("_moves") == 0
      and sim.var("_shuffle_moves") >= 10
      and b0 != solved_board(8)
      and counts(b0) == [16, 16, 16, 16],
      "contagens=%s embaralha=%d" % (counts(b0),
                                     sim.var("_shuffle_moves")))
# movimento 1 (esquerda sobe) e seu inverso 3
tap_fast(sim, "1")
b1 = board(sim)
check("1 desliza a metade esquerda p/ cima",
      sim.var("_moves") == 1 and sim.var("_sel_move") == 1
      and b1 != b0 and counts(b1) == [16, 16, 16, 16])
tap_fast(sim, "3")
check("3 (inverso) recompoe o embaralhamento",
      sim.var("_moves") == 2 and board(sim) == b0)
# desfazer duas vezes volta ao inicio
tap_fast(sim, "U")
check("U desfaz o ultimo movimento",
      sim.var("_moves") == 1 and board(sim) == b1)
tap_fast(sim, "U")
check("U de novo: movimentos zero, quadro inicial",
      sim.var("_moves") == 0 and board(sim) == b0)
tap_fast(sim, "U")
check("U sem historico nao faz nada",
      sim.var("_moves") == 0 and board(sim) == b0)
# movimentos horizontais e inversos (5/7 topo, 6/8 base, 2/4 dir)
for mv, inv in (("5", "7"), ("6", "8"), ("2", "4")):
    tap_fast(sim, mv)
    changed = board(sim) != b0
    tap_fast(sim, inv)
    check("%s desliza e %s desfaz pelo inverso" % (mv, inv),
          changed and board(sim) == b0
          and counts(board(sim)) == [16, 16, 16, 16])
check("seis movimentos contados", sim.var("_moves") == 6,
      "mov=%d" % sim.var("_moves"))
# reembaralhar
tap(sim, "R")
br = board(sim)
check("R reembaralha: movimentos zero, nao resolvido",
      sim.var("_game_state") == 2
      and sim.var("_moves") == 0
      and br != solved_board(8)
      and counts(br) == [16, 16, 16, 16])
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
# vitoria: quadro resolvido posto por poke de cenario
# (movimentos/inversos/desfazer ja provados sem pokes);
# um movimento desmancha e o inverso resolve de verdade
tap(sim, "M")
n = sim.var("_grid_n")
base = symbols["_board"]
for i, v in enumerate(solved_board(n)):
    sim.m.memory[base + i] = v
tap_fast(sim, "1")
check("cenario: movimento desmancha o quadro resolvido",
      sim.var("_game_state") == 2
      and board(sim) != solved_board(n))
tap_fast(sim, "3")
check("inverso recompoe os quadrados: vitoria",
      sim.var("_game_state") == 3
      and sim.var("_won_flag") == 1
      and sim.var("_solved_flag") == 1
      and board(sim) == solved_board(n),
      "mov=%d placar=%d" % (sim.var("_moves"),
                            sim.var("_score")))
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "M")
check("M joga de novo embaralhado",
      sim.var("_game_state") == 2
      and sim.var("_moves") == 0
      and board(sim) != solved_board(sim.var("_grid_n")))
tap(sim, "X")
check("X volta ao titulo apos vitoria",
      sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: fogo comeca, direcoes escolhem o
# movimento (Q = baixo), fogo executa
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
bj0 = board(sim2)
check("fogo comeca no modo joystick (nivel 1, 4x4)",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_grid_n") == 4
      and sim2.var("_sel_move") == 1
      and bj0 != solved_board(4)
      and counts(bj0) == [4, 4, 4, 4])
hold(sim2, "1", 0.5)
check("joystick direita escolhe movimento 2",
      sim2.var("_sel_move") == 2)
hold(sim2, "Y", 0.5)
check("joystick esquerda volta ao movimento 1",
      sim2.var("_sel_move") == 1)
hold(sim2, "Q", 0.5)
check("joystick baixo (Q) escolhe movimento 3",
      sim2.var("_sel_move") == 3)
hold(sim2, "I", 0.5)
check("joystick cima volta ao movimento 1",
      sim2.var("_sel_move") == 1)
hold(sim2, "9", 0.5)
check("fogo executa o movimento 1",
      sim2.var("_moves") == 1 and board(sim2) != bj0)
hold(sim2, "Q", 0.5)
hold(sim2, "9", 0.5)
check("baixo + fogo executa o inverso 3 e recompoe",
      sim2.var("_moves") == 2
      and sim2.var("_sel_move") == 3
      and board(sim2) == bj0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural nivel 2 com
# alguns movimentos
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "D")
tap(sim3, "M")
tap_fast(sim3, "1")
tap_fast(sim3, "5")
tap_fast(sim3, "2")
check("partida natural em andamento",
      sim3.var("_game_state") == 2
      and sim3.var("_grid_n") == 8
      and sim3.var("_moves") == 3,
      "mov=%d" % sim3.var("_moves"))
sim3.run(0.83)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
