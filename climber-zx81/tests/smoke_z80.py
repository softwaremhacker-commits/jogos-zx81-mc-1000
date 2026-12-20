#!/usr/bin/env python3
"""Smoke CLIMBER (substituto de BioShock, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: o piloto so observa variaveis e aperta teclas/joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "climber-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/climber-sg6-screen.ppm" if SG6 else
    "/tmp/climber-mono-screen.ppm" if MONO else
    "/tmp/climber-screen.ppm")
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
             "_jump_timer", "_climb_timer",
             "_screens_done", "_chain", "_dots_eaten",
             "_monster_x", "_ghosts_eaten",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


LADDERS = [104, 16, 104, 16]
MLEVEL = [1, 2, 3]


def monster_x(sim, i):
    addr = symbols["_monster_x"] + 2 * i
    return int.from_bytes(sim.m.memory[addr:addr + 2],
                          "little", signed=True)


def move_to(sim, tx, keys, limit=260):
    """Anda ate tx pulando monstros no caminho.
    keys = (esq, dir, pula). So observa variaveis."""
    left, right, jump = keys
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return False
        px = sim.var("_player_x")
        if abs(px - tx) <= 3:
            return True
        direction = right if px < tx else left
        # monstro perto no mesmo andar: pula andando
        danger = False
        for i in range(3):
            if MLEVEL[i] == sim.var("_player_y"):
                dx = monster_x(sim, i) - px
                if (px < tx and 8 <= dx <= 28) or \
                   (px > tx and -28 <= dx <= -8):
                    danger = True
        if danger and sim.var("_jump_timer") == 0:
            l1, m1 = KEY_POS[direction]
            l2, m2 = KEY_POS[jump]
            sim.pressed[l1] |= m1
            sim.pressed[l2] |= m2
            sim.run(0.35)
            sim.pressed[l2] &= ~m2
            sim.run(0.9)
            sim.pressed[l1] &= ~m1
        else:
            hold(sim, direction, 0.22)
    return abs(sim.var("_player_x") - tx) <= 4


def climb(sim, up_key, down_key, keys):
    """Sobe uma escada a partir do andar atual."""
    level = sim.var("_player_y")
    if level >= 4:
        return False
    if not move_to(sim, LADDERS[level], keys):
        return False
    for _ in range(40):
        if sim.var("_player_y") == level + 1:
            return True
        if sim.var("_game_state") != 2:
            return False
        # se caiu de andar (monstro), tenta de novo
        if sim.var("_player_y") < level:
            return climb(sim, up_key, down_key, keys)
        hold(sim, up_key, 0.3)
        if sim.var("_climb_timer") == 0 and \
                abs(sim.var("_player_x") - LADDERS[level]) > 4:
            move_to(sim, LADDERS[level], keys)
    return sim.var("_player_y") == level + 1


def play_screen(sim, keys, up_key, down_key):
    """Joga uma tela inteira ate a porta do topo."""
    for _ in range(30):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_player_y") == 4:
            return move_to(sim, 110, keys)
        if not climb(sim, up_key, down_key, keys):
            if sim.var("_game_state") != 2:
                return False
    return False


KB = ("A", "L", "M")        # esq dir pula (teclado)
JOY = ("Y", "1", "9")       # esq dir fogo (joystick)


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
    check("inicio pelo teclado, terreo, 3 vidas",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_player_y") == 0
          and sim.var("_lives") == 3,
          "x=%d vidas=%d" % (sim.var("_player_x"),
                             sim.var("_lives")))
    save_images(sim, PPM, PREVIEW)
    x0 = sim.var("_player_x")
    hold(sim, "L", 1.2)
    check("L anda para a direita e pega moeda",
          sim.var("_player_x") > x0 + 8
          and sim.var("_ghosts_eaten") >= 1
          and sim.var("_score") >= 50,
          "x=%d moedas=%d pts=%d"
          % (sim.var("_player_x"), sim.var("_ghosts_eaten"),
             sim.var("_score")))
    x1 = sim.var("_player_x")
    hold(sim, "A", 0.8)
    check("A anda para a esquerda",
          sim.var("_player_x") < x1 - 4,
          "x=%d" % sim.var("_player_x"))
    b0 = sim.var("_boosts")
    tap(sim, "M", sec=0.35); sim.run(0.2)
    check("M pula", sim.var("_boosts") == b0 + 1,
          "pulos=%d" % sim.var("_boosts"))
    sim.run(1.5)
    check("sobe a primeira escada (K)",
          climb(sim, "K", "S", KB)
          and sim.var("_player_y") == 1
          and sim.var("_dist_no") >= 1,
          "andar=%d subidas=%d" % (sim.var("_player_y"),
                                   sim.var("_dist_no")))
    # desce de volta (S) e sobe de novo
    move_to(sim, LADDERS[0], KB)
    for _ in range(30):
        if sim.var("_player_y") == 0:
            break
        hold(sim, "S", 0.3)
    check("S desce a escada", sim.var("_player_y") == 0,
          "andar=%d" % sim.var("_player_y"))
    check("completa a tela 1 ate a porta",
          play_screen(sim, KB, "K", "S")
          and sim.var("_screens_done") >= 1
          and sim.var("_round_no") == 2,
          "telas=%d tela=%d vidas=%d pts=%d"
          % (sim.var("_screens_done"), sim.var("_round_no"),
             sim.var("_lives"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "T", sec=0.4); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    # nivel 3 = comeca na tela 3; completar vence
    tap(sim, "A", sec=0.4); sim.run(1.0)
    tap(sim, "A", sec=0.4); sim.run(1.0)
    tap(sim, "M"); sim.run(0.3)
    check("nivel 3 comeca na tela 3",
          sim.var("_game_state") == 2
          and sim.var("_round_no") == 3,
          "tela=%d" % sim.var("_round_no"))
    play_screen(sim, KB, "K", "S")
    sim.run(1.5)
    check("completa a tela 3 e vence",
          sim.var("_game_state") == 5
          and sim.var("_screens_done") >= 1
          and sim.var("_score") > 0,
          "estado=%d telas=%d vidas=%d pts=%d"
          % (sim.var("_game_state"), sim.var("_screens_done"),
             sim.var("_lives"), sim.var("_score")))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)
    # joystick: fogo comeca, 1/Y anda, Q desce, I sobe
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_player_y") == 0)
    x0 = sim.var("_player_x")
    hold(sim, "1", 1.2)
    check("joystick direita (1) anda e pega moeda",
          sim.var("_player_x") > x0 + 8
          and sim.var("_ghosts_eaten") >= 1,
          "x=%d moedas=%d" % (sim.var("_player_x"),
                              sim.var("_ghosts_eaten")))
    x1 = sim.var("_player_x")
    hold(sim, "Y", 0.8)
    check("joystick esquerda (Y) anda",
          sim.var("_player_x") < x1 - 4,
          "x=%d" % sim.var("_player_x"))
    b0 = sim.var("_boosts")
    tap(sim, "9", sec=0.35); sim.run(0.2)
    check("fogo do joystick pula",
          sim.var("_boosts") == b0 + 1,
          "pulos=%d" % sim.var("_boosts"))
    sim.run(1.5)
    check("joystick sobe a escada (I)",
          climb(sim, "I", "Q", JOY)
          and sim.var("_player_y") == 1,
          "andar=%d" % sim.var("_player_y"))
    move_to(sim, LADDERS[0], JOY)
    for _ in range(30):
        if sim.var("_player_y") == 0:
            break
        hold(sim, "Q", 0.3)   # Q = baixo do joystick 1
    check("Q (baixo do joystick) desce a escada",
          sim.var("_player_y") == 0,
          "andar=%d" % sim.var("_player_y"))
    check("joystick completa a tela 1",
          play_screen(sim, JOY, "I", "Q")
          and sim.var("_screens_done") >= 1,
          "telas=%d vidas=%d pts=%d"
          % (sim.var("_screens_done"), sim.var("_lives"),
             sim.var("_score")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
