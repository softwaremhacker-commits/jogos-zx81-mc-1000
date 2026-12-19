#!/usr/bin/env python3
"""Smoke test do binario do ESPIONAGE ISLAND num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas variantes: colorida CG6 128x192
(binario espionage-island, porta 0x98) e fiel monocromatica
RG6/HGR 256x192 (espionage-island-mono, porta 0x9E; detectada
pelo nome). Variaveis lidas pelos enderecos do .map. A simulacao
do AY impoe a direcao do registrador 7 (comeca errado de
proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece. Matriz completa: linha r pelo latch ~(1<<r),
colunas @ABCDEFG / HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER,
\\ = espaco, ] = DEL) / 01234567 / 89:;,-./

Roteiro, mesmo nas duas variantes, digitando comandos de verdade
na matriz: titulo; comecar com ENTER; SALTAR barrado (porta
fechada), PEGAR PARAQUEDAS (com erro corrigido pelo DEL),
VESTIR PARAQUEDAS, ABRIR PORTA, SALTAR, PUXAR ALCA e pouso na
praia; AJUDA/I/desconhecido; destrocos: LANTERNA, COLAR escondido
ate EXAMINAR DESTROCOS; selva: deposito trancado sem chave;
aldeia: CHAVE guardada, DAR COLAR e troca; deposito com chave e
lanterna: UNIFORME e MAPA (EXAMINAR MAPA revela o codigo);
posto: guarda barra sem uniforme, VESTIR UNIFORME e passagem;
acampamento (preview), torre e BINOCULO; escritorio: DOCUMENTOS
no cofre, ABRIR COFRE, PEGAR DOCUMENTOS; cais: FUGIR sem
uniforme barrado, vestir de novo e VITORIA com pontuacao;
recomeco e morte saltando sem paraquedas.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "espionage-island"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/espionage-island-mono-screen.ppm" if MONO
    else "/tmp/espionage-island-screen.ppm")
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
             "_moves", "_plane_door", "_chute_worn", "_landed",
             "_colar_found", "_traded", "_depot_open",
             "_uniform_worn", "_code_known", "_safe_open",
             "_item_loc", "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

# salas e itens (mesma numeracao do fonte)
PLANE, FALL, BEACH, WRECK, JUNGLE, VILLAGE, DEPOT, POST, \
    CAMP, OFFICE, TOWER, PIER = range(12)
CHUTE, LAMP, COLAR, CHAVE, UNIF, MAPA, DOCS, BINOC = range(8)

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

    def press(self, ch, sec=0.16):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_cmd(self, cmd):
        for ch in cmd:
            self.press(ch)
        self.press("\n")
        self.run(4.0)               # executa e redesenha a tela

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

# ---------- cenario 2: aviao, paraquedas e pouso
sim.press("\n")
sim.run(3.5)
check("comecou no aviao", sim.var("_game_state") == 1
      and sim.var("_player_room") == PLANE,
      "estado=%d sala=%d" % (sim.var("_game_state"),
                             sim.var("_player_room")))
sim.type_cmd("SALTAR")
check("saltar barrado com porta fechada",
      sim.var("_player_room") == PLANE
      and sim.var("_game_state") == 1)
for ch in "PEGAR PARAQUEDAX":
    sim.press(ch)
sim.press("\b")                     # DEL apaga o X
sim.press("S")
sim.press("\n")
sim.run(4.0)
check("PEGAR PARAQUEDAS (DEL corrigiu)",
      sim.item(CHUTE) == -2, str(sim.item(CHUTE)))
sim.type_cmd("VESTIR PARAQUEDAS")
check("paraquedas vestido", sim.var("_chute_worn") == 1)
sim.type_cmd("ABRIR PORTA")
check("porta da fuselagem aberta", sim.var("_plane_door") == 1)
sim.type_cmd("SALTAR")
check("queda livre", sim.var("_player_room") == FALL)
sim.type_cmd("PUXAR ALCA")
check("pousou na praia", sim.var("_player_room") == BEACH
      and sim.var("_landed") == 1)
sim.type_cmd("AJUDA")
sim.type_cmd("I")
sim.type_cmd("XYZZY")
check("AJUDA/I/desconhecido sem sair da praia",
      sim.var("_player_room") == BEACH, str(sim.var("_player_room")))

# ---------- cenario 3: destrocos, colar e deposito trancado
sim.type_cmd("NORTE")
check("destrocos", sim.var("_player_room") == WRECK)
sim.type_cmd("PEGAR LANTERNA")
check("pegou a lanterna", sim.item(LAMP) == -2)
sim.type_cmd("PEGAR COLAR")
check("colar escondido antes de examinar",
      sim.item(COLAR) == WRECK and sim.var("_colar_found") == 0)
sim.type_cmd("EXAMINAR DESTROCOS")
check("colar descoberto", sim.var("_colar_found") == 1)
sim.type_cmd("PEGAR COLAR")
check("pegou o colar", sim.item(COLAR) == -2)
sim.type_cmd("SUL")
sim.type_cmd("LESTE")
check("selva", sim.var("_player_room") == JUNGLE)
sim.type_cmd("NORTE")
check("deposito trancado sem chave",
      sim.var("_player_room") == JUNGLE
      and sim.var("_depot_open") == 0)

# ---------- cenario 4: aldeia, troca e deposito
sim.type_cmd("LESTE")
check("aldeia", sim.var("_player_room") == VILLAGE)
sim.type_cmd("PEGAR CHAVE")
check("nativa guarda a chave", sim.item(CHAVE) == VILLAGE
      and sim.var("_traded") == 0)
sim.type_cmd("DAR COLAR")
check("troca feita: chave na mochila",
      sim.var("_traded") == 1 and sim.item(CHAVE) == -2
      and sim.item(COLAR) == -3)
sim.type_cmd("OESTE")
sim.type_cmd("ABRIR PORTA")
check("deposito aberto com a chave", sim.var("_depot_open") == 1)
sim.type_cmd("NORTE")
check("deposito (com lanterna)", sim.var("_player_room") == DEPOT)
sim.type_cmd("PEGAR UNIFORME")
sim.type_cmd("PEGAR MAPA")
check("uniforme e mapa pegos",
      sim.item(UNIF) == -2 and sim.item(MAPA) == -2)
sim.type_cmd("EXAMINAR MAPA")
check("codigo do cofre conhecido", sim.var("_code_known") == 1)

# ---------- cenario 5: guarda, acampamento, torre, escritorio
sim.type_cmd("SUL")
sim.type_cmd("LESTE")
sim.type_cmd("LESTE")
check("posto de guarda", sim.var("_player_room") == POST)
sim.type_cmd("NORTE")
check("guarda barra sem uniforme",
      sim.var("_player_room") == POST
      and sim.var("_uniform_worn") == 0)
sim.type_cmd("VESTIR UNIFORME")
check("uniforme vestido", sim.var("_uniform_worn") == 1)
sim.type_cmd("NORTE")
check("acampamento", sim.var("_player_room") == CAMP)
save_images(sim, PPM, PREVIEW)
sim.type_cmd("NORTE")
check("torre de vigia", sim.var("_player_room") == TOWER)
sim.type_cmd("PEGAR BINOCULO")
check("pegou o binoculo", sim.item(BINOC) == -2)
sim.type_cmd("SUL")
sim.type_cmd("LESTE")
check("escritorio", sim.var("_player_room") == OFFICE)
sim.type_cmd("PEGAR DOCUMENTOS")
check("documentos presos no cofre",
      sim.item(DOCS) == OFFICE and sim.var("_safe_open") == 0)
sim.type_cmd("ABRIR COFRE")
check("cofre aberto com o codigo", sim.var("_safe_open") == 1)
sim.type_cmd("PEGAR DOCUMENTOS")
check("pegou os documentos", sim.item(DOCS) == -2)

# ---------- cenario 6: cais e vitoria
sim.type_cmd("OESTE")
sim.type_cmd("SUL")
sim.type_cmd("OESTE")
sim.type_cmd("OESTE")
sim.type_cmd("OESTE")
sim.type_cmd("SUL")
check("cais escondido", sim.var("_player_room") == PIER)
sim.type_cmd("LARGAR UNIFORME")
sim.type_cmd("FUGIR")
check("fugir sem uniforme barrado",
      sim.var("_game_state") == 1
      and sim.var("_uniform_worn") == 0)
sim.type_cmd("PEGAR UNIFORME")
sim.type_cmd("VESTIR UNIFORME")
sim.type_cmd("FUGIR")
sim.run(2.0)
check("VITORIA: fugiu com o segredo",
      sim.var("_game_state") == 2,
      "estado=%d" % sim.var("_game_state"))
check("pontuacao do caminho completo (315)",
      sim.var("_score") == 315, str(sim.var("_score")))
check("recorde atualizado", sim.var("_hi_score") == 315,
      str(sim.var("_hi_score")))

# ---------- cenario 7: recomeco e morte sem paraquedas
sim.press("\n")
sim.run(3.5)
check("voltou ao titulo", sim.var("_game_state") == 0)
sim.press("\n")
sim.run(3.5)
check("novo jogo no aviao", sim.var("_game_state") == 1
      and sim.var("_player_room") == PLANE
      and sim.var("_score") == 0)
sim.type_cmd("ABRIR PORTA")
sim.type_cmd("SALTAR")
sim.run(2.0)
check("morreu saltando sem paraquedas",
      sim.var("_game_state") == 3,
      "estado=%d" % sim.var("_game_state"))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
