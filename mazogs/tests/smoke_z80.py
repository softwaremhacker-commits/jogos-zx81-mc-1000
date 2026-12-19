#!/usr/bin/env python3
"""Smoke test do MAZOGS MC-1000 num emulador Z80 generico.

Roda as duas versoes com o mesmo roteiro:
  colorida CG6 128x192/4 cores (porta 0x80=0x98, padrao)
  fiel monocromatica RG6 256x192 (porta 0x80=0x9E, argv modo=mono)

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM em 0x8000. Variaveis do jogo sao lidas da memoria pelos
enderecos do .map do build (-m); quase todas sao char (1 byte),
so o placar e int.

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

Uso: smoke_z80.py [binario] [preview.png] [preview-title.png] [mono]
Cenarios, cada um numa maquina fresca:
  1. titulo -> M comeca (teclado): labirinto gerado com 4 espadas,
     4 prisioneiros, 4 Mazogs, tesouro alcancavel e longe.
  2. andar pelo corredor e janela rolando (camera segue).
  3. encostar no nicho pega a espada; encostar no prisioneiro
     revela a trilha ate o tesouro.
  4. Mazog persegue pelo labirinto (distancia BFS diminui).
  5. com espada, Mazog morre e a espada quebra.
  6. desarmado, Mazog mata e renasce na entrada.
  7. pegar o tesouro larga a espada (maos cheias); voltar a
     entrada com ele vence e sobe o nivel.
  8. game over com 1 vida e fogo recomeca.
  9. fogo do joystick comeca (modo joystick) e anda.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mazogs"
PREVIEW = sys.argv[2] if len(sys.argv) > 2 else "preview.png"
PREVIEW_TITLE = sys.argv[3] if len(sys.argv) > 3 else "preview-title.png"
MONO = len(sys.argv) > 4 and sys.argv[4] == "mono"
SG6 = len(sys.argv) > 4 and sys.argv[4] == "sg6"
MW, MH = 32, 17

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_hero_cx", "_hero_cy", "_level_no", "_score", "_lives",
             "_has_sword", "_carrying", "_mazogs_killed",
             "_prisoners_found", "_swords_found", "_deaths_count",
             "_wins_count", "_trail_on", "_trail_cells",
             "_treasure_cx", "_treasure_cy", "_treasure_on",
             "_mazog_cx", "_mazog_cy", "_mazog_on",
             "_sword_cx", "_sword_cy", "_sword_fx", "_sword_fy",
             "_pris_cx", "_pris_cy", "_pris_fx", "_pris_fy",
             "_sword_count", "_pris_count", "_mazog_count",
             "_cam_cx", "_cam_cy", "_maze", "_invuln",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)


class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038, bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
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

    def varb(self, name, off=0):
        return self.m.memory[symbols[name] + off]

    def varu(self, name):
        addr = symbols[name]
        return self.m.memory[addr] | (self.m.memory[addr + 1] << 8)

    def poke_b(self, name, value, off=0):
        self.m.memory[symbols[name] + off] = value & 0xFF

    def tile(self, x, y):
        return self.m.memory[symbols["_maze"] + y * MW + x] & 7

    def walkable(self, x, y):
        return 0 <= x < MW and 0 <= y < MH and self.tile(x, y) in (0, 4)

    def bfs_dist(self, sx, sy, tx, ty):
        dist = {(sx, sy): 0}
        queue = [(sx, sy)]
        for cx, cy in queue:
            if (cx, cy) == (tx, ty):
                return dist[(cx, cy)]
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                n = (cx + dx, cy + dy)
                if n not in dist and self.walkable(*n):
                    dist[n] = dist[(cx, cy)] + 1
                    queue.append(n)
        return -1

    def colors(self):
        counts = [0, 0, 0, 0]
        for i in range(0x8000, 0x8000 + 6144):
            b = self.m.memory[i]
            for shift in (6, 4, 2, 0):
                counts[(b >> shift) & 3] += 1
        return counts

    def sg6_blocks(self):
        """(blocos acesos, blocos amarelos) decodificando o SG6:
        byte da celula 2x3, bits7-6 cor CSS=0, bits5-0 blocos"""
        on = yellow = 0
        for i in range(512):
            b = self.m.memory[0x8000 + i]
            n = bin(b & 0x3F).count("1")
            on += n
            if (b >> 6) == 1:
                yellow += n
        return on, yellow

    def white_bits(self):
        return sum(bin(self.m.memory[i]).count("1")
                   for i in range(0x8000, 0x8000 + 6144))

    def pixel(self, x, y):
        if SG6:
            # x,y em blocos 64x48; devolve indice de cor ou -1 (preto)
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x >> 1)]
            bit = (y % 3) * 2 + (x & 1)
            return (b >> 6) if (b >> bit) & 1 else -1
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_image(sim, png):
    from PIL import Image
    if SG6:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220), (220, 30, 30)]
        img = Image.new("RGB", (64, 48))
        img.putdata([(0, 0, 0) if sim.pixel(x, y) < 0
                     else palette[sim.pixel(x, y)]
                     for y in range(48) for x in range(64)])
        img = img.resize((512, 384), Image.NEAREST)
        img.save(png)
        return
    if MONO:
        palette = [(0, 0, 0), (255, 255, 255)]
        w = 256
    else:
        palette = [(0, 200, 0), (240, 220, 0), (0, 60, 220), (220, 30, 30)]
        w = 128
    img = Image.new("RGB", (w, 192))
    img.putdata([palette[sim.pixel(x, y)]
                 for y in range(192) for x in range(w)])
    img = img.resize((512, 768 if not MONO else 384), Image.NEAREST)
    img.save(png)


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def poke_hold(sim, values, sec=0.25):
    """values: {(nome, offset): byte} forcados durante a espera"""
    def sample(s):
        for (name, off), value in values.items():
            s.poke_b(name, value, off)
    sim.run(sec, sample=sample)


def wait_title(sim):
    for _ in range(16):
        if sim.latches_seen:
            return
        sim.run(0.5)


def start_keyboard():
    sim = Sim()
    wait_title(sim)
    sim.press(5, 0x02)                  # M comeca (teclado)
    sim.run(2.5)                        # gerar labirinto + desenhar
    return sim


KEY = {(1, 0): (0, 0x04), (-1, 0): (7, 0x02),
       (0, -1): (1, 0x04), (0, 1): (1, 0x01)}   # P O Q A
JOY = {(1, 0): 0x10, (-1, 0): 0x08, (0, -1): 0x02, (0, 1): 0x04}


def free_dir(sim, x, y):
    for d in ((1, 0), (0, -1), (0, 1), (-1, 0)):
        if sim.walkable(x + d[0], y + d[1]) and sim.tile(x + d[0], y + d[1]) == 0:
            return d
    return None


# ---------- cenario 1: titulo e labirinto gerado
sim = Sim()
wait_title(sim)
want_port = 0x60 if SG6 else (0x9E if MONO else 0x98)
check("video %s (porta 0x80=0x%02X)" % (
      "SG6 blocos" if SG6 else ("RG6 mono" if MONO else "CG6"),
      want_port), sim.video_mode == want_port, hex(sim.video_mode or 0))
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
if SG6:
    check("titulo SG6 desenhado (blocos coloridos sobre preto)",
          sim.sg6_blocks()[0] > 300 and sim.sg6_blocks()[1] > 50,
          str(sim.sg6_blocks()))
elif MONO:
    check("titulo monocromatico desenhado (branco sobre preto)",
          3000 < sim.white_bits() < 30000, str(sim.white_bits()))
else:
    check("titulo desenhado (parede vermelha, chao azul, amarelo)",
          sim.colors()[3] > 1500 and sim.colors()[2] > 3000
          and sim.colors()[1] > 500, str(sim.colors()))
save_image(sim, PREVIEW_TITLE)
print(PREVIEW_TITLE, "atualizado")

sim.press(5, 0x02)                      # M comeca (teclado)
sim.run(2.5)
hx, hy = sim.varb("_hero_cx"), sim.varb("_hero_cy")
tx, ty = sim.varb("_treasure_cx"), sim.varb("_treasure_cy")
dist_treasure = sim.bfs_dist(hx, hy, tx, ty)
check("M comeca no modo teclado: entrada, 3 vidas, nivel 1",
      sim.varb("_control_joystick_mode") == 0
      and (hx, hy) == (1, 9) and sim.varb("_lives") == 3
      and sim.varb("_level_no") == 1 and sim.varu("_score") == 0,
      "pos=(%d,%d) vidas=%d" % (hx, hy, sim.varb("_lives")))
check("labirinto: 4 espadas, 4 prisioneiros, 4 Mazogs",
      sim.varb("_sword_count") == 4 and sim.varb("_pris_count") == 4
      and sim.varb("_mazog_count") == 4,
      "espadas=%d prisioneiros=%d mazogs=%d" % (
          sim.varb("_sword_count"), sim.varb("_pris_count"),
          sim.varb("_mazog_count")))
check("tesouro alcancavel e longe da entrada (BFS >= 20)",
      dist_treasure >= 20, "distancia=%d tesouro=(%d,%d)"
      % (dist_treasure, tx, ty))
check("nichos de espada/prisioneiro nas paredes com corredor vizinho",
      all(sim.tile(sim.varb("_sword_cx", i), sim.varb("_sword_cy", i)) == 2
          and sim.walkable(sim.varb("_sword_fx", i),
                           sim.varb("_sword_fy", i))
          for i in range(4))
      and all(sim.tile(sim.varb("_pris_cx", i), sim.varb("_pris_cy", i)) == 3
              and sim.walkable(sim.varb("_pris_fx", i),
                               sim.varb("_pris_fy", i))
              for i in range(4)))
check("Mazogs nascem longe da entrada (BFS >= 20)",
      all(sim.bfs_dist(hx, hy, sim.varb("_mazog_cx", i),
                       sim.varb("_mazog_cy", i)) >= 20
          for i in range(4)),
      str([sim.bfs_dist(hx, hy, sim.varb("_mazog_cx", i),
                        sim.varb("_mazog_cy", i)) for i in range(4)]))
if SG6:
    check("janela do labirinto SG6 desenhada (blocos, 16x12 celulas)",
          sim.sg6_blocks()[0] > 800, str(sim.sg6_blocks()))
elif MONO:
    check("janela do labirinto monocromatica desenhada",
          3000 < sim.white_bits() < 30000, str(sim.white_bits()))
else:
    check("janela do labirinto CG6 desenhada (4 cores)",
          sim.colors()[0] > 200 and sim.colors()[1] > 300
          and sim.colors()[2] > 3000 and sim.colors()[3] > 1500,
          str(sim.colors()))

# ---------- cenario 2: andar e janela rolando
d = free_dir(sim, hx, hy)
line, mask = KEY[d]
sim.hold(line, mask, 0.6)
sim.run(0.2)
check("tecla de direcao anda pelo corredor",
      (sim.varb("_hero_cx"), sim.varb("_hero_cy")) != (hx, hy),
      "pos (%d,%d) -> (%d,%d)" % (hx, hy, sim.varb("_hero_cx"),
      sim.varb("_hero_cy")))
poke_hold(sim, {("_hero_cx", 0): tx - 1 if sim.walkable(tx - 1, ty) else tx,
                ("_hero_cy", 0): ty,
                ("_invuln", 0): 200}, 0.3)
sim.run(0.3)
check("janela rola: camera segue o aventureiro ate o fundo",
      sim.varb("_cam_cx") > 0, "cam=(%d,%d)" % (sim.varb("_cam_cx"),
      sim.varb("_cam_cy")))
check("sem violacao de direcao do AY no jogo",
      sim.direction_violations == 0, str(sim.direction_violations))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 100,
      str(sim.reg7_writes))

# ---------- cenario 3: espada e prisioneiro nos nichos
sim3 = start_keyboard()
fx, fy = sim3.varb("_sword_fx"), sim3.varb("_sword_fy")
sx, sy = sim3.varb("_sword_cx"), sim3.varb("_sword_cy")
poke_hold(sim3, {("_hero_cx", 0): fx, ("_hero_cy", 0): fy,
                 ("_invuln", 0): 200}, 0.2)
line, mask = KEY[(sx - fx, sy - fy)]
sim3.pressed[line] = mask
poke_hold(sim3, {("_invuln", 0): 200}, 1.5)
sim3.pressed[line] = 0
sim3.run(0.2)
check("encostar no nicho pega a espada (+20)",
      sim3.varb("_swords_found") == 1
      and (sim3.varb("_has_sword") == 1
           or sim3.varb("_mazogs_killed") >= 1)
      and sim3.varu("_score") >= 20,
      "espada=%d pontos=%d" % (sim3.varb("_has_sword"),
      sim3.varu("_score")))

fx, fy = sim3.varb("_pris_fx"), sim3.varb("_pris_fy")
px, py = sim3.varb("_pris_cx"), sim3.varb("_pris_cy")
poke_hold(sim3, {("_hero_cx", 0): fx, ("_hero_cy", 0): fy,
                 ("_invuln", 0): 200}, 0.2)
line, mask = KEY[(px - fx, py - fy)]
sim3.pressed[line] = mask
poke_hold(sim3, {("_invuln", 0): 200}, 1.5)
sim3.pressed[line] = 0
sim3.run(0.2)
check("prisioneiro revela a trilha ate o tesouro (+50)",
      sim3.varb("_prisoners_found") == 1 and sim3.varb("_trail_on") == 1
      and sim3.varb("_trail_cells") > 5,
      "prisioneiros=%d trilha=%d celulas=%d pos=(%d,%d) nicho=(%d,%d)"
      % (sim3.varb("_prisoners_found"), sim3.varb("_trail_on"),
      sim3.varb("_trail_cells"), sim3.varb("_hero_cx"),
      sim3.varb("_hero_cy"), px, py))

# previa de jogo: aventureiro, trilha e um Mazog na janela
camx, camy = sim3.varb("_cam_cx"), sim3.varb("_cam_cy")
spot = None
for yy in range(camy, camy + 10):
    for xx in range(camx, camx + 8):
        if sim3.walkable(xx, yy) and (xx, yy) != (fx, fy) \
                and abs(xx - fx) + abs(yy - fy) == 3:
            spot = (xx, yy)
if spot:
    poke_hold(sim3, {("_mazog_cx", 0): spot[0], ("_mazog_cy", 0): spot[1],
                     ("_mazog_on", 0): 1, ("_invuln", 0): 0}, 0.2)
best = (0, None)
for _ in range(24):
    sim3.run(0.02)
    metric = (sim3.sg6_blocks()[1] if SG6 else
              sim3.white_bits() if MONO else sim3.colors()[1])
    if metric > best[0]:
        best = (metric, bytes(sim3.m.memory[0x8000:0x8000 + 6144]))


class Snap:
    def pixel(self, x, y):
        if SG6:
            # x,y em blocos 64x48; devolve indice de cor ou -1 (preto)
            b = best[1][(y // 3) * 32 + (x >> 1)]
            bit = (y % 3) * 2 + (x & 1)
            return (b >> 6) if (b >> bit) & 1 else -1
        if MONO:
            b = best[1][y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = best[1][y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


save_image(Snap(), PREVIEW)
print(PREVIEW, "atualizado")

# ---------- cenario 4: Mazog persegue
sim4 = start_keyboard()
mx, my = sim4.varb("_mazog_cx"), sim4.varb("_mazog_cy")
d0 = sim4.bfs_dist(1, 9, mx, my)
sim4.run(4)
mx2, my2 = sim4.varb("_mazog_cx"), sim4.varb("_mazog_cy")
d1 = sim4.bfs_dist(sim4.varb("_hero_cx"), sim4.varb("_hero_cy"), mx2, my2)
check("Mazog persegue pelos corredores (BFS diminui)",
      (mx2, my2) != (mx, my) and 0 <= d1 < d0,
      "mazog (%d,%d)->(%d,%d) distancia %d->%d" % (mx, my, mx2, my2, d0, d1))

# ---------- cenario 5: espada mata Mazog e quebra
sim5 = start_keyboard()
sim5.poke_b("_has_sword", 1)
sim5.poke_b("_mazog_on", 1)
poke_hold(sim5, {("_mazog_cx", 0): sim5.varb("_hero_cx"),
                 ("_mazog_cy", 0): sim5.varb("_hero_cy"),
                 ("_invuln", 0): 0}, 0.3)
sim5.run(0.5)
check("com espada, Mazog morre, espada quebra (+200)",
      sim5.varb("_mazogs_killed") == 1 and sim5.varb("_has_sword") == 0
      and sim5.varb("_mazog_on") == 0 and sim5.varu("_score") >= 200
      and sim5.varb("_lives") == 3,
      "mortos=%d espada=%d pontos=%d" % (sim5.varb("_mazogs_killed"),
      sim5.varb("_has_sword"), sim5.varu("_score")))

# ---------- cenario 6: desarmado, Mazog mata
sim6 = start_keyboard()
poke_hold(sim6, {("_mazog_cx", 0): sim6.varb("_hero_cx"),
                 ("_mazog_cy", 0): sim6.varb("_hero_cy"),
                 ("_mazog_on", 0): 1, ("_invuln", 0): 0}, 0.3)
sim6.run(2.5)
check("desarmado, Mazog mata e renasce na entrada",
      sim6.varb("_lives") == 2 and sim6.varb("_deaths_count") == 1
      and (sim6.varb("_hero_cx"), sim6.varb("_hero_cy")) == (1, 9),
      "vidas=%d mortes=%d pos=(%d,%d)" % (sim6.varb("_lives"),
      sim6.varb("_deaths_count"), sim6.varb("_hero_cx"),
      sim6.varb("_hero_cy")))

# ---------- cenario 7: tesouro, maos cheias e fuga
sim7 = start_keyboard()
tx, ty = sim7.varb("_treasure_cx"), sim7.varb("_treasure_cy")
sim7.poke_b("_has_sword", 1)
poke_hold(sim7, {("_hero_cx", 0): tx,
                 ("_hero_cy", 0): ty, ("_invuln", 0): 200}, 0.3)
sim7.run(0.3)
check("pegar o tesouro larga a espada: maos cheias (+500)",
      sim7.varb("_carrying") == 1 and sim7.varb("_has_sword") == 0
      and sim7.varb("_treasure_on") == 0 and sim7.varu("_score") >= 500,
      "carregando=%d espada=%d pontos=%d" % (sim7.varb("_carrying"),
      sim7.varb("_has_sword"), sim7.varu("_score")))
poke_hold(sim7, {("_hero_cx", 0): 0, ("_hero_cy", 0): 9,
                 ("_invuln", 0): 200}, 0.3)
sim7.run(6)
check("voltar a entrada com o tesouro vence e sobe o nivel (+1000)",
      sim7.varb("_wins_count") == 1 and sim7.varb("_level_no") == 2
      and (sim7.varb("_hero_cx"), sim7.varb("_hero_cy")) == (1, 9)
      and sim7.varu("_score") >= 1500,
      "fugas=%d nivel=%d pontos=%d" % (sim7.varb("_wins_count"),
      sim7.varb("_level_no"), sim7.varu("_score")))

# ---------- cenario 8: game over e recomeco
sim8 = start_keyboard()
sim8.poke_b("_lives", 1)
poke_hold(sim8, {("_mazog_cx", 0): sim8.varb("_hero_cx"),
                 ("_mazog_cy", 0): sim8.varb("_hero_cy"),
                 ("_mazog_on", 0): 1, ("_invuln", 0): 0}, 0.3)
sim8.run(3)
check("perder a ultima vida encerra o jogo",
      sim8.varb("_lives") == 0 and sim8.varb("_deaths_count") == 1,
      "vidas=%d mortes=%d" % (sim8.varb("_lives"),
      sim8.varb("_deaths_count")))
sim8.press(5, 0x02)                     # M: volta ao titulo
sim8.run(0.5)
sim8.press(5, 0x02)                     # M: recomeca
sim8.run(3)
check("fogo apos o fim recomeca com 3 vidas",
      sim8.varb("_lives") == 3 and sim8.varu("_score") == 0,
      "vidas=%d pontos=%d" % (sim8.varb("_lives"), sim8.varu("_score")))

# ---------- cenario 9: fogo do joystick comeca (modo joystick)
sim9 = Sim()
wait_title(sim9)
sim9.press(1, 0x20)                     # fogo / tecla 9
sim9.run(2.5)
hx, hy = sim9.varb("_hero_cx"), sim9.varb("_hero_cy")
check("fogo comeca no modo joystick",
      sim9.varb("_control_joystick_mode") == 1
      and sim9.varb("_lives") == 3 and (hx, hy) == (1, 9))
d = free_dir(sim9, hx, hy)
sim9.hold(1, JOY[d], 0.6)
sim9.run(0.2)
check("joystick anda pelo corredor (Q e baixo neste modo)",
      (sim9.varb("_hero_cx"), sim9.varb("_hero_cy")) != (hx, hy),
      "pos (%d,%d) -> (%d,%d)" % (hx, hy, sim9.varb("_hero_cx"),
      sim9.varb("_hero_cy")))
check("nao travou (halted=False)", not sim9.m.halted)

ok = all(checks)
print("SMOKE TEST %s:" % ("SG6 FIEL-COLORIDO" if SG6 else
      "MONO RG6" if MONO else "COLORIDO CG6"),
      "OK" if ok else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if ok else 1)
