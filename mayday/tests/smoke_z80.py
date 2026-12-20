#!/usr/bin/env python3
"""Smoke MAYDAY (substituto de Star Wars Zero Company, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: missao inicial/treino no titulo, ajuda, ping com custo e distancia, movimento nas 3 dimensoes, bot teclado resgata, asteroide, R, joystick (Y/1/I/Q=baixo, fogo+I/Q camada, toque no fogo sonda) resgata, sem oxigenio perde vida e recomecos levam ao fim."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mayday"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mayday-sg6-screen.ppm" if SG6 else
    "/tmp/mayday-mono-screen.ppm" if MONO else
    "/tmp/mayday-screen.ppm")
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
             "_player_x", "_player_y", "_deaths",
             "_end_reason", "_players_mode",
             "_control_joystick_mode",
             "_cursor_x", "_cursor_y", "_cursor_z",
             "_ship_x", "_ship_y", "_ship_z",
             "_oxygen_no", "_pings_no", "_dist_no",
             "_rescues_no", "_retries_no", "_moves_no",
             "_ast_n", "_hist_n", "_ast_x", "_ast_y",
             "_ast_z", "_ast_seen",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.3)
    sim.run(0.35)


def wait_state(sim, want, max_sec=90):
    t = 0.0
    while sim.var("_game_state") != want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var("_game_state") == want


def tap_until(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        tap(sim, ch)
        sim.run(0.8)
    return sim.var("_game_state") == want


def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value




def set_keys(sim, chars):
    sim.pressed = {line: 0 for line in range(8)}
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def hold_until(sim, ch, fn, attempts=8):
    for _ in range(attempts):
        if fn():
            return True
        hold(sim, ch, 0.6)
        sim.run(0.4)
    return fn()



def settle_frame(sim):
    f0 = sim.var("_frame_no")
    for _ in range(40000):
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
        if sim.var("_frame_no") != f0:
            return



def cursor(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"),
            sim.var("_cursor_z"))


def ship(sim):
    return (sim.var("_ship_x"), sim.var("_ship_y"),
            sim.var("_ship_z"))


def step(sim, chars, axis, delta):
    """Segura teclas ate a coordenada mudar
    do jeito esperado; solta em seguida."""
    before = cursor(sim)[axis]
    set_keys(sim, chars)
    ok = False
    for _ in range(120):
        sim.run(0.05)
        if (cursor(sim)[axis] - before) * delta >= 1:
            ok = True
            break
    set_keys(sim, [])
    sim.run(0.2)
    return ok


def goto_kb(sim, tx, ty, tz):
    ok = True
    while cursor(sim)[0] < tx:
        ok = step(sim, ["P"], 0, 1) and ok
    while cursor(sim)[0] > tx:
        ok = step(sim, ["O"], 0, -1) and ok
    while cursor(sim)[1] < ty:
        ok = step(sim, ["Q"], 1, 1) and ok
    while cursor(sim)[1] > ty:
        ok = step(sim, ["I"], 1, -1) and ok
    while cursor(sim)[2] < tz:
        ok = step(sim, ["A"], 2, 1) and ok
    while cursor(sim)[2] > tz:
        ok = step(sim, ["Z"], 2, -1) and ok
    return cursor(sim) == (tx, ty, tz)


def goto_joy(sim, tx, ty, tz):
    ok = True
    while cursor(sim)[0] < tx:
        ok = step(sim, ["1"], 0, 1) and ok
    while cursor(sim)[0] > tx:
        ok = step(sim, ["Y"], 0, -1) and ok
    while cursor(sim)[1] < ty:
        ok = step(sim, ["Q"], 1, 1) and ok
    while cursor(sim)[1] > ty:
        ok = step(sim, ["I"], 1, -1) and ok
    while cursor(sim)[2] < tz:
        ok = step(sim, ["9", "I"], 2, 1) and ok
    while cursor(sim)[2] > tz:
        ok = step(sim, ["9", "Q"], 2, -1) and ok
    return cursor(sim) == (tx, ty, tz)


def ping_kb(sim):
    p0 = sim.var("_pings_no")
    for _ in range(4):
        if sim.var("_pings_no") != p0:
            break
        tap(sim, "M")
        sim.run(0.2)
    return sim.var("_pings_no") == p0 + 1


def ping_joy(sim):
    p0 = sim.var("_pings_no")
    for _ in range(4):
        if sim.var("_pings_no") != p0:
            break
        hold(sim, "9", 0.3)
        sim.run(0.45)
    return sim.var("_pings_no") == p0 + 1


def main():
    sim = Sim()
    sim.run(1.2)
    check("boot no titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "modo=%s esperado=%s" % (sim.video_mode,
                                   EXPECT_PORT))
    check("BSS < $4000",
          symbols["__BSS_END_head"] < 0x4000,
          "BSS_END=$%04X" % symbols["__BSS_END_head"])
    save_images(sim, PPM + ".title", PREVIEW_TITLE)
    cols = sim.colors()
    if MONO:
        check("mono preto sobre branco",
              cols[1] > cols[0] and cols[0] > 500,
              "preto=%d branco=%d" % (cols[0], cols[1]))
    elif SG6:
        check("SG6 com blocos coloridos",
              sum(1 for c in cols[:4] if c > 20) >= 2,
              "cores=%s" % cols)
    else:
        check("CG6 colorido",
              sum(1 for c in cols if c > 500) >= 3,
              "cores=%s" % cols)
    tap(sim, "A")
    check("A gira missao inicial",
          sim.var("_skill_mode") == 2,
          "skill=%d" % sim.var("_skill_mode"))
    for _ in range(4):
        tap(sim, "A")
    check("A volta a missao 1",
          sim.var("_skill_mode") == 1)
    tap(sim, "2")
    check("2 liga treino", sim.var("_players_mode") == 2)
    tap(sim, "2")
    check("2 volta normal", sim.var("_players_mode") == 1)
    check("H mostra ajuda", tap_until(sim, "H", 1))
    check("M volta ao titulo", tap_until(sim, "M", 0))
    tap_until(sim, "M", 2)
    check("M comeca teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("sonda no centro, O2 44",
          cursor(sim) == (3, 3, 3)
          and sim.var("_oxygen_no") == 44,
          "cursor=%s O2=%d" % (cursor(sim),
                               sim.var("_oxygen_no")))
    sx, sy, sz = ship(sim)
    check("nave fora do centro, 5 asteroides",
          (sx, sy, sz) != (3, 3, 3)
          and sim.var("_ast_n") == 5,
          "nave=%s ast=%d" % (ship(sim),
                              sim.var("_ast_n")))
    d_expect = abs(3 - sx) + abs(3 - sy) + abs(3 - sz)
    check("ping M custa 3 e mede distancia",
          ping_kb(sim) and sim.var("_oxygen_no") == 41
          and sim.var("_dist_no") == d_expect
          and sim.var("_hist_n") == 1,
          "O2=%d dist=%d esperado=%d"
          % (sim.var("_oxygen_no"), sim.var("_dist_no"),
             d_expect))
    ok = step(sim, ["O"], 0, -1)
    ok = step(sim, ["P"], 0, 1) and ok
    ok = step(sim, ["I"], 1, -1) and ok
    ok = step(sim, ["Q"], 1, 1) and ok
    ok = step(sim, ["A"], 2, 1) and ok
    ok = step(sim, ["Z"], 2, -1) and ok
    check("O/P/I/Q/A/Z movem nas 3 dimensoes",
          ok and cursor(sim) == (3, 3, 3),
          "cursor=%s" % (cursor(sim),))
    save_images(sim, PPM, PREVIEW)
    check("bot teclado chega a nave",
          goto_kb(sim, sx, sy, sz),
          "cursor=%s nave=%s" % (cursor(sim), ship(sim)))
    ping_kb(sim)
    check("ping exato resgata e avanca missao",
          sim.var("_rescues_no") == 1
          and sim.var("_level_no") == 2
          and sim.var("_score") >= 500,
          "resg=%d nivel=%d pts=%d"
          % (sim.var("_rescues_no"), sim.var("_level_no"),
             sim.var("_score")))
    ax = arr(sim, "_ast_x", 0)
    ay = arr(sim, "_ast_y", 0)
    az = arr(sim, "_ast_z", 0)
    goto_kb(sim, ax, ay, az)
    o2_before = sim.var("_oxygen_no")
    ping_kb(sim)
    check("ping em asteroide custa 9 e revela",
          sim.byte("_ast_seen", 0) == 1
          and o2_before - sim.var("_oxygen_no") == 9,
          "O2 %d->%d" % (o2_before,
                         sim.var("_oxygen_no")))
    lives0 = sim.var("_lives")
    for _ in range(5):
        if sim.var("_lives") != lives0:
            break
        tap(sim, "R")
        sim.run(0.3)
    check("R recomeca custando vida",
          sim.var("_lives") == lives0 - 1
          and sim.var("_game_state") == 2,
          "vidas %d->%d" % (lives0, sim.var("_lives")))
    check("T volta ao titulo", tap_until(sim, "T", 0))
    tap_until(sim, "9", 2)
    check("fogo comeca joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    ok = step(sim, ["Y"], 0, -1)
    ok = step(sim, ["1"], 0, 1) and ok
    ok = step(sim, ["I"], 1, -1) and ok
    ok = step(sim, ["Q"], 1, 1) and ok
    check("joystick Y/1/I/Q=baixo move",
          ok and cursor(sim) == (3, 3, 3),
          "cursor=%s" % (cursor(sim),))
    p0 = sim.var("_pings_no")
    ok = step(sim, ["9", "I"], 2, 1)
    ok = step(sim, ["9", "Q"], 2, -1) and ok
    check("fogo+I/Q muda camada sem ping",
          ok and cursor(sim) == (3, 3, 3)
          and sim.var("_pings_no") == p0,
          "cursor=%s pings=%d" % (cursor(sim),
                                  sim.var("_pings_no")))
    check("toque no fogo sonda", ping_joy(sim),
          "pings=%d dist=%d" % (sim.var("_pings_no"),
                                sim.var("_dist_no")))
    sx, sy, sz = ship(sim)
    check("bot joystick chega a nave",
          goto_joy(sim, sx, sy, sz),
          "cursor=%s nave=%s" % (cursor(sim), ship(sim)))
    ping_joy(sim)
    check("resgate pelo joystick",
          sim.var("_rescues_no") == 1
          and sim.var("_level_no") == 2,
          "resg=%d nivel=%d" % (sim.var("_rescues_no"),
                                sim.var("_level_no")))
    tap_until(sim, "T", 0)
    tap_until(sim, "M", 2)
    # esgota o oxigenio sondando longe da nave
    sx, sy, sz = ship(sim)
    cx = 0 if sx > 3 else 6
    goto_kb(sim, cx, 0 if sy > 3 else 6,
            0 if sz > 3 else 6)
    lives0 = sim.var("_lives")
    deaths0 = sim.var("_deaths")
    for _ in range(20):
        if sim.var("_deaths") > deaths0:
            break
        ping_kb(sim)
    check("sem oxigenio perde vida e recomeca",
          sim.var("_deaths") == deaths0 + 1
          and sim.var("_lives") == lives0 - 1
          and sim.var("_game_state") == 2,
          "mortes=%d vidas=%d" % (sim.var("_deaths"),
                                  sim.var("_lives")))
    for _ in range(12):
        if sim.var("_game_state") == 5:
            break
        tap(sim, "R")
        sim.run(0.3)
    check("recomecos levam ao fim de jogo",
          sim.var("_game_state") == 5
          and sim.var("_lives") == 0,
          "estado=%d vidas=%d" % (sim.var("_game_state"),
                                  sim.var("_lives")))
    check("AY reg7 sempre reescrito (sem violacao)",
          sim.direction_violations == 0,
          "violacoes=%d" % sim.direction_violations)
    print("SMOKE %s: %d/%d verificacoes"
          % (BIN, sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
