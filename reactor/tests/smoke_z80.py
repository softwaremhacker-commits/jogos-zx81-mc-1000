#!/usr/bin/env python3
"""Smoke REACTOR (ZX81), sem pokes: opcoes, ajuda, Q inerte, movimento, mapa breve, piloto acha os digitos, codigo errado/certo, chave segura, derrota esgotando tentativas, pausa, recomecar, cota 5, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "reactor"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/reactor-sg6-screen.ppm" if SG6 else
    "/tmp/reactor-mono-screen.ppm" if MONO else
    "/tmp/reactor-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_maze_wall","__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target



def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target

def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]
def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def player(sim):
    return pat(sim, 0), pat(sim, 1)


def walls(sim):
    return {(x, y) for y in range(11) for x in range(16)
            if sim.m.memory[symbols["_maze_wall"] + y * 16 + x]}


def bfs_next(sim, tx, ty, allow_radio=False):
    from collections import deque
    start = player(sim)
    if start == (tx, ty):
        return None
    blocked = walls(sim)
    if not allow_radio:
        for i in range(6, 9):
            blocked.add((inv(sim, "_inv_x", i),
                         inv(sim, "_inv_y", i)))
    if (tx, ty) != (14, 9):
        blocked.add((14, 9))
    blocked.discard(start)
    blocked.discard((tx, ty))
    q = deque([start])
    prev = {start: None}
    while q:
        x, y = q.popleft()
        if (x, y) == (tx, ty):
            break
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n not in prev and n not in blocked \
                    and 0 <= n[0] < 16 and 0 <= n[1] < 11:
                prev[n] = (x, y)
                q.append(n)
    if (tx, ty) not in prev:
        return False
    node = (tx, ty)
    while prev[node] != start:
        node = prev[node]
    return node


def goto(sim, tx, ty, joy=False):
    keys = {"L": "Y" if joy else "O", "R": "1" if joy else "P",
            "U": "I" if joy else "A", "D": "Q" if joy else "Z"}
    for _ in range(3000):
        if player(sim) == (tx, ty):
            for k in keys.values():
                set_key(sim, k, False)
            # deixa o quadro fechar: a coleta
            # e a porta processam depois da
            # posicao ja ter mudado
            sim.run(0.3)
            return player(sim) == (tx, ty)
        if sim.var("_phase_no") != 1:
            for k in keys.values():
                set_key(sim, k, False)
            return player(sim) == (tx, ty)
        nxt = bfs_next(sim, tx, ty)
        if nxt is False:
            nxt = bfs_next(sim, tx, ty, allow_radio=True)
        if not nxt:
            break
        px, py = player(sim)
        want = None
        if nxt[0] < px:
            want = "L"
        elif nxt[0] > px:
            want = "R"
        elif nxt[1] < py:
            want = "U"
        elif nxt[1] > py:
            want = "D"
        for d, k in keys.items():
            set_key(sim, k, d == want)
        sim.run(0.05)
    for k in keys.values():
        set_key(sim, k, False)
    return player(sim) == (tx, ty)


def collect_all(sim, joy=False):
    for i in range(sim.var("_nsym_no")):
        if inv(sim, "_inv_on", i) == 0:
            if not goto(sim, inv(sim, "_inv_x", i),
                        inv(sim, "_inv_y", i), joy):
                return False
    return sim.var("_matches_no") == sim.var("_nsym_no")


def code(sim):
    return [pat(sim, 10 + i)
            for i in range(sim.var("_nsym_no"))]


def tap_code(sim, ch):
    # painel do codigo redesenha a tela:
    # toque curto se perde entre quadros
    hold(sim, ch, 0.3)
    sim.run(0.6)


def set_slot(sim, slot, value):
    for _ in range(12):
        if pat(sim, 6) == slot:
            break
        tap_code(sim, "P" if pat(sim, 6) < slot else "O")
    for _ in range(20):
        if inv(sim, "_inv_ch", 10 + slot) == value:
            return True
        tap_code(sim, "A")
    return inv(sim, "_inv_ch", 10 + slot) == value


def submit(sim, joy=False):
    # segurar mais: o painel redesenha
    # a tela e o quadro fica longo
    hold(sim, "9" if joy else "M", 0.6)
    sim.run(1.0)


def enter_correct_code(sim):
    for i, v in enumerate(code(sim)):
        if not set_slot(sim, i, v):
            return False
    submit(sim)
    return sim.var("_phase_no") == 4


def enter_wrong_code(sim):
    wrong = code(sim)[0] % 9 + 1
    if not set_slot(sim, 0, wrong):
        return False
    submit(sim)
    return True


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 20201", sim.var("_round_no") == 20201)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/reactor-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 digitos", sim.var("_nsym_no") == 3)
check("agua 200", sim.var("_time_left") == 200)
check("3 vidas", sim.var("_lives_no") == 3)
check("mapa espiado", pat(sim, 14) == 1)
check("jogo comeca", wait_phase(sim, 1, 30))
check("mapa fechado", pat(sim, 14) == 0)
check("jogador inicio", player(sim) == (1, 1))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", player(sim) == (1, 1) and pat(sim, 4) == 0)
hold(sim, "P", 0.5); sim.run(0.3)
check("P direita", pat(sim, 0) > 1, str(player(sim)) + " dig=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i),inv(sim,"_inv_on",i)) for i in range(3)]) + " rad=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i)) for i in range(6,9)]))
hold(sim, "O", 0.8); sim.run(0.3)
check("O esquerda volta", pat(sim, 0) == 1, str(player(sim)) + " dig=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i),inv(sim,"_inv_on",i)) for i in range(3)]) + " rad=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i)) for i in range(6,9)]))
hold(sim, "Z", 0.5); sim.run(0.3)
check("Z desce", pat(sim, 1) > 1, str(player(sim)) + " dig=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i),inv(sim,"_inv_on",i)) for i in range(3)]) + " rad=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i)) for i in range(6,9)]))
hold(sim, "A", 0.8); sim.run(0.3)
check("A sobe volta", pat(sim, 1) == 1, str(player(sim)) + " dig=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i),inv(sim,"_inv_on",i)) for i in range(3)]) + " rad=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i)) for i in range(6,9)]))
agua0 = sim.var("_time_left")
hold(sim, "M", 0.15); sim.run(0.3)
check("mapa breve custa agua",
      pat(sim, 14) == 1 and sim.var("_peeks_no") == 1
      and sim.var("_time_left") <= agua0 - 5,
      "agua %d->%d" % (agua0, sim.var("_time_left")))
sim.run(2.5)
check("mapa breve fecha", pat(sim, 14) == 0)
check("piloto acha 1o digito",
      goto(sim, inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0)))
check("digito +100", sim.var("_matches_no") >= 1
      and sim.var("_total_pts") == sim.var("_matches_no") * 100,
      "pts=%d" % sim.var("_total_pts"))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("piloto acha todos", collect_all(sim),
      "digitos=%d" % sim.var("_matches_no"))
check("tres digitos 300", sim.var("_total_pts") == 300)
check("piloto vai a porta", goto(sim, 14, 9))
sim.run(0.4)
check("fase do codigo", sim.var("_phase_no") == 3
      and pat(sim, 2) == 3)
check("codigo errado gasta tentativa",
      enter_wrong_code(sim) and pat(sim, 2) == 2
      and sim.var("_phase_no") == 3)
check("codigo certo abre", enter_correct_code(sim))
check("codigo +200", sim.var("_total_pts") == 500)
safe = pat(sim, 15)
hold(sim, "O" if safe == 0 else "P", 0.25); sim.run(0.3)
check("chave escolhida", pat(sim, 7) == safe)
submit(sim)
check("chave certa desliga", sim.var("_phase_no") == 2
      and sim.var("_last_result") == 1)
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("bonus vida e agua", sim.var("_total_pts") > 800,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("agua dificil 140", sim.var("_time_left") == 140)
check("derrota: digitos", collect_all(sim), "matches=%d agua=%d lives=%d phase=%d pos=%s" % (sim.var("_matches_no"), sim.var("_time_left"), sim.var("_lives_no"), sim.var("_phase_no"), player(sim)) + " dig=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i),inv(sim,"_inv_on",i)) for i in range(3)]) + " rad=" + str([(inv(sim,"_inv_x",i),inv(sim,"_inv_y",i)) for i in range(6,9)]))
ok = True
for vida in (2, 1, 0):
    if not goto(sim, 14, 9):
        ok = False
        break
    sim.run(0.4)
    if sim.var("_phase_no") != 3:
        ok = False
        break
    if not enter_wrong_code(sim):
        ok = False
        break
    submit(sim)
    submit(sim)
    sim.run(0.4)
    if sim.var("_lives_no") != vida:
        ok = False
        break
check("vidas zeradas no codigo", ok and sim.var("_lives_no") == 0,
      "lives=%d phase=%d tent=%d pos=%s agua=%d" % (sim.var("_lives_no"), sim.var("_phase_no"), pat(sim, 2), player(sim), sim.var("_time_left")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
goto(sim, inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera digitos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R agua cheia", sim.var("_time_left") >= 195, str(sim.var("_time_left")))
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R jogador inicio", player(sim) == (1, 1))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 5 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 5 jogo", wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("agua cota 5", sim.var("_time_left") >= 255, str(sim.var("_time_left")))
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 3 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
check("joy inicio", player(sim) == (1, 1))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4 e jogador", pat(sim, 4) == 1 and pat(sim, 1) > 1)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy acha digito",
      goto(sim, inv(sim, "_inv_x", 0), inv(sim, "_inv_y", 0),
           joy=True) and sim.var("_matches_no") == 1,
      "digitos=%d" % sim.var("_matches_no"))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
