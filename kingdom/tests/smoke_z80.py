#!/usr/bin/env python3
"""Smoke test do KINGDOM num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro: titulo,
nivel 1-3, ajuda, inicio pelo teclado, selecao e ajuste
dos campos (passo 10/100), primavera com plantio,
relatorio, compra forcada de milho, verao, outono com
colheita e venda do excedente, inverno, virada de ano,
enchente por dique fraco, fim do reinado, vila vazia,
nova partida, abandono e joystick (Q = baixo, fogo
confirma, cima+fogo muda o passo). Valores sao forcados
por poke apenas para encurtar o reinado; as decisoes
sao jogadas de verdade na matriz.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "kingdom"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/kingdom-sg6-screen.ppm" if SG6 else
    "/tmp/kingdom-mono-screen.ppm" if MONO else
    "/tmp/kingdom-screen.ppm")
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
             "_skill", "_games", "_year", "_season",
             "_years_total", "_pop", "_corn", "_money",
             "_alloc_workers", "_plant_sacks",
             "_plant_workers", "_field_idx", "_step_big",
             "_newcomers", "_price", "_trade_mode",
             "_trade_amt", "_trade_max", "_deaths_total",
             "_floods", "_thief_hits", "_starved_total",
             "_harvest_total", "_sold_total",
             "_bought_total", "_last_deaths", "_msg_id",
             "_ended_reason", "_frame_no",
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


def alloc(sim, i):
    return sim.var_idx("_alloc_workers", i) | (
        sim.var_idx("_alloc_workers", i + 1) << 8)


def confirm(sim, n=1):
    for _ in range(n):
        sim.press("M", 0.6)
        sim.run(1.9)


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
sim.press("1", 0.6); sim.run(0.6)
d1 = sim.var("_skill")
sim.press("3", 0.6); sim.run(0.6)
d3 = sim.var("_skill")
sim.press("2", 0.6); sim.run(0.6)
check("nivel selecionavel 1 a 3 (3/5/7 anos)",
      d1 == 1 and d3 == 3 and sim.var("_skill") == 2,
      "%d/%d/%d" % (d1, d3, sim.var("_skill")))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
pop0 = sim.var("_pop")
check("inicio teclado: $1000, 1000 pessoas, 2500 sacas",
      sim.var("_game_state") == 2 and sim.var("_money") == 1000
      and 1000 <= pop0 <= 1009 and sim.var("_corn") == 2500
      and sim.var("_year") == 1 and sim.var("_season") == 0
      and sim.var("_years_total") == 5
      and sim.var("_control_joystick_mode") == 0,
      "estado=%d povo=%d milho=%d dinheiro=%d" % (
          sim.var("_game_state"), pop0, sim.var("_corn"),
          sim.var("_money")))
a0, b0, c0 = alloc(sim, 0), alloc(sim, 2), alloc(sim, 4)
check("alocacao padrao 45/10/45 soma o povo",
      a0 + b0 + c0 == pop0 and a0 >= pop0 * 45 // 100 - 1
      and c0 >= pop0 * 45 // 100 - 1
      and sim.var("_plant_sacks") == min(2500, pop0 * 2),
      "A=%d B=%d C=%d sacas=%d" % (a0, b0, c0,
                                   sim.var("_plant_sacks")))
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# selecao de campo e ajuste com passo 10
sim.press("A", 0.55); sim.run(0.55)
check("A desce para o plantio", sim.var("_field_idx") == 1)
sim.press("O", 0.55); sim.run(0.55)
b1 = alloc(sim, 2)
check("O reduz o plantio em 10", b1 == b0 - 10,
      "B %d->%d" % (b0, b1))
sim.press("P", 0.55); sim.run(0.55)
check("P devolve o plantio", alloc(sim, 2) == b0)
sim.press("B", 0.55); sim.run(0.55)
check("B muda o passo para 100", sim.var("_step_big") == 1)
sim.press("O", 0.55); sim.run(0.55)
check("passo 100 reduz de uma vez",
      alloc(sim, 2) == max(0, b0 - 100),
      "B=%d" % alloc(sim, 2))
sim.press("P", 0.55); sim.run(0.55)
sim.press("B", 0.55); sim.run(0.55)
check("B volta ao passo 10 e plantio restaurado",
      sim.var("_step_big") == 0 and alloc(sim, 2) == b0)
sim.press("I", 0.55); sim.run(0.55)
check("I sobe para o dique", sim.var("_field_idx") == 0)
# confirma os 4 campos da primavera -> relatorio
confirm(sim, 4)
check("primavera resolve para o relatorio",
      sim.var("_game_state") == 3 and sim.var("_season") == 0
      and sim.var("_floods") == 0
      and sim.var("_thief_hits") == 0,
      "estado=%d ench=%d ladroes=%d povo=%d milho=%d" % (
          sim.var("_game_state"), sim.var("_floods"),
          sim.var("_thief_hits"), sim.var("_pop"),
          sim.var("_corn")))
corn_rep, money_rep = sim.var("_corn"), sim.var("_money")
confirm(sim)          # relatorio -> comercio
check("estoque baixo obriga a comprar a $15-19",
      sim.var("_game_state") == 4 and sim.var("_trade_mode") == 1
      and 15 <= sim.var("_price") <= 19
      and sim.var("_trade_amt") == sim.var("_trade_max") > 0,
      "preco=%d amt=%d" % (sim.var("_price"),
                           sim.var("_trade_amt")))
amt0 = sim.var("_trade_amt")
sim.press("O", 0.55); sim.run(0.55)
check("O reduz a compra em 10",
      sim.var("_trade_amt") == amt0 - 10)
sim.press("P", 0.55); sim.run(0.55)
confirm(sim)          # compra -> verao
check("compra paga e avanca para o verao",
      sim.var("_game_state") == 2 and sim.var("_season") == 1
      and sim.var("_bought_total") == amt0
      and sim.var("_money") < money_rep
      and sim.var("_corn") == corn_rep + amt0,
      "compradas=%d dinheiro %d->%d milho=%d" % (
          sim.var("_bought_total"), money_rep,
          sim.var("_money"), sim.var("_corn")))
# verao: 3 campos, relatorio, comercio
confirm(sim, 3)
check("verao resolve", sim.var("_game_state") == 3
      and sim.var("_season") == 1)
confirm(sim)
if sim.var("_game_state") == 4:
    confirm(sim)
check("outono chega", sim.var("_game_state") == 2
      and sim.var("_season") == 2,
      "estado=%d estacao=%d" % (sim.var("_game_state"),
                                sim.var("_season")))
# outono: colheita e venda do excedente
confirm(sim, 3)
check("colheita de outono entra no estoque",
      sim.var("_game_state") == 3
      and sim.var("_harvest_total") > 0,
      "colheita=%d milho=%d povo=%d" % (
          sim.var("_harvest_total"), sim.var("_corn"),
          sim.var("_pop")))
confirm(sim)
money_pre = sim.var("_money")
check("excedente pode ser vendido a $5-9",
      sim.var("_game_state") == 4 and sim.var("_trade_mode") == 2
      and 5 <= sim.var("_price") <= 9
      and sim.var("_trade_amt") > 0,
      "preco=%d amt=%d" % (sim.var("_price"),
                           sim.var("_trade_amt")))
confirm(sim)          # vende -> inverno
check("venda enriquece e avanca para o inverno",
      sim.var("_game_state") == 2 and sim.var("_season") == 3
      and sim.var("_sold_total") > 0
      and sim.var("_money") > money_pre,
      "vendidas=%d dinheiro %d->%d" % (sim.var("_sold_total"),
                                       money_pre,
                                       sim.var("_money")))
# inverno -> ano 2 primavera
confirm(sim, 3)
confirm(sim)
if sim.var("_game_state") == 4:
    confirm(sim)
check("inverno vira o ano",
      sim.var("_game_state") == 2 and sim.var("_year") == 2
      and sim.var("_season") == 0,
      "ano=%d estacao=%d povo=%d" % (sim.var("_year"),
                                     sim.var("_season"),
                                     sim.var("_pop")))
# enchente: dique fraco forcado por poke, decisao confirmada
sim.poke_idx("_alloc_workers", 0, 10)
sim.poke_idx("_alloc_workers", 1, 0)
fl0, dt0 = sim.var("_floods"), sim.var("_deaths_total")
confirm(sim, 4)
check("dique abaixo de povo/2.2 traz enchente mortal",
      sim.var("_game_state") == 3
      and sim.var("_floods") == fl0 + 1
      and sim.var("_deaths_total") > dt0,
      "enchentes=%d mortos %d->%d" % (sim.var("_floods"), dt0,
                                      sim.var("_deaths_total")))
confirm(sim)
if sim.var("_game_state") == 4:
    confirm(sim)
# fim do reinado forcado: ultimo inverno
sim.poke("_year", sim.var("_years_total"))
sim.poke("_season", 3)
sim.poke("_corn", 2500)
confirm(sim, 3)
confirm(sim)
if sim.var("_game_state") == 4:
    confirm(sim)
check("fim do reinado com recorde",
      sim.var("_game_state") == 5
      and sim.var("_ended_reason") == 0
      and sim.var("_hi_score") >= sim.var("_score")
      and sim.var("_score") == sim.var("_money"),
      "estado=%d dinheiro=%d recorde=%d" % (
          sim.var("_game_state"), sim.var("_money"),
          sim.var("_hi_score")))
confirm(sim)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# vila vazia: povo zerado encerra
sim.press("M", 0.7); sim.run(1.0)
check("nova partida", sim.var("_game_state") == 2
      and sim.var("_year") == 1 and sim.var("_money") == 1000)
sim.poke("_pop", 0)
confirm(sim, 4)
confirm(sim)
check("vila vazia encerra o reinado",
      sim.var("_game_state") == 5
      and sim.var("_ended_reason") == 1,
      "estado=%d motivo=%d" % (sim.var("_game_state"),
                               sim.var("_ended_reason")))
confirm(sim)
sim.press("M", 0.7); sim.run(1.0)
sim.press("T", 0.7); sim.run(0.8)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.2)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_money") == 1000)
joy.press("Q", 0.55); joy.run(0.55)
check("joystick desce (Q) para o plantio",
      joy.var("_field_idx") == 1)
jb0 = alloc(joy, 2)
joy.press("Y", 0.55); joy.run(0.55)
check("joystick esquerda reduz",
      alloc(joy, 2) == jb0 - 10,
      "B %d->%d" % (jb0, alloc(joy, 2)))
joy.press("1", 0.55); joy.run(0.55)
check("joystick direita devolve", alloc(joy, 2) == jb0)
joy.press("I", 0.55); joy.run(0.55)
check("joystick sobe para o dique", joy.var("_field_idx") == 0)
joy.press2("I", "9", 0.55); joy.run(0.55)
check("cima+fogo muda o passo sem confirmar",
      joy.var("_step_big") == 1 and joy.var("_field_idx") == 0
      and joy.var("_game_state") == 2)
joy.press("9", 0.55); joy.run(0.55)
check("fogo do joystick confirma o campo",
      joy.var("_field_idx") == 1)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
