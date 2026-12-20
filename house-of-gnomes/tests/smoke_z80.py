#!/usr/bin/env python3
"""Smoke HOUSE OF GNOMES (substituto de Final Fantasy VII Rebirth, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores no titulo, ajuda, move O/P/A/Z, navega pela casa ate uma gema pelo teclado, fim de jogo sem pokes, e navega/move pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "house-of-gnomes"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/house-of-gnomes-sg6-screen.ppm" if SG6 else
    "/tmp/house-of-gnomes-mono-screen.ppm" if MONO else
    "/tmp/house-of-gnomes-screen.ppm")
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
             "_timer_no", "_cross_no", "_safe_up", "_room_row", "_player_col",
             "_gems_left", "_door_open",
             "_cur_player",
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


def step_tap(sim, ch):
    hold(sim, ch, 0.18)
    sim.run(0.30)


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


# mapa do nivel 1 (espelho das paredes do fonte)
GAP_V = [2, 7, 3]
GAP_H = [2, 6, 10, 13]
GEMS = [(1, 1), (6, 1), (14, 2),
        (1, 6), (10, 7), (14, 8)]


def wall(col, row):
    if col <= 0 or col >= 15 or row <= 0 or row >= 9:
        return True
    for i in range(3):
        if col == 4 + i * 4 and row != GAP_V[i] \
                and row != 5:
            return True
    if row == 5:
        return col not in GAP_H
    return False


def bfs_step(start):
    """Primeiro passo BFS ate a gema mais perto."""
    from collections import deque
    q = deque([start])
    prev = {start: None}
    while q:
        cur = q.popleft()
        if cur in GEMS and cur != start:
            node = cur
            while prev[node] != start:
                node = prev[node]
            return node
        for dc, dr in ((-1, 0), (0, -1),
                       (1, 0), (0, 1)):
            nxt = (cur[0] + dc, cur[1] + dr)
            if nxt not in prev \
                    and not wall(nxt[0], nxt[1]):
                prev[nxt] = cur
                q.append(nxt)
    return None


def fetch_gem(sim, keys):
    """Anda ate recolher uma gema. Sem pokes;
    se um gnomo pegar no caminho, espera o
    renascimento e tenta de novo."""
    left, right, up, down = keys
    for _ in range(80):
        if sim.var("_hits_no") >= 1:
            return True
        if sim.var("_game_state") != 2:
            if not wait_state(sim, 2, max_sec=20):
                return False
            continue
        pos = (sim.var("_player_col"),
               sim.var("_room_row"))
        nxt = bfs_step(pos)
        if nxt is None:
            return False
        if nxt[0] < pos[0]:
            step_tap(sim, left)
        elif nxt[0] > pos[0]:
            step_tap(sim, right)
        elif nxt[1] < pos[1]:
            step_tap(sim, up)
        else:
            step_tap(sim, down)
    return sim.var("_hits_no") >= 1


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
          and sim.var("_player_col") == 2
          and sim.var("_room_row") == 8
          and sim.var("_gems_left") == 6
          and sim.var("_time_left") > 0,
          "vidas=%d tempo=%d pos=%d,%d"
          % (sim.var("_lives"), sim.var("_time_left"),
             sim.var("_player_col"),
             sim.var("_room_row")))
    step_tap(sim, "O"); c_left = sim.var("_player_col")
    step_tap(sim, "P"); c_right = sim.var("_player_col")
    check("teclado esquerda (O) e direita (P)",
          c_left == 1 and c_right == 2,
          "%d -> %d" % (c_left, c_right))
    step_tap(sim, "A"); r_up = sim.var("_room_row")
    step_tap(sim, "Z"); r_down = sim.var("_room_row")
    check("teclado sobe (A) e desce (Z)",
          r_up == 7 and r_down == 8,
          "fileira %d -> %d" % (r_up, r_down))
    ok_gem = fetch_gem(sim, ("O", "P", "A", "Z"))
    check("gema recolhida pelo teclado",
          ok_gem and sim.var("_score") >= 100
          and sim.var("_gems_left") <= 5
          and sim.var("_shots_no") >= 5,
          "passos=%d gemas=%d pts=%d mortes=%d"
          % (sim.var("_shots_no"), sim.var("_hits_no"),
             sim.var("_score"), sim.var("_deaths")))
    sim.run(2.37)
    _f = sim.var("_frame_no")
    while sim.var("_frame_no") == _f:
        sim.run(0.01)
    sim.run(0.05)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    # parado na casa, gnomos/tempo esgotam as vidas
    ok_end = wait_state(sim, 5, max_sec=300)
    check("fim de jogo sem pokes",
          ok_end and sim.var("_deaths") >= 3
          and sim.var("_lives") == 0
          and sim.var("_hits_no") >= 1
          and sim.var("_score") >= 100,
          "mortes=%d vidas=%d nivel=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_level_no"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, Y/1 movem, I sobe, Q desce
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 3)
    step_tap(sim, "Y"); c_left = sim.var("_player_col")
    step_tap(sim, "1"); c_right = sim.var("_player_col")
    check("joystick esquerda (Y) e direita (1)",
          c_left == 1 and c_right == 2,
          "%d -> %d" % (c_left, c_right))
    step_tap(sim, "I"); r_up = sim.var("_room_row")
    step_tap(sim, "Q"); r_down = sim.var("_room_row")
    check("joystick sobe (I) e desce (Q=baixo)",
          r_up == 7 and r_down == 8,
          "fileira %d -> %d" % (r_up, r_down))
    ok_gem = fetch_gem(sim, ("Y", "1", "I", "Q"))
    check("gema recolhida pelo joystick",
          ok_gem and sim.var("_score") >= 100,
          "passos=%d gemas=%d pts=%d mortes=%d"
          % (sim.var("_shots_no"), sim.var("_hits_no"),
             sim.var("_score"), sim.var("_deaths")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    wait_state(sim, 2, max_sec=20)
    st0 = sim.var("_game_state")
    hold(sim, "T", 1.2); sim.run(1.0)
    check("T volta ao titulo", sim.var("_game_state") == 0,
          "antes=%d depois=%d vidas=%d mortes=%d"
          % (st0, sim.var("_game_state"),
             sim.var("_lives"), sim.var("_deaths")))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
