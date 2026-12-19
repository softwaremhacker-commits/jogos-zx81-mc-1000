#!/usr/bin/env python3
"""Smoke test do binario do TRADER num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas versoes: CG6 colorida 128x192
(trader-cg6, porta 0x98) e fiel monocromatica RG6/HGR 256x192
(trader-rg6, porta 0x9E; detectada pelo nome). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito): sem reescrever o reg7
a cada varredura, nenhuma tecla aparece. Matriz completa: linha r
pelo latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 / 89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas duas versoes:
titulo; comecar com ENTER em Epsilon com 1000 creditos e tanque
vazio; ajuda e volta; comprar combustivel (com DEL corrigindo a
quantidade), selecionar mercadoria, comprar, vender parte,
cancelar operacao; depois um mercador automatico le precos,
porao e creditos da memoria e negocia viagem apos viagem
(comprar onde esta barato, vender onde a lua paga bem, resolver
quiz de Psi, pouso de Beta e angulo de Alpha digitando as
respostas) ate voltar a Epsilon com 10000+ creditos: FORTUNA.
Em seguida, novo jogo e o caminho da falencia: viajar vazio
entre Epsilon e Psi pagando combustivel, taxa e multa do quiz
(errando de proposito) ate nao ter como sair: FALENCIA.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "trader-cg6"
MONO = "rg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/trader-rg6-screen.ppm" if MONO
    else "/tmp/trader-cg6-screen.ppm")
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
             "_end_kind", "_event_kind", "_quiz_answer",
             "_angle_ideal", "_landing_pos", "_hi_credits",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

# luas e precos base (mesma tabela do fonte)
EPSILON, PSI, ALPHA, BETA, GAMMA, DELTA = range(6)
BASE = [
    [40, 18, 18, 8, 120, 60, 25],
    [55, 34, 30, 5, 90, 45, 35],
    [95, 22, 22, 10, 150, 110, 30],
    [18, 7, 8, 12, 70, 35, 20],
    [30, 26, 26, 14, 60, 22, 6],
    [65, 15, 15, 6, 28, 80, 40],
]
SPICE = 4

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
        return [self.arr("_cargo", i) for i in range(7)]

    def prices(self):
        return [self.arr("_price", i) for i in range(7)]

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


def trip_fuel(a, b):
    d = abs(a - b)
    if d > 3:
        d = 6 - d
    return 15 + d * 10


def resolve_event(sim, wrong=False):
    """Resolve encontro modal (quiz/pouso/angulo) digitando."""
    if sim.var("_game_state") != 4:
        return
    kind = sim.var("_event_kind")
    if kind == 1:                       # quiz de Psi
        ans = sim.var("_quiz_answer") + (1 if wrong else 0)
        sim.type_text(str(ans))
        sim.press("\n")
        sim.run(1.2)
    elif kind == 3:                     # angulo de Alpha
        sim.type_text(str(sim.var("_angle_ideal")))
        sim.press("\n")
        sim.run(1.2)
    elif kind == 2:                     # pouso em Beta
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
    for i in range(7):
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
check("comecou em Epsilon com 1000 creditos, tanque vazio",
      sim.var("_game_state") == 1 and sim.var("_moon") == EPSILON
      and sim.var("_credits") == 1000 and sim.var("_fuel") == 0,
      "lua=%d cr=%d comb=%d" % (sim.var("_moon"),
                                sim.var("_credits"),
                                sim.var("_fuel")))
sim.press("A")
sim.run(0.6)
check("tela de ajuda", sim.var("_game_state") == 6)
sim.press("\n")
sim.run(0.6)
check("voltou ao mercado", sim.var("_game_state") == 1)
# combustivel: digita 9, apaga com DEL, digita 90
sim.press("F")
sim.press("9")
sim.press("\b")
sim.type_text("90")
sim.press("\n")
sim.run(1.0)
check("comprou 90 de combustivel (DEL corrigiu)",
      sim.var("_fuel") == 90 and sim.var("_credits") < 1000,
      "comb=%d cr=%d" % (sim.var("_fuel"), sim.var("_credits")))
# cancelar uma compra com X nao mexe no porao
sim.press("1")
sim.press("C")
sim.type_text("5")
sim.press("X")
sim.run(0.6)
check("compra cancelada com X",
      sim.var("_game_state") == 1 and sim.cargo()[0] == 0)
# comprar 5 de petroquimico e vender 2 de volta
buy(sim, 0, 5)
check("comprou 5 de petroquimico", sim.cargo()[0] == 5,
      str(sim.cargo()))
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

# ---------- cenario 3: mercador automatico ate a fortuna
won = False
for step in range(40):
    if sim.var("_game_state") == 5:
        break
    sell_all(sim)
    if sim.var("_game_state") == 5:
        break
    moon = sim.var("_moon")
    credits = sim.var("_credits")
    prices = sim.prices()
    if moon == EPSILON and credits >= 10000:
        break
    # melhor rota: maior margem esperada por unidade
    best = None
    for dest in range(6):
        if dest == moon:
            continue
        for comm in range(7):
            if dest == EPSILON and comm == SPICE:
                continue        # ilegal em Epsilon
            margin = BASE[dest][comm] * 0.85 - prices[comm]
            if best is None or margin > best[0]:
                best = (margin, dest, comm)
    margin, dest, comm = best
    if credits >= 9200 and moon != EPSILON:
        dest = EPSILON          # hora de voltar com a fortuna
        comm = max(range(7),
                   key=lambda c: BASE[EPSILON][c] - prices[c]
                   if c != SPICE else -999)
        margin = BASE[EPSILON][comm] - prices[comm]
    if margin > 2:
        room = 50 - sum(sim.cargo())
        reserve = 250
        qty = min(room, max(0, credits - reserve) // prices[comm])
        buy(sim, comm, qty)
    need = trip_fuel(sim.var("_moon"), dest)
    if sim.var("_fuel") < need:
        buy_fuel(sim, 90 - sim.var("_fuel"))
    travel(sim, dest)
    print("   viagem %d: lua=%d cr=%d dia=%d" % (
        sim.var("_trips"), sim.var("_moon"),
        sim.var("_credits"), sim.var("_day")))
check("FORTUNA: voltou a Epsilon com 10000+ creditos",
      sim.var("_game_state") == 5 and sim.var("_end_kind") == 1
      and sim.var("_moon") == EPSILON
      and sim.var("_credits") >= 10000,
      "estado=%d fim=%d lua=%d cr=%d dias=%d viagens=%d" % (
          sim.var("_game_state"), sim.var("_end_kind"),
          sim.var("_moon"), sim.var("_credits"),
          sim.var("_day"), sim.var("_trips")))
check("recorde atualizado com a fortuna",
      sim.var("_hi_credits") >= 10000,
      str(sim.var("_hi_credits")))

# ---------- cenario 4: novo jogo e falencia viajando vazio
sim.run(2.0)                    # fanfarra termina
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("\n")
    sim.run(1.0)
check("voltou ao titulo", sim.var("_game_state") == 0)
sim.press("\n")
sim.run(2.0)
check("novo jogo com 1000 creditos",
      sim.var("_game_state") == 1 and sim.var("_credits") == 1000)
for step in range(60):
    if sim.var("_game_state") == 5:
        break
    moon = sim.var("_moon")
    dest = PSI if moon == EPSILON else EPSILON
    need = trip_fuel(moon, dest)
    if sim.var("_fuel") < need:
        qty = min(90 - sim.var("_fuel"),
                  sim.var("_credits") // sim.var("_fuel_price"))
        buy_fuel(sim, qty)
    if sim.var("_game_state") == 5:
        break
    if sim.var("_fuel") < need:
        continue                # tenta abastecer de novo
    travel(sim, dest, wrong_quiz=True)
    print("   falencia: lua=%d cr=%d comb=%d dia=%d" % (
        sim.var("_moon"), sim.var("_credits"),
        sim.var("_fuel"), sim.var("_day")))
check("FALENCIA: sem creditos/carga/combustivel para seguir",
      sim.var("_game_state") == 5 and sim.var("_end_kind") == 2,
      "estado=%d fim=%d cr=%d comb=%d" % (
          sim.var("_game_state"), sim.var("_end_kind"),
          sim.var("_credits"), sim.var("_fuel")))

# ---------- cenario 5: Beta, Gamma, Delta e alfandega
sim.run(2.0)                    # som da falencia termina
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("\n")
    sim.run(1.0)
sim.press("\n")
sim.run(2.0)
check("terceiro jogo para o giro das luas",
      sim.var("_game_state") == 1 and sim.var("_credits") == 1000)
sim.press("F")
sim.press("T")
sim.run(1.0)
travel(sim, BETA)               # pouso contra a gravidade
check("pouso em Beta resolvido na faixa segura",
      sim.var("_game_state") == 1 and sim.var("_moon") == BETA,
      "lua=%d cr=%d" % (sim.var("_moon"), sim.var("_credits")))
travel(sim, GAMMA)
check("chegou a Gamma (radiacao)",
      sim.var("_game_state") == 1 and sim.var("_moon") == GAMMA)
sim.press("F")
sim.press("T")
sim.run(1.0)
credits_before = sim.var("_credits")
travel(sim, DELTA)
check("Delta nao cobra taxa de porto",
      sim.var("_moon") == DELTA
      and sim.var("_credits") == credits_before,
      "cr %d -> %d" % (credits_before, sim.var("_credits")))
buy(sim, SPICE, 5)
check("comprou boosterspice em Delta", sim.cargo()[SPICE] == 5,
      str(sim.cargo()))
travel(sim, EPSILON)
check("alfandega de Epsilon confiscou o boosterspice",
      sim.var("_moon") == EPSILON and sim.cargo()[SPICE] == 0,
      "porao=%s cr=%d" % (sim.cargo(), sim.var("_credits")))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "RG6 mono" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
