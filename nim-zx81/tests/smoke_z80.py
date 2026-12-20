#!/usr/bin/env python3
"""Smoke NIM (substituto de Yakuza 0, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes (so leitura da sequencia)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "nim-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/nim-sg6-screen.ppm" if SG6 else
    "/tmp/nim-mono-screen.ppm" if MONO else
    "/tmp/nim-screen.ppm")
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
             "_deaths", "_boosts", "_ghosts_eaten",
             "_control_joystick_mode",
             "_dots_left", "_air_left",
             "_enemy_pos", "_cross_pos", "_phase",
             "_cursor", "_take_no", "_round_idx",
             "_wins_p", "_wins_c", "_last_pile",
             "_last_take", "_last_who", "_taken_p",
             "_moves_no", "_piles",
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
    checks.append(bool(ok)); print(("OK  " if ok else "FALHA"), name, detail)
def tap(sim, ch, sec=0.35):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask; sim.run(sec)
    sim.pressed[line] &= ~mask; sim.run(sec + 0.3)
def piles(sim):
    return [sim.byte("_piles", i * 2) for i in range(4)]
def wait_turn(sim, limit=80):
    for _ in range(limit):
        if sim.var("_phase") == 0 and sim.var("_game_state") == 2:
            return True
        if sim.var("_game_state") != 2:
            return False
        sim.run(0.2)
    return False

def main():
    sim = Sim(); sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0)
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X" % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo", sum(1 for c in cols if c > 50) >= (2 if MONO else 3), str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
    tap(sim, "A", sec=0.4); sim.run(1.2); s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.2); s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.2)
    check("A gira nivel 1-2-3-1", (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.4); sim.run(1.2)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.2)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.3)
    check("inicio teclado: pilhas 1-3-5-7",
          sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 0
          and piles(sim) == [1, 3, 5, 7] and sim.var("_dots_left") == 16
          and sim.var("_phase") == 0,
          "pilhas=%s total=%d" % (piles(sim), sim.var("_dots_left")))
    tap(sim, "P", sec=0.4)
    check("P escolhe pilha B", sim.var("_cursor") == 1, "cursor=%d" % sim.var("_cursor"))
    tap(sim, "I", sec=0.4)
    check("I aumenta quantos tirar", sim.var("_take_no") == 2,
          "tirar=%d" % sim.var("_take_no"))
    tap(sim, "Q", sec=0.4)
    check("Q reduz quantos tirar", sim.var("_take_no") == 1,
          "tirar=%d" % sim.var("_take_no"))
    tap(sim, "O", sec=0.4)
    check("O volta a pilha A", sim.var("_cursor") == 0)
    tap(sim, "P", sec=0.4); tap(sim, "I", sec=0.4)
    sim.run(0.5); save_images(sim, PPM, PREVIEW)
    tap(sim, "M", sec=0.3)
    check("M tira 2 da pilha B",
          piles(sim)[1] == 1 and sim.var("_taken_p") == 2
          and sim.var("_last_who") in (1, 2),
          "pilhas=%s tirados=%d" % (piles(sim), sim.var("_taken_p")))
    before = sim.var("_dots_left")
    ok = wait_turn(sim)
    check("CPU responde tirando de uma pilha",
          ok and sim.var("_dots_left") < before and sim.var("_moves_no") >= 2,
          "total %d->%d jogadas=%d ultima=%d/%d"
          % (before, sim.var("_dots_left"), sim.var("_moves_no"),
             sim.var("_last_pile"), sim.var("_last_take")))
    check("sem violacao de direcao AY", sim.direction_violations == 0,
          str(sim.direction_violations))
    guard = 0
    while sim.var("_game_state") == 2 and guard < 300:
        guard += 1
        if sim.var("_phase") == 0:
            tap(sim, "M", sec=0.25)
        else:
            sim.run(0.3)
    sim.run(2.0)
    check("melhor de 5 completa, placar coerente",
          sim.var("_game_state") == 5
          and (sim.var("_wins_p") >= 3 or sim.var("_wins_c") >= 3)
          and sim.var("_wins_p") + sim.var("_wins_c") <= 5
          and sim.var("_score") == sim.var("_wins_p") * 100 + sim.var("_taken_p") * 5,
          "estado=%d voce=%d cpu=%d pontos=%d jogadas=%d"
          % (sim.var("_game_state"), sim.var("_wins_p"), sim.var("_wins_c"),
             sim.var("_score"), sim.var("_moves_no")))
    for _ in range(6):
        if sim.var("_game_state") == 0: break
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)
    # joystick
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 1
          and piles(sim) == [1, 3, 5, 7])
    tap(sim, "1", sec=0.4)   # direita do joystick 1
    check("direita do joystick escolhe pilha B", sim.var("_cursor") == 1)
    tap(sim, "I", sec=0.4)   # cima
    check("cima aumenta quantos tirar", sim.var("_take_no") == 2)
    tap(sim, "Q", sec=0.4)   # baixo do joystick 1
    check("Q (baixo do joystick) reduz quantos tirar", sim.var("_take_no") == 1,
          "tirar=%d" % sim.var("_take_no"))
    tap(sim, "Y", sec=0.4)   # esquerda
    check("esquerda volta a pilha A", sim.var("_cursor") == 0)
    tap(sim, "9", sec=0.3)   # fogo tira o unico palito da pilha A
    check("fogo tira da pilha escolhida",
          piles(sim)[0] == 0 and sim.var("_taken_p") == 1,
          "pilhas=%s" % piles(sim))
    before = sim.var("_dots_left")
    ok = wait_turn(sim)
    check("CPU responde no modo joystick",
          ok and sim.var("_dots_left") < before,
          "total %d->%d" % (before, sim.var("_dots_left")))
    check("joystick sem violacao AY", sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes" % (sum(checks), len(checks)))
    return 0 if all(checks) else 1

if __name__ == "__main__":
    sys.exit(main())
