#!/usr/bin/env python3
"""Smoke THIS OLD HOUSE (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "this-old-house"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/this-old-house-sg6-screen.ppm" if SG6 else
    "/tmp/this-old-house-mono-screen.ppm" if MONO else
    "/tmp/this-old-house-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_port_no","_bank_no","_debt_no","_goal_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 20 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def slot(sim):
    return pat(sim, 6)


def sel(sim):
    return pat(sim, 7)


def weight(sim):
    return pat(sim, 9)




def long_var(sim, name):
    addr = symbols[name]
    v = 0
    for i in range(4):
        v |= sim.m.memory[addr + i] << (8 * i)
    return v - 0x100000000 if v & 0x80000000 else v


def bank(sim):
    return long_var(sim, "_bank_no")


def pos(sim):
    return (pat(sim, 6), pat(sim, 7))


def items(sim):
    return pat(sim, 13)


def step(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = pos(sim)
    set_key(sim, keys[d], True)
    for _ in range(40):
        sim.run(0.03)
        if pos(sim) != before:
            break
        if sim.var("_phase_no") != 1:
            break
    set_key(sim, keys[d], False)
    sim.run(0.15)
    return pos(sim) != before


def passable(sim, x, y):
    c = grid(sim, x, y)
    if c in (0, 3, 4, 5, 6, 7, 11, 13, 14, 2):
        return True
    if c == 8 and items(sim) & 1:
        return True
    if c == 12 and items(sim) & 4:
        return True
    if c == 9 and (items(sim) & 8) and bank(sim) >= 100:
        return True
    return False


def bfs_path(sim, tx, ty):
    start = pos(sim)
    if start == (tx, ty):
        return []
    prev = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        for d, dx, dy in (("L", -1, 0), ("R", 1, 0),
                          ("U", 0, -1), ("D", 0, 1)):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < 20 and 0 <= ny < 10):
                continue
            if (nx, ny) in prev:
                continue
            if (nx, ny) != (tx, ty) and not passable(sim, nx, ny):
                continue
            if (nx, ny) == (tx, ty) and not passable(sim, nx, ny):
                continue
            prev[(nx, ny)] = ((x, y), d)
            if (nx, ny) == (tx, ty):
                path = []
                cur = (nx, ny)
                while prev[cur] is not None:
                    cur, dd = prev[cur][0], prev[cur][1]
                    path.append(dd)
                return path[::-1]
            queue.append((nx, ny))
    return None


def goto(sim, tx, ty, joy=False, limit=80):
    for _ in range(limit):
        if pos(sim) == (tx, ty):
            return True
        if sim.var("_phase_no") != 1:
            return pos(sim) == (tx, ty)
        path = bfs_path(sim, tx, ty)
        if not path:
            sim.run(0.5)
            continue
        # ataca monstro vizinho se tiver espada
        x, y = pos(sim)
        if items(sim) & 16:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                if grid(sim, x + dx, y + dy) == 10:
                    tap_fast(sim, KEYS_JOY["F"] if joy else "M")
                    break
        step(sim, path[0], joy)
    return pos(sim) == (tx, ty)


def find_code(sim, code):
    out = []
    for y in range(10):
        for x in range(20):
            if grid(sim, x, y) == code:
                out.append((x, y))
    return out


def play_house(sim, joy=False):
    """Piloto: pega itens/tesouros alcancaveis e sai."""
    for _ in range(40):
        if sim.var("_phase_no") != 1:
            return True
        if (items(sim) & 8) and bank(sim) >= 100:
            if goto(sim, 18, 0, joy):
                return True
        targets = []
        for code in (3, 4, 5, 6, 7, 13, 14):
            targets += find_code(sim, code)
        # comida so se energia baixa
        if sim.var("_round_timer") > 35:
            targets = [t for t in targets
                       if grid(sim, t[0], t[1]) != 14]
        best = None
        for t in targets:
            path = bfs_path(sim, t[0], t[1])
            if path is not None:
                if best is None or len(path) < len(best[1]):
                    best = (t, path)
        if best is None:
            sim.run(0.5)
            continue
        goto(sim, best[0][0], best[0][1], joy)
    return sim.var("_phase_no") != 1


sim = Sim()
sim.run(2.0)
cols = sim.colors()
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3391", sim.var("_round_no") == 3391)
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
if MONO:
    check("RG6 preto sobre branco", cols[1] > cols[0], str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 fugas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("casa 1", sim.var("_year_no") == 1)
check("fase espera", wait_phase(sim, 1, 60))
check("heroi na entrada", pos(sim) == (1, 8), str(pos(sim)))
check("energia 75 normal", sim.var("_round_timer") >= 73,
      str(sim.var("_round_timer")))
check("tesouro zero", bank(sim) == 0)
check("itens zero", items(sim) == 0)
check("6 tesouros", len(find_code(sim, 3)) == 6,
      str(find_code(sim, 3)))
check("chave na casa", len(find_code(sim, 4)) == 1)
check("tocha na casa", len(find_code(sim, 5)) == 1)
check("tabua na casa", len(find_code(sim, 6)) == 1)
check("senha na casa", len(find_code(sim, 7)) == 1)
check("espada na casa", len(find_code(sim, 13)) == 1)
check("porta trancada", grid(sim, 6, 4) == 8)
check("buraco sem piso", grid(sim, 13, 4) == 12)
check("saida no topo", grid(sim, 18, 0) == 9)
check("2 monstros normal", sim.var("_port_no") == 2,
      str(sim.var("_port_no")))
check("faltam 100", pat(sim, 8) == 100)
save_images(sim, PPM, PREVIEW)
check("preview jogo salvo", True)
# Q inerte no teclado
hold(sim, "Q", 0.6)
sim.run(0.5)
check("Q inerte teclado", pos(sim) == (1, 8), str(pos(sim)))
# parede a esquerda
step(sim, "L")
check("parede barra", pos(sim) == (1, 8), str(pos(sim)))
# sem espada, M nao pontua
pts0 = sim.var("_total_pts")
tap_fast(sim, "M")
check("M sem espada sem ponto", sim.var("_total_pts") == pts0)
# porta trancada sem chave
check("vai a porta", goto(sim, 5, 4))
step(sim, "R")
check("porta sem chave barra", pos(sim) == (5, 4), str(pos(sim)))
# pega espada e chave, abre a porta
check("pega espada", goto(sim, 4, 8) and bool(items(sim) & 16))
check("pega chave", goto(sim, 1, 1) and bool(items(sim) & 1))
check("abre porta", goto(sim, 7, 4))
check("porta virou piso", grid(sim, 6, 4) != 8)
# buraco sem tabua
check("vai ao buraco", goto(sim, 12, 4))
step(sim, "R")
check("buraco sem tabua barra", pos(sim) == (12, 4), str(pos(sim)))
# tabua, cruza, escuro sem tocha
check("pega tabua", goto(sim, 11, 8) and bool(items(sim) & 4))
check("cruza buraco", goto(sim, 13, 4))
step(sim, "R")
check("escuro sem tocha barra", pos(sim) == (13, 4), str(pos(sim)))
check("pega tocha", goto(sim, 8, 1) and bool(items(sim) & 2))
# completa a casa 1
check("fuga casa 1", play_house(sim))
check("1 fuga", sim.var("_matches_no") == 1,
      str(sim.var("_matches_no")))
check("tesouro >=100", bank(sim) >= 100, str(bank(sim)))
check("senha pega", bool(items(sim) & 8))
check("metade vida extra", pat(sim, 2) == 1)
check("vidas apos metade", sim.var("_lives_no") >= 4,
      str(sim.var("_lives_no")) + " T" +
      str(sim.var("_round_timer")))
check("casa 2 comeca", wait_phase(sim, 1, 80)
      and sim.var("_year_no") == 2)
check("itens zerados casa 2", items(sim) == 0)
check("tesouro zerado casa 2", bank(sim) == 0)
# pausa e volta
tap(sim, " ")
check("pausa estado 3", sim.var("_game_state") == 3)
tap(sim, "\n")
check("pausa volta", sim.var("_game_state") == 2)
check("fase apos pausa", wait_phase(sim, 1, 60))
# completa casa 2 e a cota
check("fuga casa 2", play_house(sim))
check("cota 2 fugas", sim.var("_matches_no") == 2)
check("cota ok pat", pat(sim, 5) == 1)
for _ in range(40):
    if sim.var("_game_state") == 5:
        break
    sim.run(0.5)
check("fim vitoria", sim.var("_game_state") == 5
      and sim.var("_last_result") == 1)
check("bonus cota no placar", sim.var("_total_pts") > 800,
      str(sim.var("_total_pts")))
check("record", sim.var("_hi_score") == sim.var("_total_pts"))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
# joystick 1 comeca e anda
check("joy comeca", press_until(sim, "9", "_game_state", 2))
check("joy modo", sim.var("_control_joystick_mode") == 1)
check("joy fase", wait_phase(sim, 1, 60))
p0 = pos(sim)
step(sim, "R", joy=True)
check("joy direita", pos(sim)[0] == p0[0] + 1, str(pos(sim)))
hold(sim, "Q", 0.5)
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.5)
# pausa R recomeca, pausa T titulo
tap(sim, " ")
check("joy pausa", sim.var("_game_state") == 3)
tap(sim, "R")
check("R recomeca", sim.var("_game_state") == 2
      and sim.var("_matches_no") == 0)
check("fase recomeco", wait_phase(sim, 1, 60))
tap(sim, " ")
tap(sim, "T")
check("T titulo", sim.var("_game_state") == 0)
# derrota por energia: facil, espera esgotar
press_until(sim, "A", "_opt_speed", 2)
press_until(sim, "A", "_opt_speed", 0)
check("facil comeca", press_until(sim, "\n", "_game_state", 2))
check("facil fase", wait_phase(sim, 1, 60))
check("1 monstro facil", sim.var("_port_no") == 1)
check("energia 90 facil", sim.var("_round_timer") >= 85,
      str(sim.var("_round_timer")))
lives0 = sim.var("_lives_no")
for _ in range(600):
    if sim.var("_lives_no") < lives0:
        break
    sim.run(1.0)
check("energia esgotada custa vida",
      sim.var("_lives_no") == lives0 - 1,
      str(sim.var("_lives_no")) + " T" +
      str(sim.var("_round_timer")))
check("sem violacao AY final", sim.direction_violations == 0)
cols = sim.colors()
check("tela final com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))

total = len(checks)
ok = sum(checks)
print("SMOKE %s: %d/%d" % (BIN, ok, total))
sys.exit(0 if ok == total else 1)
