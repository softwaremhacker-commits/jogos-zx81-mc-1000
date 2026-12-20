#!/usr/bin/env python3
"""Smoke test do DALLAS num emulador Z80.

Troca declarada da sequencia 48: The Lords of
Midnight nao tem edicao ZX81 confirmada; entra
Dallas (CCS, 1982). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta $80 simulados, IRQ
368 Hz, matriz digitada de verdade, mesmo
roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, A gira o nivel 1-2-3-1, ajuda, inicio
pelo teclado (caixa 50, mes 1), cursor O/P/I/A,
financiamento F, piloto (so observa variaveis e
aperta teclas, sem pokes) sondando lotes,
escolhendo os mais ricos sondados e levando
ao oleoduto, fechando meses ate a meta
200/80 (vitoria), em maquina fresca poco seco
e prazo de 48 meses estourado (fim de jogo),
volta ao titulo e joystick em maquina fresca
(Q = baixo do joystick 1; fogo faz o passo,
na cidade fecha o mes)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dallas"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dallas-sg6-screen.ppm" if SG6 else
    "/tmp/dallas-mono-screen.ppm" if MONO else
    "/tmp/dallas-screen.ppm")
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
             "_cursor_x", "_cursor_y", "_cash",
             "_debt", "_month_no", "_price",
             "_assets", "_owned", "_surveyed",
             "_strikes", "_dry_wells", "_fields",
             "_pipelines", "_loans", "_hazards",
             "_skill_mode", "_end_reason",
             "_rounds_done", "_actions",
             "_months_done", "_plot_state",
             "_plot_rich", "_freeze_timer",
             "_freeze_kind",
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


def cursor(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def tap(sim, ch, sec=0.25):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.4)


def goto(sim, tx, ty, keys=("O", "P", "I", "A")):
    guard = 0
    while cursor(sim) != (tx, ty) and guard < 60:
        cx, cy = cursor(sim)
        if cx < tx:
            tap(sim, keys[1])
        elif cx > tx:
            tap(sim, keys[0])
        elif cy < ty:
            tap(sim, keys[3])
        else:
            tap(sim, keys[2])
        guard += 1
    return cursor(sim) == (tx, ty)


def plot(sim, x, y):
    return sim.byte("_plot_state", y * 20 + x)


def rich(sim, x, y):
    return sim.byte("_plot_rich", y * 20 + x)


SURVEY_SPOTS = [(12, 4), (14, 6), (16, 8), (18, 10),
                (12, 12), (15, 14), (18, 4), (10, 6),
                (13, 9), (17, 13), (11, 3), (19, 7),
                (9, 11), (14, 2), (19, 14), (8, 5)]


def main():
    sim = Sim()
    sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X"
          % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo", sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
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
    check("caixa e mes iniciais",
          sim.var("_cash") == 50 and sim.var("_month_no") == 1
          and sim.var("_assets") == 50,
          "caixa=%d mes=%d ativo=%d"
          % (sim.var("_cash"), sim.var("_month_no"),
             sim.var("_assets")))
    x0, y0 = cursor(sim)
    tap(sim, "O")
    left = cursor(sim) == (x0 - 1, y0)
    tap(sim, "P")
    right = cursor(sim) == (x0, y0)
    tap(sim, "I")
    up = cursor(sim) == (x0, y0 - 1)
    tap(sim, "A")
    down = cursor(sim) == (x0, y0)
    check("cursor O/P/I/A", left and right and up and down,
          str(cursor(sim)))
    tap(sim, "F")
    check("financiamento F",
          sim.var("_cash") == 70 and sim.var("_debt") == 24
          and sim.var("_loans") == 1,
          "caixa=%d divida=%d"
          % (sim.var("_cash"), sim.var("_debt")))

    surveyed = []
    for (x, y) in SURVEY_SPOTS:
        goto(sim, x, y)
        tap(sim, "S")
        if plot(sim, x, y) == 1:
            surveyed.append((rich(sim, x, y), x, y))
    check("sismica sonda lotes",
          sim.var("_surveyed") == len(SURVEY_SPOTS)
          and len(surveyed) == len(SURVEY_SPOTS),
          "sondados=%d" % sim.var("_surveyed"))
    surveyed.sort(reverse=True)
    targets = [(x, y) for (r, x, y) in surveyed if r >= 6][:5]
    check("lotes ricos sondados", len(targets) >= 4,
          "alvos=%s riquezas=%s"
          % (targets, [r for (r, x, y) in surveyed[:5]]))

    goto(sim, targets[0][0], targets[0][1])
    before = plot(sim, targets[0][0], targets[0][1])
    tap(sim, "L")
    check("ordem errada recusada",
          plot(sim, targets[0][0], targets[0][1]) == before)

    preview_saved = False
    guard = 0
    while sim.var("_game_state") == 2 and guard < 400:
        guard += 1
        pending = None
        for (x, y) in targets:
            if plot(sim, x, y) != 6:
                pending = (x, y)
                break
        if pending is None:
            tap(sim, "N")
        else:
            goto(sim, pending[0], pending[1])
            act0 = sim.var("_actions")
            tap(sim, "M")
            if sim.var("_actions") == act0:
                if sim.var("_fields") > 0:
                    tap(sim, "N")
                else:
                    tap(sim, "F")
            elif plot(sim, pending[0], pending[1]) == 7:
                targets.remove(pending)
        if sim.var("_pipelines") >= 1 and not preview_saved:
            save_images(sim, PPM, PREVIEW)
            preview_saved = True
        if sim.var("_month_no") > 48:
            break
    sim.run(4.0)
    check("preview de jogo salvo", preview_saved)
    check("petroleo achado e produzindo",
          sim.var("_strikes") >= 3 and sim.var("_fields") >= 3,
          "achados=%d campos=%d dutos=%d"
          % (sim.var("_strikes"), sim.var("_fields"),
             sim.var("_pipelines")))
    check("meta 200/80 e vitoria",
          sim.var("_assets") >= 200 and sim.var("_cash") >= 80
          and sim.var("_end_reason") == 1
          and sim.var("_game_state") == 5
          and sim.var("_rounds_done") == 1,
          "ativo=%d caixa=%d mes=%d estado=%d"
          % (sim.var("_assets"), sim.var("_cash"),
             sim.var("_month_no"), sim.var("_game_state")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)

    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    dry_spot = None
    for (x, y) in SURVEY_SPOTS:
        goto(sim, x, y)
        tap(sim, "S")
        if rich(sim, x, y) < 4:
            dry_spot = (x, y)
            break
    check("lote pobre sondado", dry_spot is not None,
          str(dry_spot))
    if dry_spot:
        goto(sim, dry_spot[0], dry_spot[1])
        tap(sim, "B")
        tap(sim, "R")
        tap(sim, "D")
    check("poco seco",
          sim.var("_dry_wells") == 1
          and plot(sim, dry_spot[0], dry_spot[1]) == 7,
          "secos=%d" % sim.var("_dry_wells"))
    guard = 0
    while sim.var("_game_state") == 2 and guard < 60:
        tap(sim, "N")
        guard += 1
    sim.run(4.0)
    check("prazo de 48 meses encerra",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 3,
          "mes=%d motivo=%d"
          % (sim.var("_month_no"), sim.var("_end_reason")))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("derrota volta ao titulo",
          sim.var("_game_state") == 0)

    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(3.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    x0, y0 = cursor(sim)
    tap(sim, "Q")
    down = cursor(sim) == (x0, y0 + 1)
    tap(sim, "I")
    up = cursor(sim) == (x0, y0)
    tap(sim, "Y")
    left = cursor(sim) == (x0 - 1, y0)
    tap(sim, "1")
    right = cursor(sim) == (x0, y0)
    check("joystick direcoes com Q descendo",
          down and up and left and right, str(cursor(sim)))
    goto(sim, 12, 8, keys=("Y", "1", "I", "Q"))
    tap(sim, "9")
    surveyed_ok = plot(sim, 12, 8) == 1
    tap(sim, "9")
    bought_ok = plot(sim, 12, 8) == 2
    check("fogo faz o passo (sonda e compra)",
          surveyed_ok and bought_ok,
          "estado=%d" % plot(sim, 12, 8))
    goto(sim, 17, 2, keys=("Y", "1", "I", "Q"))
    month0 = sim.var("_month_no")
    tap(sim, "9")
    check("fogo na cidade fecha o mes",
          sim.var("_month_no") == month0 + 1,
          "mes=%d" % sim.var("_month_no"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
