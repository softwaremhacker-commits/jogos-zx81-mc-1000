#!/usr/bin/env python3
"""Smoke test do AIRLINE num emulador Z80.

Troca declarada da sequencia 51: Daley Thompson's
Decathlon nao tem edicao ZX81 confirmada (Ocean
1984; Spectrum/C64/CPC/Amiga/ST); entra Airline
(CCS, 1982, ZX81 16K), gestao da L-Air por 7 anos
ate o ativo de 300. Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta $80 simulados, IRQ
368 Hz, matriz digitada de verdade, mesmo roteiro
nas tres versoes (CG6, RG6, SG6 pelo datasheet;
EMU1000 nao renderiza SG6). Roteiro: titulo, A
gira a dificuldade, ajuda, inicio pelo teclado,
piloto que so observa variaveis e aperta teclas
ajustando os campos ano a ano ate o fim da gestao,
em maquina fresca gestao ruinosa ate liquidar ou
esgotar o prazo, volta ao titulo e joystick em
maquina fresca (Q = baixo do joystick 1; cursor,
ajuste e fechamento do ano pelo joystick)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "airline"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/airline-sg6-screen.ppm" if SG6 else
    "/tmp/airline-mono-screen.ppm" if MONO else
    "/tmp/airline-screen.ppm")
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
             "_year", "_games", "_wins",
             "_skill_mode", "_cash", "_debt",
             "_owned", "_assets", "_field_cursor",
             "_operar", "_comprar", "_vender",
             "_equipe", "_manut", "_seguro",
             "_combust", "_emprestimo", "_demand",
             "_charter_rate", "_revenue", "_costs",
             "_profit", "_event_code",
             "_end_reason", "_years_played",
             "_frame_no",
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


FIELDS = ["_operar", "_comprar", "_vender", "_equipe",
          "_manut", "_seguro", "_combust", "_emprestimo"]


def goto_field(sim, f, down="A", up="I"):
    for _ in range(10):
        cur = sim.var("_field_cursor")
        if cur == f:
            return
        # caminho mais curto no anel de 8 campos
        if (f - cur) % 8 <= 4:
            sim.press(down, 0.18)
        else:
            sim.press(up, 0.18)


def set_field(sim, f, target, down="A", up="I",
              right="P", left="O"):
    goto_field(sim, f, down, up)
    for _ in range(12):
        v = sim.var(FIELDS[f])
        if v == target:
            return
        sim.press(right if v < target else left, 0.18)


def play_year(sim, plan, down="A", up="I",
              right="P", left="O", fire="M"):
    for f, target in enumerate(plan):
        set_field(sim, f, target, down, up, right, left)
    sim.press(fire, 0.35)
    sim.run(0.6)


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
sim.run(0.5)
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
sim.press("M", 0.4); sim.run(0.3)
check("inicio teclado: ano 1, caixa 30, ativo 30",
      sim.var("_game_state") == 2
      and sim.var("_year") == 1
      and sim.var("_cash") == 30
      and sim.var("_assets") == 30
      and sim.var("_control_joystick_mode") == 0,
      "demanda=%d frete=%d"
      % (sim.var("_demand"), sim.var("_charter_rate")))
# cursor e ajuste de campo pelo teclado
goto_field(sim, 3)
check("cursor desce ate EQUIPE",
      sim.var("_field_cursor") == 3)
set_field(sim, 3, 3)
check("P ajusta EQUIPE para 3",
      sim.var("_equipe") == 3)
set_field(sim, 3, 2)
check("O ajusta EQUIPE de volta a 2",
      sim.var("_equipe") == 2)
goto_field(sim, 0)
check("cursor sobe de volta a OPERAR",
      sim.var("_field_cursor") == 0)

# piloto: gestao sensata ano a ano, so com teclas
shot = True
for _ in range(22):
    if sim.var("_game_state") == 4:
        break
    if sim.var("_game_state") == 3:
        sim.press("M", 0.35); sim.run(0.5)
        continue
    if sim.var("_game_state") != 2:
        sim.run(0.4)
        continue
    operar = sim.var("_demand") // 34
    if operar < 4:
        operar = 4
    if operar > 8:
        operar = 8
    comprar = 1 if (sim.var("_year") <= 3
                    and sim.var("_owned") < 3) else 0
    emprestimo = 2 if (comprar
                       and sim.var("_cash") < 110) else 0
    plan = [operar, comprar, 0, 3, 3, 2, 1, emprestimo]
    play_year(sim, plan)
    print("  ano %d: receita=%d custos=%d lucro=%d "
          "caixa=%d divida=%d frota=%d ativo=%d evento=%d"
          % (sim.var("_year"), sim.var("_revenue"),
             sim.var("_costs"), sim.var("_profit"),
             sim.var("_cash"), sim.var("_debt"),
             sim.var("_owned"), sim.var("_assets"),
             sim.var("_event_code")))
    if shot and sim.var("_game_state") == 3:
        sim.run(1.5)
        save_images(sim, PPM, PREVIEW)
        shot = False
check("piloto fecha a gestao (fim de jogo)",
      sim.var("_game_state") == 4
      and sim.var("_years_played") >= 1,
      "estado=%d motivo=%d anos=%d ativo=%d"
      % (sim.var("_game_state"),
         sim.var("_end_reason"),
         sim.var("_years_played"), sim.var("_assets")))
check("piloto atinge a meta e toma a British Airways",
      sim.var("_end_reason") == 1
      and sim.var("_assets") >= 300
      and sim.var("_wins") == 1,
      "ativo=%d anos=%d frota=%d"
      % (sim.var("_assets"), sim.var("_years_played"),
         sim.var("_owned")))
check("tela de jogo com cores (preview salvo)",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
sim.run(1.2)
sim.press("M", 0.6); sim.run(0.8)
check("fim de jogo volta ao titulo",
      sim.var("_game_state") == 0)

# maquina fresca: gestao ruinosa nao atinge a meta
hard = Sim()
hard.run(3.0)
hard.press("M", 0.4); hard.run(0.3)
check("maquina fresca comeca o ano 1",
      hard.var("_game_state") == 2
      and hard.var("_assets") == 30)
for _ in range(12):
    if hard.var("_game_state") == 4:
        break
    if hard.var("_game_state") == 3:
        hard.press("M", 0.35); hard.run(0.5)
        continue
    if hard.var("_game_state") != 2:
        hard.run(0.4)
        continue
    # operar demais, sem equipe/manutencao/seguro,
    # combustivel livre e divida maxima
    play_year(hard, [8, 0, 0, 1, 1, 0, 0, 3])
    print("  ruinosa ano %d: lucro=%d ativo=%d evento=%d"
          % (hard.var("_year"), hard.var("_profit"),
             hard.var("_assets"),
             hard.var("_event_code")))
check("gestao ruinosa liquida ou esgota o prazo",
      hard.var("_game_state") == 4
      and hard.var("_end_reason") in (2, 3)
      and hard.var("_assets") < 300,
      "estado=%d motivo=%d ativo=%d anos=%d"
      % (hard.var("_game_state"),
         hard.var("_end_reason"), hard.var("_assets"),
         hard.var("_years_played")))

# joystick em maquina fresca: Q desce o cursor,
# 1/Y ajustam, fogo fecha o ano
joy = Sim()
joy.run(3.0)
joy.press("9", 0.4); joy.run(1.2)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_year") == 1)
joy.press("Q", 0.5); joy.run(0.5)
check("Q e o baixo do joystick 1 (cursor desce)",
      joy.var("_field_cursor") == 1,
      "cursor=%d" % joy.var("_field_cursor"))
joy.press("I", 0.5); joy.run(0.5)
check("joystick I sobe o cursor",
      joy.var("_field_cursor") == 0)
play_year(joy, [5, 0, 0, 3, 3, 2, 1, 0],
          down="Q", up="I", right="1", left="Y",
          fire="9")
check("joystick ajusta e fecha o ano 1",
      joy.var("_game_state") == 3
      and joy.var("_operar") == 5
      and joy.var("_equipe") == 3
      and joy.var("_revenue") > 0,
      "receita=%d lucro=%d ativo=%d"
      % (joy.var("_revenue"), joy.var("_profit"),
         joy.var("_assets")))
joy.run(1.0)
joy.press("9", 0.5); joy.run(0.8)
check("joystick continua para o ano 2",
      joy.var("_game_state") == 2
      and joy.var("_year") == 2)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d/%d" % (sim.direction_violations,
                    hard.direction_violations,
                    joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
