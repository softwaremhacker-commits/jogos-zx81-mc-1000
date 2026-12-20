#!/usr/bin/env python3
"""Smoke test do AUTOCHEF num emulador Z80.

Troca declarada da sequencia 49: Raid over Moscow
nao tem edicao ZX81 confirmada; entra Autochef
(CCS, 1982, ZX81 16K). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta $80 simulados, IRQ
368 Hz, matriz digitada de verdade, mesmo roteiro
nas tres versoes (CG6, RG6, SG6 pelo datasheet;
EMU1000 nao renderiza SG6). Roteiro: titulo, A gira
a dificuldade 1-2-3-1, ajuda, inicio pelo teclado
(ativo 10, 1 unidade, paciencia 3), cursor e
ajustes (tipo restaurante, preco, lote, expandir
unidades), fechar o ano e ler o relatorio, pagar
divida, piloto expandindo a rede ano a ano ate a
meta de 250, em maquina fresca fechar sem unidades
ate os acionistas forcares a renuncia, volta ao
titulo e joystick em maquina fresca (Q = baixo do
joystick 1; fogo fecha o ano)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "autochef"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/autochef-sg6-screen.ppm" if SG6 else
    "/tmp/autochef-mono-screen.ppm" if MONO else
    "/tmp/autochef-screen.ppm")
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
             "_year_no", "_games", "_wins", "_cash",
             "_loan", "_units", "_rest_type", "_price",
             "_ads", "_wages", "_bulk", "_fav_type",
             "_inflation", "_patience", "_revenue",
             "_costs", "_profit", "_tax_paid",
             "_event_id", "_cursor", "_skill_mode",
             "_end_reason", "_years_done",
             "_units_opened", "_type_changes",
             "_loans_repaid", "_frame_no",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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




def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def tap(sim, ch):
    set_key(sim, ch, True)
    sim.run(0.4)
    set_key(sim, ch, False)
    sim.run(0.9)


def net(sim):
    return (sim.var("_cash") + sim.var("_units") * 8
            - sim.var("_loan"))


def move_cursor(sim, target, down="A"):
    for _ in range(10):
        if sim.var("_cursor") == target:
            return True
        tap(sim, down)
    return sim.var("_cursor") == target


def adjust_to(sim, var, target, right="P", left="O"):
    for _ in range(14):
        if sim.var(var) == target:
            return True
        tap(sim, right if sim.var(var) < target else left)
    return sim.var(var) == target


def close_and_continue(sim, fire="M"):
    move_cursor(sim, 7, "A" if fire == "M" else "Q")
    tap(sim, fire)
    if sim.var("_game_state") != 3:
        return False
    sim.run(1.5)   # relatorio + beep assentam
    tap(sim, fire)
    sim.run(0.5)
    return True


check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sim.var("_skill_mode") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("A", 0.7); sim.run(0.5)
check("A muda a dificuldade 1-2",
      sim.var("_skill_mode") == 2
      and sim.var("_game_state") == 0,
      "dif=%d" % sim.var("_skill_mode"))
sim.press("A", 0.7); sim.run(0.5)
sim.press("A", 0.7); sim.run(0.5)
check("A gira a dificuldade de volta a 1",
      sim.var("_skill_mode") == 1,
      "dif=%d" % sim.var("_skill_mode"))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: ativo 10, 1 unidade, "
      "paciencia 3, ano 1",
      sim.var("_game_state") == 2
      and net(sim) == 10
      and sim.var("_units") == 1
      and sim.var("_rest_type") == 1
      and sim.var("_patience") == 3
      and sim.var("_year_no") == 1
      and sim.var("_control_joystick_mode") == 0,
      "ativo=%d caixa=%d moda=%d infl=%d"
      % (net(sim), sim.var("_cash"),
         sim.var("_fav_type"), sim.var("_inflation")))
tap(sim, "A")
check("A desce o cursor", sim.var("_cursor") == 1)
tap(sim, "I")
check("I sobe o cursor", sim.var("_cursor") == 0)
# piloto: restaurante, preco 6, lote, expandir
adjust_to(sim, "_rest_type", 3)
move_cursor(sim, 2)
adjust_to(sim, "_price", 6)
move_cursor(sim, 5)
tap(sim, "P")
move_cursor(sim, 1)
adjust_to(sim, "_units", 4)
check("ajustes: restaurante, preco 6, lote, "
      "4 unidades",
      sim.var("_rest_type") == 3
      and sim.var("_price") == 6
      and sim.var("_bulk") == 1
      and sim.var("_units") == 4
      and sim.var("_units_opened") == 3
      and sim.var("_loan") > 0,
      "tipo=%d preco=%d unid=%d div=%d ativo=%d"
      % (sim.var("_rest_type"), sim.var("_price"),
         sim.var("_units"), sim.var("_loan"), net(sim)))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
check("tela de decisoes com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
ok = close_and_continue(sim)
check("fechar ano 1: relatorio com vendas e lucro",
      ok and sim.var("_years_done") == 1
      and sim.var("_revenue") > 0
      and sim.var("_year_no") == 2
      and sim.var("_game_state") == 2,
      "vendas=%d custos=%d lucro=%d ativo=%d pac=%d"
      % (sim.var("_revenue"), sim.var("_costs"),
         sim.var("_profit"), net(sim),
         sim.var("_patience")))
# pagar divida com o caixa do ano
move_cursor(sim, 6)
tap(sim, "M")
check("pagar divida reduz o emprestimo",
      sim.var("_loans_repaid") > 0,
      "pago=%d div=%d caixa=%d"
      % (sim.var("_loans_repaid"), sim.var("_loan"),
         sim.var("_cash")))
# piloto expande ate 9 unidades e fecha anos ate a meta
for _ in range(12):
    if sim.var("_game_state") == 5:
        break
    move_cursor(sim, 1)
    target = 9 if sim.var("_cash") > 0 else 6
    if sim.var("_units") < target:
        adjust_to(sim, "_units", target)
    if not close_and_continue(sim):
        break
check("piloto atinge a meta de 250",
      sim.var("_game_state") == 5
      and sim.var("_end_reason") == 1
      and net(sim) >= 250
      and sim.var("_wins") == 1
      and sim.var("_years_done") <= 10,
      "ativo=%d anos=%d unid=%d div=%d lucro=%d"
      % (net(sim), sim.var("_years_done"),
         sim.var("_units"), sim.var("_loan"),
         sim.var("_profit")))

hard = Sim()
hard.run(3.0)
hard.press("M", 0.7); hard.run(0.5)
check("maquina fresca comeca com ativo 10",
      hard.var("_game_state") == 2
      and net(hard) == 10
      and hard.var("_patience") == 3)
move_cursor(hard, 1)
adjust_to(hard, "_units", 0)
for _ in range(6):
    if hard.var("_game_state") == 5:
        break
    if not close_and_continue(hard):
        break
check("sem unidades, acionistas forcam renuncia",
      hard.var("_game_state") == 5
      and hard.var("_end_reason") == 4
      and hard.var("_patience") <= 0,
      "estado=%d motivo=%d pac=%d anos=%d ativo=%d"
      % (hard.var("_game_state"),
         hard.var("_end_reason"),
         hard.var("_patience"),
         hard.var("_years_done"), net(hard)))
hard.run(1.0)
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and net(joy) == 10
      and joy.var("_units") == 1)
tap(joy, "Q")
check("Q e o baixo do joystick 1 (cursor desce)",
      joy.var("_cursor") == 1)
tap(joy, "I")
check("joystick I sobe o cursor",
      joy.var("_cursor") == 0)
tap(joy, "1")
check("joystick 1 ajusta o tipo",
      joy.var("_rest_type") == 2,
      "tipo=%d" % joy.var("_rest_type"))
tap(joy, "Y")
check("joystick Y volta o tipo",
      joy.var("_rest_type") == 1,
      "tipo=%d" % joy.var("_rest_type"))
move_cursor(joy, 1, down="Q")
adjust_to(joy, "_units", 2, right="1", left="Y")
check("joystick abre unidade",
      joy.var("_units") == 2
      and joy.var("_units_opened") == 1)
ok = close_and_continue(joy, fire="9")
check("fogo do joystick fecha o ano",
      ok and joy.var("_years_done") == 1
      and joy.var("_year_no") == 2
      and joy.var("_revenue") > 0,
      "vendas=%d lucro=%d ativo=%d"
      % (joy.var("_revenue"), joy.var("_profit"),
         net(joy)))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
