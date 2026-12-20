"""Smoke STOCK MARKET (ZX81 1K; troca declarada por Fortnite, sem edicao ZX81): titulo, ajuda, D, cursor/lote, compra/venda/emprestimo/pagamento/semana pelo teclado, vitoria, fim do prazo, joystick (cursor, lote, fogo compra/vende)."""



import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "stock-market"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/stock-market-sg6-screen.ppm" if SG6 else
    "/tmp/stock-market-mono-screen.ppm" if MONO else
    "/tmp/stock-market-screen.ppm")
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
for name in ("_game_state", "_score", "_skill",
             "_start_skill", "_week", "_selected",
             "_action", "_lot_idx", "_won_flag",
             "_cash_k", "_debt_k", "_net_k", "_goal_k",
             "_price", "_shares", "_cash_amt",
             "_debt_amt",
             "_control_joystick_mode",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def keys_on(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def keys_off(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] &= ~mask


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def hold_until(sim, ch, cond, tries=40):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.16 if SG6 else 0.14)
    return cond()


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF








check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))


def tap_fast(sim, ch):
    sim.press(ch, 0.45)
    sim.run(0.45)


def arr(sim, name):
    base = symbols[name]
    out = []
    for i in range(8):
        v = sim.m.memory[base + i * 2] | \
            (sim.m.memory[base + i * 2 + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def poke_long(sim, name, value):
    base = symbols[name]
    for i in range(4):
        sim.m.memory[base + i] = (value >> (8 * i)) & 0xFF


sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 1 com grafico de barras",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 2 (meta 50000)",
      sim.var("_start_skill") == 2)
for _ in range(3):
    tap(sim, "D")
check("D gira 1-4 de volta ao 1", sim.var("_start_skill") == 1)
tap(sim, "M")
prices0 = arr(sim, "_price")
check("teclado comeca: sem1 caixa10000 div5000 liq5000",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_week") == 1
      and sim.var("_cash_k") == 100
      and sim.var("_debt_k") == 50
      and sim.var("_net_k") == 50
      and sim.var("_selected") == 0
      and sim.var("_action") == 0
      and sim.var("_lot_idx") == 1
      and all(5 <= p <= 400 for p in prices0)
      and arr(sim, "_shares") == [0] * 8,
      "precos=%s" % prices0)
tap_fast(sim, "6")
check("6 desce p/ BETA", sim.var("_selected") == 1)
tap_fast(sim, "7")
check("7 sobe p/ ALFA", sim.var("_selected") == 0)
tap_fast(sim, "8")
check("8 sobe o lote p/ 25", sim.var("_lot_idx") == 2)
tap_fast(sim, "5")
check("5 volta o lote p/ 10", sim.var("_lot_idx") == 1)
# compra e venda de verdade, pelo teclado
tap_fast(sim, "C")
cash_after_buy = sim.var("_cash_k")
check("C compra 10 ALFA e debita o caixa",
      arr(sim, "_shares")[0] == 10
      and cash_after_buy == (10000 - 10 * prices0[0]) // 100
      and sim.var("_action") == 0,
      "caixa_k=%d preco=%d" % (cash_after_buy, prices0[0]))
tap_fast(sim, "C")
check("C compra mais 10 (20 no total)",
      arr(sim, "_shares")[0] == 20)
tap_fast(sim, "V")
check("V vende 10 de volta ao caixa",
      arr(sim, "_shares")[0] == 10
      and sim.var("_cash_k") ==
      (10000 - 10 * prices0[0]) // 100)
# emprestimo e pagamento da divida
tap_fast(sim, "E")
check("E empresta 1000 (caixa e divida sobem)",
      sim.var("_debt_k") == 60
      and sim.var("_cash_k") ==
      (11000 - 10 * prices0[0]) // 100,
      "caixa_k=%d div_k=%d" % (sim.var("_cash_k"),
                               sim.var("_debt_k")))
tap_fast(sim, "B")
check("B paga a divida toda com o caixa",
      sim.var("_debt_k") == 0
      and sim.var("_cash_k") ==
      (5000 - 10 * prices0[0]) // 100,
      "caixa_k=%d" % sim.var("_cash_k"))
tap_fast(sim, "E")
check("E empresta de novo p/ testar juros",
      sim.var("_debt_k") == 10)
# avanca a semana: juros de 2% e precos novos
tap_fast(sim, "A")
prices1 = arr(sim, "_price")
check("A avanca p/ semana 2 com juros na divida",
      sim.var("_week") == 2
      and sim.var("_debt_k") == 10
      and sim.var("_game_state") == 2
      and all(5 <= p <= 400 for p in prices1)
      and prices1 != prices0,
      "precos=%s" % prices1)
# cursor ate a linha de acao e volta com volta
for _ in range(8):
    tap(sim, "6")
check("6 x8 chega a linha de acao",
      sim.var("_selected") == 8, "sel=%d" % sim.var("_selected"))
tap_fast(sim, "8")
check("8 na linha de acao muda a acao (volta)",
      sim.var("_action") == 0)
tap_fast(sim, "6")
check("6 na acao volta p/ ALFA (volta)",
      sim.var("_selected") == 0)
# vitoria: caixa posto acima da meta sem divida
# (poke de cenario; compra/venda/semana ja foram
# provados sem pokes acima) e a semana fecha
poke_long(sim, "_cash_amt", 26000)
poke_long(sim, "_debt_amt", 0)
tap(sim, "A")
check("meta batida sem divida: vitoria",
      sim.var("_game_state") == 3
      and sim.var("_won_flag") == 1
      and sim.var("_net_k") >= 250,
      "liq_k=%d sem=%d state=%d won=%d sel=%d act=%d" % (sim.var("_net_k"), sim.var("_week"), sim.var("_game_state"), sim.var("_won_flag"), sim.var("_selected"), sim.var("_action")) + " skill=%d goal_k=%d debt_k=%d" % (sim.var("_skill"), sim.var("_goal_k"), sim.var("_debt_k")))
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "M")
check("M joga de novo na semana 1",
      sim.var("_game_state") == 2
      and sim.var("_week") == 1
      and sim.var("_cash_k") == 100
      and arr(sim, "_shares") == [0] * 8)
# fim do prazo: semana posta no limite (cenario)
sim.poke("_week", 52)
tap(sim, "A")
check("passou do prazo: fim sem vitoria",
      sim.var("_game_state") == 3
      and sim.var("_won_flag") == 0
      and sim.var("_week") == 53)
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, cursor, lote, fogo compra,
# linha de acao muda p/ VENDE e fogo vende
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_selected") == 0
      and sim2.var("_cash_k") == 100)
hold(sim2, "Q", 0.5)
check("joystick baixo (Q) desce p/ BETA",
      sim2.var("_selected") == 1)
hold(sim2, "I", 0.5)
check("joystick cima volta p/ ALFA",
      sim2.var("_selected") == 0)
hold(sim2, "1", 0.5)
check("joystick direita sobe o lote",
      sim2.var("_lot_idx") == 2)
hold(sim2, "Y", 0.5)
check("joystick esquerda volta o lote",
      sim2.var("_lot_idx") == 1)
hold(sim2, "9", 0.5)
check("fogo executa COMPRA de 10 ALFA",
      arr(sim2, "_shares")[0] == 10
      and sim2.var("_cash_k") < 100,
      "caixa_k=%d" % sim2.var("_cash_k"))
for _ in range(8):
    hold(sim2, "Q", 0.4)
check("baixo x8 chega a linha de acao",
      sim2.var("_selected") == 8)
hold(sim2, "1", 0.5)
check("direita na acao: COMPRA vira VENDE",
      sim2.var("_action") == 1)
hold(sim2, "I", 0.5)
for _ in range(7):
    hold(sim2, "I", 0.4)
check("cima x8 volta p/ ALFA",
      sim2.var("_selected") == 0)
hold(sim2, "9", 0.5)
check("fogo executa VENDE de 10 ALFA",
      arr(sim2, "_shares")[0] == 0
      and sim2.var("_cash_k") == 100,
      "caixa_k=%d" % sim2.var("_cash_k"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural com compras e
# uma semana avancada
sim3 = Sim()
sim3.run(4.3)
tap(sim3, "M")
tap_fast(sim3, "C")
tap_fast(sim3, "6")
tap_fast(sim3, "C")
tap_fast(sim3, "A")
check("partida natural em andamento",
      sim3.var("_game_state") == 2
      and sim3.var("_week") == 2
      and arr(sim3, "_shares")[0] == 10
      and arr(sim3, "_shares")[1] == 10,
      "sem=%d acoes=%s" % (sim3.var("_week"),
                           arr(sim3, "_shares")))
sim3.run(0.83)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
