#!/usr/bin/env python3
"""Smoke BARON (substituto de Crusader Kings III, sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes: cursor nas 4 direcoes, comprar terra, contratar mercenarios, alimentar, pilhar uma vez por ano, colheita e os 10 anos ate o fim, teclado e joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "baron"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/baron-sg6-screen.ppm" if SG6 else
    "/tmp/baron-mono-screen.ppm" if MONO else
    "/tmp/baron-screen.ppm")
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
             "_skill_mode", "_year_no", "_menu_no",
             "_qty_no", "_land_no", "_peasants_no",
             "_cash_no", "_merc_no", "_fed_no",
             "_rivals_no", "_pillages_no",
             "_harvests_no", "_buys_no", "_hires_no",
             "_feeds_no", "_end_reason", "_msg_id",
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


def tap(sim, ch, sec=0.5):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.85)


def hold(sim, chars, sec=0.1):
    for line in sim.pressed:
        sim.pressed[line] = 0
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for line in sim.pressed:
        sim.pressed[line] = 0


def capture(sim, ppm, png):
    f = sim.var("_frame_no")
    for _ in range(20000):
        if sim.var("_frame_no") != f:
            break
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
    save_images(sim, ppm, png)


KB = {"up": "K", "down": "S", "left": "O", "right": "P",
      "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y", "right": "1",
       "fire": "9"}


def idle(sim):
    """Espera o desenho da tela terminar (frame avancar)."""
    f = sim.var("_frame_no")
    for _ in range(200):
        sim.run(0.1)
        if sim.var("_frame_no") >= f + 3:
            return


def quick_tap(sim, ch):
    idle(sim)
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.4)
    sim.pressed[line] &= ~mask
    sim.run(0.4)


def goto_menu(sim, keys, target):
    for _ in range(8):
        if sim.var("_menu_no") == target:
            return True
        cur = sim.var("_menu_no")
        step = "down" if (target - cur) % 5 <= 2 else "up"
        quick_tap(sim, keys[step])
    return sim.var("_menu_no") == target


def set_qty(sim, keys, target):
    for _ in range(8):
        if sim.var("_qty_no") == target:
            return True
        step = "right" if sim.var("_qty_no") < target else "left"
        quick_tap(sim, keys[step])
    return sim.var("_qty_no") == target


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
    check("dificuldade padrao 1", sim.var("_skill_mode") == 1)
    tap(sim, "A"); s2 = sim.var("_skill_mode")
    tap(sim, "A"); s3 = sim.var("_skill_mode")
    tap(sim, "A")
    check("A gira dificuldade 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M")
    check("volta ao titulo", sim.var("_game_state") == 0)
    quick_tap(sim, "M"); sim.run(1.2)
    check("inicio teclado: ano 1, feudos iguais",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_year_no") == 1
          and sim.var("_land_no") == 100
          and sim.var("_peasants_no") == 100
          and sim.var("_cash_no") == 500
          and sim.var("_merc_no") == 0
          and sim.var("_rivals_no") == 3
          and sim.var("_menu_no") == 0
          and sim.var("_qty_no") == 10,
          "terra=%d caixa=%d" % (sim.var("_land_no"),
                                 sim.var("_cash_no")))
    quick_tap(sim, KB["down"])
    check("S desce o cursor", sim.var("_menu_no") == 1)
    quick_tap(sim, KB["up"])
    check("K sobe o cursor", sim.var("_menu_no") == 0)
    quick_tap(sim, KB["right"])
    check("P aumenta a quantidade", sim.var("_qty_no") == 20)
    quick_tap(sim, KB["left"])
    check("O diminui a quantidade", sim.var("_qty_no") == 10)
    set_qty(sim, KB, 20)
    quick_tap(sim, "M"); sim.run(0.3)
    check("M compra 20 de terra por 100",
          sim.var("_buys_no") == 1
          and sim.var("_land_no") == 120
          and sim.var("_cash_no") == 400,
          "terra=%d caixa=%d" % (sim.var("_land_no"),
                                 sim.var("_cash_no")))
    goto_menu(sim, KB, 1)
    quick_tap(sim, "M"); sim.run(0.3)
    check("contrata 4 mercenarios por 80",
          sim.var("_hires_no") == 1
          and sim.var("_merc_no") == 4
          and sim.var("_cash_no") == 320,
          "merc=%d caixa=%d" % (sim.var("_merc_no"),
                                sim.var("_cash_no")))
    goto_menu(sim, KB, 2)
    for _ in range(5):
        quick_tap(sim, "M")
    sim.run(0.3)
    check("alimenta 100 camponeses por 200",
          sim.var("_feeds_no") == 5
          and sim.var("_fed_no") == 100
          and sim.var("_cash_no") == 120,
          "comida=%d caixa=%d" % (sim.var("_fed_no"),
                                  sim.var("_cash_no")))
    idle(sim)
    capture(sim, PPM, PREVIEW)
    goto_menu(sim, KB, 3)
    quick_tap(sim, "M"); sim.run(1.2)
    check("pilha um vizinho",
          sim.var("_pillages_no") == 1
          and sim.var("_msg_id") in (5, 6),
          "msg=%d terra=%d merc=%d viz=%d"
          % (sim.var("_msg_id"), sim.var("_land_no"),
             sim.var("_merc_no"), sim.var("_rivals_no")))
    quick_tap(sim, "M"); sim.run(0.3)
    check("segunda pilhagem no ano e recusada",
          sim.var("_pillages_no") == 1
          and sim.var("_msg_id") == 9)
    goto_menu(sim, KB, 4)
    quick_tap(sim, "M"); sim.run(1.2)
    check("encerra o ano: colheita e ano 2",
          sim.var("_harvests_no") == 1
          and sim.var("_year_no") == 2
          and sim.var("_fed_no") == 0
          and sim.var("_peasants_no") >= 100,
          "ano=%d camp=%d caixa=%d"
          % (sim.var("_year_no"), sim.var("_peasants_no"),
             sim.var("_cash_no")))
    # joga os anos restantes alimentando e colhendo
    for _ in range(12):
        idle(sim)
        if sim.var("_game_state") != 2:
            break
        if sim.var("_harvests_no") >= 10:
            break
        goto_menu(sim, KB, 2)
        set_qty(sim, KB, 50)
        for _ in range(6):
            if sim.var("_fed_no") >= sim.var("_peasants_no"):
                break
            if sim.var("_cash_no") < 100:
                break
            quick_tap(sim, "M")
        goto_menu(sim, KB, 4)
        quick_tap(sim, "M"); sim.run(0.4)
    idle(sim)
    check("fim apos 10 anos com riqueza final",
          sim.var("_game_state") == 3
          and sim.var("_end_reason") == 2
          and sim.var("_year_no") == 10
          and sim.var("_harvests_no") == 10
          and sim.var("_score") > 0,
          "estado=%d motivo=%d ano=%d riqueza=%d"
          % (sim.var("_game_state"), sim.var("_end_reason"),
             sim.var("_year_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    idle(sim)
    if sim.var("_game_state") == 3:
        quick_tap(sim, "M")
    idle(sim)
    check("M volta ao titulo", sim.var("_game_state") == 0)
    # joystick: fogo comeca/confirma, I/Q/Y/1 movem
    sim = Sim(); sim.run(3.0); quick_tap(sim, "9")
    sim.run(0.5)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_land_no") == 100
          and sim.var("_cash_no") == 500)
    quick_tap(sim, JOY["down"])
    check("joystick desce o cursor (Q=baixo)",
          sim.var("_menu_no") == 1)
    quick_tap(sim, JOY["up"])
    check("joystick sobe o cursor (I)",
          sim.var("_menu_no") == 0)
    quick_tap(sim, JOY["right"])
    check("joystick direita (1) aumenta qtd",
          sim.var("_qty_no") == 20)
    quick_tap(sim, JOY["left"])
    check("joystick esquerda (Y) diminui qtd",
          sim.var("_qty_no") == 10)
    quick_tap(sim, "9"); sim.run(0.3)
    check("fogo compra 10 de terra por 50",
          sim.var("_buys_no") == 1
          and sim.var("_land_no") == 110
          and sim.var("_cash_no") == 450,
          "terra=%d caixa=%d" % (sim.var("_land_no"),
                                 sim.var("_cash_no")))
    goto_menu(sim, JOY, 4)
    quick_tap(sim, "9"); sim.run(0.5)
    check("joystick encerra o ano: colheita",
          sim.var("_harvests_no") == 1
          and sim.var("_year_no") == 2,
          "ano=%d camp=%d caixa=%d"
          % (sim.var("_year_no"), sim.var("_peasants_no"),
             sim.var("_cash_no")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
