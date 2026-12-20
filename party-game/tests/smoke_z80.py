#!/usr/bin/env python3
"""Smoke PARTY GAME (ZX81, Tyrant 1982; troca do Ants in the Pants, jogo de mesa sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes, ajuda, mover, impulso, estourar balao que sobe, abelha acerta, pausa, desistencia, tempo curto e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "party-game"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/party-game-sg6-screen.ppm" if SG6 else
    "/tmp/party-game-mono-screen.ppm" if MONO else
    "/tmp/party-game-screen.ppm")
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
for name in ("_game_state","_score","_games","_level_opt","_time_opt","_sound_opt","_player_x","_player_y","_lives","_time_left","_round_no","_quota","_stars_no","_dashes_no","_hits_no","_wins_no","_deaths","_result_no","_end_reason","_phase_no","_last_points","_rounds_done","_star_x","_star_y","_star_on","_enemy_x","_enemy_y","_active_enemies","_active_stars","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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
        self.ay_regs[7] = 0xFF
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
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
    sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask






def press_poll(sim, ch, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for i in range(1600):
        sim.run(0.01)
        if until is not None and until():
            break
        if until is None and i >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2)
        t += 0.2
    return fn()


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out





sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
if MONO:
    desenho = counts[0] > 200
elif SG6:
    desenho = counts[1] > 20
else:
    desenho = counts[1] > 200 and counts[2] > 1000
check("titulo com desenho", desenho, str(counts))
save_images(sim, "/tmp/party-game-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A nivel 3", sim.var("_level_opt") == 3)
tap_med(sim, "A"); check("A nivel 1", sim.var("_level_opt") == 1)
tap_med(sim, "A"); check("A nivel 2", sim.var("_level_opt") == 2)
tap_med(sim, "Z"); check("Z tempo 45", sim.var("_time_opt") == 45)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(1.0)
check("teclado comeca limpo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_round_no") == 0
      and sim.var("_quota") == 4
      and sim.var("_active_stars") == 1,
      "tempo=%d" % sim.var("_time_left"))
x0 = sim.var("_player_x")
press_poll(sim, "P", lambda: sim.var("_player_x") >= x0 + 5)
check("P move a direita", sim.var("_player_x") >= x0 + 5,
      "x=%d" % sim.var("_player_x"))
press_poll(sim, "O", lambda: sim.var("_player_x") <= x0)
check("O move a esquerda", sim.var("_player_x") <= x0,
      "x=%d" % sim.var("_player_x"))
y0 = sim.var("_player_y")
press_poll(sim, "A", lambda: sim.var("_player_y") <= y0 - 4)
check("A sobe", sim.var("_player_y") <= y0 - 4,
      "y=%d" % sim.var("_player_y"))
press_poll(sim, "Z", lambda: sim.var("_player_y") >= y0)
check("Z desce", sim.var("_player_y") >= y0,
      "y=%d" % sim.var("_player_y"))
# preview na arena
prev_counts = None
for _ in range(300):
    sim.run(0.01)
    cc = sim.colors()
    full = (cc[0] > 4500 if MONO else
            sum(cc[:4]) > 360 if SG6 else cc[3] > 200)
    if cc == prev_counts and full:
        break
    prev_counts = cc
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
if MONO:
    desenho = counts[0] > 300
elif SG6:
    desenho = counts[1] > 20 and counts[3] > 5
else:
    desenho = counts[1] > 200 and counts[2] > 1000 \
        and counts[3] > 50
check("tela de jogo com desenho", desenho, str(counts))
# impulso com M segurando P
before = sim.var("_dashes_no")
set_key(sim, "P", True)
press_poll(sim, "M", lambda: sim.var("_dashes_no") > before)
set_key(sim, "P", False)
sim.run(0.5)
check("M da impulso", sim.var("_dashes_no") > before)


def is_block_py(x, y, r):
    if x < 2 or x > 61 or y < 12 or y > 42:
        return True
    if y == 27 and 10 + r * 2 <= x <= 20 + r * 2:
        return True
    if y == 20 and 40 - r <= x <= 50 - r:
        return True
    if x == 32 and 30 <= y <= 36 and r >= 4:
        return True
    if x == 16 and 14 <= y <= 18 and r >= 6:
        return True
    if x == 48 and 33 <= y <= 38 and r >= 7:
        return True
    return False


def steer(sim, tx, ty, sec=20.0):
    # BFS na arena (2x2) e segue o caminho
    r = sim.var("_round_no")
    start = (sim.var("_player_x"), sim.var("_player_y"))
    goal = (max(2, min(60, tx)), max(12, min(41, ty)))
    prev = {start: None}
    queue = [start]
    while queue:
        cur = queue.pop(0)
        if abs(cur[0] - goal[0]) < 2 and abs(cur[1] - goal[1]) < 2:
            goal = cur
            break
        for dx, dy in [(1, 0), (-1, 0), (0, 1), (0, -1)]:
            nx, ny = cur[0] + dx, cur[1] + dy
            if (nx, ny) in prev:
                continue
            if any(is_block_py(nx + a, ny + b, r)
                   for a in (0, 1) for b in (0, 1)):
                continue
            prev[(nx, ny)] = cur
            queue.append((nx, ny))
    if goal not in prev:
        return
    if goal == start:
        sim.run(0.8)
        return
    path = []
    cur = goal
    while cur is not None:
        path.append(cur)
        cur = prev[cur]
    path.reverse()
    for (gx, gy) in path[::2] + [path[-1]]:
        t = 0.0
        while t < 4.0 and sim.var("_game_state") == 2:
            x = sim.var("_player_x"); y = sim.var("_player_y")
            if x == gx and y == gy:
                break
            set_key(sim, "P", x < gx)
            set_key(sim, "O", x > gx)
            set_key(sim, "Z", y < gy)
            set_key(sim, "A", y > gy)
            sim.run(0.03); t += 0.03
        for k in "POZA":
            set_key(sim, k, False)


# estoura um balao perseguindo a posicao dele
got = False
for attempt in range(10):
    if sim.var("_game_state") != 2:
        break
    if sim.var("_stars_no") >= 1 or sim.var("_rounds_done") >= 1:
        got = True; break
    steer(sim, sim.var("_star_x"), sim.var("_star_y"))
    if sim.var("_stars_no") >= 1 or sim.var("_rounds_done") >= 1:
        got = True; break
check("estoura balao e pontua", got and sim.var("_score") >= 10,
      "baloes=%d pts=%d" % (sim.var("_stars_no"),
                              sim.var("_score")))
# abelha acerta: persegue a abelha 0
hit = False
lives_before = sim.var("_lives")
for attempt in range(24):
    if sim.var("_game_state") != 2:
        break
    if sim.var("_hits_no") >= 1:
        hit = True; break
    ex = arr(sim, "_enemy_x", 3); ey = arr(sim, "_enemy_y", 3)
    steer(sim, ex[0], ey[0], sec=3.0)
    if sim.var("_hits_no") >= 1:
        hit = True; break
check("abelha acerta e tira vida",
      hit and sim.var("_lives") <= 2,
      "vidas=%d hits=%d" % (sim.var("_lives"),
                            sim.var("_hits_no")))
# pausa e desistencia (se ainda em jogo; senao recomeca)
if sim.var("_game_state") != 2:
    for _ in range(8):
        if sim.var("_game_state") == 0: break
        press_poll(sim, "T", lambda: sim.var("_game_state") == 0)
        sim.run(0.5)
    tap_med(sim, "M")
    wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
for _ in range(8):
    if sim.var("_game_state") == 6: break
    press_poll(sim, ":", lambda: sim.var("_game_state") == 6)
    sim.run(0.5)
check("pausa estado 6", sim.var("_game_state") == 6)
for _ in range(8):
    if sim.var("_game_state") == 2: break
    press_poll(sim, ":", lambda: sim.var("_game_state") == 2)
    sim.run(0.5)
check("volta da pausa", sim.var("_game_state") == 2)
for _ in range(8):
    if sim.var("_game_state") == 4: break
    press_poll(sim, "D", lambda: sim.var("_game_state") == 4)
    sim.run(0.5)
check("D desiste fim", sim.var("_game_state") == 4
      and sim.var("_end_reason") == 3
      and sim.var("_result_no") == 2)
# partida curta: tempo 20 por rodada ate esgotar
for _ in range(8):
    if sim.var("_game_state") == 0: break
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0)
    sim.run(0.5)
check("T volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "Z")
check("Z tempo 20", sim.var("_time_opt") == 20)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("nova partida limpa", sim.var("_game_state") == 2
      and sim.var("_score") == 0
      and sim.var("_lives") == 3
      and sim.var("_round_no") == 0
      and sim.var("_time_left") >= 18,
      "tempo=%d" % sim.var("_time_left"))
wait_until(sim, lambda: sim.var("_game_state") == 4, 120.0)
check("tempo esgotado encerra",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 1
      and sim.var("_time_left") == 0,
      "motivo=%d pts=%d vidas=%d" % (sim.var("_end_reason"),
                                     sim.var("_score"),
                                     sim.var("_lives")))
check("resultado coerente", sim.var("_result_no") == 2)
check("AY reg7 teclado sem violacao",
      sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
sim2.run(2.0)
x0 = sim2.var("_player_x")
press_poll(sim2, "1", lambda: sim2.var("_player_x") >= x0 + 4)
check("joy direita move", sim2.var("_player_x") >= x0 + 4,
      "x=%d" % sim2.var("_player_x"))
x1 = sim2.var("_player_x")
press_poll(sim2, "Y", lambda: sim2.var("_player_x") <= x1 - 4)
check("joy esquerda move", sim2.var("_player_x") <= x1 - 4,
      "x=%d" % sim2.var("_player_x"))
y0 = sim2.var("_player_y")
press_poll(sim2, "I", lambda: sim2.var("_player_y") <= y0 - 4)
check("joy cima move", sim2.var("_player_y") <= y0 - 4,
      "y=%d" % sim2.var("_player_y"))
press_poll(sim2, "Q", lambda: sim2.var("_player_y") >= y0)
check("joy baixo (Q) move", sim2.var("_player_y") >= y0,
      "y=%d" % sim2.var("_player_y"))
before = sim2.var("_dashes_no")
set_key(sim2, "1", True)
press_poll(sim2, "9", lambda: sim2.var("_dashes_no") > before)
set_key(sim2, "1", False)
sim2.run(0.5)
check("joy fogo da impulso", sim2.var("_dashes_no") > before)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(9.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True); set_key(sim2, "1", True)
sim2.run(9.0)
set_key(sim2, "Y", False); set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta", sim2.var("_game_state") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
