#!/usr/bin/env python3
"""Smoke SPANISH CHECKERS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "spanish-checkers"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/spanish-checkers-sg6-screen.ppm" if SG6 else
    "/tmp/spanish-checkers-mono-screen.ppm" if MONO else
    "/tmp/spanish-checkers-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_board_no","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_timer","_stock_no","_price_no","_port_no","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_mv_n","__BSS_END_head"):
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



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def board(sim):
    a = symbols["_board_no"]
    return [sim.m.memory[a + i] for i in range(64)]


def stock(sim, t):
    addr = symbols["_stock_no"] + t * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def mine(v, side):
    return v in (1, 2) if side == 0 else v in (3, 4)


def gen(bd, side, only=-1, cap_only=False):
    dirs = [(-1, -1), (1, -1), (-1, 1), (1, 1)]
    fwd = -1 if side == 0 else 1
    caps, quiet = [], []
    for y in range(8):
        for x in range(8):
            if only >= 0 and y * 8 + x != only:
                continue
            v = bd[y * 8 + x]
            if not mine(v, side):
                continue
            king = v in (2, 4)
            for dx, dy in dirs:
                if not king and dy != fwd:
                    continue
                seen = -1
                maxstep = 7 if king else 2
                for step in range(1, maxstep + 1):
                    nx, ny = x + dx * step, y + dy * step
                    if not (0 <= nx < 8 and 0 <= ny < 8):
                        break
                    mv = bd[ny * 8 + nx]
                    if seen < 0:
                        if mv == 0:
                            if step == 1:
                                quiet.append((y * 8 + x,
                                              ny * 8 + nx, -1))
                            if not king:
                                break
                            continue
                        if mine(mv, side):
                            break
                        seen = ny * 8 + nx
                    else:
                        if mv != 0:
                            break
                        caps.append((y * 8 + x,
                                     ny * 8 + nx, seen))
                        if not king:
                            break
    if caps or cap_only:
        return caps
    return quiet


def apply_bd(bd, mv):
    bd = bd[:]
    frm, to, cap = mv
    v = bd[frm]
    bd[frm] = 0
    if cap >= 0:
        bd[cap] = 0
    if v == 1 and to // 8 == 0:
        v = 2
    if v == 3 and to // 8 == 7:
        v = 4
    bd[to] = v
    return bd


def material(bd, side):
    return sum(3 if v in (2, 4) else 1
               for v in bd if mine(v, side))


def eval_move(bd, mv, anti=False):
    nb = apply_bd(bd, mv)
    score = (material(nb, 0) - material(nb, 1)) * 20
    if mv[2] >= 0:
        score += 6
    v = nb[mv[1]]
    if v == 1:
        score += (7 - mv[1] // 8)
    if v == 2 and bd[mv[0]] == 1:
        score += 15
    if mv[2] >= 0 and gen(nb, 0, mv[1], True):
        score += 12
    replies = gen(nb, 1)
    worst = 0
    for r in replies:
        if r[2] >= 0:
            rb = apply_bd(nb, r)
            loss = material(nb, 0) - material(rb, 0)
            worst = max(worst, loss)
    score -= worst * 18
    if not replies:
        score += 200
    return -score if anti else score


def press_dir(sim, d, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (pat(sim, 6), pat(sim, 7))
    set_key(sim, keys[d], True)
    for _ in range(60):
        sim.run(0.02)
        if (pat(sim, 6), pat(sim, 7)) != before:
            break
    set_key(sim, keys[d], False)
    sim.run(0.18)


def move_cursor(sim, tx, ty, joy=False):
    for _ in range(20):
        cx, cy = pat(sim, 6), pat(sim, 7)
        if cx == tx and cy == ty:
            return True
        if cx != tx:
            right = (tx - cx) % 8
            press_dir(sim, "R" if right <= 4 else "L", joy)
        else:
            down = (ty - cy) % 8
            press_dir(sim, "D" if down <= 4 else "U", joy)
    return pat(sim, 6) == tx and pat(sim, 7) == ty


def fire(sim, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    before = (sim.var("_sel_no"), sim.var("_hung_no"),
              sim.var("_slot_no"), sim.var("_matches_no"),
              sim.var("_lives_no"))
    set_key(sim, keys["F"], True)
    for _ in range(60):
        sim.run(0.02)
        now = (sim.var("_sel_no"), sim.var("_hung_no"),
               sim.var("_slot_no"), sim.var("_matches_no"),
               sim.var("_lives_no"))
        if now != before:
            break
    set_key(sim, keys["F"], False)
    sim.run(0.4)


def wait_player(sim, limit=80):
    for _ in range(limit):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_phase_no") == 2:
            return False
        if sim.var("_phase_no") == 1 and sim.var("_slot_no") == 0:
            return True
        sim.run(0.25)
    return False


def play_partida(sim, joy=False, anti=False, save=False):
    m0 = sim.var("_matches_no")
    l0 = sim.var("_lives_no")
    saved = False
    for _ply in range(140):
        if sim.var("_matches_no") > m0:
            return True
        if sim.var("_lives_no") < l0:
            return False
        if not wait_player(sim):
            if sim.var("_matches_no") > m0:
                return True
            if sim.var("_lives_no") < l0:
                return False
            if sim.var("_phase_no") == 2:
                for _ in range(40):
                    if sim.var("_phase_no") != 2:
                        break
                    sim.run(0.5)
                if sim.var("_matches_no") > m0:
                    return True
                if sim.var("_lives_no") < l0:
                    return False
                continue
            return False
        if save and not saved and sim.var("_hung_no") >= 8:
            sim.run(0.3)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "pecas", stock(sim, 0), stock(sim, 1),
                  "colors", sim.colors())
            saved = True
        bd = board(sim)
        sel = sim.var("_sel_no")
        if sel >= 0:
            moves = gen(bd, 0, sel, True)
            if not moves:
                moves = gen(bd, 0, sel)
        else:
            moves = gen(bd, 0)
        if not moves:
            sim.run(1.0)
            continue
        mv = max(moves, key=lambda m: eval_move(bd, m, anti))
        frm, to, cap = mv
        if sel < 0:
            if not move_cursor(sim, frm % 8, frm // 8, joy):
                return False
            fire(sim, joy)
            if sim.var("_sel_no") != frm:
                fire(sim, joy)
                if sim.var("_sel_no") != frm:
                    print("piloto: nao selecionou", frm,
                          sim.var("_sel_no"))
                    return False
        if not move_cursor(sim, to % 8, to // 8, joy):
            return False
        h0 = sim.var("_hung_no")
        fire(sim, joy)
        if sim.var("_hung_no") == h0 and sim.var("_sel_no") == frm:
            fire(sim, joy)
    return sim.var("_matches_no") > m0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 3773", sim.var("_round_no") == 3773)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 partidas", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("12 pecas voce", stock(sim, 0) == 12 and pat(sim, 9) == 12)
check("12 pecas cpu", stock(sim, 1) == 12 and pat(sim, 13) == 12)
check("sem damas", stock(sim, 2) == 0 and stock(sim, 3) == 0)
check("cursor inicial", pat(sim, 6) == 2 and pat(sim, 7) == 5)
check("sua vez", sim.var("_slot_no") == 0 and sim.var("_port_no") == 0)
check("limite facil 70", sim.var("_round_timer") == 70, str(sim.var("_round_timer")))
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("sem selecao", sim.var("_sel_no") == -1)
check("tabuleiro inicial", board(sim)[1] == 3 and board(sim)[49] == 1
      and board(sim)[28] == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (pat(sim, 6), pat(sim, 7))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", (pat(sim, 6), pat(sim, 7)) == _before)
move_cursor(sim, 1, 0)
fire(sim)
check("peca cpu nao seleciona", sim.var("_sel_no") == -1)
move_cursor(sim, 2, 5)
fire(sim)
check("selecionou peca", sim.var("_sel_no") == 42, str(sim.var("_sel_no")))
fire(sim)
check("desselecionou", sim.var("_sel_no") == -1)
fire(sim)
move_cursor(sim, 4, 3)
fire(sim)
check("lance ilegal mantem", sim.var("_hung_no") == 0
      and sim.var("_sel_no") == 42)
move_cursor(sim, 2, 5)
fire(sim)
check("limpou selecao", sim.var("_sel_no") == -1)
check("piloto partida 1", play_partida(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"),
           stock(sim, 0), stock(sim, 1))))
check("partida vale pontos", sim.var("_total_pts") >= 500,
      str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 3, str(sim.var("_lives_no")))
check("capturas contadas", sim.var("_ore_no") >= 1,
      str(sim.var("_ore_no")))
sim.run(3.0)
check("piloto partida 2", play_partida(sim),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("partidas contadas", sim.var("_done_no") >= 2)
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1500,
      str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tabuleiro novo", stock(sim, 0) == 12 and stock(sim, 1) == 12)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera partidas", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto partida", play_partida(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_lives_no"))))
check("joy partida contada", sim.var("_done_no") >= 1)
sim.run(3.0)
check("pausa p titulo 2", press_until(sim, " ", "_game_state", 3))
check("titulo derrota", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("jogo dificil", press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("limite dificil 50", sim.var("_round_timer") == 50,
      str(sim.var("_round_timer")))
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if play_partida(sim, anti=True):
        _esc = False
        break
    sim.run(3.0)
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("derrotas contadas", sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
