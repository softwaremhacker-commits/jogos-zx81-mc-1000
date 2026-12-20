#!/usr/bin/env python3
"""Smoke ADVENTURE (substituto de Where Winds Meet, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: habilidade, ajuda, fim sem espada, bot pega lampiao/espada/chave, os 6 tesouros (cofre incluso) e volta a entrada, joystick com Q=baixo."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "adventure-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/adventure-zx81-sg6-screen.ppm" if SG6 else
    "/tmp/adventure-zx81-mono-screen.ppm" if MONO else
    "/tmp/adventure-zx81-screen.ppm")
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
             "_guard_speed", "_maze_cells", "_room_no",
             "_has_sword", "_has_key", "_has_lamp",
             "_item_room", "_item_state", "_mon_x", "_mon_y",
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


def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value




def set_keys(sim, chars):
    sim.pressed = {line: 0 for line in range(8)}
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def hold_until(sim, ch, fn, attempts=8):
    for _ in range(attempts):
        if fn():
            return True
        hold(sim, ch, 0.6)
        sim.run(0.4)
    return fn()


def can_go(room, dirn, has_key):
    if dirn == 0:
        return room >= 5 and room not in (7, 17, 24)
    if dirn == 1:
        return room < 20 and room not in (2, 12, 19)
    if dirn == 2:
        return room % 5 > 0 and room not in (8, 18)
    if room == 23:
        return bool(has_key)
    return room % 5 < 4 and room not in (7, 17)


def bfs(sim, target):
    start = sim.var("_room_no")
    has_key = sim.var("_has_key")
    prev = {start: None}
    queue = [start]
    while queue:
        room = queue.pop(0)
        if room == target:
            break
        for dirn, delta in ((0, -5), (1, 5), (2, -1), (3, 1)):
            nxt = room + delta
            if 0 <= nxt < 25 and nxt not in prev \
                    and can_go(room, dirn, has_key):
                prev[nxt] = (room, dirn)
                queue.append(nxt)
    if target not in prev:
        return None
    path = []
    room = target
    while prev[room] is not None:
        room, dirn = prev[room][0], prev[room][1]
        path.append(dirn)
    return list(reversed(path))


KEYS = ("O", "P", "A", "Z", "M")
DOOR = {0: (60, 44, "A"), 1: (60, 146, "Z"),
        2: (22, 96, "O"), 3: (98, 96, "P")}


def walk_to(sim, tx, ty, keys=KEYS, loops=220):
    left, right, up, down, fire = keys
    room0 = sim.var("_room_no")
    for _ in range(loops):
        if sim.var("_game_state") != 2:
            break
        if sim.var("_room_no") != room0:
            break
        px, py = sim.var("_player_x"), sim.var("_player_y")
        if abs(px - tx) <= 3 and abs(py - ty) <= 3:
            break
        ks = ""
        if px < tx - 3:
            ks += right
        elif px > tx + 3:
            ks += left
        if py < ty - 3:
            ks += down
        elif py > ty + 3:
            ks += up
        set_keys(sim, ks)
        sim.run(0.12)
    set_keys(sim, "")
    sim.run(0.1)


def go_room(sim, target, keys=KEYS):
    for _attempt in range(6):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_room_no") == target:
            return True
        path = bfs(sim, target)
        if path is None:
            return False
        for dirn in path:
            if sim.var("_game_state") != 2:
                return False
            tx, ty, key = DOOR[dirn]
            if keys != KEYS:
                key = {"A": "I", "Z": "Q",
                       "O": "Y", "P": "1"}[key]
            walk_to(sim, tx, ty, keys)
            room0 = sim.var("_room_no")
            for _ in range(14):
                if sim.var("_room_no") != room0:
                    break
                hold(sim, key, 0.35)
            if sim.var("_room_no") == room0:
                break
    return sim.var("_room_no") == target


def fetch_item(sim, idx, flag):
    for _ in range(5):
        if sim.var(flag):
            return True
        if sim.var("_game_state") != 2:
            return False
        room = arr(sim, "_item_room", idx)
        if not go_room(sim, room):
            continue
        px = (30, 90, 60, 90)[idx]
        py = (124, 124, 52, 64)[idx]
        walk_to(sim, px, py)
        sim.run(0.5)
    return bool(sim.var(flag))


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
    check("A gira habilidade 2-3-1",
          s3 == 3 and s1 == 1,
          "%d %d" % (s3, s1))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # fim de jogo sem pokes: monstro sem espada
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 3
          and sim.var("_room_no") == 0
          and sim.var("_quota_no") == 6,
          "sala=%d" % sim.var("_room_no"))
    for _ in range(8):
        if sim.var("_game_state") == 5:
            break
        mroom = None
        for i in range(8):
            if arr(sim, "_guard_state", i):
                mroom = arr(sim, "_guard_x", i)
                break
        if mroom is None:
            break
        go_room(sim, mroom)
        # espera o monstro alcancar (sem espada)
        for _ in range(40):
            if sim.var("_game_state") != 2 \
                    or sim.var("_room_no") == 0:
                break
            walk_to(sim, sim.var("_mon_x"),
                    sim.var("_mon_y"), loops=20)
            sim.run(0.4)
    check("fim de jogo sem pokes",
          sim.var("_game_state") == 5
          and sim.var("_deaths") >= 3,
          "mortes=%d vidas=%d estado=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_game_state")))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # partida completa: lampiao, espada, chave,
    # 6 tesouros e volta a entrada
    sim = Sim(); sim.run(3.0)
    tap(sim, "A"); sim.run(0.4)
    tap(sim, "A"); sim.run(0.4)
    tap(sim, "M"); sim.run(1.0)
    ok_lamp = fetch_item(sim, 2, "_has_lamp")
    check("pega o lampiao", ok_lamp,
          "sala=%d vidas=%d" % (sim.var("_room_no"),
                                 sim.var("_lives")))
    ok_sword = fetch_item(sim, 0, "_has_sword")
    check("pega a espada", ok_sword,
          "sala=%d" % sim.var("_room_no"))
    ok_key = fetch_item(sim, 1, "_has_key")
    check("pega a chave", ok_key,
          "sala=%d" % sim.var("_room_no"))
    preview_done = False
    for _round in range(4):
        if sim.var("_treasure_got") >= 6:
            break
        for i in range(6):
            if not arr(sim, "_treasure_state", i):
                continue
            room = arr(sim, "_treasure_x", i)
            if go_room(sim, room):
                if not preview_done:
                    sim.run(1.4)
                    save_images(sim, PPM, PREVIEW)
                    preview_done = True
                walk_to(sim, 24 + (i % 3) * 36,
                        58 + (i // 3) * 52)
                sim.run(0.5)
    check("coleta os 6 tesouros",
          sim.var("_treasure_got") >= 6,
          "tesouros=%d pts=%d vidas=%d sala=%d"
          % (sim.var("_treasure_got"), sim.var("_score"),
             sim.var("_lives"), sim.var("_room_no")))
    go_room(sim, 0)
    sim.run(1.0)
    check("volta a entrada e limpa o nivel",
          sim.var("_clues_no") >= 1
          and sim.var("_level_no") >= 2
          and sim.var("_score") >= 600,
          "niveis=%d nivel=%d pts=%d abates=%d"
          % (sim.var("_clues_no"), sim.var("_level_no"),
             sim.var("_score"), sim.var("_hits_no")))
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "T"); sim.run(1.0)
    check("T volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, 1/Y/I/Q (Q=baixo)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3)
    x0 = sim.var("_player_x")
    hold(sim, "1", 0.65); x_right = sim.var("_player_x")
    hold(sim, "Y", 1.1); x_left = sim.var("_player_x")
    check("joystick direita (1) e esquerda (Y)",
          x_right > x0 and x_left < x_right,
          "x %d -> %d -> %d" % (x0, x_right, x_left))
    y0 = sim.var("_player_y")
    hold(sim, "I", 0.65); y_up = sim.var("_player_y")
    hold(sim, "Q", 1.1); y_down = sim.var("_player_y")
    check("joystick sobe (I) e desce (Q=baixo)",
          y_up < y0 and y_down > y_up,
          "y %d -> %d -> %d" % (y0, y_up, y_down))
    hold_until(sim, "9", lambda: sim.var("_shots_no") >= 1)
    check("joystick age (fogo)",
          sim.var("_shots_no") >= 1,
          "acoes=%d" % sim.var("_shots_no"))
    ok_room = go_room(sim, 1, keys=("Y", "1", "I", "Q", "9"))
    check("joystick atravessa porta",
          ok_room and sim.var("_room_no") == 1,
          "sala=%d" % sim.var("_room_no"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "T"); sim.run(1.0)
    check("T volta ao titulo (joystick)",
          sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
