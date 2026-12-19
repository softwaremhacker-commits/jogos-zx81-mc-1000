#!/usr/bin/env python3
"""Smoke test do binario do FOOTBALL MANAGER num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do AY-3-8910
e a porta 0x80, dispara o interrupt de 368 Hz e confere a VRAM
(0x8000). Roda nas duas variantes: colorida CG6 128x192 (binario
football-manager, porta 0x98 nas tabelas e 0x60 na cena SG6 da
partida) e fiel monocromatica RG6/HGR 256x192 (football-manager-mono,
porta 0x9E). A cena SG6 e renderizada aqui pelo datasheet do
MC6847: e o harness proprio da variante, ja que o EMU1000 so
renderiza SG4. O binario tem ~25 KB e exige expansao de 48 KB
(PL48/EM1000); o harness simula RAM de 64 KB. Variaveis lidas
pelos enderecos do .map; sq/tm sao structs de 8 bytes.
A simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito). Matriz: linha=bit apagado do latch, coluna=bit:
Q=(1,0x04) A=(1,0x01) O=(7,0x02) P=(0,0x04) M=(5,0x02) B=(2,0x01)
fogo/joystick=(1,0x20), joystick desce=(1,0x04).
Roteiro (mesmo nas duas variantes): titulo; escolha do time;
menu; escalacao (tira/poe, melhor 11); treino uma vez por semana;
mercado (compra e vende); tabela; financas; partida com cena
SG6/RG6 e pulo para o resultado; rodada soma na tabela e no
caixa; fim de temporada com subida de divisao; demissao por
caixa negativo; recomeco pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "football-manager"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else "/tmp/football-manager.ppm"

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_screen_id", "_cursor", "_division", "_season_no",
             "_week", "_my_team", "_cash", "_morale", "_board",
             "_squad_count", "_selected_count", "_team_rating",
             "_league_pos", "_points", "_matches_played", "_wins",
             "_last_for", "_last_against", "_training_focus",
             "_training_done", "_transfers_done", "_promotions",
             "_market_mode", "_match_minute", "_lives",
             "_deaths_count", "_score", "_control_joystick_mode",
             "_ticks", "_sq", "_tm", "_mkt_price", "_fx_home",
             "_fx_away", "_res_home", "_res_away", "_wages_week",
             "_last_gate"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)


class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038, bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
        self.m.pc = 0x0200
        self.m.sp = 0xBFFF
        self.ay_reg = 0
        self.ay_regs = [0] * 16
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
        self.keylatch = 0xFF
        self.video_mode = None
        self.video_modes = set()
        self.pressed = {line: 0 for line in range(8)}
        self.latches_seen = set()
        self.direction_violations = 0
        self.m.set_output_callback(self.on_output)
        self.m.set_input_callback(self.on_input)

    def on_output(self, port, value):
        port &= 0xFF
        if port == 0x80:
            self.video_mode = value
            self.video_modes.add(value)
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

    def press(self, line, mask, sec=0.8):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(2.4)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def varu(self, name):
        addr = symbols[name]
        return self.m.memory[addr] | (self.m.memory[addr + 1] << 8)

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def sq(self, i, field):
        return self.m.memory[symbols["_sq"] + i * 8 + field]

    def tm(self, i, field):
        return self.m.memory[symbols["_tm"] + i * 8 + field]

    def poke_tm(self, i, field, value):
        self.m.memory[symbols["_tm"] + i * 8 + field] = value & 0xFF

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

    def pixel(self, x, y, sg6=False):
        if sg6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
            return (b >> 6) & 3
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_image(sim, png, sg6=False):
    if sg6:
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
    try:
        from PIL import Image
    except ImportError:
        return False
    img = Image.new("RGB", (width, height))
    img.putdata([palette[sim.pixel(x, y, sg6)]
                 for y in range(height) for x in range(width)])
    img = img.resize((512, 384 if sg6 else 768), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def wait_screen(sim, sid, sec=8.0):
    steps = int(sec * 10)
    for _ in range(steps):
        if sim.var("_screen_id") == sid:
            sim.run(2.0)      # deixa a tela terminar de desenhar
            return True
        sim.run(0.1)
    return sim.var("_screen_id") == sid


M = (5, 0x02)
Q = (1, 0x04)
A = (1, 0x01)
O = (7, 0x02)
P = (0, 0x04)
B = (2, 0x01)
FIRE = (1, 0x20)

# ---------- titulo
sim = Sim()
sim.run(2.5)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("reg7 configurado (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY", sim.direction_violations == 0)
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x103] == 0xFF and mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9
      and mem[0x163] == 0x00 and mem[0x164] == 0x80
      and mem[0x165] == 0x00 and mem[0x166] == 0x82)
check("vetor IM1 aponta para a IRQ propria",
      mem[0x38] == 0xC3 and (mem[0x39] | (mem[0x3A] << 8)) != 0x003B)
if MONO:
    check("titulo desenhado (preto sobre branco, campo preto)",
          sim.colors()[1] > 20000 and sim.colors()[0] > 3000,
          str(sim.colors()))
else:
    check("titulo desenhado (azul, campo verde, letras amarelas)",
          sim.colors()[2] > 12000 and sim.colors()[0] > 3000
          and sim.colors()[1] > 300, str(sim.colors()))
save_image(sim, "preview-title-mono.png" if MONO
           else "preview-title.png")

# ---------- escolha do time e menu
sim.press(*M)
check("M comeca no teclado e abre a escolha do time",
      wait_screen(sim, 1) and sim.var("_control_joystick_mode") == 0)
sim.press(*A)
check("A desce na lista de times", sim.var("_cursor") == 1)
sim.press(*Q)
check("Q sobe na lista de times", sim.var("_cursor") == 0)
sim.press(*A)
sim.press(*A)
sim.press(*M)
check("confirma o time: menu, 4a divisao, rodada 1",
      wait_screen(sim, 2) and sim.var("_division") == 4
      and sim.var("_week") == 1 and sim.var("_my_team") == 2)
check("elenco de 16, 11 escalados, caixa e forca plausiveis",
      sim.var("_squad_count") == 16
      and sim.var("_selected_count") == 11
      and 100 <= sim.var("_cash") <= 400
      and 25 <= sim.var("_team_rating") <= 75,
      "caixa=%d forca=%d" % (sim.var("_cash"),
                             sim.var("_team_rating")))
save_image(sim, "preview-mono.png" if MONO else "preview.png")

# ---------- escalacao
sim.press(*M)                       # ESCALACAO
check("abre a escalacao", wait_screen(sim, 3))
sel_idx = next(i for i in range(16) if sim.sq(i, 4))
for _ in range(sel_idx):
    sim.press(*A)
sim.press(*M)                       # tira do time
check("M tira o jogador dos 11", sim.var("_selected_count") == 10)
sim.press(*M)                       # poe de volta
check("M poe o jogador de volta", sim.var("_selected_count") == 11)
sim.press(*A)
sim.press(*P)                       # melhor 11
check("P escala o melhor 11", sim.var("_selected_count") == 11)
sim.press(*B)
check("B volta ao menu", wait_screen(sim, 2))

# ---------- treino
cash0 = sim.var("_cash")
sim.press(*A)                       # TREINO
sim.press(*M)
check("abre o treino", wait_screen(sim, 4))
sim.press(*M)                       # DEFESA
check("treino aplicado e cobrado uma vez",
      sim.var("_training_done") == 1
      and sim.var("_training_focus") == 1
      and sim.var("_cash") == cash0 - 4,
      "caixa %d->%d" % (cash0, sim.var("_cash")))
sim.press(*M)
check("segundo treino na semana e recusado",
      sim.var("_cash") == cash0 - 4)
sim.press(*B)
check("volta ao menu apos treino", wait_screen(sim, 2))

# ---------- mercado: compra e vende
sim.press(*A)                       # MERCADO (cursor estava em 1)
sim.press(*M)
check("abre o mercado em modo comprar",
      wait_screen(sim, 5) and sim.var("_market_mode") == 0)
sim.poke("_cash", 900)
sim.press(*M)                       # compra o primeiro
check("compra entra no elenco e sai do caixa",
      sim.var("_squad_count") == 17
      and sim.var("_transfers_done") == 1
      and sim.var("_cash") < 900,
      "caixa=%d" % sim.var("_cash"))
sim.press(*P)                       # modo vender
check("P troca para vender", sim.var("_market_mode") == 1)
bench_idx = next(i for i in range(sim.var("_squad_count"))
                 if not sim.sq(i, 4))
for _ in range(bench_idx):
    sim.press(*A)
cash0 = sim.var("_cash")
sim.run(2.0)
sim.press(*M)                       # vende o reserva
sim.run(1.5)
check("venda sai do elenco e entra no caixa",
      sim.var("_squad_count") == 16
      and sim.var("_transfers_done") == 2
      and sim.var("_cash") > cash0)
sim.run(2.0)                        # espera o redesenho
sim.press(*O)                       # volta a comprar
sim.run(1.5)
check("O volta para comprar", sim.var("_market_mode") == 0,
      "modo=%d cursor=%d tela=%d" % (sim.var("_market_mode"), sim.var("_cursor"), sim.var("_screen_id")))
sim.press(*B)
check("volta ao menu apos mercado", wait_screen(sim, 2))

# ---------- tabela e financas
sim.press(*A)                       # TABELA
sim.press(*M)
check("abre a tabela zerada",
      wait_screen(sim, 6) and sim.var("_points") == 0
      and 1 <= sim.var("_league_pos") <= 8)
save_image(sim, "preview-table-mono.png" if MONO
           else "preview-table.png")
sim.press(*M)
sim.press(*A)                       # FINANCAS
sim.press(*M)
check("abre as financas com salarios calculados",
      wait_screen(sim, 7) and sim.var("_wages_week") > 0)
sim.press(*B)
check("volta ao menu apos financas", wait_screen(sim, 2))

# ---------- partida
sim.press(*A)                       # JOGAR RODADA
sim.press(*M)
check("partida comeca", wait_screen(sim, 8, 4.0))
sim.run(2.0)
check("minutos passam na partida", sim.var("_match_minute") >= 3,
      "min=%d" % sim.var("_match_minute"))
if MONO:
    check("cena da partida em RG6 (0x9E)",
          sim.video_mode == 0x9E, hex(sim.video_mode or 0))
    save_image(sim, "preview-match-mono.png")
else:
    check("cena da partida em SG6 (0x60, tela inteira)",
          sim.video_mode == 0x60, hex(sim.video_mode or 0))
    save_image(sim, "preview-sg6.png", sg6=True)
cash0 = sim.var("_cash")
sim.press(*M)                       # pula para o resultado
check("M pula para os resultados", wait_screen(sim, 9, 6.0))
if not MONO:
    check("voltou as tabelas CG6 apos a partida (0x98)",
          sim.video_mode == 0x98, hex(sim.video_mode or 0))
res_h = [mem[symbols["_res_home"] + i] for i in range(4)]
res_a = [mem[symbols["_res_away"] + i] for i in range(4)]
fx_h = [mem[symbols["_fx_home"] + i] for i in range(4)]
my_i = next(i for i in range(4)
            if fx_h[i] == 0 or mem[symbols["_fx_away"] + i] == 0)
my_res = ((res_h[my_i], res_a[my_i]) if fx_h[my_i] == 0
          else (res_a[my_i], res_h[my_i]))
check("resultado do meu jogo bate com o placar",
      my_res == (sim.var("_last_for"), sim.var("_last_against")),
      str(my_res))
pts_total = sum(sim.tm(i, 1) for i in range(8))
check("tabela soma os pontos da rodada",
      sim.var("_matches_played") == 1 and 8 <= pts_total <= 12,
      "pontos totais=%d" % pts_total)
check("bilheteria entrou e salarios sairam do caixa",
      sim.var("_last_gate") > 0
      and sim.var("_cash") == cash0 + sim.var("_last_gate")
      - sim.var("_wages_week"),
      "caixa %d->%d gate=%d sal=%d" % (cash0, sim.var("_cash"),
                                       sim.var("_last_gate"),
                                       sim.var("_wages_week")))
sim.press(*M)
check("rodada avanca e treino libera",
      wait_screen(sim, 2) and sim.var("_week") == 2
      and sim.var("_training_done") == 0)

# ---------- fim de temporada com subida
sim.poke("_week", 14)
sim.poke_tm(0, 1, 30)               # lider isolado
for i in range(1, 8):
    sim.poke_tm(i, 1, 0)
sim.press(*M)                       # cursor segue em JOGAR
check("ultima rodada comeca", wait_screen(sim, 8, 4.0))
sim.run(0.5)
sim.press(*M)
check("resultados da ultima rodada", wait_screen(sim, 9, 6.0))
sim.press(*M)
check("fim de temporada anuncia a subida",
      wait_screen(sim, 10, 4.0) and sim.var("_promotions") == 1)
sim.press(*M)
check("nova temporada na 3a divisao, tabela zerada",
      wait_screen(sim, 2) and sim.var("_division") == 3
      and sim.var("_season_no") == 2 and sim.var("_week") == 1
      and sim.var("_points") == 0)

# ---------- demissao por caixa negativo
sim.poke("_cash", -200)
sim.press(*M)                       # JOGAR
check("partida da demissao comeca", wait_screen(sim, 8, 4.0))
sim.run(0.5)
sim.press(*M)
check("resultados antes da demissao", wait_screen(sim, 9, 6.0))
sim.press(*M)
check("caixa abaixo de -100 demite",
      wait_screen(sim, 11, 4.0) and sim.var("_lives") == 0
      and sim.var("_deaths_count") == 1)
sim.press(*M)
check("volta ao titulo apos demissao", wait_screen(sim, 0, 4.0))

# ---------- recomeco pelo joystick
sim.press(*FIRE)
check("fogo comeca no joystick e abre a escolha",
      wait_screen(sim, 1) and sim.var("_control_joystick_mode") == 1)
sim.press(*Q)                       # Q = desce do joystick
sim.run(1.5)
check("joystick desce na lista", sim.var("_cursor") == 1,
      "cursor=%d tela=%d" % (sim.var("_cursor"), sim.var("_screen_id")))
sim.press(*FIRE)
check("fogo confirma o time e recomeca a carreira",
      wait_screen(sim, 2) and sim.var("_division") == 4
      and sim.var("_squad_count") == 16
      and sim.var("_lives") == 1)

print()
print("SMOKE TEST %s: %d/%d verificacoes" % (
      "MONO" if MONO else "CG6/SG6",
      sum(1 for c in checks if c), len(checks)))
sys.exit(0 if all(checks) else 1)
