#!/usr/bin/env python3
"""Smoke KEYS TO GONDRUN (substituto de Baldur's Gate 3, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: teclado explora as cavernas, luta o combate cronometrado, pega as 4 chaves e sai; joystick luta e pega uma chave."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "keys-to-gondrun"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/keys-to-gondrun-sg6-screen.ppm" if SG6 else
    "/tmp/keys-to-gondrun-mono-screen.ppm" if MONO else
    "/tmp/keys-to-gondrun-screen.ppm")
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
             "_strength_no", "_hp_no", "_keys_no",
             "_inventory_no", "_kills_no",
             "_monster_hp", "_monster_attack",
             "_combat_timer", "_combat_phase",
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



MAP = [
    "################",
    "#P...#....K.MK.#",
    "#.#..#..##.###.#",
    "#.#....#.G.#..K#",
    "#.####.#...#.#.#",
    "#...M#...#...!.#",
    "#.##.#####.###.#",
    "#L.#..M......#.#",
    "##.####.####.#.#",
    "#K...E...C..MX.#",
    "################",
]
KEYS = [(10, 1), (13, 1), (14, 3), (1, 9)]
EXIT = (13, 9)
KB_DIR = {(0, -1): "W", (0, 1): "S",
          (-1, 0): "A", (1, 0): "D"}
JOY_DIR = {(0, -1): "I", (0, 1): "Q",
           (-1, 0): "Y", (1, 0): "1"}
DEF_KB = "DPCB"
DEF_JOY = ["I", "1", "Q", "Y"]


def quick_tap(sim, ch):
    hold(sim, ch, 0.25)
    sim.run(0.45)


def bfs_next(sim, target, allow_exit=False):
    from collections import deque
    start = (sim.var("_player_x"), sim.var("_player_y"))
    if start == target:
        return None
    prev = {start: None}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for dx, dy in ((0, -1), (0, 1), (-1, 0), (1, 0)):
            nx, ny = x + dx, y + dy
            if (nx, ny) in prev:
                continue
            t = MAP[ny][nx]
            if t == "#":
                continue
            if t == "X" and not allow_exit \
                    and (nx, ny) != target:
                continue
            prev[(nx, ny)] = (x, y)
            if (nx, ny) == target:
                q.clear()
                break
            q.append((nx, ny))
    if target not in prev:
        return None
    cur = target
    while prev[cur] != start:
        cur = prev[cur]
    return (cur[0] - start[0], cur[1] - start[1])


def fight(sim, joystick):
    rounds = 0
    while sim.var("_game_state") in (3, 4) and rounds < 60:
        rounds += 1
        if sim.var("_game_state") == 3:
            quick_tap(sim, "I" if joystick else "H")
        else:
            atk = sim.var("_monster_attack")
            quick_tap(sim, DEF_JOY[atk] if joystick
                      else DEF_KB[atk])
    return sim.var("_game_state") == 2


def go_to(sim, target, joystick, allow_exit=False):
    for _ in range(300):
        if sim.var("_game_state") in (3, 4):
            if not fight(sim, joystick):
                return False
            continue
        if sim.var("_game_state") != 2:
            return sim.var("_game_state") == 5
        pos = (sim.var("_player_x"), sim.var("_player_y"))
        if pos == target:
            return True
        step = bfs_next(sim, target, allow_exit)
        if step is None:
            return False
        quick_tap(sim, (JOY_DIR if joystick
                        else KB_DIR)[step])
    return False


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
    for _ in range(4):
        tap(sim, "A"); sim.run(0.4)
    s1 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6)
    check("A gira habilidade 2-3-...-1-2",
          s3 == 3 and s1 == 1 and sim.var("_skill_mode") == 2,
          "%d %d %d" % (s3, s1, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.5)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and 3 <= sim.var("_strength_no") <= 18
          and sim.var("_hp_no") == sim.var("_strength_no"),
          "forca=%d vida=%d" % (sim.var("_strength_no"),
                                sim.var("_hp_no")))
    ok = go_to(sim, KEYS[0], False)
    check("teclado chega a 1a chave (lutando se preciso)",
          ok and sim.var("_keys_no") >= 1,
          "pos=%d,%d chaves=%d monstros=%d vida=%d"
          % (sim.var("_player_x"), sim.var("_player_y"),
             sim.var("_keys_no"), sim.var("_kills_no"),
             sim.var("_hp_no")))
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores da caverna",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    for key in KEYS[1:]:
        if not go_to(sim, key, False):
            break
    check("quatro chaves recuperadas",
          sim.var("_keys_no") == 4
          and sim.var("_inventory_no") <= 6
          and sim.var("_hp_no") > 0,
          "chaves=%d inv=%d vida=%d pts=%d"
          % (sim.var("_keys_no"), sim.var("_inventory_no"),
             sim.var("_hp_no"), sim.var("_score")))
    ok = go_to(sim, EXIT, False, allow_exit=True)
    check("sai pela porta e vence",
          ok and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 2
          and sim.var("_kills_no") >= 1
          and sim.var("_shots_no") >= sim.var("_hits_no"),
          "monstros=%d ataques=%d acertos=%d pts=%d"
          % (sim.var("_kills_no"), sim.var("_shots_no"),
             sim.var("_hits_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, direcoes movem e lutam
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.5)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    ok = go_to(sim, (4, 5), True)
    check("joystick luta com o monstro",
          ok and sim.var("_kills_no") >= 1
          and sim.var("_hp_no") > 0,
          "monstros=%d vida=%d" % (sim.var("_kills_no"),
                                   sim.var("_hp_no")))
    ok = go_to(sim, KEYS[3], True)
    check("joystick pega uma chave",
          ok and sim.var("_keys_no") >= 1,
          "chaves=%d pts=%d" % (sim.var("_keys_no"),
                                sim.var("_score")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap(sim, "T"); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
