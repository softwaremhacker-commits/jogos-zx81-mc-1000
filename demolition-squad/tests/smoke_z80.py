#!/usr/bin/env python3
"""Smoke DEMOLITION SQUAD (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "demolition-squad"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/demolition-squad-sg6-screen.ppm" if SG6 else
    "/tmp/demolition-squad-mono-screen.ppm" if MONO else
    "/tmp/demolition-squad-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_q_correct","_charge_left","_charge_x","_charge_y","_tgt_on","_tgt_x","_tgt_y","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def player(sim):
    return (pat(sim, 6), pat(sim, 7))


def guard(sim):
    return (inv(sim, "_inv_x", 1), inv(sim, "_inv_y", 1))


def targets(sim):
    out = []
    for i in range(8):
        if sim.m.memory[symbols["_tgt_on"] + i]:
            out.append((sim.m.memory[symbols["_tgt_x"] + i],
                        sim.m.memory[symbols["_tgt_y"] + i]))
    return out


def solid(sim, x, y):
    if x < 0 or x > 19 or y < 0 or y > 9:
        return True
    if grid(sim, x, y) in (2, 8):
        return True
    return (x, y) in targets(sim)


def bfs(sim, start, goals, avoid=()):
    avoid = set(avoid)
    goals = set(goals)
    if start in goals:
        return [start]
    prev = {start: None}
    queue = [start]
    while queue:
        cur = queue.pop(0)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nxt = (cur[0] + dx, cur[1] + dy)
            if nxt in prev or nxt in avoid:
                continue
            if solid(sim, nxt[0], nxt[1]):
                continue
            prev[nxt] = cur
            if nxt in goals:
                path = [nxt]
                while prev[path[-1]] is not None:
                    path.append(prev[path[-1]])
                return list(reversed(path))
            queue.append(nxt)
    return None


def guard_avoid(sim, radius=1):
    gx, gy = guard(sim)
    out = []
    for x in range(20):
        for y in range(10):
            if abs(x - gx) + abs(y - gy) <= radius:
                out.append((x, y))
    return out


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = player(sim)
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.03)
        if player(sim) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.02)
    return player(sim) != before


def goto(sim, goals, joy=False, avoid=(), steps=80):
    goals = set(goals)
    for _ in range(steps):
        if player(sim) in goals:
            return True
        if sim.var("_phase_no") != 1:
            return player(sim) in goals
        av = list(avoid) + guard_avoid(sim, 2)
        path = bfs(sim, player(sim), goals, av)
        if path is None:
            path = bfs(sim, player(sim), goals,
                       list(avoid) + guard_avoid(sim, 1))
        if path is None:
            path = bfs(sim, player(sim), goals,
                       list(avoid) + [guard(sim)])
        if path is None or len(path) < 2:
            return player(sim) in goals
        dx = path[1][0] - path[0][0]
        dy = path[1][1] - path[0][1]
        d = "R" if dx > 0 else "L" if dx < 0 else \
            "D" if dy > 0 else "U"
        press_dir(sim, d, joy)
    return player(sim) in goals


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    sim.run(0.3)
    before = pat(sim, 9)
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.03)
        if pat(sim, 9) != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.2)
    return pat(sim, 9) != before


def blast_cells(sim, cx, cy):
    r = sim.var("_q_correct")
    out = []
    for d in range(-r, r + 1):
        out.append((cx + d, cy))
        out.append((cx, cy + d))
    return out


def wait_explosion(sim, joy=False):
    # foge da cruz e do fiscal ate explodir
    for _ in range(200):
        if sim.var("_charge_left") <= 0:
            break
        cx = sim.var("_charge_x")
        cy = sim.var("_charge_y")
        cross = blast_cells(sim, cx, cy)
        px, py = player(sim)
        gx, gy = guard(sim)
        if (px, py) in cross or abs(px - gx) + abs(py - gy) <= 3:
            safe = [(x, y) for x in range(20) for y in range(10)
                    if (x, y) not in cross
                    and not solid(sim, x, y)
                    and abs(x - gx) + abs(y - gy) >= 6]
            if not safe:
                safe = [(x, y) for x in range(20) for y in range(10)
                        if (x, y) not in cross
                        and not solid(sim, x, y)]
            goto(sim, safe, joy, steps=25)
        else:
            sim.run(0.2)
    for _ in range(60):
        if sim.var("_phase_no") != 1:
            break
        sim.run(0.2)


def demolish_one(sim, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    before_t = pat(sim, 1)
    before_m = sim.var("_matches_no")
    r = sim.var("_q_correct")
    best = None
    for (tx, ty) in targets(sim):
        for d in range(-r, r + 1):
            for cell in ((tx + d, ty), (tx, ty + d)):
                if solid(sim, cell[0], cell[1]):
                    continue
                cross = blast_cells(sim, cell[0], cell[1])
                safe = [(x, y) for x in range(20)
                        for y in range(10)
                        if (x, y) not in cross
                        and not solid(sim, x, y)]
                flee = bfs(sim, cell, safe)
                if flee is None or len(flee) > 7:
                    continue
                path = bfs(sim, player(sim), [cell],
                           guard_avoid(sim, 1))
                if path is None:
                    continue
                gx, gy = guard(sim)
                score = len(path) + max(
                    0, 6 - (abs(cell[0] - gx)
                            + abs(cell[1] - gy))) * 3
                if best is None or score < best[0]:
                    best = (score, cell)
    if best is None:
        return False
    if not goto(sim, [best[1]], joy):
        return False
    if not fire(sim, joy):
        return False
    wait_explosion(sim, joy)
    px, py = player(sim)
    gx, gy = guard(sim)
    if sim.var("_phase_no") == 1 and \
            abs(px - gx) + abs(py - gy) <= 3:
        far = [(x, y) for x in range(20) for y in range(10)
               if not solid(sim, x, y)
               and abs(x - gx) + abs(y - gy) >= 9]
        goto(sim, far, joy, steps=30)
    for _ in range(40):
        if pat(sim, 1) < before_t:
            return True
        if sim.var("_matches_no") > before_m:
            return True
        if sim.var("_phase_no") == 1:
            break
        sim.run(0.3)
    return pat(sim, 1) < before_t or \
        sim.var("_matches_no") > before_m


def demolish_building(sim, joy=False, save=False):
    before_m = sim.var("_matches_no")
    for _ in range(14):
        if sim.var("_matches_no") > before_m:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before_m
        if not wait_phase(sim, 1, 60):
            return False
        if save:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            save = False
        if not demolish_one(sim, joy):
            if sim.var("_lives_no") <= 0:
                return False
            wait_phase(sim, 1, 60)
    return sim.var("_matches_no") > before_m



sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3531", sim.var("_round_no") == 3531)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 5", press_until(sim, "B", "_opt_lives", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 3 predios", sim.var("_nsym_no") == 3)
check("3 vidas", sim.var("_lives_no") == 3)
check("predio 1", sim.var("_year_no") == 1)
check("jogador comeca", player(sim) == (1, 8), str(player(sim)))
check("alvos 4", pat(sim, 1) == 4 and pat(sim, 14) == 4)
check("cargas 8", pat(sim, 9) == 8, str(pat(sim, 9)))
check("tempo facil 60s", pat(sim, 13) == 60, str(pat(sim, 13)))
check("faltam 3 predios", pat(sim, 8) == 3)
check("cena ativa", pat(sim, 10) == 1)
check("inv jogador", inv(sim, "_inv_x", 0) == 1 and inv(sim, "_inv_y", 0) == 8)
check("cota nao cumprida", pat(sim, 5) == 0)
check("relogio cheio", sim.var("_round_timer") > 1700, str(sim.var("_round_timer")))
check("parede na grade", grid(sim, 6, 0) == 2, str(grid(sim, 6, 0)))
check("barreira na grade", grid(sim, 3, 5) == 8, str(grid(sim, 3, 5)))
check("alvo rachado", (4, 2) in targets(sim), str(targets(sim)))
check("fiscal longe", guard(sim) == (18, 0), str(guard(sim)))
check("raio facil 2", sim.var("_q_correct") == 2)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = player(sim)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", player(sim) == _before, str(player(sim)))
# caixa de TNT da carga extra
check("chega na TNT", goto(sim, [(1, 1)]), str(player(sim)))
check("TNT carga +1", pat(sim, 9) == 9, str(pat(sim, 9)))
check("evento TNT", pat(sim, 15) == 2, str(pat(sim, 15)))
check("demole alvo 1", demolish_one(sim), str(pat(sim, 1)))
check("alvo vale pontos", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("evento alvo", pat(sim, 15) in (1, 3), str(pat(sim, 15)))
check("alvos caidos 1", sim.var("_hung_no") >= 1)
# ficar na cruz custa vida e o predio recomeca
_far = [(x, y) for x in range(20) for y in range(10)
        if not solid(sim, x, y)
        and abs(x - guard(sim)[0]) + abs(y - guard(sim)[1]) >= 12]
check("longe do fiscal", goto(sim, _far), str(player(sim)))
_lives0 = sim.var("_lives_no")
check("poe carga e fica", fire(sim))
for _ in range(80):
    if sim.var("_lives_no") < _lives0:
        break
    sim.run(0.3)
check("explosao custa vida", sim.var("_lives_no") == _lives0 - 1,
      str(sim.var("_lives_no")))
check("evento explosao", pat(sim, 15) == 8, str(pat(sim, 15)))
check("predio recomeca", wait_phase(sim, 1, 60) and pat(sim, 1) == 4,
      str(pat(sim, 1)))
check("cargas refeitas", pat(sim, 9) == 8, str(pat(sim, 9)))
check("demole predio 1", demolish_building(sim), str(sim.var("_matches_no")))
check("predio 2", wait_phase(sim, 1, 60) and sim.var("_year_no") == 2,
      str(sim.var("_year_no")))
check("demole predio 2", demolish_building(sim, save=True),
      str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") == 3,
      str(sim.var("_lives_no")))
check("predio 3", wait_phase(sim, 1, 60) and sim.var("_year_no") == 3,
      str(sim.var("_year_no")))
check("demole predio 3", demolish_building(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("predios contados", sim.var("_done_no") >= 3, str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("B cota 5 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 5 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("cinco de cota", sim.var("_nsym_no") == 5)
check("faltam 5", pat(sim, 8) == 5, str(pat(sim, 8)))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera predios", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 1))
check("A normal de novo", press_until(sim, "A", "_opt_speed", 1))
check("A dificil de novo", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("tempo dificil 30s", pat(sim, 13) == 30, str(pat(sim, 13)))
check("alvos dificil 8", pat(sim, 1) == 8, str(pat(sim, 1)))
check("cargas dificil 10", pat(sim, 9) == 10, str(pat(sim, 9)))
check("raio dificil 1", sim.var("_q_correct") == 1)
# tempo esgotado fugindo do fiscal
_lives0 = sim.var("_lives_no")
_timeout = False
for _ in range(300):
    if sim.var("_lives_no") < _lives0:
        _timeout = True
        break
    px, py = player(sim)
    gx, gy = guard(sim)
    if abs(px - gx) + abs(py - gy) <= 4:
        far = [(x, y) for x in range(20) for y in range(10)
               if not solid(sim, x, y)
               and abs(x - gx) + abs(y - gy) >= 10]
        goto(sim, far, steps=30)
    else:
        sim.run(0.3)
check("tempo esgotado", _timeout, str(sim.var("_lives_no")))
check("evento tempo", pat(sim, 15) == 9, str(pat(sim, 15)))
check("pausa dificil", press_until(sim, " ", "_game_state", 3))
check("titulo dificil", press_until(sim, "T", "_game_state", 0))
check("A facil de novo", press_until(sim, "A", "_opt_speed", 0))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.2)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy demole alvo", demolish_one(sim, joy=True), str(pat(sim, 1)))
check("joy alvo contado", sim.var("_hung_no") >= 1)
# derrota: ficar na cruz da propria carga
for _ in range(6):
    if sim.var("_lives_no") <= 0:
        break
    if sim.var("_game_state") != 2:
        break
    if not wait_phase(sim, 1, 60):
        break
    _l0 = sim.var("_lives_no")
    fire(sim, joy=True)
    for _ in range(80):
        if sim.var("_lives_no") < _l0:
            break
        sim.run(0.3)
check("derrota vidas zeram", sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
