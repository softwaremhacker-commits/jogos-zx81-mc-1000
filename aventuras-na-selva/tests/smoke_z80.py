#!/usr/bin/env python3
"""Smoke test do AVENTURAS NA SELVA num emulador Z80 generico.

Carrega o binario em 0x0100, entra em 0x0200 (gaming/TLOAD),
simula AY-3-8910 e porta 0x80, interrupt de 368 Hz, confere a
VRAM (0x8000). Roda nas duas variantes: CG6 (porta 0x98) e mono
RG6/HGR (nome com -mono, porta 0x9E). A simulacao do AY impoe a
direcao do reg7 (comeca errado): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa Y0-Y7 x D0-D5
(mapa da ROM: "@HPX08","AIQY19","BJRZ2:","CKS<ENTER>3;",
"DLT 4<","EMU<DEL>5=","FNV^6>","GOW_7?"); os comandos sao
DIGITADOS letra a letra, como no aparelho.
Roteiro de vitoria: titulo, ajuda, pegar itens, caverna escura
barrando, fruta/madeira, chave/cabana (fosforo/pilha), posto
(lanterna), rio (beber/encher/pescar), mirante, espelho,
pantano com facao, caverna com luz, estatua de ouro e fogueira
no mirante = resgate com tesouro; depois recomeco e morte.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "aventuras-na-selva"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/aventuras-mono-screen.ppm" if MONO
    else "/tmp/aventuras-screen.ppm")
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
for name in ("_room", "_health", "_hunger", "_thirst",
             "_score", "_hi_score", "_game_state",
             "_ending_code", "_moves", "_parser_code",
             "_has_treasure", "_inv_count", "_ticks"):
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

    def run(self, sec):
        steps = int(sec * 368)
        for _ in range(steps):
            self.m.ticks_to_stop = 3579545 // 368
            self.m.run()
            self.m.on_handle_active_int()

    def press(self, line, mask, sec=0.18):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.14)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def pop(self, idx):
        addr = symbols["_pop"] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke_pop(self, idx, value):
        addr = symbols["_pop"] + idx * 2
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
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)



# ---------- digitacao na matriz completa ----------
KEYMAP = ["@HPX08", "AIQY19", "BJRZ2:", "CKS\r3;",
          "DLT 4<", "EMU\x7f5=", "FNV^6>", "GOW_7?"]
KEYPOS = {}
for _r, _row in enumerate(KEYMAP):
    for _c, _ch in enumerate(_row):
        KEYPOS[_ch] = (_r, 1 << _c)


def type_key(sim, ch):
    line, mask = KEYPOS[ch]
    sim.press(line, mask)


def cmd(sim, text):
    sim.run(1.6)
    for ch in text:
        type_key(sim, ch)
    type_key(sim, "\r")
    sim.run(0.6)


def wait_state(sim, state, timeout=8.0):
    waited = 0.0
    while sim.var("_game_state") != state and waited < timeout:
        sim.run(0.2)
        waited += 0.2
    sim.run(1.0)
    return sim.var("_game_state") == state


# ---------- titulo ----------
sim = Sim()
sim.run(3.0)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("estado titulo", sim.var("_game_state") == 0)
check("reg7 configurado (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, str(sim.direction_violations))
check("matriz inteira varrida Y0-Y7",
      {0xFE, 0xFD, 0xFB, 0xF7, 0xEF, 0xDF, 0xBF, 0x7F}
      <= sim.latches_seen,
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
sim.run(2.5)
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)

# ---------- comeco e ajuda ----------
type_key(sim, "\r")
wait_state(sim, 1)
check("comecou na clareira, saude 100",
      sim.var("_room") == 0 and sim.var("_health") == 100,
      "sala=%d saude=%d" % (sim.var("_room"), sim.var("_health")))
cmd(sim, "AJUDA")
check("tela de ajuda", sim.var("_game_state") == 2)
type_key(sim, "\r")
sim.run(0.8)
check("voltou da ajuda ao jogo", sim.var("_game_state") == 1)

# ---------- parser e itens iniciais ----------
cmd(sim, "PEGAR FACAO")
check("parser PEGAR (codigo 2), mochila 1",
      sim.var("_parser_code") == 2 and sim.var("_inv_count") == 1,
      "parser=%d inv=%d" % (sim.var("_parser_code"),
                            sim.var("_inv_count")))
cmd(sim, "PEGAR CANTIL")
cmd(sim, "PEGAR MAPA")
check("mochila com 3 itens", sim.var("_inv_count") == 3)
cmd(sim, "INVENTARIO")
check("parser INVENTARIO (codigo 6)",
      sim.var("_parser_code") == 6)
cmd(sim, "XYZABC")
check("comando invalido nao move nem quebra",
      sim.var("_parser_code") == 0 and sim.var("_room") == 0)
cmd(sim, "EXAMINAR MAPA")
check("parser EXAMINAR (codigo 5)",
      sim.var("_parser_code") == 5)

# ---------- caverna escura barra sem lanterna ----------
cmd(sim, "SUL")
cmd(sim, "SUL")
check("chegou a boca da caverna (sala 6)",
      sim.var("_room") == 6, str(sim.var("_room")))
health_before = sim.var("_health")
cmd(sim, "LESTE")
check("escuro barra e machuca (saude -5)",
      sim.var("_room") == 6
      and sim.var("_health") == health_before - 5,
      "sala=%d saude=%d" % (sim.var("_room"), sim.var("_health")))
cmd(sim, "NORTE")
cmd(sim, "NORTE")
check("voltou a clareira", sim.var("_room") == 0)

# ---------- mata: fruta e madeira ----------
cmd(sim, "NORTE")
check("mata fechada (sala 1)", sim.var("_room") == 1)
cmd(sim, "PEGAR FRUTA")
cmd(sim, "CORTAR GALHOS")
check("fruta e madeira na mochila (5)",
      sim.var("_inv_count") == 5, str(sim.var("_inv_count")))
hunger_before = sim.var("_hunger")
cmd(sim, "COMER FRUTA")
check("comer fruta alivia a fome",
      sim.var("_hunger") > hunger_before
      and sim.var("_inv_count") == 4,
      "fome %d->%d" % (hunger_before, sim.var("_hunger")))

# ---------- chave e cabana ----------
cmd(sim, "LESTE")
check("margem de lama (sala 3)", sim.var("_room") == 3)
cmd(sim, "PEGAR CHAVE")
cmd(sim, "LESTE")
check("cabana trancada barra", sim.var("_room") == 3)
cmd(sim, "ABRIR PORTA")
cmd(sim, "LESTE")
check("entrou na cabana (sala 4)", sim.var("_room") == 4)
cmd(sim, "PEGAR FOSFORO")
cmd(sim, "PEGAR PILHA")
check("mochila cheia com 7", sim.var("_inv_count") == 7)
cmd(sim, "SOLTAR CHAVE")
cmd(sim, "SOLTAR MAPA")
check("soltou chave e mapa (5)", sim.var("_inv_count") == 5)

# ---------- posto: lanterna ----------
cmd(sim, "OESTE")
cmd(sim, "NORTE")
check("posto de pesquisa (sala 12)", sim.var("_room") == 12)
cmd(sim, "PEGAR LANTERNA")
cmd(sim, "ACENDER LANTERNA")
check("lanterna acesa (parser ACENDER=10)",
      sim.var("_parser_code") == 10 and sim.var("_inv_count") == 6)

# ---------- rio: beber, encher, pescar ----------
cmd(sim, "SUL")
cmd(sim, "SUL")
check("rio claro (sala 2)", sim.var("_room") == 2)
cmd(sim, "BEBER AGUA")
check("beber no rio zera a sede", sim.var("_thirst") >= 95,
      str(sim.var("_thirst")))
cmd(sim, "ENCHER CANTIL")
cmd(sim, "PESCAR")
check("pescou um peixe (mochila 7)", sim.var("_inv_count") == 7)
cmd(sim, "COMER PEIXE")
check("comeu o peixe (mochila 6)", sim.var("_inv_count") == 6)

# ---------- mirante e espelho ----------
cmd(sim, "LESTE")
cmd(sim, "NORTE")
check("mirante (sala 9)", sim.var("_room") == 9)
sim.run(2.5)
save_images(sim, PPM, PREVIEW)
cmd(sim, "OESTE")
check("arvore gigante (sala 11)", sim.var("_room") == 11)
cmd(sim, "SUBIR ARVORE")
cmd(sim, "PEGAR ESPELHO")
check("espelho na mochila (7)", sim.var("_inv_count") == 7)

# ---------- pantano com facao e caverna com luz ----------
cmd(sim, "SUL")
cmd(sim, "SUL")
cmd(sim, "SUL")
check("trilha de pedras (sala 5)", sim.var("_room") == 5)
health_before = sim.var("_health")
cmd(sim, "LESTE")
check("pantano: jacare recua do facao",
      sim.var("_room") == 10
      and sim.var("_health") >= health_before - 1,
      "sala=%d saude=%d" % (sim.var("_room"), sim.var("_health")))
cmd(sim, "OESTE")
cmd(sim, "SUL")
cmd(sim, "LESTE")
check("fundo da caverna com luz (sala 7)",
      sim.var("_room") == 7, str(sim.var("_room")))
cmd(sim, "SOLTAR PILHA")
cmd(sim, "PEGAR ESTATUA")
check("estatua de ouro na mochila",
      sim.var("_has_treasure") == 1 and sim.var("_score") >= 250,
      "tesouro=%d pts=%d" % (sim.var("_has_treasure"),
                             sim.var("_score")))

# ---------- volta e fogueira: vitoria ----------
cmd(sim, "OESTE")
cmd(sim, "NORTE")
cmd(sim, "NORTE")
cmd(sim, "LESTE")
cmd(sim, "LESTE")
cmd(sim, "NORTE")
check("de volta ao mirante com o tesouro",
      sim.var("_room") == 9 and sim.var("_has_treasure") == 1)
cmd(sim, "ACENDER FOGUEIRA")
wait_state(sim, 3)
check("RESGATE COM TESOURO (fim 1)",
      sim.var("_ending_code") == 1 and sim.var("_game_state") == 3,
      "fim=%d pts=%d mov=%d" % (sim.var("_ending_code"),
                                sim.var("_score"),
                                sim.var("_moves")))
check("pontuacao de vitoria e recorde",
      sim.var("_score") >= 600
      and sim.var("_hi_score") == sim.var("_score"),
      "pts=%d recorde=%d" % (sim.var("_score"),
                             sim.var("_hi_score")))
check("saude/fome/sede dentro de 0..100",
      all(0 <= sim.var(v) <= 100
          for v in ("_health", "_hunger", "_thirst")))

# ---------- recomeco e morte ----------
type_key(sim, "\r")
wait_state(sim, 0)
check("voltou ao titulo", sim.var("_game_state") == 0)
type_key(sim, "\r")
wait_state(sim, 1)
check("nova partida na clareira",
      sim.var("_room") == 0 and sim.var("_health") == 100
      and sim.var("_score") == 0)
sim.poke("_health", 0)
cmd(sim, "ESPERAR")
wait_state(sim, 3)
check("morte encerra (fim 3)", sim.var("_ending_code") == 3)

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
