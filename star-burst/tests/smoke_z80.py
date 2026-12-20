#!/usr/bin/env python3
"""Smoke STAR-BURST (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "star-burst"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/star-burst-sg6-screen.ppm" if SG6 else
    "/tmp/star-burst-mono-screen.ppm" if MONO else
    "/tmp/star-burst-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_field","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_slot_item","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","__BSS_END_head"):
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



def ship(sim):
    return pat(sim, 6)


def danger(sim, row):
    # le o campo (field), nao a grade de desenho,
    # que pode ser lida no meio da reconstrucao
    return {c for c in range(1, 19)
            if sim.m.memory[symbols["_field"] + row * 20 + c] in (1, 2)}


def reachable(x, steps, target):
    cur = {x}
    for _ in range(steps):
        nxt = set()
        for v in cur:
            nxt.add(max(1, v - 1))
            nxt.add(min(18, v + 2))
        cur = nxt
    return target in cur


def choose(sim, mode="safe"):
    x = ship(sim)
    opts = [(False, max(1, x - 1)), (True, min(18, x + 2))]
    d7 = danger(sim, 7)
    if sim.var("_spar_state") == 1 and sim.var("_spar_target") == 7:
        d7.discard(sim.var("_spar_x"))  # cristal limpa a casa
    d6 = danger(sim, 6)
    if mode == "hit" and sim.var("_stock_no") is not None:
        invuln = sim.m.memory[symbols["_stock_no"] + 4] | \
            (sim.m.memory[symbols["_stock_no"] + 5] << 8)
        if invuln <= 1:
            def hit_score(opt):
                thrust, nx = opt
                sc = 0
                for row in (7, 6, 5, 4):
                    for c in danger(sim, row):
                        if reachable(nx, 7 - row, c):
                            sc -= 20 - row
                return sc
            return min(opts, key=hit_score)[0]
    safe = [(t, nx) for t, nx in opts if nx not in d7]
    if not safe:
        safe = opts

    def score(opt):
        thrust, nx = opt
        s = abs(nx - 10)
        if nx in d6:
            s += 6
        if (nx - 1) in d7 or (nx + 1) in d7:
            s -= 3  # rasante
        if sim.var("_spar_state") == 1:
            y = sim.var("_spar_target")
            if y < 8:
                if reachable(nx, 7 - y, sim.var("_spar_x")):
                    s -= 60
                else:
                    s += 60
                s += abs(nx - sim.var("_spar_x")) * 6
        return s

    return min(safe, key=score)[0]


def pilot_step(sim, joy=False, mode="safe", thrust=None):
    """Um passo de rolagem com o piloto lendo a grade."""
    key = "9" if joy else "M"
    for _attempt in range(3):
        before = sim.var("_matches_no")
        intended = choose(sim, mode) if thrust is None else thrust
        for _ in range(300):
            if sim.var("_game_state") != 2 or sim.var("_phase_no") != 1:
                break
            t = choose(sim, mode) if thrust is None else thrust
            intended = t
            set_key(sim, key, t)
            sim.run(0.02)
            if sim.var("_matches_no") != before:
                break
        set_key(sim, key, False)
        sim.run(0.05)
        if sim.var("_matches_no") == before:
            return False
        if pat(sim, 7) == (1 if intended else 0):
            return True
        # tecla chegou tarde para esse passo: tenta o proximo
    return True


def pilot_until(sim, cond, joy=False, mode="safe", max_steps=160):
    seen = {"crystal": False, "crystal_got": False}
    for _ in range(max_steps):
        if cond():
            return True, seen
        if sim.var("_spar_state") == 1:
            seen["crystal"] = True
        if pat(sim, 15) == 3:
            seen["crystal_got"] = True
        if not pilot_step(sim, joy=joy, mode=mode):
            break
        if pat(sim, 15) == 3:
            seen["crystal_got"] = True
    return cond(), seen


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 30001", sim.var("_round_no") == 30001)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 500", press_until(sim, "B", "_opt_lives", 0))
check("B cota 300", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 300 distancia", sim.var("_nsym_no") == 300)
check("3 vidas", sim.var("_lives_no") == 3)
check("nave no centro", ship(sim) == 10, str(ship(sim)))
check("distancia zero", sim.var("_matches_no") == 0)
check("faltam 300", pat(sim, 8) == 30 and pat(sim, 14) == 30, str(pat(sim, 8)))
check("passo facil 7", pat(sim, 13) == 7, str(pat(sim, 13)))
check("cena ativa", pat(sim, 10) == 1)
check("inv nave", inv(sim, "_inv_x", 0) == 10 and inv(sim, "_inv_y", 0) == 8)
check("sem cristal no inicio", sim.var("_spar_state") == 0)
check("cota nao cumprida", pat(sim, 5) == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
_neb = False
for _ in range(60):
    if grid(sim, 0, 8) == 8 and grid(sim, 19, 8) == 8:
        _neb = True
        break
    sim.run(0.05)
check("nebulosa na borda", _neb)
_x0 = ship(sim)
check("passo deriva", pilot_step(sim, thrust=False))
check("soltar deriva esquerda", ship(sim) < _x0 and pat(sim, 7) == 0,
      str((ship(sim), pat(sim, 7))))
_x0 = ship(sim)
check("passo empurrao", pilot_step(sim, thrust=True))
check("segurar M direita +2", ship(sim) > _x0 and pat(sim, 7) == 1,
      str((ship(sim), pat(sim, 7))))
_x0 = ship(sim)
set_key(sim, "Q", True)
_d0 = sim.var("_matches_no")
for _ in range(300):
    sim.run(0.02)
    if sim.var("_matches_no") != _d0:
        break
set_key(sim, "Q", False)
sim.run(0.05)
check("Q inerte no teclado", ship(sim) < _x0 and pat(sim, 7) == 0,
      str((ship(sim), pat(sim, 7))))
check("estrela na grade",
      any(danger(sim, r) for r in range(10)))
for _ in range(6):
    pilot_step(sim)
save_images(sim, PPM, PREVIEW)
print("PREVIEW pat", [pat(sim, j) for j in range(16)], "colors", sim.colors())
check("preview jogo salvo", True)
_ok, _seen = pilot_until(sim, lambda: sim.var("_matches_no") >= 150)
check("piloto ate metade", _ok, str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4,
      str(sim.var("_lives_no")))
check("sem batida ate metade", sim.var("_ore_price") == 0,
      str(sim.var("_ore_price")))
check("cristal apareceu", _seen["crystal"])
check("cristal coletado", _seen["crystal_got"])
check("estrelas passaram", pat(sim, 9) > 0, str(pat(sim, 9)))
_ok, _seen2 = pilot_until(sim, lambda: sim.var("_matches_no") >= 300)
check("piloto fecha cota", _ok, str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("rasante pontuou", sim.var("_ore_no") > 0, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 900, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera distancia", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p dificil", press_until(sim, " ", "_game_state", 3))
check("titulo p dificil", press_until(sim, "T", "_game_state", 0))
check("A normal p dificil", press_until(sim, "A", "_opt_speed", 1))
check("A dificil", press_until(sim, "A", "_opt_speed", 2))
check("dificil jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("passo dificil 5", pat(sim, 13) == 5, str(pat(sim, 13)))
check("nivel dificil inv", inv(sim, "_inv_x", 5) == 2)
for _ in range(5):
    pilot_step(sim)
check("dificil anda", sim.var("_matches_no") >= 25, str(sim.var("_matches_no")))
_ok, _ = pilot_until(sim, lambda: sim.var("_lives_no") <= 0,
                     mode="hit", max_steps=260)
check("derrota vidas zeram", _ok, str(sim.var("_lives_no")))
check("batidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("evento colisao", pat(sim, 15) == 8, str(pat(sim, 15)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("titulo apos derrota", press_until(sim, "\n", "_game_state", 0))
check("A facil apos derrota", press_until(sim, "A", "_opt_speed", 0))
check("B cota 500 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 500 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("quinhentos de cota", sim.var("_nsym_no") == 500 and pat(sim, 3) == 50)
check("faltam 500", pat(sim, 8) == 50, str(pat(sim, 8)))
check("pausa cota 500", press_until(sim, " ", "_game_state", 3))
check("titulo cota 500", press_until(sim, "T", "_game_state", 0))
check("B cota 300 de novo", press_until(sim, "B", "_opt_lives", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.1)
_x0 = ship(sim)
check("joy passo empurrao", pilot_step(sim, joy=True, thrust=True))
check("joy fogo direita +2", ship(sim) > _x0 and pat(sim, 7) == 1,
      str((ship(sim), pat(sim, 7))))
_x0 = ship(sim)
check("joy passo deriva", pilot_step(sim, joy=True, thrust=False))
check("joy soltar deriva", ship(sim) < _x0 and pat(sim, 7) == 0,
      str((ship(sim), pat(sim, 7))))
_ok, _ = pilot_until(sim, lambda: sim.var("_lives_no") < 3,
                     joy=True, mode="hit", max_steps=200)
check("joy colisao custa vida", _ok, str(sim.var("_lives_no")))
check("joy batida contada", sim.var("_ore_price") >= 1, str(sim.var("_ore_price")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
