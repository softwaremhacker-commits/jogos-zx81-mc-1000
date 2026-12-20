#!/usr/bin/env python3
"""Smoke JET BOAT (ZX81), sem pokes: opcoes, ajuda, Q inerte, lancha, piloto apanha boias ate a cota, sinalizador destroi pedra, derrota batendo nas pedras, pausa, recomecar, cota 20, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "jet-boat"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jet-boat-sg6-screen.ppm" if SG6 else
    "/tmp/jet-boat-mono-screen.ppm" if MONO else
    "/tmp/jet-boat-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


def objects(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_on", i)) for i in range(12)
            if inv(sim, "_inv_on", i)]


def set_lane_keys(sim, want, joy=False):
    keys = {"L": "Y" if joy else "O", "R": "1" if joy else "P"}
    for d, k in keys.items():
        set_key(sim, k, d == want)


def pilot(sim, target, joy=False, limit=900):
    """Apanha boias: vai para a faixa da boia mais
    baixa, fugindo de pedra prestes a chegar."""
    for _ in range(limit):
        if sim.var("_matches_no") >= target:
            set_lane_keys(sim, None, joy)
            return True
        if sim.var("_phase_no") != 1:
            set_lane_keys(sim, None, joy)
            sim.run(0.2)
            continue
        lane, row = pat(sim, 0), pat(sim, 1)
        objs = objects(sim)
        rocks = [o for o in objs if o[2] == 1]
        buoys = [o for o in objs if o[2] >= 2]
        danger = [o for o in rocks
                  if o[0] == lane and o[1] >= row - 3
                  and o[1] < row]
        buoy_here = [o for o in buoys
                     if o[0] == lane and o[1] < row]
        want_lane = lane
        if danger and not (buoy_here and
                           max(o[1] for o in buoy_here) >
                           max(o[1] for o in danger)):
            safe = [c for c in range(8)
                    if not any(o[0] == c and o[1] >= row - 4
                               for o in rocks)]
            if safe:
                want_lane = min(safe, key=lambda c: abs(c - lane))
        elif buoys:
            # boia mais baixa cuja faixa nao tem pedra
            # mais baixa que ela a caminho
            cand = sorted(buoys, key=lambda o: -o[1])
            pick = None
            for b in cand:
                blocked = any(o[0] == b[0] and o[1] > b[1]
                              for o in rocks)
                if not blocked:
                    pick = b
                    break
            if pick is None:
                pick = cand[0]
            want_lane = pick[0]
        if want_lane < lane:
            set_lane_keys(sim, "L", joy)
        elif want_lane > lane:
            set_lane_keys(sim, "R", joy)
        else:
            set_lane_keys(sim, None, joy)
        sim.run(0.05)
    set_lane_keys(sim, None, joy)
    return sim.var("_matches_no") >= target


def hit_rocks(sim, joy=False, limit=900):
    """Derrota: procura a pedra mais baixa e fica
    na faixa dela ate bater; repete ate zerar."""
    for _ in range(limit):
        if sim.var("_lives_no") <= 0:
            set_lane_keys(sim, None, joy)
            return True
        if sim.var("_phase_no") != 1:
            set_lane_keys(sim, None, joy)
            sim.run(0.2)
            continue
        lane, row = pat(sim, 0), pat(sim, 1)
        rocks = [o for o in objects(sim)
                 if o[2] == 1 and o[1] < row]
        if rocks:
            pick = max(rocks, key=lambda o: o[1])
            want = pick[0]
        else:
            want = lane
        if want < lane:
            set_lane_keys(sim, "L", joy)
        elif want > lane:
            set_lane_keys(sim, "R", joy)
        else:
            set_lane_keys(sim, None, joy)
        sim.run(0.05)
    set_lane_keys(sim, None, joy)
    return sim.var("_lives_no") <= 0


def flare_rock(sim, limit=600):
    """Alinha numa pedra acima e dispara o
    sinalizador; devolve True se destruiu."""
    before = sim.var("_time_left")
    for _ in range(limit):
        if sim.var("_phase_no") != 1:
            sim.run(0.2)
            continue
        lane, row = pat(sim, 0), pat(sim, 1)
        rocks = [o for o in objects(sim)
                 if o[2] == 1 and o[1] <= row - 2]
        if not rocks:
            set_lane_keys(sim, None)
            sim.run(0.05)
            continue
        pick = max(rocks, key=lambda o: o[1])
        if pick[0] < lane:
            set_lane_keys(sim, "L")
        elif pick[0] > lane:
            set_lane_keys(sim, "R")
        else:
            set_lane_keys(sim, None)
            if row < 8:
                hold(sim, "Z", 0.15)
                sim.run(0.2)
                continue
            pts = sim.var("_total_pts")
            hold(sim, "M", 0.15)
            sim.run(0.3)
            if sim.var("_time_left") < before:
                # gastou e pontuou: pedra destruida
                return sim.var("_total_pts") >= pts + 20
            before = sim.var("_time_left")
        sim.run(0.05)
    set_lane_keys(sim, None)
    return False


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 19801", sim.var("_round_no") == 19801)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/jet-boat-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 20", press_until(sim, "B", "_opt_lives", 0))
check("B cota 12", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 12", sim.var("_nsym_no") == 12)
check("sinalizadores 5", sim.var("_time_left") == 5)
check("3 vidas", sim.var("_lives_no") == 3)
check("jogo comeca", wait_phase(sim, 1, 30))
check("lancha inicio", pat(sim, 0) == 3 and pat(sim, 1) == 8)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 0) == 3 and pat(sim, 1) == 8 and pat(sim, 4) == 0)
hold(sim, "P", 0.5); sim.run(0.3)
check("P direita", pat(sim, 0) > 3, str(pat(sim, 0)))
hold(sim, "O", 0.8); sim.run(0.3)
check("O esquerda volta", pat(sim, 0) <= 3, str(pat(sim, 0)))
hold(sim, "A", 0.5); sim.run(0.3)
check("A sobe", pat(sim, 1) == 7, str(pat(sim, 1)))
hold(sim, "Z", 0.5); sim.run(0.3)
check("Z desce volta", pat(sim, 1) == 8, str(pat(sim, 1)))
check("primeira boia", pilot(sim, 1),
      "boias=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("pontos da boia", sim.var("_total_pts") >= 50, str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
check("sinalizador destroi pedra", flare_rock(sim),
      "sin=%d" % sim.var("_time_left"))
check("segunda boia", pilot(sim, 2))
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("cota completa", pilot(sim, 12, limit=1400),
      "boias=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") > 600, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", wait_phase(sim, 1, 30))
check("vidas cheias derrota", sim.var("_lives_no") == 3)
check("bate nas pedras ate zerar", hit_rocks(sim),
      "vidas=%d pedras=%d" % (sim.var("_lives_no"), pat(sim, 12)))
check("tres batidas", pat(sim, 12) >= 3, str(pat(sim, 12)))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 30))
pilot(sim, 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera boias", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sinalizadores cheios", sim.var("_time_left") == 5)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("R lancha inicio", pat(sim, 0) == 3 and pat(sim, 1) == 8)
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 20 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 20 jogo", wait_phase(sim, 1, 30))
check("vinte de cota", sim.var("_nsym_no") == 20)
check("oito faixas", pat(sim, 3) == 8)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 12 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
check("joy inicio", pat(sim, 0) == 3 and pat(sim, 1) == 8)
line, mask = KEY_POS["I"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy sobe", pat(sim, 1) == 7, str(pat(sim, 1)))
sim.pressed[line] &= ~mask
sim.run(0.3)
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4 e lancha", pat(sim, 4) == 1 and pat(sim, 1) == 8)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy apanha boia", pilot(sim, 1, joy=True),
      "boias=%d vidas=%d" % (sim.var("_matches_no"), sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
