#!/usr/bin/env python3
"""Smoke ROBBERS OF THE LOST TOMB (substituto de Dark Souls, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: piloto automatico em malha fechada faz BFS nas 100 salas, recolhe as 4 tabuletas e sai pela entrada."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "robbers"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/robbers-sg6-screen.ppm" if SG6 else
    "/tmp/robbers-mono-screen.ppm" if MONO else
    "/tmp/robbers-screen.ppm")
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
             "_player_x", "_player_y", "_room_x",
             "_room_y", "_tab_room", "_tab_x",
             "_tab_y", "_tab_got", "_hazard_type",
             "_hazard_x", "_hazard_y", "_pit_on",
             "_pit_x", "_pit_y", "_rooms_visited",
             "_ghosts_eaten", "_deaths", "_boosts",
             "_end_reason", "_control_joystick_mode",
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


def hold(sim, chars, sec=0.1):
    for line in sim.pressed:
        sim.pressed[line] = 0
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for line in sim.pressed:
        sim.pressed[line] = 0


KB = {"up": "K", "down": "S", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def arr(sim, name, i):
    return int.from_bytes(
        sim.m.memory[symbols[name] + 2 * i:
                     symbols[name] + 2 * i + 2],
        "little", signed=True)


def next_dir(sim, target_room):
    """BFS na grade 10x10; devolve direcao da proxima sala."""
    start = sim.var("_room_y") * 10 + sim.var("_room_x")
    if start == target_room:
        return None
    prev = {start: None}
    queue = [start]
    while queue:
        cur = queue.pop(0)
        cx, cy = cur % 10, cur // 10
        for d, nx, ny in (("up", cx, cy - 1), ("down", cx, cy + 1),
                          ("left", cx - 1, cy), ("right", cx + 1, cy)):
            if 0 <= nx < 10 and 0 <= ny < 10:
                nid = ny * 10 + nx
                if nid not in prev:
                    prev[nid] = (cur, d)
                    queue.append(nid)
    node = target_room
    while prev[node][0] != start:
        node = prev[node][0]
    return prev[node][1]


DOOR = {"up": (30, 9), "down": (30, 36),
        "left": (4, 23), "right": (56, 23)}


def steer(sim, keys, tx, ty):
    """Um passo em direcao a (tx,ty), desviando do poco
    e chicoteando perigo colado. Sem pokes."""
    px, py = sim.var("_player_x"), sim.var("_player_y")
    ht = sim.var("_hazard_type")
    if ht in (1, 3):
        hx, hy = sim.var("_hazard_x"), sim.var("_hazard_y")
        if abs(hx - px) <= 6 and abs(hy - py) <= 3:
            # encara o perigo e chicoteia
            if hx > px:
                hold(sim, [keys["right"]], 0.05)
            elif hx < px:
                hold(sim, [keys["left"]], 0.05)
            hold(sim, [keys["fire"]], 0.15)
            hold(sim, [], 0.1)
            return
    chars = []
    if px < tx:
        chars.append(keys["right"])
    elif px > tx:
        chars.append(keys["left"])
    if py < ty:
        chars.append(keys["down"])
    elif py > ty:
        chars.append(keys["up"])
    # desvio do poco: se o passo cai no poco, contorna
    if sim.var("_pit_on"):
        pitx, pity = sim.var("_pit_x"), sim.var("_pit_y")
        nx = px + (1 if px < tx else -1 if px > tx else 0)
        ny = py + (1 if py < ty else -1 if py > ty else 0)
        if pitx - 1 <= nx + 1 <= pitx + 5 and pity - 1 <= ny + 1 <= pity + 3:
            chars = [keys["up"] if py <= pity else keys["down"]]
    hold(sim, chars, 0.07)


def autopilot(sim, keys, want_tablets, max_steps=6000,
              shot=None):
    """Malha fechada: BFS entre salas + direcao as portas.
    Sem pokes. Para ao juntar want_tablets (ou vencer,
    se want_tablets>=4 e voltar a entrada)."""
    shot_done = False
    for step in range(max_steps):
        if sim.var("_game_state") == 5:
            return sim.var("_end_reason") == 2, shot_done
        if sim.var("_game_state") != 2:
            return False, shot_done
        tabs = sim.var("_ghosts_eaten")
        if tabs >= want_tablets and want_tablets < 4:
            return True, shot_done
        in_tab_room = any(
            not arr(sim, "_tab_got", i)
            and arr(sim, "_tab_room", i)
            == sim.var("_room_y") * 10 + sim.var("_room_x")
            for i in range(4))
        if shot and not shot_done and in_tab_room:
            for _ in range(8):   # entra na sala p/ a foto
                steer(sim, keys, tx, ty)
            sim.run(0.4)
            save_images(sim, PPM, PREVIEW)
            shot_done = True
        if tabs >= 4:
            target_room, tx, ty = 0, 30, 10
        else:
            # tabuleta nao recolhida mais perto (Manhattan)
            rx, ry = sim.var("_room_x"), sim.var("_room_y")
            best, bestd = None, 999
            for i in range(4):
                if arr(sim, "_tab_got", i):
                    continue
                room = arr(sim, "_tab_room", i)
                d = abs(room % 10 - rx) + abs(room // 10 - ry)
                if d < bestd:
                    best, bestd = i, d
            target_room = arr(sim, "_tab_room", best)
            tx, ty = arr(sim, "_tab_x", best), arr(sim, "_tab_y", best)
        d = next_dir(sim, target_room)
        if d is None:
            steer(sim, keys, tx, ty)
        else:
            dx, dy = DOOR[d]
            px, py = sim.var("_player_x"), sim.var("_player_y")
            # alinha no vao da porta antes de atravessar
            if d in ("up", "down") and not (29 <= px <= 32):
                steer(sim, keys, 30, py)
            elif d in ("left", "right") and not (22 <= py <= 25):
                steer(sim, keys, px, 23)
            else:
                hold(sim, [keys[d]], 0.07)
    return False, shot_done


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
    check("A gira nivel 1-2-3 (de 10)",
          (s2, s3) == (2, 3), "%d %d" % (s2, s3))
    for _ in range(8):
        tap(sim, "A", sec=0.4); sim.run(1.0)
    check("A volta ao nivel 1 apos o 10",
          sim.var("_skill_mode") == 1,
          "nivel=%d" % sim.var("_skill_mode"))
    tap(sim, "H", sec=0.4); sim.run(1.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M", sec=0.4); sim.run(0.3)
    check("inicio pelo teclado, 3 vidas, entrada",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 3
          and sim.var("_room_x") == 0
          and sim.var("_room_y") == 0
          and sim.var("_ghosts_eaten") == 0,
          "vidas=%d sala=%d,%d tabuletas=%s"
          % (sim.var("_lives"), sim.var("_room_x"),
             sim.var("_room_y"),
             [arr(sim, "_tab_room", i) for i in range(4)]))
    # quatro direcoes pelo teclado
    x0, y0 = sim.var("_player_x"), sim.var("_player_y")
    hold(sim, ["L"], 0.8)
    check("L anda para a direita",
          sim.var("_player_x") > x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    hold(sim, ["S"], 0.8)
    check("S desce", sim.var("_player_y") > y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x1 = sim.var("_player_x")
    hold(sim, ["A"], 0.8)
    check("A anda para a esquerda",
          sim.var("_player_x") < x1,
          "x %d->%d" % (x1, sim.var("_player_x")))
    y1 = sim.var("_player_y")
    hold(sim, ["K"], 0.8)
    check("K sobe", sim.var("_player_y") < y1,
          "y %d->%d" % (y1, sim.var("_player_y")))
    # expedicao completa em malha fechada (com reinicios
    # se os perigos custarem as 3 vidas)
    won = False
    shot = False
    for attempt in range(5):
        if sim.var("_game_state") == 5:
            tap(sim, "M", sec=0.4); sim.run(1.0)
            tap(sim, "M", sec=0.4); sim.run(0.3)
        won, shot = autopilot(sim, KB, 4, shot=True)
        if won:
            break
    check("4 tabuletas e saida: venceu",
          won and sim.var("_ghosts_eaten") == 4
          and sim.var("_score") >= 1500
          and sim.var("_rooms_visited") >= 5,
          "tab=%d pts=%d salas=%d vidas=%d mortes=%d chicote=%d"
          % (sim.var("_ghosts_eaten"), sim.var("_score"),
             sim.var("_rooms_visited"), sim.var("_lives"),
             sim.var("_deaths"), sim.var("_boosts")))
    if not shot:
        save_images(sim, PPM, PREVIEW)
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    sim.run(2.0)
    tap(sim, "M", sec=0.6); sim.run(2.0)
    check("M volta ao titulo apos vencer",
          sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    # joystick: fogo comeca, Q e o baixo, 1 tabuleta
    sim = Sim(); sim.run(3.0); tap(sim, "9", sec=0.4)
    sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    x0, y0 = sim.var("_player_x"), sim.var("_player_y")
    hold(sim, ["1"], 0.8)
    check("joystick direita anda",
          sim.var("_player_x") > x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    hold(sim, ["Q"], 0.8)          # Q = baixo do joystick 1
    check("Q (baixo do joystick) desce",
          sim.var("_player_y") > y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x1 = sim.var("_player_x")
    hold(sim, ["Y"], 0.8)
    check("joystick esquerda anda",
          sim.var("_player_x") < x1,
          "x %d->%d" % (x1, sim.var("_player_x")))
    y1 = sim.var("_player_y")
    hold(sim, ["I"], 0.8)
    check("joystick cima sobe",
          sim.var("_player_y") < y1,
          "y %d->%d" % (y1, sim.var("_player_y")))
    got = False
    for attempt in range(5):
        if sim.var("_game_state") == 5:
            tap(sim, "9", sec=0.4); sim.run(1.0)
            tap(sim, "9", sec=0.4); sim.run(0.3)
        got, _ = autopilot(sim, JOY, 1)
        if got:
            break
    check("joystick recolhe 1 tabuleta",
          got and sim.var("_score") >= 250,
          "tab=%d pts=%d salas=%d vidas=%d"
          % (sim.var("_ghosts_eaten"), sim.var("_score"),
             sim.var("_rooms_visited"), sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
