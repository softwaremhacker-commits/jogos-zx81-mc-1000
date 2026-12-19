#!/usr/bin/env python3
"""Smoke test do MERCHANT OF VENUS num emulador Z80 (sem BIOS):
carrega em 0x0100, entra em 0x0200 (gaming/TLOAD), simula AY e
porta 0x80, IRQ 368 Hz, matriz completa digitada de verdade.
CG6 (0x98) e fiel RG6/HGR (0x9E, pelo nome). Roteiro: titulo;
Capital com 2000 cr. e 40 de combustivel; ajuda; combustivel
com DEL; cancelar; comprar/vender maquinas; investir e retirar;
estaleiro (LEVE e volta a HI-LINER); mercador automatico le
precos/porao/creditos e negocia viagem apos viagem, atracando
na faixa segura a cada chegada, ate voltar a Capital com
patrimonio 20000+: VITORIA. Novo jogo viajando vazio ate a
FALENCIA. Terceiro jogo: investir 500, viajar e receber
dividendos, voltar e retirar o investimento.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "merchant-of-venus-cg6"
MONO = "rg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/merchant-of-venus-rg6-screen.ppm" if MONO
    else "/tmp/merchant-of-venus-cg6-screen.ppm")
PREVIEW = "preview-rg6.png" if MONO else "preview-cg6.png"
PREVIEW_TITLE = ("preview-title-rg6.png" if MONO
                 else "preview-title-cg6.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_credits", "_fuel", "_day", "_moon",
             "_cargo", "_price", "_fuel_price", "_sel", "_trips",
             "_end_kind", "_event_kind", "_landing_pos", "_hi_credits",
             "_ship_kind", "_ship_hold", "_ship_tank", "_invest",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

# portos e precos base (mesma tabela do fonte)
CAPITAL, PLANALTO, CRATERA, VALE, LITORAL, ORBITAL = range(6)
BASE = [
    [50, 80, 30, 45, 20],
    [70, 110, 40, 18, 28],
    [28, 55, 55, 60, 24],
    [65, 95, 12, 50, 30],
    [60, 120, 45, 55, 8],
    [45, 35, 70, 90, 35],
]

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

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def arr(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def cargo(self):
        return [self.arr("_cargo", i) for i in range(5)]

    def prices(self):
        return [self.arr("_price", i) for i in range(5)]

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


def trip_fuel(sim, a, b):
    d = abs(a - b)
    if d > 3:
        d = 6 - d
    return 15 + d * 10 + sim.var("_ship_kind") * 5


def resolve_event(sim, wrong=False):
    """Atracacao: ENTER com o marcador na faixa segura."""
    if sim.var("_game_state") != 4:
        return
    for _ in range(200):
        pos = sim.var("_landing_pos")
        if 28 <= pos <= 36:
            break
        sim.run(0.03)
    sim.press("\n")
    sim.run(1.2)


def travel(sim, dest, wrong_quiz=False):
    sim.press("P")
    sim.run(0.4)
    sim.press(str(dest + 1))
    sim.run(1.6)
    resolve_event(sim, wrong=wrong_quiz)
    sim.run(0.4)


def sell_all(sim):
    for i in range(5):
        if sim.cargo()[i] > 0 and sim.var("_game_state") == 1:
            sim.press(str(i + 1))
            sim.press("V")
            sim.press("T")
            sim.run(0.8)


def buy(sim, comm, qty):
    if qty <= 0:
        return
    sim.press(str(comm + 1))
    sim.press("C")
    sim.type_text(str(qty))
    sim.press("\n")
    sim.run(0.8)


def buy_fuel(sim, qty):
    if qty <= 0:
        return
    sim.press("F")
    sim.type_text(str(qty))
    sim.press("\n")
    sim.run(0.8)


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

# ---------- cenario 2: comeco, ajuda, combustivel e mercado
sim.press("\n")
sim.run(2.0)
check("comecou na Capital: 2000 cr., 40 comb., HI-LINER",
      sim.var("_game_state") == 1 and sim.var("_moon") == CAPITAL
      and sim.var("_credits") == 2000 and sim.var("_fuel") == 40
      and sim.var("_ship_kind") == 1 and sim.var("_ship_hold") == 50
      and sim.var("_ship_tank") == 90,
      "porto=%d cr=%d comb=%d nave=%d" % (sim.var("_moon"),
        sim.var("_credits"), sim.var("_fuel"), sim.var("_ship_kind")))
sim.press("A")
sim.run(0.6)
check("tela de ajuda", sim.var("_game_state") == 6)
sim.press("\n")
sim.run(0.6)
check("voltou ao mercado", sim.var("_game_state") == 1)
# combustivel: digita 9, apaga com DEL, digita 50 -> tanque cheio
sim.press("F")
sim.press("9")
sim.press("\b")
sim.type_text("50")
sim.press("\n")
sim.run(1.0)
check("comprou 50 de combustivel (DEL corrigiu)",
      sim.var("_fuel") == 90 and sim.var("_credits") < 2000,
      "comb=%d cr=%d" % (sim.var("_fuel"), sim.var("_credits")))
# cancelar uma compra com X nao mexe no porao
sim.press("1")
sim.press("C")
sim.type_text("5")
sim.press("X")
sim.run(0.6)
check("compra cancelada com X",
      sim.var("_game_state") == 1 and sim.cargo()[0] == 0)
# comprar 5 maquinas e vender 2 de volta
buy(sim, 0, 5)
check("comprou 5 maquinas", sim.cargo()[0] == 5, str(sim.cargo()))
credits_before = sim.var("_credits")
sim.press("1")
sim.press("V")
sim.type_text("2")
sim.press("\n")
sim.run(0.8)
check("vendeu 2 de volta e o caixa subiu",
      sim.cargo()[0] == 3
      and sim.var("_credits") > credits_before,
      "porao=%s cr=%d" % (sim.cargo(), sim.var("_credits")))
save_images(sim, PPM, PREVIEW)
# investir 300 na Capital e retirar com R
credits_before = sim.var("_credits")
sim.press("I")
sim.type_text("300")
sim.press("\n")
sim.run(0.8)
check("investiu 300 na Capital",
      sim.arr("_invest", CAPITAL) == 300
      and sim.var("_credits") == credits_before - 300,
      "inv=%d cr=%d" % (sim.arr("_invest", CAPITAL),
                        sim.var("_credits")))
sim.press("R")
sim.run(0.8)
check("retirou o investimento com R",
      sim.arr("_invest", CAPITAL) == 0
      and sim.var("_credits") == credits_before)
# estaleiro: desce para a LEVE (reembolso) e volta a HI-LINER
sim.press("N")
sim.run(0.6)
check("tela do estaleiro", sim.var("_game_state") == 7)
credits_before = sim.var("_credits")
sim.press("1")
sim.run(0.8)
check("trocou para a LEVE com reembolso de 900",
      sim.var("_ship_kind") == 0 and sim.var("_ship_hold") == 30
      and sim.var("_ship_tank") == 60 and sim.var("_fuel") == 60
      and sim.var("_credits") == credits_before + 900,
      "nave=%d cr=%d" % (sim.var("_ship_kind"), sim.var("_credits")))
sim.press("N")
sim.run(0.6)
sim.press("2")
sim.run(0.8)
check("voltou a HI-LINER pagando a diferenca",
      sim.var("_ship_kind") == 1 and sim.var("_ship_hold") == 50
      and sim.var("_credits") == credits_before)

# ---------- cenario 3: mercador automatico ate a vitoria
for step in range(40):
    if sim.var("_game_state") == 5:
        break
    sell_all(sim)
    if sim.var("_game_state") == 5:
        break
    moon = sim.var("_moon")
    credits = sim.var("_credits")
    prices = sim.prices()
    if moon == CAPITAL and credits >= 20000:
        break
    best = None
    for dest in range(6):
        if dest == moon:
            continue
        for comm in range(5):
            margin = BASE[dest][comm] * 0.85 - prices[comm]
            if best is None or margin > best[0]:
                best = (margin, dest, comm)
    margin, dest, comm = best
    if credits >= 17500 and moon != CAPITAL:
        dest = CAPITAL          # hora de voltar e fechar o contrato
        comm = max(range(5),
                   key=lambda c: BASE[CAPITAL][c] - prices[c])
        margin = BASE[CAPITAL][comm] - prices[comm]
    if margin > 2:
        room = sim.var("_ship_hold") - sum(sim.cargo())
        reserve = 250
        qty = min(room, max(0, credits - reserve) // prices[comm])
        buy(sim, comm, qty)
    need = trip_fuel(sim, sim.var("_moon"), dest)
    if sim.var("_fuel") < need:
        buy_fuel(sim, sim.var("_ship_tank") - sim.var("_fuel"))
    travel(sim, dest)
    print("   viagem %d: porto=%d cr=%d dia=%d" % (
        sim.var("_trips"), sim.var("_moon"),
        sim.var("_credits"), sim.var("_day")))
check("VITORIA: patrimonio 20000+ na Capital",
      sim.var("_game_state") == 5 and sim.var("_end_kind") == 1
      and sim.var("_moon") == CAPITAL
      and sim.var("_credits") >= 20000,
      "estado=%d fim=%d porto=%d cr=%d dias=%d viagens=%d" % (
          sim.var("_game_state"), sim.var("_end_kind"),
          sim.var("_moon"), sim.var("_credits"),
          sim.var("_day"), sim.var("_trips")))
check("recorde atualizado com a vitoria",
      sim.var("_hi_credits") >= 20000, str(sim.var("_hi_credits")))

# ---------- cenario 4: novo jogo e falencia viajando vazio
sim.run(2.0)
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("\n")
    sim.run(1.0)
check("voltou ao titulo", sim.var("_game_state") == 0)
sim.press("\n")
sim.run(2.0)
check("novo jogo com 2000 creditos",
      sim.var("_game_state") == 1 and sim.var("_credits") == 2000)
for step in range(60):
    if sim.var("_game_state") == 5:
        break
    moon = sim.var("_moon")
    dest = PLANALTO if moon == CAPITAL else CAPITAL
    need = trip_fuel(sim, moon, dest)
    if sim.var("_fuel") < need:
        qty = min(sim.var("_ship_tank") - sim.var("_fuel"),
                  sim.var("_credits") // sim.var("_fuel_price"))
        buy_fuel(sim, qty)
    if sim.var("_game_state") == 5:
        break
    if sim.var("_fuel") < need:
        continue
    travel(sim, dest)
    print("   falencia: porto=%d cr=%d comb=%d dia=%d" % (
        sim.var("_moon"), sim.var("_credits"),
        sim.var("_fuel"), sim.var("_day")))
check("FALENCIA: sem creditos/carga/combustivel para seguir",
      sim.var("_game_state") == 5 and sim.var("_end_kind") == 2,
      "estado=%d fim=%d cr=%d comb=%d" % (
          sim.var("_game_state"), sim.var("_end_kind"),
          sim.var("_credits"), sim.var("_fuel")))

# ---------- cenario 5: investimento rende dividendos
sim.run(2.0)
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("\n")
    sim.run(1.0)
sim.press("\n")
sim.run(2.0)
check("terceiro jogo para dividendos",
      sim.var("_game_state") == 1 and sim.var("_credits") == 2000)
sim.press("I")
sim.type_text("500")
sim.press("\n")
sim.run(0.8)
sim.press("F")
sim.press("T")
sim.run(1.0)
credits_before = sim.var("_credits")
travel(sim, VALE)               # atracacao na faixa segura
check("dividendos na chegada ao Vale (taxa 15, bonus 20)",
      sim.var("_moon") == VALE
      and sim.var("_credits") > credits_before,
      "cr %d -> %d" % (credits_before, sim.var("_credits")))
sim.press("F")
sim.press("T")
sim.run(1.0)
travel(sim, CAPITAL)
credits_before = sim.var("_credits")
sim.press("R")
sim.run(0.8)
check("retirou os 500 investidos na Capital",
      sim.arr("_invest", CAPITAL) == 0
      and sim.var("_credits") == credits_before + 500,
      "cr %d -> %d" % (credits_before, sim.var("_credits")))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "RG6 mono" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
