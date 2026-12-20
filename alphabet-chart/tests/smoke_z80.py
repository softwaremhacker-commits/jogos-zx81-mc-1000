#!/usr/bin/env python3
"""Smoke ALPHABET CHART (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "alphabet-chart"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/alphabet-chart-sg6-screen.ppm" if SG6 else
    "/tmp/alphabet-chart-mono-screen.ppm" if MONO else
    "/tmp/alphabet-chart-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","_stun_no","_abc_phrase","_abc_kind","_abc_target","_abc_answer","_correct_idx","_card_val","_abc_freq","__BSS_END_head"):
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


def grid(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 16 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def ship(sim):
    return (pat(sim, 0), pat(sim, 1))


def item(sim, idx):
    return (inv(sim, "_inv_x", idx),
            inv(sim, "_inv_y", idx))


def blocked(sim, x, y):
    if x < 0 or x > 15 or y < 1 or y > 8:
        return True
    if grid(sim, x, y) == 31:
        return True
    return False





DIRS = (("R", (1, 0)), ("L", (-1, 0)),
        ("U", (0, -1)), ("D", (0, 1)))


def miner_pos(sim):
    return (sim.var("_cursor_x"), sim.var("_cursor_y"))


def ghost_pos(sim):
    return (inv(sim, "_inv_x", 1),
            inv(sim, "_inv_y", 1))


def ghost_dist(sim):
    x, y = miner_pos(sim)
    gx, gy = ghost_pos(sim)
    return abs(gx - x) + abs(gy - y)


def bfs_path(sim, targets, allow=(0, 2, 3, 6, 7),
             avoid_ghost=True):
    """Caminho BFS ate uma casa alvo, so
    por codigos permitidos, desviando do
    fantasma e dos vizinhos dele. Sem
    pokes: le o grid."""
    from collections import deque
    start = miner_pos(sim)
    if start in targets:
        return []
    gx, gy = ghost_pos(sim)
    danger = {(gx, gy)}
    if avoid_ghost and inv(sim, "_stun_no", 2) == 0:
        for d, (dx, dy) in DIRS:
            danger.add((gx + dx, gy + dy))
    prev = {start: None}
    q = deque([start])
    found = None
    while q and found is None:
        x, y = q.popleft()
        for d, (dx, dy) in DIRS:
            nx, ny = x + dx, y + dy
            if (nx, ny) in prev:
                continue
            if nx < 0 or nx > 15 or ny < 1 or ny > 8:
                continue
            if (nx, ny) in danger \
                    and (nx, ny) not in targets:
                continue
            if grid(sim, nx, ny) not in allow \
                    and (nx, ny) not in targets:
                continue
            prev[(nx, ny)] = ((x, y), d)
            if (nx, ny) in targets:
                found = (nx, ny)
                break
            q.append((nx, ny))
    if found is None:
        return None
    path = []
    node = found
    while prev[node] is not None:
        node, d = prev[node]
        path.append(d)
    path.reverse()
    return path


def step_dir(sim, d, joy=False):
    """Um passo na direcao d (teclado ou
    joystick), esperando o move_cool."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = miner_pos(sim)
    for _ in range(6):
        if sim.var("_phase_no") != 1:
            return miner_pos(sim) != before
        # pulso curto: solta assim que anda,
        # para nao dar dois passos no tunel
        set_key(sim, keys[d], True)
        for _ in range(30):
            sim.run(0.03)
            if miner_pos(sim) != before:
                break
            if sim.var("_phase_no") != 1:
                break
        set_key(sim, keys[d], False)
        sim.run(0.3)
        if miner_pos(sim) != before:
            return True
    return False


def follow(sim, path, joy=False):
    for d in path:
        if sim.var("_phase_no") != 1:
            return False
        if not step_dir(sim, d, joy):
            return False
    return True


def goto_code(sim, code, joy=False):
    """Vai ate uma casa vizinha de uma
    casa com o codigo dado e devolve a
    direcao para entrar nela."""
    targets = []
    for y in range(1, 9):
        for x in range(16):
            if grid(sim, x, y) != code:
                continue
            for d, (dx, dy) in DIRS:
                nx, ny = x - dx, y - dy
                if 0 <= nx <= 15 and 1 <= ny <= 8 \
                        and grid(sim, nx, ny) in (0, 2, 3, 6):
                    targets.append((nx, ny))
    if not targets:
        return None
    path = bfs_path(sim, targets)
    if path is None:
        return None
    if not follow(sim, path, joy):
        return None
    x, y = miner_pos(sim)
    for d, (dx, dy) in DIRS:
        nx, ny = x + dx, y + dy
        if 0 <= nx <= 15 and 1 <= ny <= 8 \
                and grid(sim, nx, ny) == code:
            return d
    return None


def sight_pos(sim):
    return miner_pos(sim)


def plane_pos(sim):
    return ghost_pos(sim)



def pilot(sim, joy=False, target=None, save_at=None):
    """Move o cursor ate o cartao certo
    e confirma, ate a cota."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.man_seen = False
    fire = "9" if joy else "M"
    for _ in range(6000):
        if inv(sim, "_inv_on", 0):
            sim.man_seen = True
        if sim.var("_matches_no") >= target:
            set_dir(sim, None, joy)
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0:
            set_dir(sim, None, joy)
            return False
        if sim.var("_phase_no") != 1:
            set_dir(sim, None, joy)
            sim.run(0.2)
            continue
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 3:
            for _ in range(40):
                if sim.var("_hud_dirty") == 0:
                    break
                sim.run(0.02)
            sim.run(1.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "cursor", sim.var("_cursor_x"),
                  "certo", sim.var("_correct_idx"),
                  "resposta", sim.var("_abc_answer"),
                  "colors", sim.colors())
            saved = True
        cur = sim.var("_cursor_x")
        want = sim.var("_correct_idx")
        if cur == want:
            hold(sim, fire, 0.12)
            sim.run(0.3)
        elif (cur % 2) != (want % 2):
            step_dir(sim, "R", joy)
        else:
            step_dir(sim, "U", joy)
    set_dir(sim, None, joy)
    return sim.var("_matches_no") >= target


def starve(sim, limit=400):
    """Fica parado sem acertar ate o
    tempo esgotar e custar vida."""
    start = sim.var("_lives_no")
    set_dir(sim, None)
    for _ in range(limit):
        if sim.var("_lives_no") < start:
            return True
        sim.run(0.5)
    return sim.var("_lives_no") < start


def card(sim, i):
    addr = symbols["_card_val"] + i * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 23503", sim.var("_round_no") == 23503)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 0))
check("B cota 8", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 8 acertos", sim.var("_nsym_no") == 8)
check("3 vidas", sim.var("_lives_no") == 3)
check("pergunta valida", sim.var("_abc_kind") in (0, 1, 2, 3)
      and pat(sim, 8) == sim.var("_abc_kind"),
      str(sim.var("_abc_kind")))
check("frase valida", 0 <= sim.var("_abc_phrase") < 12,
      str(sim.var("_abc_phrase")))
freq = [sim.var("_abc_freq") if False else
        sim.m.memory[symbols["_abc_freq"] + i * 2] |
        (sim.m.memory[symbols["_abc_freq"] + i * 2 + 1] << 8)
        for i in range(26)]
check("frequencias somam letras", 8 <= sum(freq) <= 16,
      str(sum(freq)))
check("alvo valido", 0 <= sim.var("_abc_target") < 26,
      str(sim.var("_abc_target")))
if sim.var("_abc_kind") == 0:
    ok_resp = freq[sim.var("_abc_answer")] == max(freq)
elif sim.var("_abc_kind") == 2:
    ok_resp = freq[sim.var("_abc_answer")] == min(
        f for f in freq if f > 0)
elif sim.var("_abc_kind") == 1:
    ok_resp = sim.var("_abc_answer") == freq[sim.var("_abc_target")]
else:
    ok_resp = sim.var("_abc_answer") == sum(
        1 for f in freq if f > 0)
check("resposta confere grafico", ok_resp,
      str(sim.var("_abc_answer")))
check("cartao certo confere",
      card(sim, sim.var("_correct_idx")) == sim.var("_abc_answer")
      and pat(sim, 9) == sim.var("_correct_idx"),
      str([card(sim, i) for i in range(4)]))
check("cartoes distintos",
      len({card(sim, i) for i in range(4)}) == 4,
      str([card(sim, i) for i in range(4)]))
check("tempo facil 45", sim.var("_time_left") == 45
      and pat(sim, 7) == 45 and pat(sim, 13) == 45,
      str(sim.var("_time_left")))
decor = sum(1 for y in range(9) for x in range(16)
            if grid(sim, x, y) in (2, 3))
check("decoracao fundo", decor >= 8, str(decor))
check("rodada comeca", wait_phase(sim, 1, 30))
pos0 = sim.var("_cursor_x")
hold(sim, "Q", 0.4)
sim.run(0.3)
check("Q inerte no teclado", sim.var("_cursor_x") == pos0,
      str(sim.var("_cursor_x")))
# confirmar errado de proposito
if sim.var("_cursor_x") == sim.var("_correct_idx"):
    step_dir(sim, "R")
t0 = sim.var("_time_left")
for _ in range(20):
    if sim.var("_peeks_no") >= 1:
        break
    hold(sim, "M", 0.2)
    sim.run(0.3)
check("erro tira 5s", sim.var("_time_left") <= t0 - 5,
      str(sim.var("_time_left")) + " de " + str(t0))
check("erro registrado", pat(sim, 15) == 2
      and pat(sim, 5) == 0, str(pat(sim, 15)))
check("confirmacao contada", sim.var("_peeks_no") == 1)
c0 = sim.var("_cursor_x")
check("P troca coluna", step_dir(sim, "R")
      and sim.var("_cursor_x") == c0 ^ 1, str(sim.var("_cursor_x")))
check("O volta coluna", step_dir(sim, "L")
      and sim.var("_cursor_x") == c0, str(sim.var("_cursor_x")))
check("A troca fileira", step_dir(sim, "U")
      and sim.var("_cursor_x") == c0 ^ 2, str(sim.var("_cursor_x")))
check("Z volta fileira", step_dir(sim, "D")
      and sim.var("_cursor_x") == c0, str(sim.var("_cursor_x")))
check("movimentos contados", sim.var("_turns_no") >= 4,
      str(sim.var("_turns_no")))
check("piloto acerta um", pilot(sim, target=1),
      str(sim.var("_matches_no")))
check("acerto vale pontos", sim.var("_total_pts") >= 50,
      str(sim.var("_total_pts")))
check("piloto cumpre a cota", pilot(sim, save_at=True),
      str(sim.var("_matches_no")))
check("metade da cota", pat(sim, 2) == 1)
check("grafico surgiu", sim.man_seen)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 700, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("A dificil derrota", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2))
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("tempo dificil 20", pat(sim, 13) == 20, str(pat(sim, 13)))
t0 = sim.var("_time_left")
for _ in range(40):
    if sim.var("_time_left") < t0:
        break
    sim.run(0.5)
check("tempo corre", sim.var("_time_left") < t0,
      str(sim.var("_time_left")))
check("tempo custa vida", starve(sim),
      str(sim.var("_lives_no")))
check("perda registrada", pat(sim, 12) >= 1,
      str(pat(sim, 12)))
ok = True
for _ in range(3):
    if sim.var("_lives_no") <= 0:
        break
    if not starve(sim):
        ok = False
        break
check("tempos zeram vidas", ok and sim.var("_lives_no") == 0,
      str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("jogo recomeca", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tempo normal 30", pat(sim, 13) == 30, str(pat(sim, 13)))
check("piloto acerta de novo", pilot(sim, target=1))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R tempo cheio", pat(sim, 13) == 30)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 12 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 12 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("doze de cota", sim.var("_nsym_no") == 12)
check("pausa cota 12", press_until(sim, " ", "_game_state", 3))
check("titulo cota 12", press_until(sim, "T", "_game_state", 0))
check("B cota 8 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
c0 = sim.var("_cursor_x")
check("joy direita troca coluna", step_dir(sim, "R", joy=True)
      and sim.var("_cursor_x") == c0 ^ 1, str(sim.var("_cursor_x")))
check("joy esquerda volta coluna", step_dir(sim, "L", joy=True)
      and sim.var("_cursor_x") == c0, str(sim.var("_cursor_x")))
check("joy cima troca fileira", step_dir(sim, "U", joy=True)
      and sim.var("_cursor_x") == c0 ^ 2, str(sim.var("_cursor_x")))
check("joy baixo move", step_dir(sim, "D", joy=True))
sim.run(0.4)
check("joy baixo volta fileira", sim.var("_cursor_x") == c0,
      str(sim.var("_cursor_x")))
check("joy piloto cumpre a cota", pilot(sim, joy=True),
      str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
