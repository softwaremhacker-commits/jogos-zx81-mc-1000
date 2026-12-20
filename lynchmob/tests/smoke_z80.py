#!/usr/bin/env python3
"""Smoke LYNCHMOB (substituto de Exodus/Archetype, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores 1-6, ajuda, modo arbitro 2 jogadores (palavra secreta CASA com apagar, acerto/erro/turnos, completar, segunda rodada BOLA enforcada, placar e fim), solo contra o computador; o mesmo pelo joystick (cursor no alfabeto, Q=desce, fogo escolhe C/A/S e completa)."""


import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "lynchmob"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/lynchmob-sg6-screen.ppm" if SG6 else
    "/tmp/lynchmob-mono-screen.ppm" if MONO else
    "/tmp/lynchmob-screen.ppm")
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
             "_time_left", "_end_reason",
             "_control_joystick_mode", "_players_mode",
             "_phase_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player",
             "_treasure_left", "_facing_no", "_guard_no",
             "_reveal_no", "_clues_no", "_dist_no",
             "_spawn_no", "_p_score",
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


def tap_until(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        tap(sim, ch)
        sim.run(0.8)
    return sim.var("_game_state") == want


def arr(sim, name, i):
    v = (sim.m.memory[symbols[name] + 2 * i]
         | sim.m.memory[symbols[name] + 2 * i + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def type_word(sim, word):
    for ch in word:
        tap(sim, ch)


def joy_to(sim, ch):
    """Move o cursor do alfabeto ate a letra e escolhe."""
    idx = ord(ch) - ord("A")
    col, row = idx % 13, idx // 13
    tap(sim, "I" if row == 0 else "Q")
    guard = 0
    while sim.var("_cell_x") != col and guard < 20:
        cur = sim.var("_cell_x")
        # caminho mais curto com volta nas pontas
        right = (col - cur) % 13
        tap(sim, "1" if right <= 6 else "Y")
        guard += 1
    tap(sim, "9")


def main():
    # preview do jogo: arbitro, CASA, C certo e X errado
    psim = Sim(); psim.run(3.0)
    tap(psim, "2"); tap(psim, "M"); psim.run(1.0)
    type_word(psim, "CASA")
    tap(psim, "\n"); psim.run(1.0)
    tap(psim, "C")
    for ch in "XDEFG":
        tap(psim, ch)
    psim.run(1.0)
    save_images(psim, PPM, PREVIEW)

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
    seen = []
    for _ in range(6):
        tap(sim, "2"); sim.run(0.4)
        seen.append(sim.var("_players_mode"))
    check("2 gira jogadores 1-2-3-4-5-6-1",
          seen == [2, 3, 4, 5, 6, 1], str(seen))
    tap(sim, "2"); sim.run(0.4)
    check("jogadores=2 p/ arbitro",
          sim.var("_players_mode") == 2)
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("arbitro: J1 arma palavra secreta",
          sim.var("_game_state") == 3
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_guard_no") == 0
          and sim.var("_level_no") == 1,
          "estado=%d arma=%d" % (sim.var("_game_state"),
                                 sim.var("_guard_no")))
    type_word(sim, "CASAX")
    tap(sim, "]"); sim.run(0.6)
    check("digita escondido e ] apaga",
          sim.var("_game_state") == 3
          and sim.var("_spawn_no") == 4,
          "letras=%d" % sim.var("_spawn_no"))
    tap(sim, "\n"); sim.run(1.0)
    check("ENTER confirma: J2 adivinha CASA",
          sim.var("_game_state") == 2
          and sim.var("_quota_no") == 4
          and sim.var("_enemy_no") == 1
          and sim.var("_time_left") == 7,
          "quota=%d vez=%d erros=%d"
          % (sim.var("_quota_no"), sim.var("_enemy_no"),
             sim.var("_time_left")))
    tap(sim, "C"); sim.run(0.6)
    check("C certo: +10 p/ J2 (quem arma nao chuta)",
          sim.var("_dist_no") == 1
          and arr(sim, "_p_score", 1) == 10
          and sim.var("_enemy_no") == 1,
          "pal=%d J2=%d vez=%d"
          % (sim.var("_dist_no"), arr(sim, "_p_score", 1),
             sim.var("_enemy_no")))
    tap(sim, "X"); sim.run(0.6)
    check("X errado: cadafalso sobe, erro 1/7",
          sim.var("_clues_no") == 1
          and sim.var("_reveal_no") == 1
          and sim.var("_time_left") == 6,
          "erros=%d restam=%d" % (sim.var("_clues_no"),
                                  sim.var("_time_left")))
    tap(sim, "C"); sim.run(0.6)
    check("letra repetida nao conta",
          sim.var("_shots_no") == 2
          and sim.var("_clues_no") == 1,
          "chutes=%d" % sim.var("_shots_no"))
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    tap(sim, "A"); sim.run(0.6)
    check("A certo x2: +20 p/ J2",
          sim.var("_dist_no") == 3
          and arr(sim, "_p_score", 1) == 30,
          "pal=%d J2=%d" % (sim.var("_dist_no"),
                             arr(sim, "_p_score", 1)))
    tap(sim, "S"); sim.run(1.0)
    check("S completa: +10 e bonus 50+6x5 p/ J2",
          sim.var("_game_state") == 4
          and sim.var("_treasure_got") == 1
          and arr(sim, "_p_score", 1) == 120,
          "estado=%d J2=%d" % (sim.var("_game_state"),
                               arr(sim, "_p_score", 1)))
    tap(sim, "M"); sim.run(1.0)
    check("rodada 2: J2 arma",
          sim.var("_game_state") == 3
          and sim.var("_level_no") == 2
          and sim.var("_guard_no") == 1)
    type_word(sim, "BOLA")
    tap(sim, "\n"); sim.run(1.0)
    for ch in "CDEFGHI":
        tap(sim, ch); sim.run(0.4)
    check("7 erros enforcam BOLA: J2 (arma) +50",
          sim.var("_game_state") == 4
          and sim.var("_deaths") == 1
          and arr(sim, "_p_score", 1) == 170
          and arr(sim, "_p_score", 0) == 0,
          "estado=%d J1=%d J2=%d"
          % (sim.var("_game_state"), arr(sim, "_p_score", 0),
             arr(sim, "_p_score", 1)))
    tap(sim, "M"); sim.run(1.5)
    check("fim: cada um armou uma, vence J2",
          sim.var("_game_state") == 5
          and sim.var("_hi_score") == 170)
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    # solo contra o computador (adaptacao declarada)
    for _ in range(5):
        tap(sim, "2"); sim.run(0.3)
    check("jogadores volta a 1 (solo)",
          sim.var("_players_mode") == 1,
          "jog=%d" % sim.var("_players_mode"))
    tap(sim, "M"); sim.run(1.0)
    check("solo: palavra sorteada com dica, 3 vidas",
          sim.var("_game_state") == 2
          and sim.var("_lives") == 3
          and sim.var("_quota_no") >= 3,
          "quota=%d vidas=%d" % (sim.var("_quota_no"),
                                 sim.var("_lives")))
    tap(sim, "A"); sim.run(0.6)
    check("solo: chute conta (certo ou errado)",
          sim.var("_shots_no") == 1
          and (sim.var("_dist_no") > 0
               or sim.var("_clues_no") == 1),
          "chutes=%d pal=%d erros=%d"
          % (sim.var("_shots_no"), sim.var("_dist_no"),
             sim.var("_clues_no")))
    tap_until(sim, "0", 0)
    check("0 volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, cursor no alfabeto, Q desce
    sim = Sim(); sim.run(3.0)
    tap(sim, "2"); sim.run(0.4)
    tap(sim, "9"); sim.run(1.0)
    check("fogo comeca arbitro pelo joystick",
          sim.var("_game_state") == 3
          and sim.var("_control_joystick_mode") == 1)
    type_word(sim, "CASA")
    tap(sim, "\n"); sim.run(1.0)
    check("secreta digitada, cursor em A",
          sim.var("_game_state") == 2
          and sim.var("_cell_x") == 0
          and sim.var("_cell_y") == 0)
    tap(sim, "1"); sim.run(0.4); cx1 = sim.var("_cell_x")
    tap(sim, "Q"); sim.run(0.4); cy1 = sim.var("_cell_y")
    tap(sim, "Y"); sim.run(0.4); cx0 = sim.var("_cell_x")
    tap(sim, "I"); sim.run(0.4); cy0 = sim.var("_cell_y")
    check("joystick move cursor 1/Q=desce/Y/I",
          cx1 == 1 and cy1 == 1 and cx0 == 0 and cy0 == 0,
          "cursor %d,%d -> %d,%d" % (cx1, cy1, cx0, cy0))
    joy_to(sim, "C"); sim.run(0.6)
    check("fogo escolhe C certo",
          sim.var("_dist_no") == 1
          and arr(sim, "_p_score", 1) == 10,
          "pal=%d J2=%d" % (sim.var("_dist_no"),
                             arr(sim, "_p_score", 1)))
    joy_to(sim, "A"); sim.run(0.6)
    joy_to(sim, "S"); sim.run(1.0)
    check("fogo escolhe A e S: completa CASA",
          sim.var("_game_state") == 4
          and sim.var("_treasure_got") == 1
          and arr(sim, "_p_score", 1) == 125,
          "estado=%d J2=%d" % (sim.var("_game_state"),
                               arr(sim, "_p_score", 1)))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap(sim, "M"); sim.run(1.0)
    type_word(sim, "BOLA")
    tap(sim, "\n"); sim.run(1.0)
    tap_until(sim, "0", 0)
    check("T/0 volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
