#!/usr/bin/env python3
"""Smoke TRADER JACK (troca declarada: Starfield sem edicao ZX81; Sniper duplicata da seq. 69). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: compra, zarpa, desvia, vende e navega ate o fim pelo teclado; compra e zarpa pelo joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "trader-jack"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/trader-jack-sg6-screen.ppm" if SG6 else
    "/tmp/trader-jack-mono-screen.ppm" if MONO else
    "/tmp/trader-jack-screen.ppm")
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
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_end_reason",
             "_control_joystick_mode",
             "_mode_no", "_fortune", "_provisions",
             "_hull", "_island_no", "_dest_no",
             "_cargo_total", "_cursor_no",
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
    hold(sim, ch, 0.45)
    sim.run(0.85)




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


def wait_var(sim, name, want, max_sec=30):
    t = 0.0
    while sim.var(name) < want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var(name) >= want



def wait_mode(sim, want, max_sec=70):
    t = 0.0
    while sim.var("_mode_no") != want and \
            sim.var("_game_state") != 5 and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var("_mode_no") == want


def tap_until_var(sim, ch, name, want, attempts=8):
    for _ in range(attempts):
        if sim.var(name) == want:
            return True
        tap(sim, ch)
        sim.run(0.5)
    return sim.var(name) == want


def tap_until_mode(sim, ch, want, attempts=8):
    return tap_until_var(sim, ch, "_mode_no", want, attempts)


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
    tap(sim, "A"); sim.run(0.4); s3 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.4); s1 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.4)
    check("A gira risco 2-3-1-2",
          s3 == 3 and s1 == 1 and sim.var("_skill_mode") == 2,
          "%d %d %d" % (s3, s1, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(1.2)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.8)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_mode_no") == 0
          and sim.var("_fortune") == 400
          and sim.var("_provisions") == 30
          and sim.var("_hull") == 100
          and sim.var("_island_no") == 0,
          "fortuna=%d prov=%d casco=%d"
          % (sim.var("_fortune"), sim.var("_provisions"),
             sim.var("_hull")))
    tap(sim, "M"); sim.run(0.6)
    check("menu comprar", sim.var("_mode_no") == 1)
    for _n in range(1, 6):
        tap_until_var(sim, "M", "_shots_no", _n)
    sim.run(0.6)
    check("compra 5 copra no Taiti",
          sim.var("_shots_no") == 5
          and sim.var("_cargo_total") == 5
          and sim.var("_fortune") < 400,
          "compras=%d carga=%d fortuna=%d"
          % (sim.var("_shots_no"), sim.var("_cargo_total"),
             sim.var("_fortune")))
    tap_until_mode(sim, "T", 0)
    tap_until_var(sim, "Z", "_cursor_no", 3)
    sim.run(0.4)
    check("cursor em ZARPAR",
          sim.var("_mode_no") == 0
          and sim.var("_cursor_no") == 3)
    tap_until_mode(sim, "M", 4)
    check("destino Samoa",
          sim.var("_mode_no") == 4
          and sim.var("_cursor_no") == 1)
    tap_until_mode(sim, "M", 5)
    check("zarpou", sim.var("_mode_no") == 5,
          "modo=%d" % sim.var("_mode_no"))
    y0 = sim.var("_player_y")
    hold(sim, "A", 0.6); sim.run(0.3)
    y_up = sim.var("_player_y")
    hold(sim, "Z", 0.6); sim.run(0.3)
    y_down = sim.var("_player_y")
    check("teclado sobe (A) e desce (Z)",
          y_up < y0 and y_down > y_up,
          "%d -> %d -> %d" % (y0, y_up, y_down))
    hold(sim, "M", 1.0)
    sim.run(0.2)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores da travessia",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_arr = wait_mode(sim, 6, 70)
    check("chegou a Samoa",
          ok_arr and sim.var("_island_no") == 1
          and sim.var("_round_no") == 2
          and sim.var("_provisions") < 30,
          "ilha=%d viagem=%d prov=%d casco=%d"
          % (sim.var("_island_no"), sim.var("_round_no"),
             sim.var("_provisions"), sim.var("_hull")))
    tap_until_mode(sim, "M", 0)
    tap_until_var(sim, "Z", "_cursor_no", 1)
    tap_until_mode(sim, "M", 2)
    check("menu vender", sim.var("_mode_no") == 2)
    for _n in range(1, 6):
        tap_until_var(sim, "M", "_hits_no", _n)
    sim.run(0.6)
    check("vende com lucro",
          sim.var("_hits_no") == 5
          and sim.var("_cargo_total") == 0
          and sim.var("_fortune") > 400,
          "vendas=%d carga=%d fortuna=%d"
          % (sim.var("_hits_no"), sim.var("_cargo_total"),
             sim.var("_fortune")))
    tap_until_mode(sim, "T", 0)
    # navega de ilha em ilha ate o fim, sem pokes
    for _voy in range(25):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_mode_no") == 6:
            tap_until_mode(sim, "M", 0)
        tap_until_var(sim, "Z", "_cursor_no", 3)
        tap_until_mode(sim, "M", 4)
        tap_until_mode(sim, "M", 5)
        wait_mode(sim, 6, 70)
    check("fim de jogo sem pokes",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") != 0
          and sim.var("_hits_no") >= 5,
          "motivo=%d viagem=%d fortuna=%d casco=%d"
          % (sim.var("_end_reason"), sim.var("_round_no"),
             sim.var("_fortune"), sim.var("_hull")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, Q/I cursor, fogo compra/zarpa
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.8)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_mode_no") == 0
          and sim.var("_fortune") == 400)
    tap(sim, "Q"); sim.run(0.4)
    c_down = sim.var("_cursor_no")
    tap(sim, "I"); sim.run(0.4)
    check("joystick cursor desce (Q) e sobe (I)",
          c_down == 1 and sim.var("_cursor_no") == 0,
          "%d -> %d" % (c_down, sim.var("_cursor_no")))
    tap_until_mode(sim, "9", 1)
    for _n in range(1, 4):
        tap_until_var(sim, "9", "_shots_no", _n)
    sim.run(0.6)
    check("joystick compra",
          sim.var("_mode_no") == 1
          and sim.var("_shots_no") == 3
          and sim.var("_cargo_total") == 3,
          "compras=%d carga=%d fortuna=%d"
          % (sim.var("_shots_no"), sim.var("_cargo_total"),
             sim.var("_fortune")))
    tap_until_mode(sim, "Y", 0)
    tap_until_var(sim, "Q", "_cursor_no", 3)
    tap_until_mode(sim, "9", 4)
    tap_until_mode(sim, "9", 5)
    check("joystick zarpou", sim.var("_mode_no") == 5)
    y0 = sim.var("_player_y")
    hold(sim, "I", 0.6); sim.run(0.3)
    y_up = sim.var("_player_y")
    hold(sim, "Q", 0.6); sim.run(0.3)
    y_down = sim.var("_player_y")
    check("joystick sobe (I) e desce (Q=baixo)",
          y_up < y0 and y_down > y_up,
          "%d -> %d -> %d" % (y0, y_up, y_down))
    hold(sim, "9", 1.0); sim.run(0.3)
    check("fogo acelera a travessia",
          sim.var("_target_x") > 10,
          "progresso=%d%%" % sim.var("_target_x"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    if sim.var("_mode_no") == 5:
        tap(sim, "T"); sim.run(1.0)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
