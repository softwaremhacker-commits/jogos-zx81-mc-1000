#!/usr/bin/env python3
"""Smoke SIMON (substituto de God of War 2018, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes (so leitura da sequencia)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "simon-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/simon-sg6-screen.ppm" if SG6 else
    "/tmp/simon-mono-screen.ppm" if MONO else
    "/tmp/simon-screen.ppm")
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
             "_deaths", "_boosts",
             "_frightened", "_control_joystick_mode",
             "_dist_no", "_dots_left", "_air_left",
             "_seq", "_seq_len", "_seq_pos", "_phase",
             "_show_pos", "_lit_pad", "_pending",
             "_ghosts_eaten",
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


def tap(sim, ch, sec=0.6):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.55)


KB = ["K", "A", "L", "S"]       # cima esq dir baixo
JOY = ["I", "Y", "1", "Q"]      # cima esq dir baixo(Q)


def seq(sim):
    out = []
    for i in range(16):
        addr = symbols["_seq"] + 2 * i
        out.append(int.from_bytes(
            sim.m.memory[addr:addr + 2], "little", signed=True))
    return out


def wait_phase(sim, want, limit=120):
    for _ in range(limit):
        if sim.var("_phase") == want and sim.var("_game_state") == 2:
            return True
        if sim.var("_game_state") != 2:
            return False
        sim.run(0.25)
    return sim.var("_phase") == want


def play_seq(sim, keys):
    if not wait_phase(sim, 1):
        return False
    s = seq(sim)
    n = sim.var("_seq_len")
    for i in range(n):
        tap(sim, keys[s[i]])
    sim.run(1.2)
    return True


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
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.4); sim.run(1.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.55)
    check("inicio pelo teclado, seq de 1, 3 vidas",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_seq_len") == 1
          and sim.var("_lives") == 3,
          "seq=%d vidas=%d" % (sim.var("_seq_len"),
                               sim.var("_lives")))
    save_images(sim, PPM, PREVIEW)
    check("exibicao termina e passa a vez",
          wait_phase(sim, 1),
          "fase=%d" % sim.var("_phase"))
    play_seq(sim, KB)
    check("acertou seq 1 e cresceu p/ 2",
          sim.var("_seq_len") == 2
          and sim.var("_ghosts_eaten") == 1
          and sim.var("_score") > 0,
          "seq=%d pts=%d" % (sim.var("_seq_len"),
                              sim.var("_score")))
    check("nova exibicao passa a vez", wait_phase(sim, 1))
    tap(sim, "M")
    check("M mostra a sequencia de novo",
          sim.var("_dist_no") == 1
          and sim.var("_phase") in (0, 1),
          "repetiu=%d fase=%d" % (sim.var("_dist_no"),
                                  sim.var("_phase")))
    check("reexibicao passa a vez", wait_phase(sim, 1))
    wrong = (seq(sim)[0] + 1) % 4
    tap(sim, KB[wrong]); sim.run(1.2)
    check("pad errado custa 1 vida",
          sim.var("_lives") == 2
          and sim.var("_frightened") == 1,
          "vidas=%d erros=%d" % (sim.var("_lives"),
                                 sim.var("_frightened")))
    play_seq(sim, KB)
    check("apos erro repete e acerta seq 2 -> 3",
          sim.var("_seq_len") == 3
          and sim.var("_ghosts_eaten") == 2,
          "seq=%d feitas=%d" % (sim.var("_seq_len"),
                                sim.var("_ghosts_eaten")))
    play_seq(sim, KB)
    check("acerta seq 3 -> 4",
          sim.var("_seq_len") == 4
          and sim.var("_ghosts_eaten") == 3
          and sim.var("_lives") == 2,
          "seq=%d pts=%d" % (sim.var("_seq_len"),
                             sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "T", sec=0.4); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "A", sec=0.4); sim.run(1.0)
    tap(sim, "A", sec=0.4); sim.run(1.0)
    tap(sim, "M"); sim.run(0.3)
    check("nivel 3 comeca com seq de 7",
          sim.var("_game_state") == 2
          and sim.var("_seq_len") == 7,
          "seq=%d" % sim.var("_seq_len"))
    for _ in range(6):
        if sim.var("_game_state") != 2:
            break
        play_seq(sim, KB)
    sim.run(2.0)
    check("completa seq de 10 e vence",
          sim.var("_game_state") == 5
          and sim.var("_seq_len") == 10
          and sim.var("_ghosts_eaten") >= 4,
          "estado=%d seq=%d feitas=%d pts=%d"
          % (sim.var("_game_state"), sim.var("_seq_len"),
             sim.var("_ghosts_eaten"), sim.var("_score")))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_seq_len") == 1)
    check("joystick: exibicao passa a vez", wait_phase(sim, 1))
    first = seq(sim)[0]
    tap(sim, JOY[3]); sim.run(1.2)   # Q = baixo do joystick 1
    if first == 3:
        ok = sim.var("_ghosts_eaten") == 1
    else:
        ok = sim.var("_lives") == 2 and sim.var("_frightened") == 1
    check("Q (baixo do joystick) aperta o pad de baixo",
          ok and sim.var("_boosts") == 1,
          "primeiro=%d vidas=%d feitas=%d"
          % (first, sim.var("_lives"),
             sim.var("_ghosts_eaten")))
    g0 = sim.var("_ghosts_eaten")
    play_seq(sim, JOY)
    check("joystick repete a sequencia e acerta",
          sim.var("_ghosts_eaten") == g0 + 1,
          "feitas=%d seq=%d" % (sim.var("_ghosts_eaten"),
                                sim.var("_seq_len")))
    check("joystick: nova exibicao passa a vez",
          wait_phase(sim, 1))
    tap(sim, JOY[0]); sim.run(0.3)   # I = cima (certo ou errado)
    b0 = sim.var("_boosts")
    check("joystick cima (I) aperta pad",
          b0 >= 3, "pads=%d" % b0)
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
