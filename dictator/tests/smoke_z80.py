#!/usr/bin/env python3
"""Smoke test do binario do DICTATOR num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas variantes: colorida CG6 128x192
(binario dictator, porta 0x98) e fiel monocromatica RG6/HGR
256x192 (dictator-mono, porta 0x9E; detectada pelo nome).
Variaveis lidas pelos enderecos do .map. A simulacao do AY impoe
a direcao do registrador 7 (comeca errado de proposito): sem
reescrever o reg7 a cada varredura, nenhuma tecla aparece.
Matriz: Y1 (0xFD) A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
1/joy-dir=10 9/fogo=20; Y0 (0xFE) P=04; Y5 (0xDF) M=02;
Y7 (0x7F) O=02; Y4 (0xEF) espaco=08.
Roteiro, mesmo nas duas variantes: titulo; comecar pelo teclado;
relatorio do mes 1 (receita/despesa/tesouro/grupos); decisao com
cursor Q/A; resultado; menu de fim de mes com desvio para a
Suica; mes 2; fuga com o dinheiro e fim de jogo; recomeco pelo
fogo do joystick; tesouro quebrado depos o ditador; guerrilha a
100% vence; povo a 0% se revolta.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dictator"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dictator-mono-screen.ppm" if MONO
    else "/tmp/dictator-screen.ppm")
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
for name in ("_month_no", "_treasury", "_suisse", "_pop", "_score",
             "_hi_score", "_game_state", "_decisions_made",
             "_steals_made", "_ending_code", "_current_decision",
             "_last_income", "_last_expense",
             "_control_joystick_mode", "_ticks"):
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

    def press(self, line, mask, sec=0.35):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.35)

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


# teclas: M=(5,02) Q=(1,04) A=(1,01) fogo=(1,20)
def key_m(sim):
    sim.press(5, 0x02)


def key_down(sim):
    sim.press(1, 0x01)                  # A


def key_up(sim):
    sim.press(1, 0x04)                  # Q (teclado)


def key_fire(sim):
    sim.press(1, 0x20)


def wait_state(sim, state, timeout=8.0):
    """Espera a tela chegar ao estado e terminar de desenhar."""
    waited = 0.0
    while sim.var("_game_state") != state and waited < timeout:
        sim.run(0.2)
        waited += 0.2
    sim.run(2.5)
    return sim.var("_game_state") == state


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
check("linhas varridas Y0/Y1/Y4/Y5/Y7",
      {0xFE, 0xFD, 0xEF, 0xDF, 0x7F} <= sim.latches_seen,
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

# ---------- cenario 2: relatorio do mes 1
key_m(sim)
wait_state(sim, 1)
check("comecou pelo teclado", sim.var("_control_joystick_mode") == 0)
check("relatorio do mes 1", sim.var("_game_state") == 1
      and sim.var("_month_no") == 1,
      "estado=%d mes=%d" % (sim.var("_game_state"),
                            sim.var("_month_no")))
check("receita/despesa do mes 1 (11/12)",
      sim.var("_last_income") == 11
      and sim.var("_last_expense") == 12,
      "%d/%d" % (sim.var("_last_income"), sim.var("_last_expense")))
check("tesouro 60-1=59, Suica 0",
      sim.var("_treasury") == 59 and sim.var("_suisse") == 0,
      "%d/%d" % (sim.var("_treasury"), sim.var("_suisse")))
check("grupos iniciais 60/55/55/60/30",
      [sim.pop(i) for i in range(5)] == [60, 55, 55, 60, 30],
      str([sim.pop(i) for i in range(5)]))
save_images(sim, PPM, PREVIEW)

# ---------- cenario 3: decisao com cursor
key_m(sim)
wait_state(sim, 2)
check("tela de decisao", sim.var("_game_state") == 2,
      str(sim.var("_game_state")))
check("decisao sorteada valida",
      0 <= sim.var("_current_decision") < 18,
      str(sim.var("_current_decision")))
key_down(sim)                           # cursor desce
key_up(sim)                             # e volta (1a opcao)
key_m(sim)
wait_state(sim, 3)
check("resultado da decisao", sim.var("_game_state") == 3
      and sim.var("_decisions_made") == 1,
      "estado=%d decisoes=%d" % (sim.var("_game_state"),
                                 sim.var("_decisions_made")))
check("popularidades dentro de 0..100",
      all(0 <= sim.pop(i) <= 100 for i in range(5)),
      str([sim.pop(i) for i in range(5)]))

# ---------- cenario 4: desvio e mes 2
key_m(sim)
wait_state(sim, 4)
check("menu de fim de mes", sim.var("_game_state") == 4,
      str(sim.var("_game_state")))
treasury_before = sim.var("_treasury")
key_down(sim)                           # DESVIAR
key_m(sim)
sim.run(2.5)
check("desviou $5M para a Suica",
      sim.var("_suisse") == 5 and sim.var("_steals_made") == 1
      and sim.var("_treasury") == treasury_before - 5,
      "suica=%d tesouro=%d" % (sim.var("_suisse"),
                               sim.var("_treasury")))
check("segue no menu apos desviar", sim.var("_game_state") == 4)
key_m(sim)                              # CONTINUAR GOVERNANDO
wait_state(sim, 1)
check("mes 2 no relatorio", sim.var("_game_state") == 1
      and sim.var("_month_no") == 2,
      "estado=%d mes=%d" % (sim.var("_game_state"),
                            sim.var("_month_no")))

# ---------- cenario 5: fuga com o dinheiro
key_m(sim)                              # decisao
wait_state(sim, 2)
key_m(sim)                              # 1a opcao
wait_state(sim, 3)
key_m(sim)                              # menu de fim de mes
wait_state(sim, 4)
check("menu de fim de mes (mes 2)", sim.var("_game_state") == 4)
key_down(sim)
key_down(sim)                           # FUGIR DO PAIS
key_m(sim)
wait_state(sim, 5)
check("fugiu com o dinheiro (fim 7)",
      sim.var("_game_state") == 5 and sim.var("_ending_code") == 7,
      "estado=%d fim=%d" % (sim.var("_game_state"),
                            sim.var("_ending_code")))
check("pontuacao conta Suica e meses", sim.var("_score") >= 50,
      str(sim.var("_score")))
check("recorde atualizado", sim.var("_hi_score") == sim.var("_score"))

# ---------- cenario 6: recomeco pelo fogo do joystick
key_m(sim)                              # volta ao titulo
wait_state(sim, 0)
check("voltou ao titulo", sim.var("_game_state") == 0)
key_fire(sim)
wait_state(sim, 1)
check("comecou pelo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_game_state") == 1
      and sim.var("_month_no") == 1,
      "joy=%d estado=%d" % (sim.var("_control_joystick_mode"),
                            sim.var("_game_state")))

# ---------- cenario 7: tesouro quebrado depos
sim.poke("_treasury", -50)
key_fire(sim)                           # decisao
wait_state(sim, 2)
key_fire(sim)                           # 1a opcao
wait_state(sim, 3)
key_fire(sim)                           # confirma -> deposto
wait_state(sim, 5)
check("tesouro quebrado depos (fim 6)",
      sim.var("_game_state") == 5 and sim.var("_ending_code") == 6,
      "estado=%d fim=%d" % (sim.var("_game_state"),
                            sim.var("_ending_code")))

# ---------- cenario 8: guerrilha a 100% vence
key_fire(sim)                           # titulo
wait_state(sim, 0)
key_m(sim)                              # teclado, relatorio
wait_state(sim, 1)
sim.poke_pop(4, 100)
key_m(sim)                              # decisao
wait_state(sim, 2)
key_m(sim)                              # opcao -> resultado
wait_state(sim, 3)
key_m(sim)                              # confirma resultado
wait_state(sim, 5)
check("guerrilha a 100% vence (fim 5)",
      sim.var("_game_state") == 5 and sim.var("_ending_code") == 5,
      "estado=%d fim=%d" % (sim.var("_game_state"),
                            sim.var("_ending_code")))

# ---------- cenario 9: povo a 0% se revolta
key_m(sim)                              # titulo
wait_state(sim, 0)
key_m(sim)                              # relatorio
wait_state(sim, 1)
sim.poke_pop(1, 0)
key_m(sim)
wait_state(sim, 2)
key_m(sim)
wait_state(sim, 3)
# a decisao pode devolver pontos ao povo; zera de novo no resultado
sim.poke_pop(1, 0)
key_m(sim)
wait_state(sim, 5)
check("povo a 0% se revolta (fim 2)",
      sim.var("_game_state") == 5 and sim.var("_ending_code") == 2,
      "estado=%d fim=%d" % (sim.var("_game_state"),
                            sim.var("_ending_code")))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
