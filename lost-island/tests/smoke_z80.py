#!/usr/bin/env python3
"""Smoke LOST ISLAND (substituto de Enshrouded, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores no titulo, ajuda, cadeia espada-urtigas-cobra-telescopio-lenha/polvora-sinal-barco com direcao fechada pelo teclado, fim sem pokes (mordidas do caranguejo), e espada/move/corte pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "lost-island"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/lost-island-sg6-screen.ppm" if SG6 else
    "/tmp/lost-island-mono-screen.ppm" if MONO else
    "/tmp/lost-island-screen.ppm")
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
             "_shield_no", "_rams_no",
             "_cur_player", "_quest_no", "_wood_no",
             "_has_sword", "_has_scope",
             "_has_powder", "_nettles_cut",
             "_snake_alive", "_fire_lit",
             "_snake_x", "_snake_y", "_crab_x",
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


def tap_fast(sim, ch):
    hold(sim, ch, 0.25)
    sim.run(0.35)


def steer(sim, tx, ty, joy=False, order="xy",
          max_iter=400):
    """Direcao fechada: le player_x/y e segura a
    tecla em pulsos curtos ate chegar (tol. 4px).
    Sem pokes; so matriz simulada."""
    left = "Y" if joy else "O"
    right = "1" if joy else "P"
    up = "I" if joy else "A"
    down = "Q" if joy else "Z"
    stuck = 0
    last = None
    for _ in range(max_iter):
        if sim.var("_game_state") != 2:
            sim.run(0.5)
            continue
        x = sim.var("_player_x")
        y = sim.var("_player_y")
        dx = tx - x
        dy = ty - y
        if abs(dx) <= 4 and abs(dy) <= 4:
            return True
        if last == (x, y):
            stuck += 1
        else:
            stuck = 0
            last = (x, y)
        axes = [("x", dx), ("y", dy)]
        if order == "yx":
            axes.reverse()
        moved = False
        for axis, delta in axes:
            if abs(delta) <= 4:
                continue
            if axis == "x":
                hold(sim, right if delta > 0 else left,
                     0.06)
            else:
                hold(sim, down if delta > 0 else up,
                     0.06)
            moved = True
            break
        if not moved:
            return True
        if stuck >= 10:
            # desvia na perpendicular e tenta de novo
            hold(sim, down if dy >= 0 else up, 0.18)
            hold(sim, right if dx >= 0 else left, 0.18)
            stuck = 0
            last = None
    x = sim.var("_player_x")
    y = sim.var("_player_y")
    return abs(tx - x) <= 6 and abs(ty - y) <= 6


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
          and sim.var("_lives") == 3
          and sim.var("_level_no") == 1
          and sim.var("_quest_no") == 0
          and sim.var("_shield_no") > 90,
          "vidas=%d saude=%d x=%d y=%d"
          % (sim.var("_lives"), sim.var("_shield_no"),
             sim.var("_player_x"), sim.var("_player_y")))
    # 1. espada na praia
    ok = steer(sim, 36, 146)
    sim.run(0.5)
    check("pega a espada",
          ok and sim.var("_has_sword") == 1
          and sim.var("_quest_no") == 1
          and sim.var("_score") >= 50,
          "quest=%d pts=%d x=%d"
          % (sim.var("_quest_no"), sim.var("_score"),
             sim.var("_player_x")))
    # move nos dois eixos pelo teclado (O/P/A/Z)
    x0 = sim.var("_player_x")
    hold(sim, "O", 0.6); sim.run(0.3)
    x_left = sim.var("_player_x")
    hold(sim, "P", 0.6); sim.run(0.3)
    x_right = sim.var("_player_x")
    check("teclado esquerda (O) e direita (P)",
          x_left < x0 and x_right > x_left,
          "%d -> %d -> %d" % (x0, x_left, x_right))
    y0 = sim.var("_player_y")
    hold(sim, "A", 0.6); sim.run(0.3)
    y_up = sim.var("_player_y")
    hold(sim, "Z", 0.6); sim.run(0.3)
    y_down = sim.var("_player_y")
    check("teclado sobe (A) e desce (Z)",
          y_up < y0 and y_down > y_up,
          "%d -> %d -> %d" % (y0, y_up, y_down))
    # 2. urtigas: encosta pelo sul e corta com M
    steer(sim, 40, 124)
    steer(sim, 40, 112, order="yx")
    for _ in range(6):
        if sim.var("_nettles_cut") == 1:
            break
        tap_fast(sim, "M")
        steer(sim, 40, 110, order="yx", max_iter=60)
    check("corta as urtigas com M",
          sim.var("_nettles_cut") == 1
          and sim.var("_quest_no") == 2
          and sim.var("_shots_no") >= 1,
          "quest=%d acoes=%d"
          % (sim.var("_quest_no"), sim.var("_shots_no")))
    # 3. cobra na selva: persegue e golpeia com M
    steer(sim, 40, 80, order="yx")
    for _ in range(24):
        if sim.var("_snake_alive") == 0:
            break
        steer(sim, sim.var("_snake_x"),
              sim.var("_snake_y") - 2, max_iter=80)
        tap_fast(sim, "M")
    check("mata a cobra com a espada",
          sim.var("_snake_alive") == 0
          and sim.var("_quest_no") == 3,
          "quest=%d saude=%d pts=%d"
          % (sim.var("_quest_no"), sim.var("_shield_no"),
             sim.var("_score")))
    # 4. telescopio junto ao idolo
    steer(sim, 40, 64, order="yx")
    steer(sim, 92, 52)
    steer(sim, 104, 48)
    sim.run(0.5)
    check("pega o telescopio",
          sim.var("_has_scope") == 1
          and sim.var("_quest_no") >= 4,
          "quest=%d x=%d y=%d"
          % (sim.var("_quest_no"), sim.var("_player_x"),
             sim.var("_player_y")))
    sim.run(1.37)
    _f = sim.var("_frame_no")
    while sim.var("_frame_no") == _f:
        sim.run(0.01)
    sim.run(0.05)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    # 5. lenha x3 e polvora
    steer(sim, 92, 60, order="yx")
    steer(sim, 48, 60)
    steer(sim, 48, 34, order="yx")
    steer(sim, 48, 60, order="yx")
    steer(sim, 16, 60)
    steer(sim, 16, 48, order="yx")
    steer(sim, 16, 64, order="yx")
    steer(sim, 34, 64)
    if sim.var("_wood_no") < 3:
        steer(sim, 84, 64)
        steer(sim, 84, 56, order="yx")
    sim.run(0.5)
    check("lenha 3 e polvora",
          sim.var("_wood_no") == 3
          and sim.var("_has_powder") == 1
          and sim.var("_quest_no") >= 5,
          "lenha=%d polvora=%d quest=%d saude=%d"
          % (sim.var("_wood_no"), sim.var("_has_powder"),
             sim.var("_quest_no"), sim.var("_shield_no")))
    # 6. fogueira de sinal no morro
    steer(sim, 84, 64, order="yx")
    steer(sim, 104, 64)
    steer(sim, 104, 72, order="yx")
    for _ in range(6):
        if sim.var("_fire_lit") == 1:
            break
        tap_fast(sim, "M")
        steer(sim, 104, 72, max_iter=60)
    check("acende o sinal",
          sim.var("_fire_lit") == 1
          and sim.var("_quest_no") >= 6,
          "quest=%d pts=%d"
          % (sim.var("_quest_no"), sim.var("_score")))
    # 7. barco: escapa e comeca a ilha 2
    for _ in range(40):
        if sim.var("_level_no") == 2:
            break
        steer(sim, 104, 146, order="yx", max_iter=30)
    sim.run(0.5)
    check("escapa de barco p/ ilha 2",
          sim.var("_level_no") == 2
          and sim.var("_quest_no") <= 1
          and sim.var("_score") >= 600,
          "ilha=%d quest=%d pts=%d vidas=%d"
          % (sim.var("_level_no"), sim.var("_quest_no"),
             sim.var("_score"), sim.var("_lives")))
    # fim sem pokes: persegue o caranguejo e
    # recebe mordidas ate perder as 3 vidas
    for _ in range(600):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_game_state") != 2:
            sim.run(0.5)
            continue
        steer(sim, sim.var("_crab_x"), 150,
              max_iter=40)
        sim.run(0.35)
    check("fim de jogo sem pokes",
          sim.var("_game_state") == 5
          and sim.var("_deaths") == 3
          and sim.var("_lives") == 0
          and sim.var("_hits_no") >= 7,
          "mortes=%d vidas=%d ilha=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_level_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, move e pega a espada
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3)
    ok = steer(sim, 36, 146, joy=True)
    sim.run(0.5)
    check("joystick pega a espada",
          ok and sim.var("_has_sword") == 1
          and sim.var("_quest_no") == 1,
          "quest=%d x=%d"
          % (sim.var("_quest_no"), sim.var("_player_x")))
    x0 = sim.var("_player_x")
    hold(sim, "Y", 0.6); sim.run(0.3)
    x_left = sim.var("_player_x")
    hold(sim, "1", 0.6); sim.run(0.3)
    x_right = sim.var("_player_x")
    check("joystick esquerda (Y) e direita (1)",
          x_left < x0 and x_right > x_left,
          "%d -> %d -> %d" % (x0, x_left, x_right))
    y0 = sim.var("_player_y")
    hold(sim, "I", 0.6); sim.run(0.3)
    y_up = sim.var("_player_y")
    hold(sim, "Q", 0.6); sim.run(0.3)
    y_down = sim.var("_player_y")
    check("joystick sobe (I) e desce (Q=baixo)",
          y_up < y0 and y_down > y_up,
          "%d -> %d -> %d" % (y0, y_up, y_down))
    # fogo do joystick e a acao: corta urtigas
    steer(sim, 40, 124, joy=True)
    steer(sim, 40, 112, joy=True, order="yx")
    for _ in range(6):
        if sim.var("_nettles_cut") == 1:
            break
        tap_fast(sim, "9")
        steer(sim, 40, 110, joy=True, order="yx",
              max_iter=60)
    check("fogo do joystick corta urtigas",
          sim.var("_nettles_cut") == 1
          and sim.var("_shots_no") >= 1,
          "quest=%d acoes=%d"
          % (sim.var("_quest_no"), sim.var("_shots_no")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap(sim, "T"); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
