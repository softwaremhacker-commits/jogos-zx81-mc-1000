#!/usr/bin/env python3
"""Smoke test do 3D TIC-TAC-TOE num emulador Z80.

Troca declarada da sequencia 54: Double Dragon nao
tem edicao ZX81 confirmada (Sinclair e ZX Spectrum
48K, Melbourne House, 1989) e entra 3D Tic-Tac-Toe
(Cassette 4 de Michael Orwin, 1982, ZX81 16K):
tabuleiro 4x4x4 contra o computador, muito dificil
de vencer. Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD),
AY e porta $80 simulados, IRQ 368 Hz, matriz
digitada de verdade, mesmo roteiro nas tres versoes
(CG6, RG6, SG6 pelo datasheet; EMU1000 nao
renderiza SG6). Roteiro: titulo, S gira o nivel do
computador ate o facil, A alterna quem comeca,
ajuda, inicio pelo teclado, quatro direcoes e
camadas Z/X, marca X e o computador responde, casa
ocupada recusada, piloto que so le o tabuleiro e
aperta teclas vence no facil; em maquina fresca,
jogo ruim no dificil perde ou empata; joystick em
maquina fresca (Q = baixo do joystick 1) move e
marca com o fogo. Requer o modulo z80 e Pillow:
python3 -m venv /tmp/z80venv && /tmp/z80venv/bin/pip
install z80 pillow, e rodar com esse python."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "3d-tic-tac-toe"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/3d-tic-tac-toe-sg6-screen.ppm" if SG6 else
    "/tmp/3d-tic-tac-toe-mono-screen.ppm" if MONO else
    "/tmp/3d-tic-tac-toe-screen.ppm")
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
             "_games", "_cpu_level", "_first_cpu",
             "_wins", "_losses", "_draws", "_moves",
             "_cpu_moves", "_rejected", "_cursor_idx",
             "_cursor_x", "_cursor_y", "_cursor_z",
             "_want_dir", "_end_reason", "_last_cpu",
             "_board_cells", "_frame_no",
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



# ---- piloto: le o tabuleiro e aperta teclas ----
LINES = []
for dz in (-1, 0, 1):
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            if dz < 0 or (dz == 0 and dy < 0):
                continue
            if dz == 0 and dy == 0 and dx <= 0:
                continue
            for z in range(4):
                for y in range(4):
                    for x in range(4):
                        ex, ey, ez = x + dx * 3, y + dy * 3, z + dz * 3
                        if 0 <= ex < 4 and 0 <= ey < 4 and 0 <= ez < 4:
                            LINES.append([(z + dz * k) * 16
                                          + (y + dy * k) * 4
                                          + x + dx * k
                                          for k in range(4)])
assert len(LINES) == 76


def board(sim):
    base = symbols["_board_cells"]
    return [sim.m.memory[base + i] for i in range(64)]


def eval_move(bd, idx, who):
    opp = 3 - who
    own_w = [0, 2, 20, 400, 4000]
    opp_w = [0, 1, 18, 380, 0]
    total = 0
    for line in LINES:
        if idx not in line:
            continue
        c = sum(1 for i in line if bd[i] == who)
        p = sum(1 for i in line if bd[i] == opp)
        if p == 0:
            total += own_w[c]
        elif c == 0:
            total += opp_w[p]
    return total


def threats(bd, who):
    opp = 3 - who
    n = 0
    for line in LINES:
        c = sum(1 for i in line if bd[i] == who)
        p = sum(1 for i in line if bd[i] == opp)
        if c == 3 and p == 0:
            n += 1
    return n


def pilot_choice(bd):
    best, best_val = None, -10 ** 9
    for idx in range(64):
        if bd[idx]:
            continue
        bd2 = bd[:]
        bd2[idx] = 1
        if any(all(bd2[i] == 1 for i in line)
               for line in LINES):
            return idx
        val = eval_move(bd, idx, 1) * 2
        val += threats(bd2, 1) * 300
        cpu_best = -10 ** 9
        for j in range(64):
            if bd2[j]:
                continue
            bd3 = bd2[:]
            bd3[j] = 2
            if any(all(bd3[i] == 2 for i in line)
                   for line in LINES):
                cpu_best = 100000
                break
            v = eval_move(bd2, j, 2) + threats(bd3, 2) * 300
            cpu_best = max(cpu_best, v)
        val -= cpu_best
        if val > best_val:
            best, best_val = idx, val
    return best


def hold(sim, ch, sec=0.12):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(0.08)


def go_to(sim, target, right="P", left="O"):
    for _ in range(80):
        cur = sim.var("_cursor_idx")
        if cur == target:
            return True
        steps_r = (target - cur) % 64
        steps_l = (cur - target) % 64
        hold(sim, right if steps_r <= steps_l else left)
    return sim.var("_cursor_idx") == target


def wait_cpu(sim):
    for _ in range(60):
        if sim.var("_game_state") == 4:
            return
        if sim.var("_cpu_moves") >= sim.var("_moves"):
            sim.run(0.3)
            if sim.var("_cpu_moves") >= sim.var("_moves"):
                return
        sim.run(0.25)


def play_at(sim, target, right="P", left="O", fire="M"):
    assert go_to(sim, target, right, left), \
        "cursor nao chegou a %d" % target
    sim.press(fire, 0.35)
    sim.run(0.4)
    wait_cpu(sim)


check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo: nivel dificil, jogador comeca",
      sim.var("_game_state") == 0
      and sim.var("_cpu_level") == 2
      and sim.var("_first_cpu") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
sim.run(0.5)
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("S", 0.45); sim.run(0.45)
check("S gira o nivel 2-0 (facil)",
      sim.var("_cpu_level") == 0)
for want in (1, 2, 0):
    sim.press("S", 0.45); sim.run(0.45)
check("S gira os 3 niveis de volta ao facil",
      sim.var("_cpu_level") == 0,
      "nivel=%d" % sim.var("_cpu_level"))
sim.press("A", 0.45); sim.run(0.45)
check("A poe o computador comecando",
      sim.var("_first_cpu") == 1)
sim.press("A", 0.45); sim.run(0.45)
check("A volta o jogador comecando",
      sim.var("_first_cpu") == 0)
sim.press("H", 0.5); sim.run(0.8)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.4); sim.run(0.6)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.3); sim.run(2.5)
check("inicio teclado: tabuleiro vazio, cursor 0",
      sim.var("_game_state") == 2
      and sim.var("_moves") == 0
      and sim.var("_cpu_moves") == 0
      and sim.var("_cursor_idx") == 0
      and sim.var("_control_joystick_mode") == 0)
hold(sim, "P")
check("tecla P direita", sim.var("_cursor_idx") == 1
      and sim.var("_want_dir") == 0)
hold(sim, "O")
check("tecla O esquerda", sim.var("_cursor_idx") == 0
      and sim.var("_want_dir") == 1)
hold(sim, "A")
check("tecla A baixo", sim.var("_cursor_idx") == 4
      and sim.var("_want_dir") == 2)
hold(sim, "I")
check("tecla I cima", sim.var("_cursor_idx") == 0
      and sim.var("_want_dir") == 3)
sim.press("X", 0.35); sim.run(0.4)
check("tecla X sobe de camada",
      sim.var("_cursor_idx") == 16
      and sim.var("_cursor_z") == 1,
      "cursor=%d camada=%d" % (sim.var("_cursor_idx"),
                               sim.var("_cursor_z")))
sim.press("Z", 0.35); sim.run(0.4)
check("tecla Z desce de camada",
      sim.var("_cursor_idx") == 0
      and sim.var("_cursor_z") == 0,
      "cursor=%d camada=%d" % (sim.var("_cursor_idx"),
                               sim.var("_cursor_z")))
play_at(sim, 0)
check("marca X e computador responde O",
      sim.var("_moves") == 1
      and sim.var("_cpu_moves") == 1
      and board(sim)[0] == 1
      and board(sim).count(2) == 1,
      "cpu em %d" % sim.var("_last_cpu"))
sim.press("M", 0.35); sim.run(0.6)
check("casa ocupada recusada",
      sim.var("_rejected") == 1
      and sim.var("_moves") == 1)
saved_preview = False
for _ in range(32):
    if sim.var("_game_state") == 4:
        break
    if sim.var("_moves") >= 4 and not saved_preview:
        save_images(sim, PPM, PREVIEW)
        saved_preview = True
    play_at(sim, pilot_choice(board(sim)))
if not saved_preview:
    save_images(sim, PPM, PREVIEW)
print("  piloto: estado=%d motivo=%d jogadas=%d/%d "
      "pontos=%d" % (sim.var("_game_state"),
                     sim.var("_end_reason"),
                     sim.var("_moves"),
                     sim.var("_cpu_moves"),
                     sim.var("_score")))
check("piloto faz 4 em linha e vence no facil",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1
      and sim.var("_wins") == 1
      and sim.var("_score") >= 100)
sim.run(1.0)
check("tela de jogo com cores (preview salvo)",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("M", 0.45); sim.run(0.6)
check("fim de jogo volta ao titulo",
      sim.var("_game_state") == 0)

hard = Sim()
hard.run(3.0)
hard.press("M", 0.3); hard.run(2.5)
check("maquina fresca no nivel dificil",
      hard.var("_game_state") == 2
      and hard.var("_cpu_level") == 2)
for _ in range(32):
    if hard.var("_game_state") == 4:
        break
    bd = board(hard)
    target = next(i for i in range(64) if bd[i] == 0)
    play_at(hard, target)
print("  jogo ruim: estado=%d motivo=%d jogadas=%d/%d"
      % (hard.var("_game_state"), hard.var("_end_reason"),
         hard.var("_moves"), hard.var("_cpu_moves")))
check("jogo ruim no dificil perde ou empata",
      hard.var("_game_state") == 4
      and hard.var("_end_reason") in (2, 3))

joy = Sim()
joy.run(3.0)
joy.press("9", 0.3); joy.run(2.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_moves") == 0)
hold(joy, "Q")
check("joystick baixo (Q)", joy.var("_cursor_idx") == 4
      and joy.var("_want_dir") == 2)
hold(joy, "1")
check("joystick direita", joy.var("_cursor_idx") == 5
      and joy.var("_want_dir") == 0)
hold(joy, "Y")
check("joystick esquerda", joy.var("_cursor_idx") == 4
      and joy.var("_want_dir") == 1)
hold(joy, "I")
check("joystick cima", joy.var("_cursor_idx") == 0
      and joy.var("_want_dir") == 3)
play_at(joy, 21, right="1", left="Y", fire="9")
check("joystick marca X com o fogo e cpu responde",
      joy.var("_moves") == 1
      and joy.var("_cpu_moves") == 1
      and board(joy)[21] == 1)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d/%d" % (sim.direction_violations,
                    hard.direction_violations,
                    joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
