#!/usr/bin/env python3
"""Smoke test do binario do CAVERNAS DE MARTE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas variantes: colorida CG6 128x192
(binario cavernas-de-marte, porta 0x98) e fiel monocromatica
RG6/HGR 256x192 (cavernas-de-marte-mono, porta 0x9E; detectada
pelo nome). Variaveis lidas pelos enderecos do .map. A simulacao
do AY impoe a direcao do registrador 7 (comeca errado de
proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz completa 8x6: colunas @ABCDEFG / HIJKLMNO
/ PQRSTUVW / XYZ[ENTER][ESPACO][DEL]^_ / 01234567 / 89:;,-./
(linha = posicao na coluna, latch ativo baixo no reg14).
Roteiro digitado tecla a tecla, mesmo nas duas variantes:
titulo; ENTER comeca; descer, pegar lanterna/laser/cristal/
chave; laboratorio com guardiao (nucleo bloqueado, atacar com
laser, pegar nucleo); deposito e cilindro de oxigenio; ninho
do morcego; templo e idolo; reator, porta trancada, abrir com
a chave, cofre e tesouro; elevador a superficie e ESCAPAR
(vitoria); recomeco, AJUDA, comando invalido, INVENTARIO e
morte por falta de oxigenio.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cavernas-de-marte"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cavernas-mono-screen.ppm" if MONO
    else "/tmp/cavernas-screen.ppm")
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
for name in ("_game_state", "_room", "_oxygen", "_health",
             "_score", "_hi_score", "_turns", "_commands_done",
             "_inv_mask", "_treasures", "_last_result",
             "_guard_alive", "_bat_alive", "_door_open", "_kills",
             "_keys_seen", "_ticks"):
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

    def press(self, line, mask, sec=0.35):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.25)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def var8(self, name):
        return self.m.memory[symbols[name]]

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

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
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


COLS = ["@ABCDEFG", "HIJKLMNO", "PQRSTUVW", "XYZ[\\]^_",
        "01234567", "89:;,-./"]
KEYMAP = {}
for col, chars in enumerate(COLS):
    for row, ch in enumerate(chars):
        KEYMAP[ch] = (row, 1 << col)
KEYMAP["\r"] = KEYMAP["["]
KEYMAP[" "] = KEYMAP["\\"]


def type_cmd(sim, cmd):
    for ch in cmd + "\r":
        row, mask = KEYMAP[ch]
        sim.press(row, mask)
    sim.run(2.6)                    # executa e redesenha
    print("  cmd %-16s sala=%d resultado=%d o2=%d inv=%d" % (
        cmd, sim.var8("_room"), sim.var8("_last_result"),
        sim.var("_oxygen"), sim.var("_inv_mask")))


def wait_state(sim, state, timeout=10.0):
    waited = 0.0
    while sim.var8("_game_state") != state and waited < timeout:
        sim.run(0.2)
        waited += 0.2
    sim.run(2.5)
    return sim.var8("_game_state") == state


# ---------- cenario 1: titulo
sim = Sim()
sim.run(5.0)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("estado titulo", sim.var8("_game_state") == 0,
      str(sim.var8("_game_state")))
check("reg7 configurado (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))
check("8 linhas da matriz varridas",
      {0xFE, 0xFD, 0xFB, 0xF7, 0xEF, 0xDF, 0xBF, 0x7F}
      <= sim.latches_seen and sim.var("_keys_seen") == 0xFF,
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

# ---------- cenario 2: comeco e primeiros itens
row, mask = KEYMAP["\r"]
sim.press(row, mask)
wait_state(sim, 1)
check("ENTER comeca na superficie, O2 cheio",
      sim.var8("_game_state") == 1 and sim.var8("_room") == 0
      and sim.var("_oxygen") == 120,
      "estado=%d sala=%d o2=%d" % (sim.var8("_game_state"),
      sim.var8("_room"), sim.var("_oxygen")))
type_cmd(sim, "B")
check("desceu a entrada da caverna",
      sim.var8("_room") == 1 and sim.var8("_last_result") == 1,
      "sala=%d" % sim.var8("_room"))
type_cmd(sim, "PEGAR LANTERNA")
check("pegou a lanterna",
      sim.var("_inv_mask") & 1 and sim.var8("_last_result") == 2,
      "inv=%d" % sim.var("_inv_mask"))
type_cmd(sim, "L")
type_cmd(sim, "PEGAR LASER")
check("tunel: pegou o laser",
      sim.var8("_room") == 2 and sim.var("_inv_mask") & 4)
type_cmd(sim, "O")
type_cmd(sim, "O")
type_cmd(sim, "PEGAR CRISTAL")
check("camara de cristais: 1 tesouro",
      sim.var8("_room") == 3 and sim.var8("_treasures") == 1,
      "tes=%d" % sim.var8("_treasures"))
type_cmd(sim, "L")
type_cmd(sim, "S")
type_cmd(sim, "PEGAR CHAVE")
check("rio: pegou a chave",
      sim.var8("_room") == 4 and sim.var("_inv_mask") & 8)

# ---------- cenario 3: abismo, laboratorio e guardiao
type_cmd(sim, "L")
check("beira do abismo (escura, com lanterna)",
      sim.var8("_room") == 5)
type_cmd(sim, "B")
check("laboratorio com guardiao vivo",
      sim.var8("_room") == 6 and sim.var8("_guard_alive") == 1)
save_images(sim, PPM, PREVIEW)
type_cmd(sim, "PEGAR NUCLEO")
check("guardiao bloqueia o nucleo",
      sim.var8("_last_result") == 3
      and not (sim.var("_inv_mask") & 16)
      and sim.var("_health") == 95,
      "vida=%d" % sim.var("_health"))
type_cmd(sim, "ATACAR GUARDIAO")
check("laser derruba o guardiao",
      sim.var8("_guard_alive") == 0 and sim.var8("_kills") == 1
      and sim.var8("_last_result") == 4)
type_cmd(sim, "PEGAR NUCLEO")
check("pegou o nucleo de energia",
      bool(sim.var("_inv_mask") & 16))

# ---------- cenario 4: deposito, ninho, templo
type_cmd(sim, "L")
type_cmd(sim, "PEGAR CILINDRO")
o2_before = sim.var("_oxygen")
type_cmd(sim, "USAR CILINDRO")
check("cilindro recarrega oxigenio e some",
      sim.var("_oxygen") > o2_before
      and not (sim.var("_inv_mask") & 32)
      and sim.var8("_last_result") == 6,
      "o2 %d->%d" % (o2_before, sim.var("_oxygen")))
type_cmd(sim, "S")
check("ninho com morcego vivo",
      sim.var8("_room") == 8 and sim.var8("_bat_alive") == 1)
type_cmd(sim, "PEGAR FRUTA")
type_cmd(sim, "ATACAR MORCEGO")
check("morcego derrotado",
      sim.var8("_bat_alive") == 0 and sim.var8("_kills") == 2)
type_cmd(sim, "L")
type_cmd(sim, "PEGAR IDOLO")
check("templo: 2 tesouros",
      sim.var8("_room") == 9 and sim.var8("_treasures") == 2)

# ---------- cenario 5: reator, porta, cofre, fuga
type_cmd(sim, "B")
type_cmd(sim, "PEGAR BATERIA")
check("reator: bateria recolhida",
      sim.var8("_room") == 10 and bool(sim.var("_inv_mask") & 128))
type_cmd(sim, "O")
check("porta trancada barra o cofre",
      sim.var8("_room") == 10 and sim.var8("_last_result") == 3)
type_cmd(sim, "ABRIR PORTA")
check("chave verde abre a porta",
      sim.var8("_door_open") == 1 and sim.var8("_last_result") == 5)
type_cmd(sim, "O")
type_cmd(sim, "PEGAR TESOURO")
check("cofre: 3 tesouros",
      sim.var8("_room") == 11 and sim.var8("_treasures") == 3)
type_cmd(sim, "C")
check("elevador volta a superficie e recarrega O2",
      sim.var8("_room") == 0 and sim.var("_oxygen") == 120,
      "o2=%d" % sim.var("_oxygen"))
type_cmd(sim, "ESCAPAR")
wait_state(sim, 2)
check("VITORIA: escapou com nucleo e tesouros",
      sim.var8("_game_state") == 2
      and sim.var8("_last_result") == 7,
      "estado=%d" % sim.var8("_game_state"))
check("pontuacao da vitoria (>=650)",
      sim.var("_score") >= 650, str(sim.var("_score")))
check("recorde atualizado",
      sim.var("_hi_score") == sim.var("_score"))

# ---------- cenario 6: recomeco, parser e morte por O2
sim.press(row, mask)                # ENTER: volta ao titulo
wait_state(sim, 0)
check("voltou ao titulo", sim.var8("_game_state") == 0)
sim.press(row, mask)                # ENTER: nova expedicao
wait_state(sim, 1)
check("nova expedicao na superficie",
      sim.var8("_game_state") == 1 and sim.var8("_room") == 0
      and sim.var("_oxygen") == 120)
type_cmd(sim, "AJUDA")
check("AJUDA lista os verbos", sim.var8("_last_result") == 10)
type_cmd(sim, "XYZ")
check("comando invalido recusado", sim.var8("_last_result") == 3)
type_cmd(sim, "INVENTARIO")
check("INVENTARIO responde", sim.var8("_last_result") == 10)
check("comandos contados", sim.var("_commands_done") >= 3,
      str(sim.var("_commands_done")))
sim.poke("_oxygen", 1)
type_cmd(sim, "ESPERAR")
wait_state(sim, 3)
check("morte por falta de oxigenio",
      sim.var8("_game_state") == 3
      and sim.var8("_last_result") == 8,
      "estado=%d" % sim.var8("_game_state"))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
