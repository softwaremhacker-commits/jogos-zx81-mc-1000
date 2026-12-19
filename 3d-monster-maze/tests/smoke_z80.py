#!/usr/bin/env python3
"""Smoke test do binario do 3D MONSTER MAZE num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000, RG6 256x192, 1 bit/pixel; com --color, CG6
128x192, 2 bits/pixel). Variaveis do jogo sao lidas da memoria
pelos enderecos do .map do build (-m).

A simulacao do AY impoe a direcao do registrador 7, comecando de
proposito com reg7=0xFF (IOA entrada, IOB saida): o latch de
linha (reg 14) so e aceito com IOA saida e a leitura da matriz
(reg 15) so devolve dados com IOB entrada. Se o jogo nao
reescrever o reg7 a cada varredura, nenhuma tecla aparece.

Matriz simulada (bits ativos em 0):
  Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
             1/joy-dir=10 9/fogo=20
  Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
  Y4 (0xEF): espaco=08

Cenarios, cada um numa maquina fresca:
  1. titulo RG6 -> M comeca (teclado): labirinto perfeito 16x16
     (todas as celulas alcancaveis, bordas fechadas), Q avanca,
     O/P giram, A recua, rex caca e a distancia cai.
  2. rex na linha de visada: mensagem "REX HAS SEEN YOU" e
     previa de jogo com o rex no corredor.
  3. rex atras e perto: mensagem "RUN - HE IS BEHIND YOU".
  4. rex alcanca o jogador: perde vida e renasce no inicio.
  5. chegar na saida: escapa, bonus e nivel 2 com labirinto novo.
  6. game over com 1 vida e recomeco pelo M.
  7. fogo do joystick comeca (modo joystick): cima avanca,
     esquerda gira, baixo recua.
Com --color roda os cenarios 1 (adaptado), 2, 5 e 7 na variante
CG6 colorida e gera preview-color.png.
"""
import re
import sys
from collections import deque

import z80

COLOR = "--color" in sys.argv
args = [a for a in sys.argv[1:] if a != "--color"]
BIN = args[0] if args else ("3d-monster-maze-color" if COLOR
                            else "3d-monster-maze")
PPM = args[1] if len(args) > 1 else "/tmp/monster-screen.ppm"
SCR_W = 128 if COLOR else 256

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_player_x", "_player_y", "_player_dir", "_rex_x",
             "_rex_y", "_exit_x", "_exit_y", "_level_no", "_lives",
             "_score", "_escapes_count", "_deaths_count",
             "_steps_count", "_turns_count", "_rex_dist",
             "_rex_seen", "_rex_seen_depth", "_msg_code",
             "_maze_walls", "_control_joystick_mode", "_ticks",
             "_frame_no"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)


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
        self.reg7_writes = 0
        self.latches_seen = set()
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
            if reg == 7:
                self.reg7_writes += 1
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
                    self.latches_seen.add(value)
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

    def run(self, sec, sample=None):
        steps = int(sec * 368)
        for i in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()
            if sample is not None and i % 6 == 0:
                sample(self)

    def press(self, line, mask, sec=0.3):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.3)

    def hold(self, line, mask, sec):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def varu(self, name):
        addr = symbols[name]
        return self.m.memory[addr] | (self.m.memory[addr + 1] << 8)

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def walls(self):
        """Desempacota as paredes (2 bits/celula: E,S) em dict."""
        base = symbols["_maze_walls"]
        raw = bytes(self.m.memory[base:base + 64])
        east, south = {}, {}
        for idx in range(256):
            byte = raw[idx >> 2]
            shift = (idx & 3) * 2
            east[(idx % 16, idx // 16)] = (byte >> shift) & 1
            south[(idx % 16, idx // 16)] = (byte >> (shift + 1)) & 1
        return east, south

    def has_wall(self, x, y, d):
        east, south = self.walls()
        if d == 0:
            return y == 0 or south[(x, y - 1)]
        if d == 1:
            return east[(x, y)]
        if d == 2:
            return south[(x, y)]
        return x == 0 or east[(x - 1, y)]

    def pixel(self, x, y):
        if COLOR:
            b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
            return (b >> (6 - (x & 3) * 2)) & 3
        b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
        return (b >> (7 - (x & 7))) & 1

    def ink_count(self):
        if COLOR:
            counts = [0, 0, 0, 0]
            for i in range(0x8000, 0x8000 + 6144):
                b = self.m.memory[i]
                for shift in (6, 4, 2, 0):
                    counts[(b >> shift) & 3] += 1
            return counts
        black = white = 0
        for i in range(0x8000, 0x8000 + 6144):
            bits = bin(self.m.memory[i]).count("1")
            white += bits
            black += 8 - bits
        return [black, white]


def save_images(sim, ppm_path, png):
    if COLOR:
        palette = [(0, 200, 0), (240, 220, 0),
                   (0, 60, 220), (220, 30, 30)]
    else:
        palette = [(0, 0, 0), (255, 255, 255)]
    with open(ppm_path, "wb") as f:
        f.write(b"P6\n%d 192\n255\n" % SCR_W)
        for y in range(192):
            for x in range(SCR_W):
                f.write(bytes(palette[sim.pixel(x, y)]))
    try:
        from PIL import Image
    except ImportError:
        return False
    img = Image.new("RGB", (SCR_W, 192))
    img.putdata([palette[sim.pixel(x, y)]
                 for y in range(192) for x in range(SCR_W)])
    img = img.resize((SCR_W * 3, 576), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def poke_hold(sim, values, sec=0.25):
    def sample(s):
        for name, value in values.items():
            s.poke(name, value)
    sim.run(sec, sample=sample)


def wait_started(sim, timeout=10):
    """Espera setup+primeiro desenho (lentos no sccz80) terminarem."""
    waited = 0.0
    while waited < timeout:
        if (sim.var("_player_x"), sim.var("_player_y")) == (0, 15) \
                and sim.var("_rex_dist") > 0 \
                and sim.var("_lives") == 3:
            # confirma que o laco de jogo esta rodando
            frame = sim.var("_frame_no")
            sim.run(0.5)
            if sim.var("_frame_no") != frame:
                return True
        sim.run(0.25)
        waited += 0.25
    return False


def press_until(sim, line, mask, cond, timeout=6):
    """Segura a tecla ate o efeito aparecer (redesenho e lento)."""
    sim.pressed[line] = mask
    waited = 0.0
    while waited < timeout and not cond():
        sim.run(0.1)
        waited += 0.1
    sim.pressed[line] = 0
    sim.run(0.5)


def start_keyboard():
    sim = Sim()
    sim.run(2)
    sim.press(5, 0x02)                  # M comeca (teclado)
    wait_started(sim)
    return sim


def straight_corridor(sim, length=3):
    """Acha celula com `length` passos livres em linha reta."""
    dx = [0, 1, 0, -1]
    dy = [-1, 0, 1, 0]
    for y in range(16):
        for x in range(16):
            for d in range(4):
                cx, cy, ok = x, y, (x, y) != (15, 0)
                for _ in range(length):
                    if sim.has_wall(cx, cy, d):
                        ok = False
                        break
                    cx += dx[d]
                    cy += dy[d]
                    if (cx, cy) == (15, 0):
                        ok = False
                if ok:
                    return x, y, d, cx, cy
    return None


# ---------- cenario 1: titulo, M comeca, labirinto, mover/girar
sim = Sim()
sim.run(3)
want_mode = 0x98 if COLOR else 0x9E
check("video %s (porta 0x80=0x%02X)" %
      ("CG6" if COLOR else "RG6", want_mode),
      sim.video_mode == want_mode, hex(sim.video_mode or 0))
check("reg7 configurado no titulo (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY", sim.direction_violations == 0,
      str(sim.direction_violations))
check("linhas varridas Y0/Y1/Y4/Y5/Y7",
      {0xFE, 0xFD, 0xEF, 0xDF, 0x7F} <= sim.latches_seen,
      str(sorted(hex(x) for x in sim.latches_seen)))
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x103] == 0xFF and mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9
      and mem[0x163] == 0x00 and mem[0x164] == 0x80
      and mem[0x165] == 0x00 and mem[0x166] == 0x82)
check("vetor IM1 aponta para a IRQ propria",
      mem[0x38] == 0xC3 and (mem[0x39] | (mem[0x3A] << 8)) != 0x003B,
      hex(mem[0x39] | (mem[0x3A] << 8)))
counts = sim.ink_count()
if COLOR:
    check("tela de titulo colorida (4 cores presentes)",
          all(c > 500 for c in counts), str(counts))
else:
    check("tela de titulo desenhada (preto e branco)",
          counts[0] > 3000 and counts[1] > 20000, str(counts))
sim.run(0.7)
title_png = "preview-color-title.png" if COLOR else "preview-title.png"
save_images(sim, "/tmp/monster-title.ppm", title_png)
print(title_png, "atualizado")

sim.press(5, 0x02)                      # M comeca (teclado)
wait_started(sim)
check("M comeca no modo teclado: nivel 1, 3 vidas, 0 pts",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_level_no") == 1 and sim.var("_lives") == 3
      and sim.varu("_score") == 0,
      "nivel=%d vidas=%d" % (sim.var("_level_no"), sim.var("_lives")))
check("jogador no inicio (0,15), saida (15,0), rex longe (15,15)",
      (sim.var("_player_x"), sim.var("_player_y")) == (0, 15)
      and (sim.var("_exit_x"), sim.var("_exit_y")) == (15, 0)
      and (sim.var("_rex_x"), sim.var("_rex_y")) == (15, 15),
      "rex_dist=%d" % sim.var("_rex_dist"))
# labirinto perfeito: BFS alcanca as 256 celulas, bordas fechadas
east, south = sim.walls()
seen = {(0, 15)}
queue = deque([(0, 15)])
while queue:
    x, y = queue.popleft()
    for d, (nx, ny) in enumerate([(x, y - 1), (x + 1, y),
                                  (x, y + 1), (x - 1, y)]):
        if 0 <= nx < 16 and 0 <= ny < 16 and (nx, ny) not in seen \
                and not sim.has_wall(x, y, d):
            seen.add((nx, ny))
            queue.append((nx, ny))
border = all(east[(15, y)] and south[(x, 15)]
             for x in range(16) for y in range(16))
check("labirinto perfeito: 256 celulas alcancaveis, bordas fechadas",
      len(seen) == 256 and border, "alcancaveis=%d" % len(seen))
counts = sim.ink_count()
if COLOR:
    check("vista 3D colorida desenhada (paredes vermelhas, fundo azul)",
          counts[3] > 3000 and counts[2] > 3000, str(counts))
else:
    check("vista 3D desenhada (paredes pretas sobre branco)",
          counts[0] > 5000 and counts[1] > 15000, str(counts))
# Q avanca (nasce olhando para uma abertura)
pos0 = (sim.var("_player_x"), sim.var("_player_y"))
press_until(sim, 1, 0x04,
            lambda: (sim.var("_player_x"), sim.var("_player_y")) != pos0)
check("Q avanca uma celula e pontua celula nova (+25)",
      (sim.var("_player_x"), sim.var("_player_y")) != pos0
      and sim.var("_steps_count") >= 1 and sim.varu("_score") >= 25,
      "pos %s -> (%d,%d) pontos=%d" % (pos0, sim.var("_player_x"),
      sim.var("_player_y"), sim.varu("_score")))
dir0 = sim.var("_player_dir")
press_until(sim, 0, 0x04,
            lambda: sim.var("_player_dir") == (dir0 + 1) % 4)
check("P gira a direita", sim.var("_player_dir") == (dir0 + 1) % 4
      and sim.var("_turns_count") >= 1,
      "dir %d -> %d" % (dir0, sim.var("_player_dir")))
press_until(sim, 7, 0x02,
            lambda: sim.var("_player_dir") == dir0)
check("O gira a esquerda de volta", sim.var("_player_dir") == dir0,
      "dir=%d" % sim.var("_player_dir"))
pos1 = (sim.var("_player_x"), sim.var("_player_y"))
press_until(sim, 1, 0x01,
            lambda: (sim.var("_player_x"), sim.var("_player_y")) == pos0)
check("A recua para a celula anterior",
      (sim.var("_player_x"), sim.var("_player_y")) == pos0,
      "pos %s -> (%d,%d)" % (pos1, sim.var("_player_x"),
      sim.var("_player_y")))
# rex caca: distancia cai com o tempo parado
dist0 = sim.var("_rex_dist")
sim.run(4)
check("rex caca pelo caminho mais curto (distancia cai)",
      0 <= sim.var("_rex_dist") < dist0,
      "rex_dist %d -> %d" % (dist0, sim.var("_rex_dist")))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# ---------- cenario 2: rex na linha de visada + previa
sim2 = start_keyboard()
corr = straight_corridor(sim2, 3)
check("corredor reto de 3 celulas existe no labirinto",
      corr is not None, str(corr))
x, y, d, rx, ry = corr
# rex a 2 celulas a frente do jogador
dx = [0, 1, 0, -1]
dy = [-1, 0, 1, 0]
poke_hold(sim2, {"_player_x": x, "_player_y": y, "_player_dir": d,
                 "_rex_x": x + 2 * dx[d], "_rex_y": y + 2 * dy[d]},
          0.6)
for _ in range(30):
    if sim2.var("_msg_code") == 3:
        break
    sim2.run(0.1)
check("rex a frente: visto, mensagem de avistamento",
      sim2.var("_rex_seen") == 1
      and 1 <= sim2.var("_rex_seen_depth") <= 2
      and sim2.var("_msg_code") == 3,
      "visto=%d prof=%d msg=%d" % (sim2.var("_rex_seen"),
      sim2.var("_rex_seen_depth"), sim2.var("_msg_code")))
# previa: mantem jogador/rex na posicao enquanto a vista
# redesenha, e captura logo em seguida
poke_hold(sim2, {"_player_x": x, "_player_y": y, "_player_dir": d,
                 "_rex_x": x + 2 * dx[d], "_rex_y": y + 2 * dy[d],
                 "_rex_dist": 2},
          2.5)
png = "preview-color.png" if COLOR else "preview.png"
save_images(sim2, PPM, png)
print(png, "atualizado")

if not COLOR:
    # ---------- cenario 3: rex atras e perto
    # rex a 2 celulas atras; quando ele da o passo, a distancia
    # e recalculada e a mensagem de "atras" aparece
    sim3 = start_keyboard()
    x, y, d, rx, ry = straight_corridor(sim3, 3)
    poke_hold(sim3, {"_player_x": x + 2 * dx[d],
                     "_player_y": y + 2 * dy[d],
                     "_player_dir": d, "_rex_x": x, "_rex_y": y}, 0.3)
    for _ in range(40):
        if sim3.var("_msg_code") == 4:
            break
        sim3.run(0.1)
    check("rex atras e perto: mensagem RUN - HE IS BEHIND YOU",
          sim3.var("_msg_code") == 4 and sim3.var("_rex_seen") == 0,
          "msg=%d dist=%d" % (sim3.var("_msg_code"),
          sim3.var("_rex_dist")))

    # ---------- cenario 4: rex alcanca o jogador
    sim4 = start_keyboard()
    x, y, d, rx, ry = straight_corridor(sim4, 2)
    poke_hold(sim4, {"_player_x": x, "_player_y": y,
                     "_player_dir": d,
                     "_rex_x": x + dx[d], "_rex_y": y + dy[d]}, 0.3)
    sim4.run(10)
    check("rex alcanca: perde vida e renasce no inicio",
          sim4.var("_lives") == 2 and sim4.var("_deaths_count") == 1
          and (sim4.var("_player_x"), sim4.var("_player_y")) == (0, 15),
          "vidas=%d mortes=%d pos=(%d,%d)" % (sim4.var("_lives"),
          sim4.var("_deaths_count"), sim4.var("_player_x"),
          sim4.var("_player_y")))

# ---------- cenario 5: chegar na saida escapa e sobe o nivel
sim5 = start_keyboard()
# coloca o jogador numa celula vizinha aberta da saida, olhando p/ ela
placed = None
for d in range(4):
    nx = 15 - dx[d]
    ny = 0 - dy[d]
    if 0 <= nx < 16 and 0 <= ny < 16 \
            and not sim5.has_wall(nx, ny, d):
        placed = (nx, ny, d)
        break
check("saida tem vizinha aberta", placed is not None, str(placed))
nx, ny, d = placed
poke_hold(sim5, {"_player_x": nx, "_player_y": ny, "_player_dir": d,
                 "_rex_x": 0, "_rex_y": 0}, 0.3)
press_until(sim5, 1, 0x04,
            lambda: sim5.var("_escapes_count") == 1, timeout=10)
sim5.run(7)
check("entrar na saida escapa: bonus, nivel 2, labirinto novo",
      sim5.var("_escapes_count") == 1 and sim5.var("_level_no") == 2
      and sim5.varu("_score") >= 600
      and (sim5.var("_player_x"), sim5.var("_player_y")) == (0, 15),
      "fugas=%d nivel=%d pontos=%d" % (sim5.var("_escapes_count"),
      sim5.var("_level_no"), sim5.varu("_score")))

if not COLOR:
    # ---------- cenario 6: game over e recomeco
    sim6 = start_keyboard()
    sim6.poke("_lives", 1)
    x, y, d, rx, ry = straight_corridor(sim6, 2)
    poke_hold(sim6, {"_player_x": x, "_player_y": y,
                     "_player_dir": d,
                     "_rex_x": x + dx[d], "_rex_y": y + dy[d]}, 0.3)
    sim6.run(12)
    check("perder a ultima vida encerra o jogo",
          sim6.var("_lives") == 0 and sim6.var("_deaths_count") == 1,
          "vidas=%d mortes=%d" % (sim6.var("_lives"),
          sim6.var("_deaths_count")))
    sim6.press(5, 0x02)                 # M: volta ao titulo
    sim6.run(3)                         # desenho do titulo e lento
    sim6.press(5, 0x02)                 # M: recomeca
    wait_started(sim6)
    check("M apos o fim recomeca com 3 vidas e 0 pontos",
          sim6.var("_lives") == 3 and sim6.varu("_score") == 0
          and sim6.var("_level_no") == 1,
          "vidas=%d pontos=%d" % (sim6.var("_lives"),
          sim6.varu("_score")))

# ---------- cenario 7: fogo do joystick comeca (modo joystick)
sim7 = Sim()
sim7.run(2)
sim7.press(1, 0x20)                     # fogo / tecla 9
wait_started(sim7)
check("fogo comeca no modo joystick",
      sim7.var("_control_joystick_mode") == 1
      and sim7.var("_lives") == 3)
pos0 = (sim7.var("_player_x"), sim7.var("_player_y"))
press_until(sim7, 1, 0x02,
            lambda: (sim7.var("_player_x"), sim7.var("_player_y")) != pos0)
check("joystick cima avanca",
      (sim7.var("_player_x"), sim7.var("_player_y")) != pos0,
      "pos %s -> (%d,%d)" % (pos0, sim7.var("_player_x"),
      sim7.var("_player_y")))
dir0 = sim7.var("_player_dir")
press_until(sim7, 1, 0x08,
            lambda: sim7.var("_player_dir") == (dir0 + 3) % 4)
check("joystick esquerda gira",
      sim7.var("_player_dir") == (dir0 + 3) % 4,
      "dir %d -> %d" % (dir0, sim7.var("_player_dir")))
press_until(sim7, 1, 0x10,
            lambda: sim7.var("_player_dir") == dir0)
press_until(sim7, 1, 0x04,
            lambda: sim7.var("_steps_count") >= 2)
check("joystick baixo recua (bit Q no modo joystick)",
      sim7.var("_steps_count") >= 2,
      "passos=%d pos=(%d,%d)" % (sim7.var("_steps_count"),
      sim7.var("_player_x"), sim7.var("_player_y")))
check("nao travou (halted=False)", not sim7.m.halted)

ok = all(checks)
print("SMOKE TEST:", "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
