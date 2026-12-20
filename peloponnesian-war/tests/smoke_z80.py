#!/usr/bin/env python3
"""Smoke PELOPONNESIAN WAR (substituto de Stellar Blade, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel no titulo, ajuda, cursor O/P/A/Z, treina em Atenas, diplomacia em cidades neutras, batalha final em Esparta com vitoria, e repete pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "peloponnesian-war"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/peloponnesian-war-sg6-screen.ppm" if SG6 else
    "/tmp/peloponnesian-war-mono-screen.ppm" if MONO else
    "/tmp/peloponnesian-war-screen.ppm")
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
             "_timer_no", "_cross_no", "_safe_up",
             "_cursor_state", "_year_no", "_allies_no",
             "_athens_power", "_sparta_power",
             "_army_no", "_ships_no", "_envoys_no",
             "_treasury",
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


def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] &= ~m1
    sim.pressed[l2] &= ~m2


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


# vizinhos esquerda/direita/cima/baixo, iguais aos do C
NB = [(4, 9, 3, 5), (6, 10, 5, -1), (6, 4, 3, 5),
      (13, 8, 11, 4), (2, 0, 3, 5), (6, 10, 2, 1),
      (7, 5, 13, 1), (-1, 13, 12, 6), (3, -1, 11, 9),
      (0, -1, 8, 10), (1, -1, 9, -1), (12, 8, -1, 3),
      (-1, 13, -1, 7), (7, 3, 12, 6)]
# 0 Atenas 1 Esparta 4 Megara 5 Argos 11 Macedonia


def goto(sim, target, keys):
    """BFS no grafo de cidades; keys = (esq,dir,cima,baixo)."""
    for _ in range(30):
        cur = sim.var("_cursor_state")
        if cur == target:
            return True
        # BFS
        prev = {cur: None}
        queue = [cur]
        while queue:
            node = queue.pop(0)
            if node == target:
                break
            for d in range(4):
                nb = NB[node][d]
                if nb >= 0 and nb not in prev:
                    prev[nb] = (node, d)
                    queue.append(nb)
        if target not in prev:
            return False
        node, path = target, []
        while prev[node] is not None:
            node, d = prev[node][0], prev[node][1]
            path.append(d)
            if node == cur:
                break
        tap(sim, keys[path[-1]])
        sim.run(0.4)
    return sim.var("_cursor_state") == target


def campaign(sim, keys, fire):
    """Treina, garante Argos/Megara/Macedonia e
    ataca Esparta. Sem pokes."""
    tap(sim, fire)              # treinar em Atenas
    sim.run(0.6)
    ok = goto(sim, 5, keys)     # Argos (neutra)
    tap(sim, fire); sim.run(0.6)
    ok = ok and goto(sim, 4, keys)   # Megara
    tap(sim, fire); sim.run(0.6)
    ok = ok and goto(sim, 11, keys)  # Macedonia
    tap(sim, fire); sim.run(0.6)
    return ok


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
    tap(sim, "A"); sim.run(0.6); s3 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6); s1 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6)
    check("A gira nivel 2-3-1-2",
          s3 == 3 and s1 == 1 and sim.var("_skill_mode") == 2,
          "%d %d %d" % (s3, s1, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_year_no") == 431
          and sim.var("_cursor_state") == 0
          and sim.var("_allies_no") == 2
          and sim.var("_athens_power") > 0
          and sim.var("_sparta_power") > sim.var("_athens_power"),
          "ano=%d at=%d es=%d tes=%d"
          % (sim.var("_year_no"), sim.var("_athens_power"),
             sim.var("_sparta_power"), sim.var("_treasury")))
    # cursor nos dois eixos: O->Megara P->Atenas A->Tebas Z->Megara
    tap(sim, "O"); c_left = sim.var("_cursor_state")
    tap(sim, "P"); c_right = sim.var("_cursor_state")
    tap(sim, "A"); c_up = sim.var("_cursor_state")
    tap(sim, "Z"); c_down = sim.var("_cursor_state")
    check("cursor O/P/A/Z",
          c_left == 4 and c_right == 0
          and c_up == 3 and c_down == 4,
          "%d %d %d %d" % (c_left, c_right, c_up, c_down))
    goto(sim, 0, ("O", "P", "A", "Z"))
    ok_camp = campaign(sim, ("O", "P", "A", "Z"), "M")
    check("treino e diplomacia pelo teclado",
          ok_camp and sim.var("_hits_no") >= 3
          and sim.var("_allies_no") >= 5
          and sim.var("_safe_up") == 1
          and sim.var("_year_no") < 431,
          "ano=%d aliados=%d at=%d es=%d acoes=%d"
          % (sim.var("_year_no"), sim.var("_allies_no"),
             sim.var("_athens_power"),
             sim.var("_sparta_power"), sim.var("_shots_no")))
    sim.run(2.37)
    _f = sim.var("_frame_no")
    while sim.var("_frame_no") == _f:
        sim.run(0.01)
    sim.run(0.05)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_goto = goto(sim, 1, ("O", "P", "A", "Z"))  # Esparta
    tap(sim, "M"); sim.run(1.0)
    in_battle = sim.var("_game_state") in (3, 5)
    ok_end = wait_state(sim, 5, max_sec=60)
    check("batalha final e vitoria sem pokes",
          ok_goto and in_battle and ok_end
          and sim.var("_end_reason") == 1
          and sim.var("_score") >= 500,
          "ano=%d aliados=%d pts=%d fim=%d"
          % (sim.var("_year_no"), sim.var("_allies_no"),
             sim.var("_score"), sim.var("_end_reason")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca/age, Y/1/I/Q movem (Q=baixo)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_year_no") == 431)
    tap(sim, "Y"); c_left = sim.var("_cursor_state")
    tap(sim, "1"); c_right = sim.var("_cursor_state")
    tap(sim, "I"); c_up = sim.var("_cursor_state")
    tap(sim, "Q"); c_down = sim.var("_cursor_state")
    check("joystick Y/1/I/Q (Q=baixo)",
          c_left == 4 and c_right == 0
          and c_up == 3 and c_down == 4,
          "%d %d %d %d" % (c_left, c_right, c_up, c_down))
    goto(sim, 0, ("Y", "1", "I", "Q"))
    ok_camp = campaign(sim, ("Y", "1", "I", "Q"), "9")
    ok_goto = goto(sim, 1, ("Y", "1", "I", "Q"))
    tap(sim, "9"); sim.run(1.0)
    ok_end = wait_state(sim, 5, max_sec=60)
    check("campanha e vitoria pelo joystick",
          ok_camp and ok_goto and ok_end
          and sim.var("_end_reason") == 1
          and sim.var("_hits_no") >= 3,
          "ano=%d aliados=%d pts=%d"
          % (sim.var("_year_no"), sim.var("_allies_no"),
             sim.var("_score")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
