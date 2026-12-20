#!/usr/bin/env python3
"""Smoke RUN A RAILROAD (substituto de Denshattack, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, mover nas 4 direcoes, embarque em estacao com turbo e sinal direcional parando trem desgovernado pelo teclado, piloto embarcando em 6 estacoes ate completar a rota, fim de jogo por colisao; o mesmo pelo joystick (Q=desce, fogo sinaliza)."""


import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "run-a-railroad"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/run-a-railroad-sg6-screen.ppm" if SG6 else
    "/tmp/run-a-railroad-mono-screen.ppm" if MONO else
    "/tmp/run-a-railroad-screen.ppm")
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
             "_timer_no", "_cross_no", "_exit_open",
             "_phase_no", "_kills_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player", "_exit_x", "_exit_y",
             "_treasure_left", "_facing_no", "_guard_no",
             "_reveal_no", "_lamp_left",
             "_target_y", "_guard_x", "_guard_y",
             "_guard_state", "_treasure_x", "_treasure_y",
             "_treasure_state", "_clues_no", "_speed_no", "_dist_no", "_scroll_no",
             "_guard_speed", "_maze_cells", "_curve_no",
             "_curve_target", "_seg_no", "_spawn_no",
             "_invuln_no", "_boost_no", "_ball_vx", "_ball_vy",
             "_swing_no", "_pause_no", "_runs_last",
             "_stance_no", "_advance_no",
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


def act(sim, ch, fn=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(40):
        sim.run(0.05)
        if fn is not None and fn(sim):
            break
        if fn is None:
            break
    sim.pressed[line] &= ~mask
    sim.run(0.30)


KB = {"left": "O", "right": "P", "up": "A", "down": "Z",
      "fire": "M"}
JOY = {"left": "Y", "right": "1", "up": "I", "down": "Q",
       "fire": "9"}


def arr(sim, name, i):
    v = (sim.m.memory[symbols[name] + 2 * i]
         | sim.m.memory[symbols[name] + 2 * i + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def enemies(sim):
    return [(arr(sim, "_guard_x", i), arr(sim, "_guard_y", i))
            for i in range(4) if arr(sim, "_guard_state", i)]


def stations(sim):
    return [(arr(sim, "_treasure_x", i),
             arr(sim, "_treasure_y", i))
            for i in range(3)
            if arr(sim, "_treasure_state", i)]


def set_keys(sim, chars):
    for line in sim.pressed:
        sim.pressed[line] = 0
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def release(sim):
    set_keys(sim, "")


def steer(sim, keys, tx, ty):
    px = sim.var("_player_x")
    py = sim.var("_player_y")
    chars = ""
    if py > ty + 2:
        chars += keys["up"]
    elif py < ty - 2:
        chars += keys["down"]
    if px < tx - 2:
        chars += keys["right"]
    elif px > tx + 2:
        chars += keys["left"]
    return chars


def pilot_station(sim, keys, max_sec=300):
    """Dirige ate a estacao mais proxima."""
    start = sim.var("_treasure_got")
    t = 0.0
    while t < max_sec and sim.var("_game_state") == 2:
        if sim.var("_treasure_got") > start:
            break
        if sim.var("_phase_no") != 0:
            release(sim); sim.run(0.5); t += 0.5; continue
        px = sim.var("_player_x"); py = sim.var("_player_y")
        fs = stations(sim)
        if not fs:
            sim.run(0.3); t += 0.3; continue
        fx, fy = min(fs, key=lambda s: abs(s[0] - px)
                     + abs(s[1] - py))
        chars = steer(sim, keys, fx, fy)
        if sim.var("_invuln_no") == 0:
            for ex, ey in enemies(sim):
                if abs(ex - px) < 24 and abs(ey - py) < 14:
                    chars = (keys["down"] if py < 100
                             else keys["up"])
                    break
        set_keys(sim, chars)
        sim.run(0.12); t += 0.12
    release(sim)
    return sim.var("_treasure_got") > start


def pilot_signal(sim, keys, max_sec=300):
    """Alinha num eixo com o trem mais proximo,
    vira o sinal para ele e sinaliza (direcional)."""
    start = sim.var("_hits_no")
    t = 0.0
    while t < max_sec and sim.var("_game_state") == 2:
        if sim.var("_hits_no") > start:
            break
        if sim.var("_level_no") >= 2:
            break
        if sim.var("_phase_no") != 0:
            release(sim); sim.run(0.5); t += 0.5; continue
        px = sim.var("_player_x"); py = sim.var("_player_y")
        foes = enemies(sim)
        if not foes:
            sim.run(0.3); t += 0.3; continue
        ex, ey = min(foes, key=lambda e: abs(e[0] - px)
                     + abs(e[1] - py))
        dx = ex - px; dy = ey - py
        if abs(dx) >= abs(dy):
            if abs(dy) > 4:
                chars = keys["down"] if dy > 0 else keys["up"]
            else:
                chars = (keys["right"] if dx > 0
                         else keys["left"]) + keys["fire"]
                if abs(dx) < 26:
                    # recua mantendo o sinal: sinaliza parado
                    chars = keys["fire"]
                    if sim.var("_facing_no") != (0 if dx > 0 else 1):
                        chars = (keys["right"] if dx > 0
                                 else keys["left"])
        else:
            if abs(dx) > 4:
                chars = keys["right"] if dx > 0 else keys["left"]
            else:
                chars = (keys["down"] if dy > 0
                         else keys["up"]) + keys["fire"]
                if abs(dy) < 22:
                    chars = keys["fire"]
                    if sim.var("_facing_no") != (3 if dy > 0 else 2):
                        chars = (keys["down"] if dy > 0
                                 else keys["up"])
        set_keys(sim, chars)
        sim.run(0.10); t += 0.10
    release(sim)
    return sim.var("_hits_no") > start or sim.var("_level_no") >= 2


def pilot_level(sim, keys, max_sec=900):
    t = 0.0
    while t < max_sec and sim.var("_game_state") == 2:
        if sim.var("_level_no") >= 2:
            break
        pilot_station(sim, keys, max_sec=180)
        t += 10
    release(sim)
    return sim.var("_level_no") >= 2


def pilot_suicide(sim, keys, max_sec=600):
    """Dirige ate colidir com trens, sem sinalizar."""
    t = 0.0
    while t < max_sec and sim.var("_game_state") == 2:
        if sim.var("_phase_no") != 0:
            release(sim); sim.run(0.5); t += 0.5; continue
        px = sim.var("_player_x"); py = sim.var("_player_y")
        foes = enemies(sim)
        if not foes:
            sim.run(0.3); t += 0.3; continue
        ex, ey = min(foes, key=lambda e: abs(e[0] - px)
                     + abs(e[1] - py))
        if sim.var("_invuln_no") > 0:
            chars = steer(sim, keys, ex, ey)
        else:
            chars = steer(sim, keys, ex, ey)
        set_keys(sim, chars)
        sim.run(0.12); t += 0.12
    release(sim)
    return sim.var("_game_state") == 5


def main():
    # preview do jogo numa instancia separada
    psim = Sim(); psim.run(3.0)
    tap(psim, "M"); psim.run(1.0)
    set_keys(psim, "PM")
    psim.run(0.7)
    release(psim)
    for _ in range(900):
        px = psim.var("_player_x") + 4
        py = psim.var("_player_y") + 4
        if SG6:
            vis = psim.pixel(px // 2, py // 4) == 1
        elif MONO:
            vis = psim.pixel(px * 2, py) == 0
        else:
            vis = psim.pixel(px, py) == 1
        if SG6:
            top = sum(1 for yy in range(8) for xx in range(64)
                      if psim.pixel(xx, yy) != 4)
            header_ok = top > 60
        elif MONO:
            top = sum(1 for yy in range(32) for xx in range(256)
                      if psim.pixel(xx, yy) == 0)
            tail = sum(1 for yy in range(16, 32)
                       for xx in range(192, 256)
                       if psim.pixel(xx, yy) == 0)
            header_ok = top > 500 and tail > 120
        else:
            top = sum(1 for yy in range(32) for xx in range(128)
                      if psim.pixel(xx, yy) != 2)
            tail = sum(1 for yy in range(16, 32)
                       for xx in range(96, 128)
                       if psim.pixel(xx, yy) == 3)
            header_ok = top > 600 and tail > 100
        if SG6:
            field = sum(1 for yy in range(8, 40)
                        for xx in range(64)
                        if psim.pixel(xx, yy) != 4)
            field_ok = field > 60
        elif MONO:
            field = sum(1 for yy in range(32, 160)
                        for xx in range(256)
                        if psim.pixel(xx, yy) == 0)
            field_ok = field > 180
        else:
            field = sum(1 for yy in range(32, 160)
                        for xx in range(128)
                        if psim.pixel(xx, yy) == 3)
            field_ok = field > 50
        if vis and enemies(psim) and header_ok and field_ok:
            break
        psim.run(0.013)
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
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_quota_no") == 6,
          "vidas=%d nivel=%d quota=%d"
          % (sim.var("_lives"), sim.var("_level_no"),
             sim.var("_quota_no")))
    y0 = sim.var("_player_y")
    act(sim, "A", lambda s: s.var("_player_y") < y0 - 8)
    y_up = sim.var("_player_y"); f_up = sim.var("_facing_no")
    act(sim, "Z", lambda s: s.var("_player_y") > y_up + 8)
    y_down = sim.var("_player_y"); f_down = sim.var("_facing_no")
    x0 = sim.var("_player_x")
    act(sim, "P", lambda s: s.var("_player_x") > x0 + 8)
    x_right = sim.var("_player_x")
    act(sim, "O", lambda s: s.var("_player_x") < x_right - 8)
    x_left = sim.var("_player_x")
    check("teclado move A/Z/O/P e vira sinal",
          y_up < y0 - 8 and y_down > y_up + 8
          and x_right > x0 + 8 and x_left < x_right - 8
          and f_up == 2 and f_down == 3,
          "y %d->%d->%d x %d->%d->%d sinal %d/%d"
          % (y0, y_up, y_down, x0, x_right, x_left,
             f_up, f_down))
    check("estacao e turbo (teclado)",
          pilot_station(sim, KB)
          and sim.var("_clues_no") >= 1,
          "estacoes=%d turbos=%d pontos=%d"
          % (sim.var("_treasure_got"), sim.var("_clues_no"),
             sim.var("_score")))
    check("sinal direcional para trem (teclado)",
          pilot_signal(sim, KB),
          "sinais=%d pontos=%d disparos=%d"
          % (sim.var("_hits_no"), sim.var("_score"),
             sim.var("_shots_no")))
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    pilot_level(sim, KB)
    sim.run(2.0)
    check("rota completa (teclado, 6 estacoes)",
          sim.var("_level_no") >= 2
          and sim.var("_treasure_got") >= 6
          and sim.var("_score") > 1200,
          "nivel=%d estacoes=%d pontos=%d vidas=%d mortes=%d"
          % (sim.var("_level_no"), sim.var("_treasure_got"),
             sim.var("_score"), sim.var("_lives"),
             sim.var("_deaths")))
    pilot_suicide(sim, KB)
    sim.run(1.5)
    check("fim de jogo por colisao (teclado)",
          sim.var("_game_state") == 5
          and sim.var("_lives") == 0
          and sim.var("_deaths") >= 3,
          "estado=%d vidas=%d mortes=%d pontos=%d"
          % (sim.var("_game_state"), sim.var("_lives"),
             sim.var("_deaths"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, I sobe, Q desce, Y/1 lados
    sim = Sim(); sim.run(3.0)
    tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3
          and sim.var("_quota_no") == 6)
    y0 = sim.var("_player_y")
    act(sim, "I", lambda s: s.var("_player_y") < y0 - 8)
    y_up = sim.var("_player_y")
    act(sim, "Q", lambda s: s.var("_player_y") > y_up + 8)
    y_down = sim.var("_player_y")
    x0 = sim.var("_player_x")
    act(sim, "1", lambda s: s.var("_player_x") > x0 + 8)
    x_right = sim.var("_player_x")
    act(sim, "Y", lambda s: s.var("_player_x") < x_right - 8)
    x_left = sim.var("_player_x")
    check("joystick move I/Q=desce/Y/1",
          y_up < y0 - 8 and y_down > y_up + 8
          and x_right > x0 + 8 and x_left < x_right - 8,
          "y %d->%d->%d x %d->%d->%d"
          % (y0, y_up, y_down, x0, x_right, x_left))
    ok = pilot_signal(sim, JOY)
    check("sinal direcional pelo joystick",
          ok and sim.var("_hits_no") >= 1
          and sim.var("_game_state") == 2,
          "sinais=%d pontos=%d vidas=%d"
          % (sim.var("_hits_no"), sim.var("_score"),
             sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap_until(sim, "T", 0)
    check("T volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
