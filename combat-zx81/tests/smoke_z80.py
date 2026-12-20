#!/usr/bin/env python3
"""Smoke COMBAT (substituto de Assassin's Creed Shadows, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores no titulo, ajuda, move O/P/A/Z, lanca e pilota o missil, missao completa guiada pela tela, e abates pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "combat-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/combat-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/combat-zx81-mono-screen.ppm" if MONO else
    "/tmp/combat-zx81-screen.ppm")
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
             "_control_joystick_mode", "_players_mode",
             "_timer_no", "_cross_no", "_safe_up",
             "_phase_no", "_kills_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player", "_alien_x", "_alien_y",
             "_missile_on", "_missile_x", "_missile_y",
             "_missiles_no", "_msg_id",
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


def wait_var(sim, name, want, max_sec=30):
    t = 0.0
    while sim.var(name) < want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var(name) >= want



def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def qtap(sim, ch):
    hold(sim, ch, 0.18)
    sim.run(0.22)


def manh(sim):
    return (abs(sim.var("_alien_x") - sim.var("_cell_x"))
            + abs(sim.var("_alien_y") - sim.var("_cell_y")))


def play_ai(sim, keys, stop_kills=99, max_iter=900,
            save_at_kill=False):
    """Joga como quem ve a tela, sem pokes: foge
    se o alienigena esta perto, lanca o missil
    e pilota o missil ate o alienigena."""
    left, right, up, down, fire = keys
    saved = False
    last_dir = up
    for _ in range(max_iter):
        if sim.var("_kills_no") >= stop_kills:
            return True
        if save_at_kill and not saved \
                and sim.var("_kills_no") >= 1:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            saved = True
        if sim.var("_game_state") == 5:
            return sim.var("_kills_no") >= stop_kills
        if sim.var("_game_state") != 2:
            if not wait_state(sim, 2, max_sec=20):
                return False
            last_dir = up
            continue
        if sim.var("_missile_on"):
            dx = sim.var("_alien_x") - sim.var("_missile_x")
            dy = sim.var("_alien_y") - sim.var("_missile_y")
            if dx == 0 and dy == 0:
                sim.run(0.25)
                continue
            if abs(dx) >= abs(dy) and dx != 0:
                want = right if dx > 0 else left
            else:
                want = down if dy > 0 else up
            if want == last_dir:
                sim.run(0.25)
            else:
                qtap(sim, want)
                last_dir = want
        elif manh(sim) <= 4:
            # foge para a casa vizinha mais longe
            cx, cy = sim.var("_cell_x"), sim.var("_cell_y")
            best, best_key = -1, None
            for key, nx, ny in ((left, cx - 1, cy),
                                (right, cx + 1, cy),
                                (up, cx, cy - 1),
                                (down, cx, cy + 1)):
                if nx <= 0 or nx >= 15 or ny <= 0 or ny >= 11:
                    continue
                d = (abs(sim.var("_alien_x") - nx)
                     + abs(sim.var("_alien_y") - ny))
                if d > best:
                    best, best_key = d, key
            if best_key:
                qtap(sim, best_key)
            else:
                sim.run(0.3)
        else:
            qtap(sim, fire)
            last_dir = up
    return sim.var("_kills_no") >= stop_kills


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
    tap(sim, "2"); sim.run(0.6); p2 = sim.var("_players_mode")
    tap(sim, "2"); sim.run(0.6)
    check("2 alterna jogadores 1-2-1",
          p2 == 2 and sim.var("_players_mode") == 1,
          "%d %d" % (p2, sim.var("_players_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 1
          and sim.var("_missiles_no") == 12
          and sim.var("_quota_no") == 12
          and sim.var("_enemy_no") == 1
          and sim.var("_cell_x") == 7
          and sim.var("_cell_y") == 5,
          "misseis=%d alien=(%d,%d)"
          % (sim.var("_missiles_no"), sim.var("_alien_x"),
             sim.var("_alien_y")))
    qtap(sim, "O"); cx_l = sim.var("_cell_x")
    qtap(sim, "P"); cx_r = sim.var("_cell_x")
    qtap(sim, "A"); cy_u = sim.var("_cell_y")
    qtap(sim, "Z"); cy_d = sim.var("_cell_y")
    check("teclado O/P/A/Z move a nave",
          cx_l == 6 and cx_r == 7 and cy_u == 4
          and cy_d == 5,
          "x %d->%d y %d->%d" % (cx_l, cx_r, cy_u, cy_d))
    shots0 = sim.var("_shots_no")
    qtap(sim, "M"); sim.run(0.4)
    check("teclado lanca missil (M)",
          sim.var("_missile_on") == 1
          and sim.var("_missiles_no") == 11
          and sim.var("_shots_no") > shots0,
          "misseis=%d" % sim.var("_missiles_no"))
    mx0 = sim.var("_missile_x")
    qtap(sim, "P"); sim.run(0.6)
    check("pilota o missil para a direita (P)",
          sim.var("_missile_x") > mx0
          or sim.var("_kills_no") >= 1,
          "missil x %d->%d" % (mx0, sim.var("_missile_x")))
    ok_end = play_ai(sim, ("O", "P", "A", "Z", "M"),
                     stop_kills=99, save_at_kill=True)
    wait_state(sim, 5, max_sec=60)
    check("missao completa sem pokes (teclado)",
          sim.var("_game_state") == 5
          and sim.var("_kills_no") >= 6
          and sim.var("_score") >= 600
          and sim.var("_hits_no") == sim.var("_kills_no"),
          "abates=%d pts=%d mortes=%d misseis=%d"
          % (sim.var("_kills_no"), sim.var("_score"),
             sim.var("_deaths"), sim.var("_missiles_no")))
    cols = sim.colors()
    check("cores do fim de jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca e lanca, Y/1/I/Q movem
    # e pilotam (Q=baixo da matriz)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_missiles_no") == 12
          and sim.var("_enemy_no") == 1)
    qtap(sim, "Y"); cx_l = sim.var("_cell_x")
    qtap(sim, "1"); cx_r = sim.var("_cell_x")
    qtap(sim, "I"); cy_u = sim.var("_cell_y")
    qtap(sim, "Q"); cy_d = sim.var("_cell_y")
    check("joystick Y/1/I/Q move a nave (Q=baixo)",
          cx_l == 6 and cx_r == 7 and cy_u == 4
          and cy_d == 5,
          "x %d->%d y %d->%d" % (cx_l, cx_r, cy_u, cy_d))
    qtap(sim, "9"); sim.run(0.4)
    check("joystick lanca missil (fogo)",
          sim.var("_missile_on") == 1
          and sim.var("_missiles_no") == 11)
    ok_kill = play_ai(sim, ("Y", "1", "I", "Q", "9"),
                      stop_kills=2)
    check("abates pelo joystick (Q=baixo)",
          ok_kill and sim.var("_kills_no") >= 2
          and sim.var("_score") >= 200,
          "abates=%d pts=%d mortes=%d"
          % (sim.var("_kills_no"), sim.var("_score"),
             sim.var("_deaths")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap(sim, "T"); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
