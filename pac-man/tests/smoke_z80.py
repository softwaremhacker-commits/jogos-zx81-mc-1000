#!/usr/bin/env python3
"""Smoke test do PAC-MAN num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, inicio pelo teclado, comilao andando e
comendo pontos, subida, pilula de poder nos cantos
invertendo a caca, piloto BFS (so observa variaveis e
aperta teclas na matriz, sem pokes) comendo ate o
bonus aparecer abaixo da jaula, abandono e joystick
(Q = baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pac-man"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pac-man-sg6-screen.ppm" if SG6 else
    "/tmp/pac-man-mono-screen.ppm" if MONO else
    "/tmp/pac-man-screen.ppm")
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
             "_level", "_lives", "_games", "_dots_left",
             "_dots_eaten", "_power_timer", "_pac_x",
             "_pac_y", "_pac_dir", "_pac_want",
             "_bonus_active", "_bonus_kind",
             "_freeze_timer", "_freeze_kind", "_msg_id",
             "_banner_id", "_frame_no", "_ghost_x",
             "_ghost_y", "_ghost_mode", "_grid",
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


def pac(sim):
    return (sim.var("_pac_x"), sim.var("_pac_y"))


def wait_until(sim, cond, timeout=10.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sim.var("_level") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 vidas, 141 pontos, comilao no lugar",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_dots_left") == 141
      and pac(sim) == (9, 13)
      and sim.var("_control_joystick_mode") == 0,
      "pac=%s pontos=%d" % (pac(sim), sim.var("_dots_left")))
# anda sozinho para a esquerda comendo pontos
ok = wait_until(sim, lambda: sim.var("_pac_x") == 4, 8.0)
check("anda e come pontos (1 pt cada)",
      ok and sim.var("_score") >= 4
      and sim.var("_dots_left") < 141
      and sim.var("_lives") == 3,
      "pac=%s pts=%d restantes=%d" % (pac(sim),
      sim.var("_score"), sim.var("_dots_left")))
# sobe pela coluna x=4, esquerda na fileira 11, desce a pilula
sim.press("I", 0.4)
ok = wait_until(sim, lambda: sim.var("_pac_y") == 11, 6.0)
check("I sobe ate a fileira 11", ok and sim.var("_pac_want") == 3,
      "pac=%s" % (pac(sim),))
sim.press("O", 0.4)
ok = wait_until(sim, lambda: sim.var("_pac_x") == 1, 8.0)
check("O anda para a esquerda", ok, "pac=%s" % (pac(sim),))
sim.press("A", 0.4)
ok = wait_until(sim, lambda: sim.var("_power_timer") > 0, 6.0)
check("pilula do canto liga o poder (+10)",
      ok and sim.var("_score") >= 20
      and sim.var("_lives") == 3,
      "pac=%s poder=%d pts=%d" % (pac(sim),
      sim.var("_power_timer"), sim.var("_score")))
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))

# Piloto BFS: observa grid/fantasmas e aperta teclas na
# matriz (sem pokes). Mira ponto/pilula/bonus mais
# perto, evita casas vizinhas de fantasma cacador e,
# com poder, mira o fantasma mais perto.
from collections import deque
DIRS = [(1, 0, "P"), (-1, 0, "O"), (0, 1, "A"), (0, -1, "I")]


def autopilot(sim, goal, timeout=150.0):
    t = 0.0
    while t < timeout:
        if goal():
            return True
        if sim.var("_game_state") != 2:
            return goal()
        grid = [sim.byte("_grid", i) for i in range(19 * 17)]
        ghosts = []
        for i in range(4):
            gx = sim.m.memory[symbols["_ghost_x"] + 2 * i]
            gy = sim.m.memory[symbols["_ghost_y"] + 2 * i]
            gm = sim.m.memory[symbols["_ghost_mode"] + 2 * i]
            ghosts.append((gx, gy, gm))
        powered = sim.var("_power_timer") > 40
        danger = set()
        if not powered:
            for gx, gy, gm in ghosts:
                if gm == 2:
                    for dx, dy, _ in DIRS + [(0, 0, "")]:
                        danger.add(((gx + dx) % 19, gy + dy))
        start = pac(sim)
        targets = set()
        for y in range(17):
            for x in range(19):
                if grid[y * 19 + x] in (2, 3):
                    targets.add((x, y))
        if sim.var("_bonus_active"):
            targets = {(9, 10)}
        if powered:
            for gx, gy, gm in ghosts:
                if gm == 2:
                    targets.add((gx, gy))
        # BFS ate o alvo mais perto
        prev = {start: None}
        q = deque([start])
        found = None
        while q:
            cur = q.popleft()
            if cur in targets and cur != start:
                found = cur
                break
            for dx, dy, _ in DIRS:
                nx, ny = (cur[0] + dx) % 19, cur[1] + dy
                if not (0 <= ny < 17):
                    continue
                if grid[ny * 19 + nx] in (1, 4):
                    continue
                if (nx, ny) in prev:
                    continue
                if (nx, ny) in danger and (nx, ny) not in targets:
                    continue
                prev[(nx, ny)] = cur
                q.append((nx, ny))
        if found is None:
            # sem rota segura: espera um pouco
            sim.run(0.3)
            t += 0.3
            continue
        node = found
        while prev[node] != start:
            node = prev[node]
        key = None
        for dx, dy, k in DIRS:
            if (start[0] + dx) % 19 == node[0] \
                    and start[1] + dy == node[1]:
                key = k
        if key:
            line, mask = KEY_POS[key]
            sim.pressed[line] = mask
            sim.run(0.15)
            sim.pressed[line] = 0
            sim.run(0.1)
            t += 0.25
        else:
            sim.run(0.2)
            t += 0.2
    return goal()


# come ate o bonus aparecer (60 pontos) e pega o bonus
# ou limpa o labirinto, o que vier primeiro
ok = autopilot(sim, lambda: sim.var("_bonus_active") == 1
               or sim.var("_level") > 1, 150.0)
check("bonus aparece abaixo da jaula apos 60 pontos",
      ok and sim.var("_dots_eaten") >= 60,
      "comidos=%d bonus=%d tipo=%d vidas=%d nivel=%d"
      % (sim.var("_dots_eaten"), sim.var("_bonus_active"),
         sim.var("_bonus_kind"), sim.var("_lives"),
         sim.var("_level")))
score_before = sim.var("_score")
ok = autopilot(sim, lambda: sim.var("_msg_id") == 13
               or sim.var("_level") > 1, 60.0)
check("bonus e coletado (ou labirinto limpo)",
      ok and sim.var("_score") > score_before,
      "pts %d->%d msg=%d nivel=%d" % (score_before,
      sim.var("_score"), sim.var("_msg_id"),
      sim.var("_level")))
check("segue vivo no jogo ou avancou de nivel",
      sim.var("_game_state") == 2 and sim.var("_lives") >= 1,
      "vidas=%d nivel=%d pts=%d" % (sim.var("_lives"),
      sim.var("_level"), sim.var("_score")))
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("T", 0.7)
    wait_until(sim, lambda: sim.var("_game_state") == 0, 3.0)
check("T abandona para o titulo", sim.var("_game_state") == 0,
      "estado=%d vidas=%d freeze=%d/%d msg=%d" % (sim.var("_game_state"), sim.var("_lives"), sim.var("_freeze_timer"), sim.var("_freeze_kind"), sim.var("_msg_id")))

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and pac(joy) == (9, 13))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0, 5.0)
joy.press("Q", 0.6)
wait_until(joy, lambda: joy.var("_pac_want") == 2, 6.0)
check("Q e o baixo do joystick 1 (parede segura)",
      joy.var("_pac_want") == 2 and joy.var("_pac_y") == 13,
      "want=%d pac=%s" % (joy.var("_pac_want"), pac(joy)))
joy.press("Y", 0.4)
ok = wait_until(joy, lambda: joy.var("_pac_x") < 9, 5.0)
check("joystick Y anda para a esquerda", ok,
      "pac=%s" % (pac(joy),))
joy.press("1", 0.4)
ok = wait_until(joy, lambda: joy.var("_pac_x") >= 9, 5.0)
check("joystick 1 anda para a direita", ok,
      "pac=%s" % (pac(joy),))
joy.press("I", 0.6)
wait_until(joy, lambda: joy.var("_pac_want") == 3, 6.0)
check("joystick I e cima (parede segura)",
      joy.var("_pac_want") == 3, "want=%d" % joy.var("_pac_want"))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
