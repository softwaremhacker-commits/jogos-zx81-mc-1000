#!/usr/bin/env python3
"""Smoke test do binario do MILLIONAIRE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(millionaire, porta 0x98), fiel monocromatica RG6/HGR 256x192
(millionaire-mono, porta 0x9E) e blocos SG6 64x48 elementos
(millionaire-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda, pregao, compra digitada com DEL, venda com T,
emprestimo e pagamento, ajuda no pregao; depois um investidor
automatico le o jornal da memoria (empresa/direcao anunciadas)
e joga a sessao completa ate a meta de 100000; em seguida,
emprestimo maximo com tudo nas quedas anunciadas ate a
falencia; Q encerra e fechar 60 dias encerra pelo prazo.
Precisa do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "millionaire"
MONO = "mono" in BIN or "rg6" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/millionaire-sg6-screen.ppm" if SG6 else
    "/tmp/millionaire-rg6-screen.ppm" if MONO else
    "/tmp/millionaire-screen.ppm")
PREVIEW = ("preview-sg6.png" if SG6 else
           "preview-rg6.png" if MONO else "preview.png")
PREVIEW_TITLE = ("preview-title-sg6.png" if SG6 else
                 "preview-title-rg6.png" if MONO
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
for name in ("_game_state", "_cash", "_loan", "_networth",
             "_hi_net", "_day", "_sel", "_end_kind", "_trades",
             "_price", "_prev_price", "_shares", "_news_stock",
             "_news_dir", "_news_pct", "_control_joystick_mode",
             "_ticks", "__BSS_END_head"):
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

    def press(self, ch, sec=0.60):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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


def var32(sim, name):
    addr = symbols[name]
    v = int.from_bytes(sim.m.memory[addr:addr + 4], "little")
    return v - 0x100000000 if v & 0x80000000 else v


def press(sim, ch, sec=0.70):
    sim.press(ch, sec=sec)
    sim.run(1.0)


# BSS abaixo de $4000 (limite 16 KB)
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
press(sim, "A")
check("ajuda abre", sim.var("_game_state") == 1)
press(sim, "\n")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press(sim, "\n", sec=0.65)
check("pregao: caixa 10000 dia 1",
      sim.var("_game_state") == 2 and var32(sim, "_cash") == 10000
      and sim.var("_day") == 1 and var32(sim, "_networth") == 10000,
      "caixa=%d dia=%d" % (var32(sim, "_cash"), sim.var("_day")))

# compra digitada com DEL corrigindo: 19 -> apaga -> 10 acoes FER
press(sim, "1")
check("seleciona empresa 1", sim.var("_sel") == 0)
press(sim, "C")
check("abre quantidade (compra)", sim.var("_game_state") == 3)
for ch in "19":
    press(sim, ch, sec=0.65)
press(sim, "\b", sec=0.65)
press(sim, "0", sec=0.65)
press(sim, "\n", sec=0.65)
check("comprou 10 FER com corretagem",
      sim.var("_game_state") == 2
      and sim.var_idx("_shares", 0) == 10
      and var32(sim, "_cash") == 10000 - 10 * 45 - 4,
      "caixa=%d acoes=%d" % (var32(sim, "_cash"),
                             sim.var_idx("_shares", 0)))
# venda de tudo com T
press(sim, "V")
press(sim, "T", sec=0.65)
check("vendeu tudo (T)",
      sim.var_idx("_shares", 0) == 0
      and var32(sim, "_cash") == 10000 - 8,
      "caixa=%d" % var32(sim, "_cash"))
# emprestimo e pagamento
press(sim, "E", sec=0.65)
check("emprestimo +5000",
      var32(sim, "_loan") == 5000
      and var32(sim, "_cash") == 10000 - 8 + 5000)
press(sim, "D", sec=0.65)
check("pagou a divida", var32(sim, "_loan") == 0
      and var32(sim, "_cash") == 10000 - 8)
# ajuda durante o pregao volta ao pregao
press(sim, "A")
check("ajuda no pregao", sim.var("_game_state") == 1)
press(sim, "\n")
check("ajuda volta ao pregao", sim.var("_game_state") == 2)
sim.run(1.0)
save_images(sim, PPM, PREVIEW)

# investidor automatico: le o jornal da memoria (empresa e
# direcao anunciadas), compra tudo na alta anunciada, fecha o
# dia e vende; em dia de queda anunciada, fica no caixa.
# Sessao completa ate a meta de 100000.
days_used = 0
while sim.var("_game_state") == 2 and days_used < 60:
    if sim.var("_news_dir") > 0:
        stock = sim.var("_news_stock")
        press(sim, str(stock + 1), sec=0.65)
        press(sim, "C", sec=0.65)
        press(sim, "T", sec=0.7)
        press(sim, "N", sec=0.65)
        days_used += 1
        if sim.var("_game_state") == 2:
            press(sim, str(stock + 1), sec=0.65)
            press(sim, "V", sec=0.65)
            press(sim, "T", sec=0.7)
    else:
        press(sim, "N", sec=0.65)
        days_used += 1
check("sessao completa ate a meta (milionario)",
      sim.var("_game_state") == 4 and sim.var("_end_kind") == 1
      and var32(sim, "_networth") >= 100000,
      "patrimonio=%d dia=%d" % (var32(sim, "_networth"),
                                sim.var("_day")))
check("recorde e placar espelhado",
      var32(sim, "_hi_net") >= 100000
      and sim.m.memory[0x0123] > 0)
press(sim, "\n")
check("fim volta ao titulo", sim.var("_game_state") == 0)

# falencia: emprestimo maximo e tudo na empresa em queda
# anunciada, repetindo ate o patrimonio zerar
press(sim, "\n", sec=0.65)
check("novo pregao p/ falencia",
      sim.var("_game_state") == 2 and var32(sim, "_cash") == 10000)
for _ in range(4):
    press(sim, "E", sec=0.65)
check("emprestimo maximo 20000", var32(sim, "_loan") == 20000
      and var32(sim, "_cash") == 30000)
guard = 0
while sim.var("_game_state") == 2 and guard < 58:
    guard += 1
    if sim.var("_news_dir") < 0 and var32(sim, "_cash") > 0:
        stock = sim.var("_news_stock")
        press(sim, str(stock + 1), sec=0.65)
        press(sim, "C", sec=0.65)
        press(sim, "T", sec=0.7)
        press(sim, "N", sec=0.65)
        if sim.var("_game_state") == 2:
            press(sim, str(stock + 1), sec=0.65)
            press(sim, "V", sec=0.65)
            press(sim, "T", sec=0.7)
    else:
        press(sim, "N", sec=0.65)
sim.run(2.5)  # fanfarra da falencia
check("falencia com divida e quedas",
      sim.var("_game_state") == 4 and sim.var("_end_kind") == 2
      and var32(sim, "_networth") <= 0,
      "patrimonio=%d dia=%d" % (var32(sim, "_networth"),
                                sim.var("_day")))
press(sim, "\n")
check("falencia volta ao titulo", sim.var("_game_state") == 0)

# prazo: fechar 60 dias sem investir encerra no dia 61;
# e Q encerra a sessao
press(sim, "\n", sec=0.65)
press(sim, "Q", sec=0.65)
check("Q encerra a sessao", sim.var("_game_state") == 4
      and sim.var("_end_kind") == 4)
press(sim, "\n")
press(sim, "\n", sec=0.65)
for _ in range(61):
    if sim.var("_game_state") != 2:
        break
    press(sim, "N", sec=0.65)
check("fim do prazo em 60 dias",
      sim.var("_game_state") == 4 and sim.var("_end_kind") == 3
      and sim.var("_day") > 60,
      "dia=%d patrimonio=%d" % (sim.var("_day"),
                                var32(sim, "_networth")))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
