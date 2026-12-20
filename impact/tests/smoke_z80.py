#!/usr/bin/env python3
"""Smoke IMPACT! (substituto de Resonance: A Plague Tale Legacy, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: dificuldade, vidas, ajuda, teclado O/P gira, A propele, Z hiperespaco, M atira com mira guiada so por entradas ate limpar a onda 1, onda 2, 0 volta, bater ate o fim do jogo; joystick Y/1 gira, I propele, Q=baixo hiperespaco, fogo atira e acerta."""


import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "impact"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/impact-sg6-screen.ppm" if SG6 else
    "/tmp/impact-mono-screen.ppm" if MONO else
    "/tmp/impact-screen.ppm")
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
             "_treasure_left", "_facing_no", "_guard_no", "_speed_no", "_stance_no", "_hits_no",
             "_reveal_no", "_clues_no", "_dist_no",
             "_spawn_no", "_p_score", "_target_x", "_target_y",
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


def wait_state(sim, want, secs=40):
    for _ in range(secs):
        if sim.var("_game_state") == want:
            return True
        sim.run(1.0)
    return sim.var("_game_state") == want



def aim(sim, joy):
    """Gira a nave para o asteroide mais perto
    usando so as teclas de giro (sem pokes)."""
    import math
    left = "Y" if joy else "O"
    right = "1" if joy else "P"
    for _ in range(8):
        dx = sim.var("_target_x") - sim.var("_player_x")
        dy = sim.var("_target_y") - sim.var("_player_y")
        if dx == 0 and dy == 0:
            return
        want = int(round(math.degrees(
            math.atan2(dx, -dy)) / 22.5)) & 15
        diff = (want - sim.var("_facing_no")) & 15
        if diff == 0:
            return
        hold(sim, right if diff <= 8 else left, 0.09)
        sim.run(0.05)


def aim_fire(sim, joy):
    aim(sim, joy)
    hold(sim, "9" if joy else "M", 0.09)
    sim.run(0.16)


def target_dist(sim):
    dx = sim.var("_target_x") - sim.var("_player_x")
    dy = sim.var("_target_y") - sim.var("_player_y")
    return (dx * dx + dy * dy) ** 0.5


def main():
    # preview do jogo: nave propelindo e atirando;
    # guarda o melhor quadro (nave mais visivel,
    # fora da piscada e do meio do redesenho)
    def ship_pixels(sim):
        px = sim.var("_player_x")
        py = sim.var("_player_y")
        n = 0
        if SG6:
            for yy in range(max(0, py // 4 - 3),
                            min(48, py // 4 + 4)):
                for xx in range(max(0, px // 2 - 5),
                                min(64, px // 2 + 6)):
                    if sim.pixel(xx, yy) == 3:
                        n += 1
        elif MONO:
            for yy in range(max(0, py - 10),
                            min(192, py + 11)):
                for xx in range(max(0, px * 2 - 20),
                                min(256, px * 2 + 21)):
                    if sim.pixel(xx, yy) == 0:
                        n += 1
        else:
            for yy in range(max(0, py - 10),
                            min(192, py + 11)):
                for xx in range(max(0, px - 10),
                                min(128, px + 11)):
                    if sim.pixel(xx, yy) == 3:
                        n += 1
        return n
    psim = Sim(); psim.run(3.0)
    tap(psim, "M")
    hold(psim, "A", 0.5)
    tap(psim, "M")
    best = None
    best_n = -1
    for _ in range(90):
        psim.run(0.07)
        if psim.var("_enemy_no") < 2:
            continue
        if psim.var("_shots_no") < 1:
            continue
        n = ship_pixels(psim)
        if n > best_n:
            best_n = n
            best = bytes(psim.m.memory[0x8000:0x8000 + 6144])
    if best is not None:
        psim.m.set_memory_block(0x8000, best)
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
          sum(1 for c in cols if c > 50)
          >= (3 if not (MONO or SG6) else 2),
          str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"),
                PREVIEW_TITLE)
    seen = []
    for _ in range(3):
        tap(sim, "A"); sim.run(0.4)
        seen.append(sim.var("_skill_mode"))
    check("A gira dificuldade 2-3-1", seen == [2, 3, 1],
          str(seen))
    seen = []
    for _ in range(3):
        tap(sim, "2"); sim.run(0.4)
        seen.append(sim.var("_players_mode"))
    check("2 gira vidas 5-3-5", seen == [5, 3, 5],
          str(seen))
    tap(sim, "H"); sim.run(1.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("teclado comeca a onda 1",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_level_no") == 1
          and sim.var("_lives") == 5
          and sim.var("_enemy_no") == 2
          and sim.var("_player_x") == 64
          and sim.var("_player_y") == 100,
          "nave=%d,%d vidas=%d asteroides=%d"
          % (sim.var("_player_x"), sim.var("_player_y"),
             sim.var("_lives"), sim.var("_enemy_no")))
    hold(sim, "O", 0.5); sim.run(0.4)
    dir_left = sim.var("_facing_no")
    check("O gira a esquerda", dir_left != 0,
          "direcao=%d" % dir_left)
    hold(sim, "P", 0.5); sim.run(0.4)
    check("P gira de volta",
          sim.var("_facing_no") != dir_left,
          "direcao=%d" % sim.var("_facing_no"))
    for _ in range(30):
        if sim.var("_facing_no") == 0:
            break
        hold(sim, "P", 0.09); sim.run(0.08)
    hold(sim, "A", 0.8); sim.run(0.3)
    check("A propele (inercia)",
          sim.var("_speed_no") > 0
          or sim.var("_player_y") < 100,
          "vel=%d nave=%d,%d"
          % (sim.var("_speed_no"), sim.var("_player_x"),
             sim.var("_player_y")))
    cols = sim.colors()
    for _ in range(8):
        if sum(1 for c in cols if c > 50) >= 3:
            break
        sim.run(0.7)
        cols = sim.colors()
    check("cores do campo",
          sum(1 for c in cols if c > 50)
          >= (3 if not (MONO or SG6) else 2),
          str(cols))
    hold(sim, "Z", 0.2); sim.run(0.6)
    check("Z hiperespaco", sim.var("_dist_no") >= 1,
          "hiper=%d nave=%d,%d"
          % (sim.var("_dist_no"), sim.var("_player_x"),
             sim.var("_player_y")))
    for _ in range(160):
        if sim.var("_hits_no") >= 1:
            break
        if sim.var("_game_state") != 2:
            break
        aim_fire(sim, False)
    check("M atira e acerta asteroide",
          sim.var("_shots_no") >= 1
          and sim.var("_hits_no") >= 1
          and sim.var("_score") > 0,
          "tiros=%d acertos=%d pontos=%d"
          % (sim.var("_shots_no"), sim.var("_hits_no"),
             sim.var("_score")))
    ok = False
    for _ in range(700):
        if sim.var("_game_state") == 5:
            ok = True
            break
        if sim.var("_game_state") != 2:
            break
        if target_dist(sim) < 20 \
                and sim.var("_timer_no") == 0:
            hold(sim, "Z", 0.15); sim.run(0.3)
        else:
            aim_fire(sim, False)
    check("limpa a onda 1", ok,
          "estado=%d acertos=%d pontos=%d vidas=%d"
          % (sim.var("_game_state"), sim.var("_hits_no"),
             sim.var("_score"), sim.var("_lives")))
    check("asteroides partiram (14 acertos)",
          sim.var("_hits_no") >= 14,
          "acertos=%d" % sim.var("_hits_no"))
    for _ in range(6):
        if sim.var("_game_state") == 2:
            break
        tap(sim, "M"); sim.run(0.8)
    check("M segue para a onda 2",
          sim.var("_game_state") == 2
          and sim.var("_level_no") == 2
          and sim.var("_enemy_no") == 3,
          "onda=%d asteroides=%d"
          % (sim.var("_level_no"), sim.var("_enemy_no")))
    tap_until(sim, "0", 0)
    check("0 volta ao titulo", sim.var("_game_state") == 0)
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    # fim de jogo: recomeca e bate nos
    # asteroides ate acabar as vidas
    tap(sim, "M"); sim.run(1.0)
    check("recomeca para o fim de jogo",
          sim.var("_game_state") == 2
          and sim.var("_level_no") == 1)
    ok = False
    for _ in range(500):
        if sim.var("_game_state") == 6:
            ok = True
            break
        if sim.var("_game_state") != 2:
            break
        aim(sim, False)
        hold(sim, "A", 0.3); sim.run(0.1)
    check("bate ate o fim do jogo", ok,
          "estado=%d mortes=%d vidas=%d"
          % (sim.var("_game_state"), sim.var("_deaths"),
             sim.var("_lives")))
    tap_until(sim, "M", 0)
    check("M volta ao titulo apos o fim",
          sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))

    # joystick: fogo comeca, Y/1 giram,
    # I propele, Q=baixo hiperespaco,
    # fogo atira e acerta
    sim = Sim(); sim.run(3.0)
    tap(sim, "9"); sim.run(1.0)
    check("fogo comeca pelo joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_level_no") == 1
          and sim.var("_enemy_no") == 2)
    hold(sim, "Y", 0.5); sim.run(0.4)
    dir_left = sim.var("_facing_no")
    check("joystick esquerda gira", dir_left != 0,
          "direcao=%d" % dir_left)
    hold(sim, "1", 0.5); sim.run(0.4)
    check("joystick direita gira de volta",
          sim.var("_facing_no") != dir_left,
          "direcao=%d" % sim.var("_facing_no"))
    for _ in range(30):
        if sim.var("_facing_no") == 0:
            break
        hold(sim, "1", 0.09); sim.run(0.08)
    hold(sim, "I", 0.8); sim.run(0.3)
    check("I=cima propele",
          sim.var("_speed_no") > 0
          or sim.var("_player_y") < 100,
          "vel=%d nave=%d,%d"
          % (sim.var("_speed_no"), sim.var("_player_x"),
             sim.var("_player_y")))
    hold(sim, "Q", 0.4); sim.run(0.6)
    check("Q=baixo hiperespaco",
          sim.var("_dist_no") >= 1,
          "hiper=%d" % sim.var("_dist_no"))
    for _ in range(160):
        if sim.var("_hits_no") >= 1:
            break
        if sim.var("_game_state") != 2:
            break
        aim_fire(sim, True)
    check("fogo atira e acerta",
          sim.var("_shots_no") >= 1
          and sim.var("_hits_no") >= 1,
          "tiros=%d acertos=%d"
          % (sim.var("_shots_no"), sim.var("_hits_no")))
    tap_until(sim, "0", 0)
    check("0 volta ao titulo (joystick)",
          sim.var("_game_state") == 0)
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
