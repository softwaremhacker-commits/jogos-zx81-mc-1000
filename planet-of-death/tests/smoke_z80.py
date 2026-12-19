#!/usr/bin/env python3
"""Smoke test do binario do PLANET OF DEATH num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas variantes: colorida CG6 128x192
(binario planet-of-death, porta 0x98) e fiel monocromatica
RG6/HGR 256x192 (planet-of-death-mono, porta 0x9E; detectada
pelo nome). Variaveis lidas pelos enderecos do .map. A simulacao
do AY impoe a direcao do registrador 7 (comeca errado de
proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz completa: linha r pelo latch ~(1<<r),
colunas @ABCDEFG / HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER,
\\ = espaco, ] = DEL) / 01234567 / 89:;,-./

Roteiro, mesmo nas duas variantes, digitando comandos de verdade
na matriz: titulo; comecar com ENTER; PEGAR LANTERNA (com erro
corrigido pelo DEL); AJUDA/INVENTARIO/comando desconhecido;
crateras e BARRA; gas toxico barrado sem mascara; floresta
(preview) e FRUTA; ninho: CHAVE guardada, DAR FRUTA, PEGAR
CHAVE; lago e MASCARA; caverna com lanterna, MOVER PEDRA,
PEGAR TANQUE; cratera toxica com mascara e CRISTAL; ruinas:
porta trancada, ABRIR PORTA, laboratorio e CELULA; nave:
DECOLAR falha sem instalar, INSTALAR CELULA/TANQUE, DECOLAR e
vitoria com pontuacao; recomeco e morte bebendo do lago acido.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "planet-of-death"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/planet-of-death-mono-screen.ppm" if MONO
    else "/tmp/planet-of-death-screen.ppm")
PREVIEW = "preview-mono.png" if MONO else "preview.png"
PREVIEW_TITLE = ("preview-title-mono.png" if MONO
                 else "preview-title.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_player_room", "_score", "_hi_score",
             "_moves", "_door_open", "_rock_moved", "_beast_fed",
             "_cell_in", "_tank_in", "_item_loc",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

# salas e itens (mesma numeracao do fonte)
POD, PLAIN, CRATER, FOREST, RUINS, NEST, LAKE, CAVE, LAB, \
    TOWER, TOXIC, SHIP = range(12)
LAMP, BAR, FRUIT, KEY, MASK, TANK, CELL, GEM = range(8)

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

    def run(self, sec):
        steps = int(sec * 368)
        for _ in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()

    def press(self, ch, sec=0.09):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_cmd(self, cmd):
        for ch in cmd:
            self.press(ch)
        self.press("\n")
        self.run(2.8)               # executa e redesenha a tela

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def item(self, idx):
        addr = symbols["_item_loc"] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def colors(self):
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

    def pixel(self, x, y):
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png):
    if MONO:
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
    img = img.resize((512, 384), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


# ---------- cenario 1: titulo
sim = Sim()
sim.run(4.5)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("estado titulo", sim.var("_game_state") == 0,
      str(sim.var("_game_state")))
check("reg7 configurado no titulo (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))
check("matriz completa varrida (8 linhas)",
      len(sim.latches_seen) == 8,
      str(sorted(hex(x) for x in sim.latches_seen)))
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9)
cols = sim.colors()
if MONO:
    check("titulo mono com tinta branca", cols[1] > 500, str(cols))
else:
    check("titulo CG6 com as 4 cores",
          all(c > 100 for c in cols), str(cols))
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)

# ---------- cenario 2: comeco, parser e DEL
sim.press("\n")
sim.run(3.5)
check("comecou na capsula", sim.var("_game_state") == 1
      and sim.var("_player_room") == POD,
      "estado=%d sala=%d" % (sim.var("_game_state"),
                             sim.var("_player_room")))
for ch in "PEGAR LANTERNX":
    sim.press(ch)
sim.press("\b")                     # DEL apaga o X
sim.press("A")
sim.press("\n")
sim.run(2.8)
check("PEGAR LANTERNA (DEL corrigiu)",
      sim.item(LAMP) == -2, str(sim.item(LAMP)))
sim.type_cmd("AJUDA")
sim.type_cmd("I")
sim.type_cmd("XYZZY")
check("AJUDA/I/desconhecido sem sair da capsula",
      sim.var("_player_room") == POD and sim.var("_moves") == 4,
      "sala=%d comandos=%d" % (sim.var("_player_room"),
                               sim.var("_moves")))
sim.type_cmd("LESTE")
check("LESTE: planicie", sim.var("_player_room") == PLAIN)
sim.type_cmd("N")
check("N: crateras", sim.var("_player_room") == CRATER)
sim.type_cmd("PEGAR BARRA")
check("pegou a barra", sim.item(BAR) == -2)
sim.type_cmd("NORTE")
check("gas toxico barra sem mascara",
      sim.var("_player_room") == CRATER,
      str(sim.var("_player_room")))

# ---------- cenario 3: floresta, fera e chave
sim.type_cmd("SUL")
sim.type_cmd("LESTE")
check("floresta de cristal", sim.var("_player_room") == FOREST)
save_images(sim, PPM, PREVIEW)
sim.type_cmd("PEGAR FRUTA")
sim.type_cmd("NORTE")
check("ninho da fera (com fruta)",
      sim.var("_player_room") == NEST)
sim.type_cmd("PEGAR CHAVE")
check("fera guarda a chave", sim.item(KEY) == NEST
      and sim.var("_beast_fed") == 0)
sim.type_cmd("DAR FRUTA")
check("fera alimentada", sim.var("_beast_fed") == 1
      and sim.item(FRUIT) == -3)
sim.type_cmd("PEGAR CHAVE")
check("pegou a chave", sim.item(KEY) == -2)

# ---------- cenario 4: lago, mascara, caverna e tanque
sim.type_cmd("SUL")
sim.type_cmd("SUL")
check("lago acido", sim.var("_player_room") == LAKE)
sim.type_cmd("PEGAR MASCARA")
sim.type_cmd("LESTE")
check("caverna (com lanterna)", sim.var("_player_room") == CAVE)
sim.type_cmd("PEGAR TANQUE")
check("tanque preso sob a pedra", sim.item(TANK) == CAVE
      and sim.var("_rock_moved") == 0)
sim.type_cmd("MOVER PEDRA")
check("pedra movida com a barra", sim.var("_rock_moved") == 1)
sim.type_cmd("PEGAR TANQUE")
check("pegou o tanque", sim.item(TANK) == -2)

# ---------- cenario 5: cristal, ruinas, laboratorio e celula
sim.type_cmd("OESTE")
sim.type_cmd("NORTE")
sim.type_cmd("OESTE")
sim.type_cmd("NORTE")
sim.type_cmd("NORTE")
check("cratera toxica (com mascara)",
      sim.var("_player_room") == TOXIC)
sim.type_cmd("PEGAR CRISTAL")
check("pegou o cristal", sim.item(GEM) == -2)
sim.type_cmd("SUL")
sim.type_cmd("LESTE")
check("ruinas antigas", sim.var("_player_room") == RUINS)
sim.type_cmd("SUL")
check("porta trancada barra o sul",
      sim.var("_player_room") == RUINS
      and sim.var("_door_open") == 0)
sim.type_cmd("ABRIR PORTA")
check("porta aberta com a chave", sim.var("_door_open") == 1)
sim.type_cmd("SUL")
check("laboratorio", sim.var("_player_room") == LAB)
sim.type_cmd("PEGAR CELULA")
check("pegou a celula", sim.item(CELL) == -2)

# ---------- cenario 6: nave, instalacao e vitoria
sim.type_cmd("NORTE")
sim.type_cmd("OESTE")
sim.type_cmd("SUL")
sim.type_cmd("SUL")
check("nave de resgate", sim.var("_player_room") == SHIP)
sim.type_cmd("DECOLAR")
check("decolar falha sem instalar",
      sim.var("_game_state") == 1)
sim.type_cmd("INSTALAR CELULA")
check("celula instalada", sim.var("_cell_in") == 1)
sim.type_cmd("INSTALAR TANQUE")
check("tanque instalado", sim.var("_tank_in") == 1)
sim.type_cmd("DECOLAR")
sim.run(2.0)
check("VITORIA: escapou do planeta",
      sim.var("_game_state") == 2,
      "estado=%d" % sim.var("_game_state"))
check("pontuacao do caminho completo (355)",
      sim.var("_score") == 355, str(sim.var("_score")))
check("recorde atualizado", sim.var("_hi_score") == 355,
      str(sim.var("_hi_score")))

# ---------- cenario 7: recomeco e morte no lago
sim.press("\n")
sim.run(3.5)
check("voltou ao titulo", sim.var("_game_state") == 0)
sim.press("\n")
sim.run(3.5)
check("novo jogo na capsula", sim.var("_game_state") == 1
      and sim.var("_player_room") == POD
      and sim.var("_score") == 0)
sim.type_cmd("LESTE")
sim.type_cmd("LESTE")
sim.type_cmd("SUL")
check("lago de novo", sim.var("_player_room") == LAKE)
sim.type_cmd("BEBER AGUA")
sim.run(2.0)
check("morreu bebendo do lago acido",
      sim.var("_game_state") == 3,
      "estado=%d" % sim.var("_game_state"))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
