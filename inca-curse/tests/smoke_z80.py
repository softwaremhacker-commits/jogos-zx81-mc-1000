#!/usr/bin/env python3
"""Smoke test do binario do INCA CURSE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas variantes: colorida CG6 128x192
(binario inca-curse, porta 0x98) e fiel monocromatica
RG6/HGR 256x192 (inca-curse-mono, porta 0x9E; detectada
pelo nome). Variaveis lidas pelos enderecos do .map. A simulacao
do AY impoe a direcao do registrador 7 (comeca errado de
proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz completa: linha r pelo latch ~(1<<r),
colunas @ABCDEFG / HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER,
\\ = espaco, ] = DEL) / 01234567 / 89:;,-./

Roteiro, mesmo nas duas variantes, digitando comandos de verdade
na matriz: titulo; comecar com ENTER; galho pesado de folhas
(com erro corrigido pelo DEL); AJUDA/I/desconhecido; faca nos
degraus, porta de pedra barrando, cortar folhas, abrir porta
com o galho; tocha, medalhao quente sem galho, acender tocha;
corda, moedas sob a pedra, mover pedra; maos cheias (6) e
deposito na antecamara; altar, cortar fio, idolo; vaso na
piscina apagando a tocha, cripta barrada sem luz, reacender,
diadema; masmorra de areia com contagem, esmeralda, subir pela
corda; largar ferramentas, recolher os 6 tesouros e VITORIA na
clareira com 2250 pontos e recorde; recomeco e morte nos dardos
do altar; recomeco e morte soterrado na areia.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "inca-curse"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/inca-curse-mono-screen.ppm" if MONO
    else "/tmp/inca-curse-screen.ppm")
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
             "_moves", "_door_open", "_leaves_cut", "_fio_cut",
             "_torch_lit", "_rock_moved", "_entered",
             "_sand_turns", "_item_loc",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

# salas e itens (mesma numeracao do fonte)
CLEAR, STEPS, ANTE, FIRE, SERV, SACR, NICHE, POOL, GALL, \
    SAND, CRYPT = range(11)
KNIFE, BRANCH, TORCH, ROPE, MEDAL, COINS, IDOL, VASE, \
    EMER, DIADEM = range(10)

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

# ---------- cenario 2: clareira, galho e porta de pedra
sim.press("\n")
sim.run(3.5)
check("comecou na clareira", sim.var("_game_state") == 1
      and sim.var("_player_room") == CLEAR,
      "estado=%d sala=%d" % (sim.var("_game_state"),
                             sim.var("_player_room")))
for ch in "PEGAR GALHX":
    sim.press(ch)
sim.press("\b")                     # DEL apaga o X
sim.press("O")
sim.press("\n")
sim.run(2.8)
check("galho pesado de folhas (DEL corrigiu o comando)",
      sim.item(BRANCH) == CLEAR and sim.var("_leaves_cut") == 0)
sim.type_cmd("AJUDA")
sim.type_cmd("I")
sim.type_cmd("XYZZY")
check("AJUDA/I/desconhecido sem sair da clareira",
      sim.var("_player_room") == CLEAR and sim.var("_moves") == 4,
      "sala=%d comandos=%d" % (sim.var("_player_room"),
                               sim.var("_moves")))
sim.type_cmd("SUL")
check("degraus do templo", sim.var("_player_room") == STEPS)
sim.type_cmd("PEGAR FACA")
check("pegou a faca", sim.item(KNIFE) == -2)
sim.type_cmd("SUL")
check("porta de pedra barra o sul",
      sim.var("_player_room") == STEPS
      and sim.var("_door_open") == 0)
sim.type_cmd("NORTE")
sim.type_cmd("CORTAR FOLHAS")
check("folhas cortadas com a faca",
      sim.var("_leaves_cut") == 1)
sim.type_cmd("PEGAR GALHO")
check("pegou o galho", sim.item(BRANCH) == -2)
sim.type_cmd("SUL")
sim.type_cmd("ABRIR PORTA")
check("porta aberta com o galho", sim.var("_door_open") == 1)
sim.type_cmd("SUL")
check("antecamara (entrou no templo)",
      sim.var("_player_room") == ANTE
      and sim.var("_entered") == 1)

# ---------- cenario 3: fogo, medalhao, corda e moedas
sim.type_cmd("PEGAR TOCHA")
sim.type_cmd("LESTE")
check("sala do fogo", sim.var("_player_room") == FIRE)
sim.type_cmd("LARGAR GALHO")
sim.type_cmd("PEGAR MEDALHAO")
check("medalhao quente sem o galho",
      sim.item(MEDAL) == FIRE)
sim.type_cmd("PEGAR GALHO")
sim.type_cmd("PEGAR MEDALHAO")
check("medalhao puxado com o galho", sim.item(MEDAL) == -2)
sim.type_cmd("ACENDER TOCHA")
check("tocha acesa", sim.var("_torch_lit") == 1)
sim.type_cmd("OESTE")
sim.type_cmd("OESTE")
check("sala dos servos", sim.var("_player_room") == SERV)
sim.type_cmd("PEGAR CORDA")
sim.type_cmd("SUL")
check("nicho estreito", sim.var("_player_room") == NICHE)
sim.type_cmd("PEGAR MOEDAS")
check("moedas sob a pedra", sim.item(COINS) == NICHE
      and sim.var("_rock_moved") == 0)
sim.type_cmd("MOVER PEDRA")
check("pedra movida com o galho", sim.var("_rock_moved") == 1)
sim.type_cmd("PEGAR MOEDAS")
check("moedas pegas, maos cheias (6 itens)",
      sim.item(COINS) == -2 and sim.var("_score") == 390,
      "pontos=%d" % sim.var("_score"))

# ---------- cenario 4: deposito, altar, idolo e vaso
sim.type_cmd("NORTE")
sim.type_cmd("LESTE")
sim.type_cmd("LARGAR MEDALHAO")
sim.type_cmd("LARGAR MOEDAS")
check("tesouros depositados na antecamara",
      sim.item(MEDAL) == ANTE and sim.item(COINS) == ANTE
      and sim.var("_score") == 40,
      "pontos=%d" % sim.var("_score"))
sim.type_cmd("SUL")
check("camara do sacrificio", sim.var("_player_room") == SACR)
save_images(sim, PPM, PREVIEW)
sim.type_cmd("EXAMINAR ALTAR")
sim.type_cmd("CORTAR FIO")
check("fio da armadilha cortado", sim.var("_fio_cut") == 1)
sim.type_cmd("PEGAR IDOLO")
check("pegou o idolo", sim.item(IDOL) == -2)
sim.type_cmd("SUL")
check("piscina sagrada", sim.var("_player_room") == POOL)
sim.type_cmd("PEGAR VASO")
check("vaso pego mergulhando, tocha apagou",
      sim.item(VASE) == -2 and sim.var("_torch_lit") == 0)
sim.type_cmd("LESTE")
check("galeria", sim.var("_player_room") == GALL)
sim.type_cmd("LARGAR IDOLO")
sim.type_cmd("LARGAR VASO")
sim.type_cmd("LESTE")
check("cripta barrada sem tocha acesa",
      sim.var("_player_room") == GALL)

# ---------- cenario 5: reacender, diadema e areia
sim.type_cmd("OESTE")
sim.type_cmd("NORTE")
sim.type_cmd("NORTE")
sim.type_cmd("LESTE")
sim.type_cmd("ACENDER TOCHA")
check("tocha reacendida", sim.var("_torch_lit") == 1)
sim.type_cmd("OESTE")
sim.type_cmd("SUL")
sim.type_cmd("SUL")
sim.type_cmd("LESTE")
sim.type_cmd("LESTE")
check("cripta (com tocha acesa)",
      sim.var("_player_room") == CRYPT)
sim.type_cmd("PEGAR DIADEMA")
check("pegou o diadema", sim.item(DIADEM) == -2)
sim.type_cmd("OESTE")
sim.type_cmd("SUL")
check("masmorra de areia, contagem ligada",
      sim.var("_player_room") == SAND
      and sim.var("_sand_turns") == 9,
      "turnos=%d" % sim.var("_sand_turns"))
sim.type_cmd("ESPERAR")
check("areia sobe a cada comando",
      sim.var("_sand_turns") == 8)
sim.type_cmd("PEGAR ESMERALDA")
check("pegou a esmeralda", sim.item(EMER) == -2)
sim.type_cmd("USAR CORDA")
check("escalou de volta a galeria",
      sim.var("_player_room") == GALL)

# ---------- cenario 6: largar ferramentas e vitoria total
sim.type_cmd("LARGAR FACA")
sim.type_cmd("LARGAR GALHO")
sim.type_cmd("LARGAR TOCHA")
sim.type_cmd("LARGAR CORDA")
sim.type_cmd("PEGAR IDOLO")
sim.type_cmd("PEGAR VASO")
sim.type_cmd("OESTE")
sim.type_cmd("NORTE")
sim.type_cmd("NORTE")
sim.type_cmd("PEGAR MEDALHAO")
sim.type_cmd("PEGAR MOEDAS")
check("6 tesouros nas maos, ferramentas largadas",
      sim.item(MEDAL) == -2 and sim.item(COINS) == -2
      and sim.item(KNIFE) == GALL)
sim.type_cmd("NORTE")
check("degraus, saindo", sim.var("_player_room") == STEPS)
sim.type_cmd("NORTE")
sim.run(2.0)
check("VITORIA: escapou com o tesouro",
      sim.var("_game_state") == 2
      and sim.var("_player_room") == CLEAR,
      "estado=%d" % sim.var("_game_state"))
check("pontuacao maxima (2250)", sim.var("_score") == 2250,
      str(sim.var("_score")))
check("recorde atualizado", sim.var("_hi_score") == 2250,
      str(sim.var("_hi_score")))

# ---------- cenario 7: recomeco e morte nos dardos
sim.press("\n")
sim.run(3.5)
check("voltou ao titulo", sim.var("_game_state") == 0)
sim.press("\n")
sim.run(3.5)
check("novo jogo na clareira", sim.var("_game_state") == 1
      and sim.var("_player_room") == CLEAR
      and sim.var("_score") == 0)
for cmd in ("SUL", "PEGAR FACA", "NORTE", "CORTAR FOLHAS",
            "PEGAR GALHO", "SUL", "ABRIR PORTA", "SUL", "SUL"):
    sim.type_cmd(cmd)
check("sacrificio de novo, fio intacto",
      sim.var("_player_room") == SACR
      and sim.var("_fio_cut") == 0)
sim.type_cmd("PEGAR IDOLO")
sim.run(2.0)
check("morreu nos dardos do altar",
      sim.var("_game_state") == 3,
      "estado=%d" % sim.var("_game_state"))

# ---------- cenario 8: recomeco e morte na areia
sim.press("\n")
sim.run(3.5)
sim.press("\n")
sim.run(3.5)
for cmd in ("SUL", "PEGAR FACA", "NORTE", "CORTAR FOLHAS",
            "PEGAR GALHO", "SUL", "ABRIR PORTA", "SUL",
            "OESTE", "PEGAR CORDA", "LESTE", "SUL", "SUL",
            "LESTE", "SUL"):
    sim.type_cmd(cmd)
check("areia de novo, com corda",
      sim.var("_player_room") == SAND
      and sim.item(ROPE) == -2)
for _ in range(9):
    sim.type_cmd("ESPERAR")
sim.run(2.0)
check("morreu soterrado na areia",
      sim.var("_game_state") == 3,
      "estado=%d" % sim.var("_game_state"))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
