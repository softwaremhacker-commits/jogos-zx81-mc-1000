#!/usr/bin/env python3
"""Smoke TOWER OF BRAHMA (substituto de Grand Theft Auto III, sem edicao ZX81). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes: resolve a torre de 3 discos em 7 movimentos otimos."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tower-of-brahma"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tower-of-brahma-sg6-screen.ppm" if SG6 else
    "/tmp/tower-of-brahma-mono-screen.ppm" if MONO else
    "/tmp/tower-of-brahma-screen.ppm")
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
             "_player_x", "_player_y", "_speed",
             "_dots_eaten", "_deaths", "_boosts",
             "_frightened", "_control_joystick_mode",
             "_dist_no", "_dots_left", "_air_left", "_held_disk",
             "_ndisks", "_par_moves", "_moves_no", "_peg_h",
             "_ghosts_eaten", "_frightened",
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
    sim.run(sec + 0.9)


# teclado: A/L cursor, K pega, S solta, M fogo;
# joystick: Y/1 cursor, I pega, Q solta (Q = baixo
# do joystick 1), 9 fogo
KB = {"up": "K", "down": "S", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def goto_peg(sim, peg, keys):
    for _ in range(6):
        cur = sim.var("_player_x")
        if cur == peg:
            return True
        tap(sim, keys["right"] if cur < peg else keys["left"])
    return sim.var("_player_x") == peg


def move_disk(sim, frm, to, keys):
    """Pega o disco do topo de frm e solta em to."""
    if not goto_peg(sim, frm, keys):
        return False
    tap(sim, keys["fire"])
    if sim.var("_held_disk") <= 0:
        return False
    if not goto_peg(sim, to, keys):
        return False
    tap(sim, keys["fire"])
    return sim.var("_held_disk") == 0


# solucao otima de 3 discos, pino 0 -> pino 2 (7 mov)
SOLVE3 = [(0, 2), (0, 1), (2, 1), (0, 2),
          (1, 0), (1, 2), (0, 2)]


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
    tap(sim, "A", sec=0.4); sim.run(1.5); s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.5); s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.5)
    check("A gira torre 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.4); sim.run(1.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.3)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("torre 1: 3 discos no pino 1, minimo 7, 3 vidas",
          sim.var("_lives") == 3 and sim.var("_round_no") == 1
          and sim.var("_ndisks") == 3 and sim.var("_par_moves") == 7
          and sim.var("_peg_h") == 3 and sim.var("_held_disk") == 0
          and sim.var("_air_left") == 21,
          "discos=%d min=%d restam=%d" % (sim.var("_ndisks"),
          sim.var("_par_moves"), sim.var("_air_left")))
    # K pega o disco menor, L leva ao pino 2, S solta
    tap(sim, KB["up"])
    check("K pega o disco do topo",
          sim.var("_held_disk") == 1,
          "mao=%d" % sim.var("_held_disk"))
    save_images(sim, PPM, PREVIEW)
    tap(sim, KB["right"])
    check("L move o cursor ao pino 2",
          sim.var("_player_x") == 1)
    tap(sim, KB["down"])
    check("S solta o disco (1 movimento)",
          sim.var("_held_disk") == 0 and sim.var("_moves_no") == 1,
          "mov=%d" % sim.var("_moves_no"))
    tap(sim, KB["left"])
    check("A volta o cursor ao pino 1",
          sim.var("_player_x") == 0)
    # ilegal: disco 2 sobre o disco 1
    tap(sim, KB["fire"])
    check("fogo pega o disco 2", sim.var("_held_disk") == 2)
    tap(sim, KB["right"]); tap(sim, KB["fire"])
    check("maior sobre menor e recusado",
          sim.var("_held_disk") == 2
          and sim.var("_frightened") >= 1
          and sim.var("_moves_no") == 1,
          "erros=%d mov=%d" % (sim.var("_frightened"),
          sim.var("_moves_no")))
    tap(sim, KB["left"]); tap(sim, KB["fire"])
    check("solta o disco 2 de volta (2 movimentos)",
          sim.var("_held_disk") == 0 and sim.var("_moves_no") == 2)
    # estado [3,2][1][]: resolve em 7 movimentos
    ok = True
    for frm, to in [(1, 2), (0, 1), (2, 1), (0, 2),
                    (1, 0), (1, 2), (0, 2)]:
        if not move_disk(sim, frm, to, KB):
            ok = False
            break
    check("resolve a torre de 3 discos jogando", ok,
          "mov=%d" % sim.var("_moves_no"))
    check("torre 2 comeca: 4 discos, minimo 15, pontos",
          sim.var("_round_no") == 2 and sim.var("_ndisks") == 4
          and sim.var("_par_moves") == 15
          and sim.var("_ghosts_eaten") == 1
          and sim.var("_score") > 0 and sim.var("_lives") == 3,
          "torre=%d discos=%d pts=%d" % (sim.var("_round_no"),
          sim.var("_ndisks"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))

    # estourar o limite de movimentos 3x encerra
    sim = Sim(); sim.run(3.0); tap(sim, "M"); sim.run(0.3)
    for _ in range(70):
        if sim.var("_game_state") == 5:
            break
        tap(sim, KB["fire"], sec=0.2)   # pega
        tap(sim, KB["fire"], sec=0.2)   # solta no mesmo pino
    check("3 estouros de limite encerram o jogo",
          sim.var("_game_state") == 5 and sim.var("_lives") <= 0
          and sim.var("_deaths") >= 3,
          "vidas=%d mortes=%d estado=%d" % (sim.var("_lives"),
          sim.var("_deaths"), sim.var("_game_state")))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)

    # joystick: mesmo roteiro essencial
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    tap(sim, JOY["right"])
    check("joystick direita (1) ao pino 2",
          sim.var("_player_x") == 1)
    tap(sim, JOY["left"])
    check("joystick esquerda (Y) ao pino 1",
          sim.var("_player_x") == 0)
    tap(sim, JOY["up"])
    check("joystick sobe (I) pega o disco",
          sim.var("_held_disk") == 1)
    tap(sim, JOY["down"])
    check("joystick desce (Q = baixo) solta o disco",
          sim.var("_held_disk") == 0 and sim.var("_moves_no") == 1,
          "mov=%d" % sim.var("_moves_no"))
    ok = True
    for frm, to in SOLVE3:
        if not move_disk(sim, frm, to, JOY):
            ok = False
            break
    check("joystick resolve a torre em 7 movimentos otimos",
          ok and sim.var("_round_no") == 2
          and sim.var("_ndisks") == 4,
          "torre=%d" % sim.var("_round_no"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
