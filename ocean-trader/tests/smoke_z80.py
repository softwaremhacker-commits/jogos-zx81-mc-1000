#!/usr/bin/env python3
"""Smoke test do binario do OCEAN TRADER num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (ocean-trader, porta 0x98), fiel monocromatica
RG6/HGR 256x192 (ocean-trader-mono, porta 0x9E) e blocos SG6
64x48 (ocean-trader-sg6, porta 0x60; renderizado aqui pelo
datasheet do MC6847, pois o EMU1000 nao renderiza SG6).
Variaveis lidas pelos enderecos do .map. A simulacao do AY
impoe a direcao do registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, inicio pelo teclado, precos, cursor
com giro, quantidade 1/5/10, compra e venda, carga ilegal,
emprestimo e pagamento, destino, travessia com piratas
(ilegal ao mar), venda em Londres, mapa com neblina,
tempestade perdendo carga, pausa, vencimento sem dinheiro
(navio tomado), meta de 4000, prazo de 90 dias, abandono e,
em maquina fresca, inicio, cursor, compra, venda, travessia
e continuacao pelo joystick. Eventos forcados pela variavel
force_event apenas no teste.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ocean-trader"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ocean-trader-sg6-screen.ppm" if SG6 else
    "/tmp/ocean-trader-mono-screen.ppm" if MONO else
    "/tmp/ocean-trader-screen.ppm")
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
for name in ("_game_state", "_day", "_cash", "_loan",
             "_port", "_dest", "_cursor", "_qty",
             "_score", "_hi_score", "_voyages", "_trades",
             "_events_seen", "_last_event", "_force_event",
             "_next_due", "_pending_end", "_end_reason",
             "_won", "_paused", "_frame_no", "_games",
             "_hold", "_price",
             "_control_joystick_mode", "_ticks",
             "__BSS_END_head"):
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





def sail_and_arrive(sim, force, key="M"):
    """Cursor ja na linha navegar: fogo, espera o evento."""
    sim.poke("_force_event", force)
    sim.press(key, 0.9)
    for _ in range(40):
        if sim.var("_game_state") == 4:
            break
        sim.run(0.5)
    return sim.var("_game_state") == 4


def goto_cursor(sim, target, down="Q", up="I"):
    for _ in range(10):
        cur = sim.var("_cursor")
        if cur == target:
            return True
        # caminho mais curto no anel de 7
        if (target - cur) % 7 <= 3:
            sim.press(down, 0.7)
        else:
            sim.press(up, 0.7)
    return sim.var("_cursor") == target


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
sim.press("H", 0.9)
sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.9)
sim.run(1.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.9)
sim.run(1.5)
check("inicio teclado: Liverpool, CR1000, divida1000",
      sim.var("_game_state") == 2 and sim.var("_port") == 0
      and sim.var("_cash") == 1000 and sim.var("_loan") == 1000
      and sim.var("_day") == 1
      and sim.var("_control_joystick_mode") == 0,
      "cash=%d loan=%d" % (sim.var("_cash"), sim.var("_loan")))
check("precos gerados", all(sim.var_idx("_price", i) >= 5
                            for i in range(4)),
      str([sim.var_idx("_price", i) for i in range(4)]))
# cursor desce e sobe com giro
sim.press("Q", 0.7)
check("Q desce cursor", sim.var("_cursor") == 1)
sim.press("I", 0.7)
sim.press("I", 0.7)
check("I sobe e gira para QTD", sim.var("_cursor") == 6)
sim.press("P", 0.7)
check("QTD 1 para 5", sim.var("_qty") == 5)
sim.press("P", 0.7)
check("QTD 5 para 10", sim.var("_qty") == 10)
sim.press("O", 0.7)
check("QTD gira para 1", sim.var("_qty") == 1)
# compra carvao (cursor 1) de 1 em 1 e vende
goto_cursor(sim, 1)
cash0 = sim.var("_cash")
coal_price = sim.var_idx("_price", 1)
sim.press("P", 0.7)
check("P compra 1 coal",
      sim.var_idx("_hold", 1) == 1
      and sim.var("_cash") == cash0 - coal_price,
      "cash=%d" % sim.var("_cash"))
sim.press("O", 0.7)
check("O vende 1 coal", sim.var_idx("_hold", 1) == 0
      and sim.var("_cash") == cash0)
# compra 10 coal e 1 arms (ilegal) para os piratas
goto_cursor(sim, 6)
sim.press("P", 0.7)
sim.press("P", 0.7)
goto_cursor(sim, 1)
sim.press("M", 0.7)
check("M compra QTD coal", sim.var_idx("_hold", 1) == 10)
goto_cursor(sim, 6)
sim.press("P", 0.7)          # QTD volta a 1
goto_cursor(sim, 0)
sim.press("P", 0.7)
check("compra arms ilegal", sim.var_idx("_hold", 0) == 1)
# emprestimo: toma 100 e paga 100
goto_cursor(sim, 5)
cash0, loan0 = sim.var("_cash"), sim.var("_loan")
sim.press("O", 0.7)
check("O toma emprestimo +100",
      sim.var("_cash") == cash0 + 100
      and sim.var("_loan") == loan0 + 100)
sim.press("M", 0.7)
check("M paga 100 da divida",
      sim.var("_cash") == cash0 and sim.var("_loan") == loan0)
# destino: gira e volta para London (2)
goto_cursor(sim, 4)
check("destino inicial London", sim.var("_dest") == 2)
sim.press("P", 0.7)
check("P gira destino", sim.var("_dest") == 3)
sim.press("O", 0.7)
check("O volta destino", sim.var("_dest") == 2)
# navega com piratas forcados: ilegal ao mar
day0 = sim.var("_day")
check("navega Liverpool-London",
      sail_and_arrive(sim, 3) and sim.var("_port") == 2
      and sim.var("_voyages") == 1)
check("piratas jogam ilegal ao mar",
      sim.var("_last_event") == 3
      and sim.var_idx("_hold", 0) == 0
      and sim.var_idx("_hold", 1) == 10)
check("dias da travessia", sim.var("_day") == day0 + 4,
      "dia=%d estado=%d motivo=%d pend=%d" % (
          sim.var("_day"), sim.var("_game_state"),
          sim.var("_end_reason"), sim.var("_pending_end")))
sim.press("M", 0.9)
sim.run(1.5)
check("evento continua no porto", sim.var("_game_state") == 2)
# vende o carvao em Londres (preco alto)
goto_cursor(sim, 6)
sim.press("P", 0.7)
sim.press("P", 0.7)          # QTD 10
goto_cursor(sim, 1)
cash0 = sim.var("_cash")
sim.press("O", 0.7)
check("vende 10 coal em London",
      sim.var_idx("_hold", 1) == 0 and sim.var("_cash") > cash0,
      "cash %d->%d" % (cash0, sim.var("_cash")))
goto_cursor(sim, 6)
sim.press("P", 0.7)          # QTD 1
# segunda viagem: preview no mapa, neblina forcada
goto_cursor(sim, 4)
day0 = sim.var("_day")
sim.poke("_force_event", 1)
sim.press("M", 0.9)
sim.run(2.0)
check("navegando no mapa", sim.var("_game_state") == 3)
f0 = sim.var("_frame_no")
for _ in range(200):
    if sim.var("_frame_no") != f0:
        break
    sim.run(0.01)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
for _ in range(40):
    if sim.var("_game_state") == 4:
        break
    sim.run(0.5)
check("neblina soma 2 dias",
      sim.var("_game_state") == 4 and sim.var("_last_event") == 1
      and sim.var("_day") == day0 + 2 + 2,
      "dia=%d esperado=%d" % (sim.var("_day"), day0 + 4))
sim.press("M", 0.9)
sim.run(1.0)
# tempestade com carga: compra whisky e navega
goto_cursor(sim, 2)
sim.press("P", 0.7)
sim.press("P", 0.7)
check("compra whisky", sim.var_idx("_hold", 2) == 2)
goto_cursor(sim, 4)
check("tempestade perde carga",
      sail_and_arrive(sim, 2) and sim.var("_last_event") == 2
      and sim.var_idx("_hold", 2) == 0)
sim.press("M", 0.9)
sim.run(1.0)
check("eventos contados", sim.var("_events_seen") == 3)
# pausa e abandono
sim.press("\n", 0.9)
sim.run(0.8)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.9)
sim.run(0.8)
check("ENTER retoma", sim.var("_paused") == 0)
# vencimento sem dinheiro: navio tomado
sim.poke("_cash", 0)
sim.poke("_loan", 500)
sim.poke("_day", 15)
sim.poke("_next_due", 16)
goto_cursor(sim, 4)
check("chega com vencimento",
      sail_and_arrive(sim, 0) and sim.var("_pending_end") == 2,
      "dia=%d cash=%d" % (sim.var("_day"), sim.var("_cash")))
sim.press("M", 0.9)
sim.run(2.0)
check("sem pagar, navio tomado",
      sim.var("_game_state") == 5 and sim.var("_end_reason") == 2
      and sim.var("_won") == 0)
sim.press("M", 0.9)
sim.run(1.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# meta batida
sim.press("M", 0.9)
sim.run(1.0)
sim.poke("_cash", 5200)
goto_cursor(sim, 4)
check("chega com patrimonio da meta",
      sail_and_arrive(sim, 0) and sim.var("_pending_end") == 1,
      "valor=%d" % sim.var("_score"))
sim.press("M", 0.9)
sim.run(2.0)
check("meta 4000 vence", sim.var("_game_state") == 5
      and sim.var("_won") == 1 and sim.var("_hi_score") >= 4000)
sim.press("M", 0.9)
sim.run(1.0)
# prazo de 90 dias
sim.press("M", 0.9)
sim.run(1.0)
sim.poke("_day", 89)
sim.poke("_loan", 0)
goto_cursor(sim, 4)
sail_and_arrive(sim, 0)
sim.press("M", 0.9)
sim.run(2.0)
check("prazo de 90 dias encerra",
      sim.var("_game_state") == 5 and sim.var("_end_reason") == 3,
      "dia=%d estado=%d motivo=%d pend=%d" % (
          sim.var("_day"), sim.var("_game_state"),
          sim.var("_end_reason"), sim.var("_pending_end")))
sim.press("M", 0.9)
sim.run(1.0)
sim.press("M", 0.9)
sim.run(0.8)
sim.press("T", 0.9)
sim.run(1.5)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca: fogo comeca (Q e o baixo)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.9)
joy.run(1.0)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1)
joy.press("Q", 0.7)
check("joystick baixo (Q) desce cursor", joy.var("_cursor") == 1)
joy.press("I", 0.7)
check("joystick cima sobe cursor", joy.var("_cursor") == 0)
joy.press("1", 0.7)
check("joystick direita compra arms",
      joy.var_idx("_hold", 0) == 1)
joy.press("Y", 0.7)
check("joystick esquerda vende arms",
      joy.var_idx("_hold", 0) == 0)
goto_cursor(joy, 4, down="Q", up="I")
check("joystick navega e chega",
      sail_and_arrive(joy, 4, key="9")
      and joy.var("_port") == 2 and joy.var("_last_event") == 4)
joy.press("9", 0.9)
joy.run(1.0)
check("fogo continua no porto (joystick)",
      joy.var("_game_state") == 2)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
