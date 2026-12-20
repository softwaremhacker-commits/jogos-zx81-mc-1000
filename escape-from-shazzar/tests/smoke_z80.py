#!/usr/bin/env python3
"""Smoke ESCAPE FROM SHAZZAR (substituto de Hogwarts Legacy, sem edicao ZX81; Gobbleman ja convertido). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: pelo teclado pega 500 de tesouro e a chave, luta defendendo certo, entra no templo, pega o propulsor e foge; pelo joystick anda nas 4 direcoes e larga tesouro com o fogo."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "escape-from-shazzar"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/escape-from-shazzar-sg6-screen.ppm" if SG6 else
    "/tmp/escape-from-shazzar-mono-screen.ppm" if MONO else
    "/tmp/escape-from-shazzar-screen.ppm")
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


DEFEND_KEY = ["A", "Z", "O", "P"]      # por direcao: cima baixo esq dir
DEFEND_JOY = ["I", "Q", "Y", "1"]      # joystick idem (Q=baixo)
# ataque -> direcao de defesa (0 cima 1 baixo 2 esq 3 dir)
DEFEND_DIR = [2, 3, 0, 1]


def fight(sim, joy=False):
    """Defende certo ate sair do combate (sem pokes)."""
    n = 0
    while sim.var("_game_state") == 3 and n < 12:
        atk = sim.var("_target_x")
        d = DEFEND_DIR[atk] if 0 <= atk <= 3 else 0
        key = (DEFEND_JOY if joy else DEFEND_KEY)[d]
        tap(sim, key)
        sim.run(0.6)
        n += 1
    return sim.var("_game_state") != 3


def move(sim, ch, joy=False):
    """Um toque de movimento, lutando se preciso;
    repete se um monstro bloqueava a casa."""
    for _ in range(6):
        fight(sim, joy)
        x0, y0 = sim.var("_player_x"), sim.var("_player_y")
        tap(sim, ch)
        sim.run(0.6)
        fight(sim, joy)
        if (sim.var("_player_x"), sim.var("_player_y")) != (x0, y0):
            return True
        if sim.var("_game_state") == 5:
            return True
    return False


def seq(sim, s, joy=False):
    keys = {"U": "I" if joy else "A", "D": "Q" if joy else "Z",
            "L": "Y" if joy else "O", "R": "1" if joy else "P"}
    ok = True
    for ch in s:
        if not move(sim, keys[ch], joy):
            ok = False
            break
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
    seen = []
    for _ in range(6):
        tap(sim, "A"); sim.run(0.6)
        seen.append(sim.var("_skill_mode"))
    check("A gira nivel 1-2-3-4-5-6-1",
          seen == [2, 3, 4, 5, 6, 1], str(seen))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 100
          and sim.var("_time_left") == 0
          and sim.var("_player_x") == 1
          and sim.var("_player_y") == 14,
          "forca=%d pos=%d,%d"
          % (sim.var("_lives"), sim.var("_player_x"),
             sim.var("_player_y")))
    # tesouro do fundo; monstro vizinho forca luta
    ok = seq(sim, "RRRR")
    check("tesouro + luta defendendo certo",
          ok and sim.var("_time_left") == 100
          and sim.var("_hits_no") >= 1
          and sim.var("_lives") == 100
          and sim.var("_score") >= 150,
          "tesouro=%d monstros=%d forca=%d pts=%d"
          % (sim.var("_time_left"), sim.var("_hits_no"),
             sim.var("_lives"), sim.var("_score")))
    # coluna esquerda: dois tesouros, topo: terceiro
    ok = seq(sim, "LLLLUUUR") and seq(sim, "LUUUUR")
    ok = ok and seq(sim, "LUUUUUURR")
    check("tesouros da floresta",
          ok and sim.var("_time_left") == 400,
          "tesouro=%d pos=%d,%d"
          % (sim.var("_time_left"), sim.var("_player_x"),
             sim.var("_player_y")))
    # chave e quinto tesouro junto ao templo
    ok = seq(sim, "RRRDDDDL")
    ok = ok and seq(sim, "RRRRRUUL")
    check("chave e 500 de tesouro",
          ok and sim.var("_time_left") == 500,
          "tesouro=%d pos=%d,%d"
          % (sim.var("_time_left"), sim.var("_player_x"),
             sim.var("_player_y")))
    sim.run(1.0)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    # templo, cofre com a chave, propulsor
    ok = seq(sim, "RRRRUUL")
    check("propulsor no cofre",
          ok and sim.var("_level_no") == 3
          and sim.var("_player_x") == 12
          and sim.var("_player_y") == 1,
          "nivel=%d pos=%d,%d"
          % (sim.var("_level_no"), sim.var("_player_x"),
             sim.var("_player_y")))
    # volta a nave e foge
    ok = seq(sim, "RDDLLLDDLLLLDL")
    ok = ok and seq(sim, "LLLLDDDDDDDD")
    check("fuga completa sem pokes",
          ok and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 1
          and sim.var("_deaths") == 0
          and sim.var("_time_left") == 500
          and sim.var("_score") >= 600,
          "estado=%d motivo=%d pts=%d pos=%d,%d"
          % (sim.var("_game_state"), sim.var("_end_reason"),
             sim.var("_score"), sim.var("_player_x"),
             sim.var("_player_y")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, direcoes andam, fogo larga
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 100)
    ok = seq(sim, "RRRR", joy=True)
    check("joystick anda e pega tesouro",
          ok and sim.var("_time_left") == 100
          and sim.var("_player_x") == 5,
          "tesouro=%d pos=%d,%d"
          % (sim.var("_time_left"), sim.var("_player_x"),
             sim.var("_player_y")))
    ok = seq(sim, "L", joy=True)
    x_left = sim.var("_player_x")
    ok = ok and seq(sim, "U", joy=True)
    y_up = sim.var("_player_y")
    ok = ok and seq(sim, "D", joy=True)
    check("joystick esq/cima/baixo (Q)",
          ok and x_left == 4 and y_up == 13
          and sim.var("_player_y") == 14,
          "x=%d y=%d->%d"
          % (x_left, y_up, sim.var("_player_y")))
    fight(sim, joy=True)
    tap(sim, "9"); sim.run(0.8)
    check("fogo larga tesouro",
          sim.var("_time_left") == 0,
          "tesouro=%d" % sim.var("_time_left"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap(sim, "T"); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
