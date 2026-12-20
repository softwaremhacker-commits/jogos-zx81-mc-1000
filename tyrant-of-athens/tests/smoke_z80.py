#!/usr/bin/env python3
"""Smoke TYRANT OF ATHENS (substituto de Match Day, sem edicao ZX81 confirmada). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tyrant-of-athens"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tyrant-of-athens-sg6-screen.ppm" if SG6 else
    "/tmp/tyrant-of-athens-mono-screen.ppm" if MONO else
    "/tmp/tyrant-of-athens-screen.ppm")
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
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_year_no", "_treasury", "_population",
             "_troops", "_warships", "_merchants",
             "_allies", "_food_stock", "_food_price",
             "_victories", "_defeats", "_disasters",
             "_battles_done", "_tributes", "_phase",
             "_cursor", "_enemy_strength", "_enemy_sea",
             "_end_reason", "_rounds_done",
             "_freeze_timer", "_freeze_kind",
             "_attacks_left", "_pay_cost",
             "_last_paid", "_msg_id",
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


def tap(sim, ch, sec=0.25):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.4)


def quick(sim, ch):
    """Toque curto na matriz (sem pokes)."""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.35)
    sim.pressed[line] &= ~mask
    sim.run(0.55)


# teclado: O/K/A/L + M ; joystick: I/Q/Y/1 + fogo 9
# (Q e o baixo do joystick 1)
KB = {"up": "O", "down": "K", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def plan_year(sim, keys, orders, preview=False):
    """orders: lista de (direcao, toques) por linha do
    menu; confirma em FIM DO ANO e luta as batalhas."""
    for row, (direction, count) in enumerate(orders):
        for _ in range(count):
            quick(sim, keys[direction])
        quick(sim, keys["down"])
    quick(sim, keys["fire"])          # FIM DO ANO
    sim.run(2.5)                      # desenho da batalha
    guard = 0
    shot = False
    while sim.var("_phase") in (1, 2) and guard < 40:
        guard += 1
        if sim.var("_phase") == 1:
            if preview and not shot:
                save_images(sim, PPM, PREVIEW)
                shot = True
            quick(sim, keys["fire"])  # LUTAR
        sim.run(2.5)
    return sim.var("_phase") == 3


def main():
    sim = Sim()
    sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X"
          % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"),
                PREVIEW_TITLE)
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.6)
    sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M")
    sim.run(3.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("estado inicial de Atenas",
          sim.var("_year_no") == 1
          and sim.var("_treasury") == 5000
          and sim.var("_population") == 10000
          and sim.var("_troops") == 1200
          and sim.var("_warships") == 25
          and sim.var("_food_stock") == 10000
          and sim.var("_phase") == 0,
          "ano=%d tes=%d pop=%d tro=%d nav=%d"
          % (sim.var("_year_no"), sim.var("_treasury"),
             sim.var("_population"), sim.var("_troops"),
             sim.var("_warships")))

    # 10 anos de bom governo pelo teclado:
    # +500 tropas, +10 navios, +5 mercantes,
    # +200 cidadania, +4000 comida por ano
    orders = [("right", 5), ("right", 2), ("right", 1),
              ("right", 2), ("right", 4)]
    for year in range(1, 11):
        ok = plan_year(sim, KB, orders,
                       preview=(year == 1))
        check("ano %d fecha sem desastre" % year,
              ok and sim.var("_disasters") == 0
              and sim.var("_year_no") == year,
              "vit=%d der=%d tes=%d tro=%d nav=%d com=%d"
              % (sim.var("_victories"),
                 sim.var("_defeats"),
                 sim.var("_treasury"),
                 sim.var("_troops"),
                 sim.var("_warships"),
                 sim.var("_food_stock")))
        sim.run(2.0)                  # desenho do relatorio
        quick(sim, KB["fire"])        # continua
        sim.run(2.0)
    check("10 anos vencem (Atenas temida)",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") in (1, 2)
          and sim.var("_victories") >= 20
          and sim.var("_victories") * 2
              >= sim.var("_defeats") * 5
          and sim.var("_rounds_done") == 1
          and sim.var("_tributes") > 0,
          "vit=%d der=%d pontos=%d tributos=%d"
          % (sim.var("_victories"), sim.var("_defeats"),
             sim.var("_score"), sim.var("_tributes")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("vitoria volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: encomenda acima do tesouro e recusada
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    for _ in range(25):
        quick(sim, KB["right"])       # tropas ate o teto
    quick(sim, KB["down"])
    for _ in range(8):
        quick(sim, KB["right"])       # 40 navios
    for _ in range(4):
        quick(sim, KB["down"])
    quick(sim, KB["fire"])            # FIM DO ANO
    sim.run(1.0)
    check("sem tesouro nao confirma o ano",
          sim.var("_phase") == 0
          and sim.var("_year_no") == 1
          and sim.var("_treasury") == 5000,
          "fase=%d tes=%d" % (sim.var("_phase"),
                              sim.var("_treasury")))

    # maquina fresca: exportar toda a comida 3 anos
    # seguidos gera 3 fomes e deposicao
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    ruin = [("right", 0), ("right", 0), ("right", 0),
            ("right", 0), ("left", 12)]
    for year in range(1, 4):
        ok = plan_year(sim, KB, ruin)
        check("ruina ano %d gera desastre" % year,
              ok and sim.var("_disasters") >= year,
              "desastres=%d pop=%d com=%d"
              % (sim.var("_disasters"),
                 sim.var("_population"),
                 sim.var("_food_stock")))
        sim.run(2.0)
        quick(sim, KB["fire"])
        sim.run(2.0)
    check("3 desastres depõem o governante",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 3
          and sim.var("_disasters") >= 3,
          "estado=%d desastres=%d"
          % (sim.var("_game_state"),
             sim.var("_disasters")))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("derrota volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: joystick (Q desce, I sobe, 1 direita,
    # fogo confirma), pagando o primeiro invasor
    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(3.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    quick(sim, JOY["down"])           # Q: cursor desce
    c1 = sim.var("_cursor")
    quick(sim, JOY["up"])             # I: cursor sobe
    check("joystick move o cursor (Q/I)",
          c1 == 1 and sim.var("_cursor") == 0,
          "cursor %d -> %d" % (c1, sim.var("_cursor")))
    for _ in range(3):
        quick(sim, JOY["right"])      # +300 tropas
    for _ in range(5):
        quick(sim, JOY["down"])
    quick(sim, JOY["fire"])           # FIM DO ANO
    sim.run(2.5)
    check("joystick confirma o ano e vem ataque",
          sim.var("_phase") == 1
          and sim.var("_enemy_strength") > 0,
          "fase=%d inimigo=%d naval=%d"
          % (sim.var("_phase"),
             sim.var("_enemy_strength"),
             sim.var("_enemy_sea")))
    tes0 = sim.var("_treasury")
    pay = sim.var("_pay_cost")
    quick(sim, JOY["down"])           # escolhe PAGAR
    quick(sim, JOY["fire"])
    sim.run(1.0)
    check("pagar o invasor evita a batalha",
          sim.var("_last_paid") == 1
          and sim.var("_treasury") == tes0 - pay
          and sim.var("_battles_done") == 0,
          "tes %d -> %d preco=%d"
          % (tes0, sim.var("_treasury"), pay))
    guard = 0
    while sim.var("_phase") in (1, 2) and guard < 40:
        guard += 1
        if sim.var("_phase") == 1:
            quick(sim, JOY["fire"])   # LUTAR os demais
        sim.run(2.5)
    check("joystick luta e fecha o ano",
          sim.var("_phase") == 3
          and sim.var("_battles_done") >= 1,
          "batalhas=%d vit=%d der=%d"
          % (sim.var("_battles_done"),
             sim.var("_victories"),
             sim.var("_defeats")))
    sim.run(2.0)
    quick(sim, JOY["fire"])           # continua
    sim.run(2.0)
    check("reforcos chegam no ano 2",
          sim.var("_year_no") == 2
          and sim.var("_phase") == 0
          and sim.var("_troops") >= 1300,
          "ano=%d tropas=%d" % (sim.var("_year_no"),
                                sim.var("_troops")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
