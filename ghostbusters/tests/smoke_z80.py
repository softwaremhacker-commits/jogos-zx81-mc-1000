#!/usr/bin/env python3
"""Smoke test do GHOSTBUSTERS num emulador Z80.

Edicao ZX81 confirmada (YRS, 2019, 1K hires, so a
captura do fantasma). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta $80 simulados, IRQ
368 Hz, matriz digitada de verdade, mesmo roteiro
nas tres versoes (CG6, RG6, SG6 pelo datasheet;
EMU1000 nao renderiza SG6). Roteiro: titulo, A gira
o nivel 1-2-3-1, ajuda, inicio pelo teclado, P/O
fecham o cerco e A/L abrem, fogo liga os feixes,
armadilha longe demais deixa escapar, piloto (so
observa variaveis e aperta teclas, sem pokes) fecha
o cerco e captura 5 fantasmas (vitoria), em maquina
fresca cruza os feixes ate perder as 3 vidas (fim
de jogo), volta ao titulo e joystick em maquina
fresca (Q = baixo do joystick 1; direita fecha,
esquerda abre, cima/baixo deslocam o par, fogo
liga os feixes e arma a armadilha)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ghostbusters"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ghostbusters-sg6-screen.ppm" if SG6 else
    "/tmp/ghostbusters-mono-screen.ppm" if MONO else
    "/tmp/ghostbusters-screen.ppm")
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
             "_lives", "_level_no", "_captures",
             "_escapes", "_crossed", "_left_x",
             "_right_x", "_ghost_x", "_ghost_y",
             "_phase", "_beams_on", "_points_remain",
             "_shots", "_skill_mode", "_end_reason",
             "_rounds_done", "_freeze_timer",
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


def tap(sim, ch, sec=0.25):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.4)


def gap(sim):
    return sim.var("_right_x") - sim.var("_left_x")


def hold(sim, ch, sec=0.3):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(0.15)



def preview_ready(sim):
    gx = sim.var("_ghost_x") + 4
    gy = sim.var("_ghost_y") + 5
    bx = sim.var("_left_x") + 4
    if SG6:
        return (sim.pixel(gx // 2, gy // 4) == 0
                and sim.pixel(bx // 2, 152 // 4) == 1)
    if MONO:
        return (sim.pixel(gx * 2, gy) == 0
                and sim.pixel(bx * 2, 152) == 0)
    return (sim.pixel(gx, gy) == 0
            and sim.pixel(bx, 152) == 1)


def capture_one(sim, fire_key, close_keys, preview=False):
    """Piloto: liga os feixes, fecha o cerco aos poucos
    e arma a armadilha; se o fantasma escapar do feixe
    em movimento, tenta de novo (sem pokes)."""
    target = sim.var("_captures") + 1
    guard = 0
    while sim.var("_captures") < target and guard < 80:
        guard += 1
        if sim.var("_game_state") != 2:
            break
        if sim.var("_phase") == 0:
            tap(sim, fire_key)
            sim.run(0.5)
            continue
        if gap(sim) > 64:
            for ch in close_keys:
                hold(sim, ch, 0.15)
                if sim.var("_phase") == 0:
                    break
            continue
        if preview:
            for _ in range(60):
                if preview_ready(sim):
                    break
                sim.run(0.05)
            save_images(sim, PPM, PREVIEW)
        tap(sim, fire_key)
        sim.run(0.5)
    sim.run(4.0)
    return sim.var("_captures") >= target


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
    check("vidas nivel e pontos iniciais",
          sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_points_remain") > 400
          and sim.var("_phase") == 0,
          "vidas=%d nivel=%d pts=%d"
          % (sim.var("_lives"), sim.var("_level_no"),
             sim.var("_points_remain")))
    lx0, rx0 = sim.var("_left_x"), sim.var("_right_x")
    hold(sim, "P", 0.4)
    p_ok = sim.var("_left_x") > lx0
    hold(sim, "A", 0.4)
    a_ok = sim.var("_left_x") < lx0 + 4
    hold(sim, "O", 0.4)
    o_ok = sim.var("_right_x") < rx0
    hold(sim, "L", 0.4)
    l_ok = sim.var("_right_x") > rx0 - 4
    check("P/O fecham e A/L abrem",
          p_ok and a_ok and o_ok and l_ok,
          "esq=%d dir=%d" % (sim.var("_left_x"),
                             sim.var("_right_x")))
    esc0 = sim.var("_escapes")
    for _ in range(6):
        if sim.var("_phase") == 1:
            break
        tap(sim, "M")
        sim.run(0.5)
    check("fogo liga os feixes",
          sim.var("_phase") == 1
          and sim.var("_beams_on") == 1
          and sim.var("_shots") >= 1,
          "fase=%d tiros=%d fugas=%d"
          % (sim.var("_phase"), sim.var("_shots"),
             sim.var("_escapes")))
    for _ in range(6):
        if sim.var("_phase") == 0:
            break
        tap(sim, "M")
        sim.run(0.5)
    check("longe demais o fantasma escapa",
          sim.var("_escapes") > esc0
          and sim.var("_phase") == 0
          and sim.var("_captures") == 0,
          "fugas=%d fase=%d" % (sim.var("_escapes"),
                                sim.var("_phase")))
    ok = capture_one(sim, "M", ("P", "O"), preview=True)
    check("cerco fechado captura o 1o",
          ok and sim.var("_level_no") == 2
          and sim.var("_lives") == 3
          and sim.var("_score") >= 100,
          "capturas=%d nivel=%d pontos=%d"
          % (sim.var("_captures"), sim.var("_level_no"),
             sim.var("_score")))
    for _ in range(4):
        if sim.var("_game_state") == 2:
            capture_one(sim, "M", ("P", "O"))
    sim.run(3.0)
    check("5 capturas vencem a noite",
          sim.var("_captures") == 5
          and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 1
          and sim.var("_rounds_done") == 1,
          "capturas=%d estado=%d pontos=%d"
          % (sim.var("_captures"), sim.var("_game_state"),
             sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("vitoria volta ao titulo",
          sim.var("_game_state") == 0)

    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    guard = 0
    while sim.var("_game_state") == 2 and guard < 500:
        guard += 1
        if sim.var("_freeze_kind") in (2, 3):
            sim.run(1.0)
            continue
        if sim.var("_phase") == 0:
            tap(sim, "M")
            sim.run(0.4)
            continue
        hold(sim, "P", 0.2)
        hold(sim, "O", 0.2)
    sim.run(4.0)
    check("cruzar os feixes perde as vidas",
          sim.var("_lives") <= 0
          and sim.var("_crossed") >= 1
          and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 2,
          "vidas=%d cruzados=%d estado=%d"
          % (sim.var("_lives"), sim.var("_crossed"),
             sim.var("_game_state")))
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
    g0 = gap(sim)
    hold(sim, "1", 0.4)
    close_ok = gap(sim) < g0
    hold(sim, "Y", 0.4)
    open_ok = gap(sim) > g0 - 4
    lx0 = sim.var("_left_x")
    hold(sim, "I", 0.4)
    shift_l = sim.var("_left_x") < lx0
    hold(sim, "Q", 0.4)
    shift_r = sim.var("_left_x") > lx0 - 4
    check("joystick fecha abre e desloca (Q=baixo)",
          close_ok and open_ok and shift_l and shift_r,
          "vao=%d esq=%d" % (gap(sim), sim.var("_left_x")))
    ok = capture_one(sim, "9", ("1",))
    check("joystick captura o fantasma",
          ok and sim.var("_captures") == 1,
          "capturas=%d pontos=%d"
          % (sim.var("_captures"), sim.var("_score")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
