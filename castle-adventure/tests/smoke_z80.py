#!/usr/bin/env python3
"""Smoke test do CASTLE ADVENTURE num emulador Z80.

Mesmo harness das sequencias anteriores: binario em 0x0100,
entrada em 0x0200 (gaming/TLOAD), AY-3-8910 e porta 0x80
simulados, interrupt de 368 Hz, VRAM conferida. Tres
variantes: CG6 (0x98), RG6/HGR mono (0x9E) e SG6 (0x60,
renderizado pelo datasheet do MC6847; EMU1000 nao
renderiza SG6). A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, inicio pelo teclado, movimento,
espada, contato que drena energia, teia cortada, codigo
azul e raio, dragao abatido, bau da chave preta, porta
preta, tocha espantando o goblin, chave de ouro, porta
de ouro, besta, anao abatido com o raio, varinha, bau
da esmeralda, saida com energia, morte sem energia e,
em maquina fresca, inicio, movimento e acao pelo
joystick. A navegacao le o mapa da memoria e digita as
direcoes na matriz; posicoes sao forcadas por poke
apenas no teste de contato/morte.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "castle-adventure"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/castle-adventure-sg6-screen.ppm" if SG6 else
    "/tmp/castle-adventure-mono-screen.ppm" if MONO else
    "/tmp/castle-adventure-screen.ppm")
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
for name in ("_game_state", "_energy", "_score",
             "_hi_score", "_items", "_moves", "_kills",
             "_swings", "_player_x", "_player_y",
             "_paused", "_frame_no", "_games",
             "_doors_open", "_invuln", "_map_tiles",
             "_enemy_x", "_enemy_y", "_enemy_alive",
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


MW, MH = 20, 14
DIRS = {"O": (-1, 0), "P": (1, 0), "I": (0, -1), "A": (0, 1)}


def tap(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.16)
    sim.pressed[line] = 0
    sim.run(0.34)


def pos(sim):
    return sim.var("_player_x"), sim.var("_player_y")


def tile(sim, x, y):
    return chr(sim.var_idx("_map_tiles", y * MW + x))


def enemies(sim):
    return {(sim.var_idx("_enemy_x", i),
             sim.var_idx("_enemy_y", i))
            for i in range(6) if sim.var_idx("_enemy_alive", i)}


def passable(sim, x, y):
    t = tile(sim, x, y)
    if (x, y) in enemies(sim):
        return False
    if t in ".scbtgxw":
        return True
    items = sim.var("_items")
    if t == "/":
        return bool(items & 1)
    if t == "B":
        return bool(items & 4)
    if t == "G":
        return bool(items & 8)
    if t == "X":
        return bool(items & 128)
    return False


def bfs_step(sim, tx, ty):
    from collections import deque
    start = pos(sim)
    if start == (tx, ty):
        return None
    prev = {start: None}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for ch, (dx, dy) in DIRS.items():
            n = (x + dx, y + dy)
            if n in prev or not (0 <= n[0] < MW and 0 <= n[1] < MH):
                continue
            if n != (tx, ty) and not passable(sim, *n):
                continue
            if n == (tx, ty) and not passable(sim, *n):
                continue
            prev[n] = (x, y, ch)
            if n == (tx, ty):
                q.clear()
                break
            q.append(n)
    if (tx, ty) not in prev:
        return False
    node = (tx, ty)
    while prev[node][0:2] != start:
        node = prev[node][0:2]
    return prev[node][2]


def attack_adjacent(sim):
    px, py = pos(sim)
    for ch, (dx, dy) in DIRS.items():
        if (px + dx, py + dy) in enemies(sim):
            tap(sim, ch)          # encara o inimigo
            tap(sim, "M")
            return True
    return False


def go_to(sim, tx, ty, limit=220):
    for _ in range(limit):
        if pos(sim) == (tx, ty):
            return True
        if sim.var("_game_state") != 2:
            return pos(sim) == (tx, ty)
        step = bfs_step(sim, tx, ty)
        if step is None:
            return True
        if step is False:
            if not attack_adjacent(sim):
                sim.run(0.5)
            continue
        tap(sim, step)
    return pos(sim) == (tx, ty)


def go_adjacent(sim, tx, ty):
    for dx, dy in DIRS.values():
        if go_to(sim, tx + dx, ty + dy, 60):
            return True
    return False


def kill_enemy(sim, idx, limit=60):
    for _ in range(limit):
        if not sim.var_idx("_enemy_alive", idx):
            return True
        ex = sim.var_idx("_enemy_x", idx)
        ey = sim.var_idx("_enemy_y", idx)
        px, py = pos(sim)
        if abs(px - ex) + abs(py - ey) == 1:
            ch = [c for c, (dx, dy) in DIRS.items()
                  if (px + dx, py + dy) == (ex, ey)][0]
            tap(sim, ch)
            sim.press("M", 0.35)
        else:
            go_adjacent(sim, ex, ey)
    return not sim.var_idx("_enemy_alive", idx)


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
sim.press("H", 0.9)
sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7)
sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7)
sim.run(1.0)
check("inicio teclado: energia 100 no castelo",
      sim.var("_game_state") == 2 and sim.var("_energy") == 100
      and pos(sim) == (2, 2)
      and sim.var("_control_joystick_mode") == 0,
      "estado=%d en=%d pos=%s" % (sim.var("_game_state"),
      sim.var("_energy"), pos(sim)))
tap(sim, "O")
check("O move esquerda", pos(sim) == (1, 2), str(pos(sim)))
tap(sim, "P")
check("P move direita", pos(sim) == (2, 2), str(pos(sim)))
tap(sim, "I")
check("I sobe", pos(sim) == (2, 1), str(pos(sim)))
tap(sim, "A")
check("A desce", pos(sim) == (2, 2), str(pos(sim)))
# pausa
sim.press("\n", 0.7); sim.run(0.6)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.7); sim.run(0.6)
check("ENTER retoma", sim.var("_paused") == 0)
# espada
check("pega a espada", go_to(sim, 2, 4)
      and sim.var("_items") & 1, "items=%d" % sim.var("_items"))
# contato drena energia (posicao forcada so p/ encurtar)
sim.poke("_invuln", 0)
sim.poke_idx("_enemy_x", 0, sim.var("_player_x") + 1)
sim.poke_idx("_enemy_y", 0, sim.var("_player_y"))
en0 = sim.var("_energy")
sim.run(0.8)
check("contato drena energia", sim.var("_energy") < en0,
      "%d->%d" % (en0, sim.var("_energy")))
check("cobra abatida com espada", kill_enemy(sim, 0)
      and sim.var("_kills") >= 1)
# teia -> salao de xadrez
check("espada corta a teia", go_to(sim, 10, 3)
      and sim.var("_doors_open") >= 1, str(pos(sim)))
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
check("codigo azul", go_to(sim, 18, 1)
      and sim.var("_items") & 256)
check("raio de plasma", go_to(sim, 10, 5)
      and sim.var("_items") & 32,
      "pos=%s items=%d en=%d" % (pos(sim), sim.var("_items"),
                                 sim.var("_energy")))
check("dragao abatido (3 golpes)", kill_enemy(sim, 2)
      and sim.var("_kills") >= 2)
check("bau da chave preta", go_adjacent(sim, 18, 5)
      and (tap(sim, "M") or True) and sim.var("_items") & 4,
      "items=%d" % sim.var("_items"))
check("porta preta abre", go_to(sim, 15, 7)
      and sim.var("_doors_open") >= 2, str(pos(sim)))
check("tocha espanta goblin", go_to(sim, 18, 12)
      and sim.var("_items") & 2
      and not sim.var_idx("_enemy_alive", 3))
# chave de ouro caiu onde estava o goblin
gold = [(x, y) for y in range(MH) for x in range(MW)
        if tile(sim, x, y) == "g"]
check("chave de ouro no chao", len(gold) == 1, str(gold))
check("pega chave de ouro", bool(gold)
      and go_to(sim, *gold[0]) and sim.var("_items") & 8)
check("porta de ouro abre", go_to(sim, 8, 10)
      and sim.var("_doors_open") >= 3, str(pos(sim)))
check("pega a besta", go_to(sim, 7, 12)
      and sim.var("_items") & 16)
check("anao abatido com besta+raio", kill_enemy(sim, 5)
      and not sim.var("_items") & 32,
      "items=%d vivo=%d pos=%s anao=(%d,%d) en=%d" % (
      sim.var("_items"), sim.var_idx("_enemy_alive", 5),
      pos(sim), sim.var_idx("_enemy_x", 5),
      sim.var_idx("_enemy_y", 5), sim.var("_energy")))
check("pega a varinha", go_to(sim, 1, 12)
      and sim.var("_items") & 64)
check("bau da esmeralda", go_adjacent(sim, 1, 7)
      and (tap(sim, "M") or True) and sim.var("_items") & 128,
      "items=%d" % sim.var("_items"))
check("sai do castelo com energia", go_to(sim, 0, 10)
      and sim.var("_game_state") == 3
      and sim.var("_energy") > 0
      and sim.var("_score") == sim.var("_energy")
      and sim.var("_hi_score") == sim.var("_energy"),
      "energia=%d passos=%d" % (sim.var("_energy"),
                                sim.var("_moves")))
sim.run(2.0)
sim.press("M", 0.7); sim.run(1.0)
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
# morte sem energia
sim.press("M", 0.7); sim.run(1.0)
sim.poke("_energy", 5)
sim.poke("_invuln", 0)
sim.poke_idx("_enemy_x", 0, sim.var("_player_x") + 1)
sim.poke_idx("_enemy_y", 0, sim.var("_player_y"))
sim.run(3.0)
check("sem energia morre", sim.var("_game_state") == 4
      and sim.var("_energy") == 0)
sim.press("M", 0.7); sim.run(1.0)
check("morte volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.0)
check("nova partida", sim.var("_game_state") == 2
      and sim.var("_energy") == 100 and sim.var("_items") == 0,
      "estado=%d en=%d items=%d" % (sim.var("_game_state"),
      sim.var("_energy"), sim.var("_items")))
sim.press("T", 0.7); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.0)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and pos(joy) == (2, 2))
tap(joy, "Y")
check("joystick esquerda", pos(joy) == (1, 2), str(pos(joy)))
tap(joy, "1")
check("joystick direita", pos(joy) == (2, 2), str(pos(joy)))
tap(joy, "I")
check("joystick sobe", pos(joy) == (2, 1), str(pos(joy)))
tap(joy, "Q")
check("joystick desce (Q)", pos(joy) == (2, 2), str(pos(joy)))
sw0 = joy.var("_swings")
tap(joy, "9")
check("joystick fogo usa/ataca", joy.var("_swings") > sw0)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
