#!/usr/bin/env python3
"""Smoke INHERITANCE (substituto de Civilization VII, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: nivel no titulo, ajuda, mercado O/P/A/Z/M (compra, venda, cassino), meta e heranca da mansao, 3 pistas e formula por BFS, producao e vitoria, derrota sem investir, e vitoria pelo joystick (Q=baixo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "inheritance"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/inheritance-sg6-screen.ppm" if SG6 else
    "/tmp/inheritance-mono-screen.ppm" if MONO else
    "/tmp/inheritance-screen.ppm")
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
             "_timer_no", "_cross_no", "_safe_up",
             "_phase_no", "_kills_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player", "_clues_no",
             "_cursor_no", "_week_no", "_cash_k",
             "_worth_k", "_units_total", "_moves_no",
             "_trades_no",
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



def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def wall(cx, cy):
    if cx <= 0 or cx >= 15 or cy <= 0 or cy >= 11:
        return True
    if cx == 4 and 2 <= cy <= 8 and cy != 5:
        return True
    if cx == 11 and 3 <= cy <= 9 and cy != 6:
        return True
    if cy == 6 and 6 <= cx <= 9 and cx != 8:
        return True
    if cy == 3 and 6 <= cx <= 8:
        return True
    if cy == 9 and 6 <= cx <= 7:
        return True
    return False


def bfs(start, goal):
    from collections import deque
    q = deque([start])
    prev = {start: None}
    while q:
        c = q.popleft()
        if c == goal:
            break
        for d in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (c[0] + d[0], c[1] + d[1])
            if n not in prev and not wall(*n):
                prev[n] = c
                q.append(n)
    if goal not in prev:
        return []
    path = []
    c = goal
    while c:
        path.append(c)
        c = prev[c]
    return path[::-1]


def goto_cursor(sim, down, up, row):
    for _ in range(12):
        if sim.var("_cursor_no") == row:
            return True
        if sim.var("_cursor_no") < row:
            hop_tap(sim, down)
        else:
            hop_tap(sim, up)
    return sim.var("_cursor_no") == row


def market_win(sim, keys):
    """Compra quase tudo em ACOES e avanca
    as semanas ate herdar a mansao.
    Sem pokes, como um jogador."""
    left, right, up, down, fire = keys
    if not goto_cursor(sim, down, up, 0):
        return False
    for _ in range(8):
        hop_tap(sim, right)
    if not goto_cursor(sim, down, up, 6):
        return False
    for _ in range(30):
        if sim.var("_phase_no") == 2:
            return True
        if sim.var("_game_state") != 2:
            return False
        hop_tap(sim, fire)
    return sim.var("_phase_no") == 2


def manor_route(sim, keys):
    """3 pistas, formula e volta ao
    escritorio por BFS (mesmas paredes
    do jogo). Sem pokes."""
    left, right, up, down, fire = keys
    goals = [(1, 1), (8, 5), (14, 10),
             (14, 1), (1, 10)]
    for goal in goals:
        for _ in range(80):
            start = (sim.var("_cell_x"),
                     sim.var("_cell_y"))
            if start == goal:
                break
            if sim.var("_game_state") != 2:
                return False
            path = bfs(start, goal)
            if len(path) < 2:
                return False
            nx, ny = path[1]
            if nx < start[0]:
                hop_tap(sim, left)
            elif nx > start[0]:
                hop_tap(sim, right)
            elif ny < start[1]:
                hop_tap(sim, up)
            else:
                hop_tap(sim, down)
        if (sim.var("_cell_x"), sim.var("_cell_y")) != goal:
            return False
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
    tap(sim, "A"); sim.run(0.6); s3 = sim.var("_skill_mode")
    q3 = sim.var("_quota_no")
    tap(sim, "A"); sim.run(0.6); s1 = sim.var("_skill_mode")
    q1 = sim.var("_quota_no")
    tap(sim, "A"); sim.run(0.6)
    check("A gira nivel/meta 2-3-1-2",
          s3 == 3 and s1 == 1
          and sim.var("_skill_mode") == 2
          and q3 == 150 and q1 == 60
          and sim.var("_quota_no") == 100,
          "%d/%d %d/%d %d/%d"
          % (s3, q3, s1, q1, sim.var("_skill_mode"),
             sim.var("_quota_no")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_phase_no") == 1
          and sim.var("_week_no") == 1
          and sim.var("_cash_k") == 10
          and sim.var("_worth_k") == 10
          and sim.var("_quota_no") == 100
          and sim.var("_time_left") > 0,
          "caixa=%dK valor=%dK semana=%d"
          % (sim.var("_cash_k"), sim.var("_worth_k"),
             sim.var("_week_no")))
    hop_tap(sim, "Z"); c_down = sim.var("_cursor_no")
    hop_tap(sim, "A"); c_up = sim.var("_cursor_no")
    check("teclado desce (Z) e sobe (A) no mercado",
          c_down == 1 and c_up == 0,
          "cursor %d -> %d" % (c_down, c_up))
    hop_tap(sim, "P")
    u_buy = sim.var("_units_total")
    cash_buy = sim.var("_cash_k")
    check("teclado compra (P)",
          u_buy > 0 and cash_buy < 10
          and sim.var("_trades_no") == 1,
          "unidades=%d caixa=%dK" % (u_buy, cash_buy))
    hop_tap(sim, "O")
    check("teclado vende (O)",
          sim.var("_units_total") < u_buy
          and sim.var("_cash_k") > cash_buy
          and sim.var("_trades_no") == 2,
          "unidades=%d caixa=%dK"
          % (sim.var("_units_total"), sim.var("_cash_k")))
    goto_cursor(sim, "Z", "A", 4)
    shots0 = sim.var("_shots_no")
    hop_tap(sim, "M")
    check("cassino com M",
          sim.var("_cursor_no") == 4
          and sim.var("_shots_no") > shots0,
          "caixa=%dK valor=%dK"
          % (sim.var("_cash_k"), sim.var("_worth_k")))
    sim.run(3.37)
    _f = sim.var("_frame_no")
    while sim.var("_frame_no") == _f:
        sim.run(0.01)
    sim.run(0.05)
    save_images(sim, PPM, PREVIEW)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    ok_market = market_win(sim, ("O", "P", "A", "Z", "M"))
    sim.run(2.5)  # desenho da mansao
    check("meta e heranca da mansao (teclado)",
          ok_market and sim.var("_phase_no") == 2
          and sim.var("_cross_no") == 1
          and sim.var("_worth_k") >= 100
          and sim.var("_cash_k") >= 100
          and sim.var("_week_no") <= 26
          and sim.var("_cell_x") == 1
          and sim.var("_cell_y") == 10,
          "valor=%dK semana=%d caixa=%dK"
          % (sim.var("_worth_k"), sim.var("_week_no"),
             sim.var("_cash_k")))
    ok_manor = manor_route(sim, ("O", "P", "A", "Z", "M"))
    check("3 pistas, formula e escritorio",
          ok_manor and sim.var("_clues_no") == 3
          and sim.var("_treasure_got") == 1
          and sim.var("_cell_x") == 1
          and sim.var("_cell_y") == 10,
          "pistas=%d formula=%d passos=%d"
          % (sim.var("_clues_no"),
             sim.var("_treasure_got"),
             sim.var("_moves_no")))
    hop_tap(sim, "M"); sim.run(1.0)
    check("produz e vence (teclado)",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 2
          and sim.var("_score") >= 1000,
          "valor=%dK pontos=%d"
          % (sim.var("_worth_k"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # derrota sem pokes: 26 semanas sem investir
    tap(sim, "M"); sim.run(1.0)
    goto_cursor(sim, "Z", "A", 6)
    for _ in range(30):
        if sim.var("_game_state") == 5:
            break
        hop_tap(sim, "M")
    check("derrota sem investir (26 semanas)",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 1
          and sim.var("_phase_no") == 1
          and sim.var("_worth_k") == 10,
          "semana=%d valor=%dK"
          % (sim.var("_week_no"), sim.var("_worth_k")))
    tap_until(sim, "M", 0)

    # joystick: fogo comeca/confirma, Y/1
    # vende/compra, I sobe, Q desce (Q=baixo)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_phase_no") == 1
          and sim.var("_cash_k") == 10)
    hop_tap(sim, "1")
    u_joy = sim.var("_units_total")
    hop_tap(sim, "Y")
    check("joystick compra (1) e vende (Y)",
          u_joy > 0
          and sim.var("_units_total") < u_joy,
          "unidades %d -> %d"
          % (u_joy, sim.var("_units_total")))
    hop_tap(sim, "Q"); c_down = sim.var("_cursor_no")
    hop_tap(sim, "I"); c_up = sim.var("_cursor_no")
    check("joystick desce (Q=baixo) e sobe (I)",
          c_down == 1 and c_up == 0,
          "cursor %d -> %d" % (c_down, c_up))
    ok_market = market_win(sim, ("Y", "1", "I", "Q", "9"))
    sim.run(2.5)
    ok_manor = ok_market and manor_route(
        sim, ("Y", "1", "I", "Q", "9"))
    if ok_manor:
        hop_tap(sim, "9"); sim.run(1.0)
    check("heranca completa pelo joystick (Q=baixo)",
          ok_market and ok_manor
          and sim.var("_game_state") == 5
          and sim.var("_end_reason") == 2
          and sim.var("_clues_no") == 3
          and sim.var("_treasure_got") == 1
          and sim.var("_score") >= 1000,
          "valor=%dK semana=%d passos=%d"
          % (sim.var("_worth_k"), sim.var("_week_no"),
             sim.var("_moves_no")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
