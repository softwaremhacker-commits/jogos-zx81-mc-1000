#!/usr/bin/env python3
"""Smoke SIMPLE BREAKOUT (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "simple-breakout"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/simple-breakout-sg6-screen.ppm" if SG6 else
    "/tmp/simple-breakout-mono-screen.ppm" if MONO else
    "/tmp/simple-breakout-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_spar_y","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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


def pilot(sim, joy=False, save=False):
    """Segue a bola com a raquete, variando o ponto de
    contato para dar efeito, ate limpar um muro."""
    keys = KEYS_JOY if joy else KEYS_KB
    before = sim.var("_matches_no")
    saved = False
    trips = 0
    prev_bdy = 0
    for step in range(14000):
        if sim.var("_matches_no") > before:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_matches_no") > before
        bx = pat(sim, 6)
        by = pat(sim, 7)
        px = pat(sim, 9)
        bdy = sim.var("_spar_state")
        bdx = sim.var("_spar_target")
        if prev_bdy > 0 and bdy < 0:
            trips += 1
        prev_bdy = bdy
        if bdy > 0:
            land = bx + bdx * (9 - by)
            while land < 1 or land > 18:
                if land < 1:
                    land = 2 - land
                if land > 18:
                    land = 36 - land
            # simula as 3 trajetorias da raquete
            # (ponta esquerda, centro reto, ponta
            # direita) e escolhe a que acerta tijolo
            rel = None
            width = 4 if sim.var("_opt_speed") == 0 else 3
            cands = ((0, -1), (1, 0), (width - 1, 1))
            for cand_rel, cand_dx in cands:
                if not 0 <= land - cand_rel <= 20 - width:
                    continue
                for t in range(1, 9):
                    yy = 8 - t
                    if yy > 3:
                        continue
                    xx = land + cand_dx * t
                    while xx < 1 or xx > 18:
                        if xx < 1:
                            xx = 2 - xx
                        if xx > 18:
                            xx = 36 - xx
                    if 1 <= grid(sim, xx, yy) <= 3:
                        rel = cand_rel
                        break
                if rel is not None:
                    break
            if rel is None:
                rel = cands[(trips
                             + sim.var("_done_no")) % 3][0]
            want = land - rel
        else:
            want = bx - 1
        want = max(0, min(20 - (4 if sim.var("_opt_speed") == 0 else 3), want))
        set_key(sim, keys["L"], px > want)
        set_key(sim, keys["R"], px < want)
        # efeito: se a subida nao acerta tijolo mas
        # invertendo agora acertaria, aperta fogo
        if (bdy < 0 and sim.var("_ore_price") == 0
                and sim.var("_spar_timer") == 0):
            def hits(dx):
                xx, yy = bx, by
                for _t in range(12):
                    xx += dx
                    yy -= 1
                    if xx < 1:
                        xx = 2 - xx
                        dx = 1
                    if xx > 18:
                        xx = 36 - xx
                        dx = -1
                    if yy < 0:
                        return False
                    if yy <= 3 and 1 <= grid(sim, xx, yy) <= 3:
                        return True
                return False
            if not hits(bdx) and hits(-bdx if bdx else 1):
                set_key(sim, keys["F"], True)
                sim.run(0.12)
                set_key(sim, keys["F"], False)
        sim.run(0.05)
        if save and not saved and inv(sim, "_inv_y", 1) >= 6:
            set_key(sim, keys["L"], False)
            set_key(sim, keys["R"], False)
            sim.run(0.2)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
    set_key(sim, keys["L"], False)
    set_key(sim, keys["R"], False)
    return sim.var("_matches_no") > before


def suicide(sim, joy=False):
    """Foge da bola ate perder todas as vidas."""
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(16000):
        if sim.var("_game_state") != 2:
            break
        if sim.var("_lives_no") <= 0:
            break
        bx = pat(sim, 6)
        by = pat(sim, 7)
        px = pat(sim, 9)
        bdy = sim.var("_spar_state")
        bdx = sim.var("_spar_target")
        if bdy > 0:
            land = bx + bdx * (9 - by)
            while land < 1 or land > 18:
                if land < 1:
                    land = 2 - land
                if land > 18:
                    land = 36 - land
        else:
            land = bx
        want = 0 if land > 9 else 16
        set_key(sim, keys["L"], px > want)
        set_key(sim, keys["R"], px < want)
        sim.run(0.05)
    set_key(sim, keys["L"], False)
    set_key(sim, keys["R"], False)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 6141", sim.var("_round_no") == 6141)
cols = sim.colors()
check("titulo com desenho",
      sum(cols[:-1]) > 50 if not MONO else cols[0] > 500,
      str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil",
      press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil",
      press_until(sim, "A", "_opt_speed", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 0))
check("B cota 1", press_until(sim, "B", "_opt_lives", 1))
check("B cota 2 jogo", press_until(sim, "B", "_opt_lives", 0))
check("ajuda estado 1",
      press_until(sim, "H", "_game_state", 1))
check("volta titulo",
      press_until(sim, "M", "_game_state", 0))
check("jogo estado 2",
      press_until(sim, "\n", "_game_state", 2))
check("teclado modo",
      sim.var("_control_joystick_mode") == 0)
check("cota 2 muros", sim.var("_nsym_no") == 2)
check("dez bolas", sim.var("_lives_no") == 10)
check("rodada 1", sim.var("_year_no") == 1)
check("40 tijolos", pat(sim, 13) == 40, str(pat(sim, 13)))
check("limite 40", sim.var("_limit_no") == 40)
check("sem muros", sim.var("_matches_no") == 0)
check("sem tijolos quebrados", sim.var("_done_no") == 0)
check("sem bolas perdidas", sim.var("_hung_no") == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("bola no saque",
      pat(sim, 7) == 8, str((pat(sim, 6), pat(sim, 7))))
check("raquete centrada", pat(sim, 9) == 8, str(pat(sim, 9)))
for _ in range(30):
    _nb = sum(1 for _r in range(4) for _c in range(5, 15)
              if 1 <= grid(sim, _c, _r) <= 3)
    if _nb >= 28:
        break
    sim.run(0.1)
_nb = sum(1 for _r in range(4) for _c in range(5, 15)
          if 1 <= grid(sim, _c, _r) <= 3)
check("grade tijolos", _nb >= 28, str(_nb))
check("grade parede", grid(sim, 0, 5) == 7,
      str(grid(sim, 0, 5)))
for _ in range(30):
    if any(grid(sim, _c, 9) == 5 for _c in range(20)):
        break
    sim.run(0.1)
check("grade raquete",
      any(grid(sim, _c, 9) == 5 for _c in range(20)),
      str((pat(sim, 9), [grid(sim, _c, 9)
           for _c in range(20)])))
check("periodo facil 4", sim.var("_round_timer") == 4,
      str(sim.var("_round_timer")))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = pat(sim, 9)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", pat(sim, 9) == _before,
      str(pat(sim, 9)))
check("piloto muro 1", pilot(sim, save=True),
      str((sim.var("_matches_no"), sim.var("_done_no"),
           sim.var("_lives_no"))))
check("40 tijolos no muro", sim.var("_done_no") >= 40,
      str(sim.var("_done_no")))
check("bola extra metade", sim.var("_ore_no") >= 1,
      str(sim.var("_ore_no")))
check("metade vida extra",
      pat(sim, 2) == 1 and sim.var("_lives_no") >= 10,
      str(sim.var("_lives_no")))
check("muro vale pontos", sim.var("_total_pts") >= 250,
      str(sim.var("_total_pts")))
check("piloto muro 2", pilot(sim),
      str((sim.var("_matches_no"), sim.var("_done_no"),
           sim.var("_lives_no"))))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("muros contados", sim.var("_matches_no") == 2)
check("tijolos contados", sim.var("_done_no") >= 80,
      str(sim.var("_done_no")))
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada",
      sum(cols[:-1]) > (5 if SG6 else 200)
      if not MONO else cols[0] > 200,
      str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5",
      press_until(sim, "X", "_game_state", 5, 6)
      or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1700,
      str(sim.var("_total_pts")))
check("volta titulo fim",
      press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("muro novo cheio", pat(sim, 13) == 40)
check("pausa estado 3",
      press_until(sim, " ", "_game_state", 3))
check("sai da pausa",
      press_until(sim, "\n", "_game_state", 2))
check("pausa de novo",
      press_until(sim, " ", "_game_state", 3))
check("R recomeca",
      press_until(sim, "R", "_game_state", 2))
check("R zera muros", sim.var("_matches_no") == 0)
check("R bolas cheias", sim.var("_lives_no") == 10)
check("R tijolos cheios", pat(sim, 13) == 40)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo",
      press_until(sim, " ", "_game_state", 3))
check("titulo de novo",
      press_until(sim, "T", "_game_state", 0))
check("B cota 1 de novo",
      press_until(sim, "B", "_opt_lives", 1))
check("cota 1 jogo",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("um de cota", sim.var("_nsym_no") == 1)
check("falta 1", pat(sim, 8) == 1, str(pat(sim, 8)))
check("pausa cota 1",
      press_until(sim, " ", "_game_state", 3))
check("titulo cota 1",
      press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy",
      press_until(sim, "B", "_opt_lives", 0))
check("A nivel normal",
      press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca",
      press_until(sim, "Q", "_game_state", 2))
check("joystick modo",
      sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("periodo normal 3", sim.var("_round_timer") == 3,
      str(sim.var("_round_timer")))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto muro", pilot(sim, joy=True),
      str((sim.var("_matches_no"), sim.var("_done_no"),
           sim.var("_lives_no"))))
check("joy muro contado", sim.var("_matches_no") >= 1)
check("pausa apos joy",
      press_until(sim, " ", "_game_state", 3))
check("titulo apos joy",
      press_until(sim, "T", "_game_state", 0))
check("jogo p derrota",
      press_until(sim, "\n", "_game_state", 2)
      and wait_phase(sim, 1, 30))
check("derrota vidas zeram", suicide(sim),
      str(sim.var("_lives_no")))
check("evento derrota", pat(sim, 15) == 8, str(pat(sim, 15)))
check("derrota estado 5",
      press_until(sim, "X", "_game_state", 5, 8)
      or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("bolas perdidas contadas", sim.var("_hung_no") >= 10,
      str(sim.var("_hung_no")))
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
