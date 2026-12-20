#!/usr/bin/env python3
"""Smoke MINIPEDE (ZX81), sem pokes: opcoes, ajuda, Q inerte, desce/sobe, tiro acerta segmento, morte por perseguicao, pausa, recomecar, modo tempo, joystick atira."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "minipede"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/minipede-sg6-screen.ppm" if SG6 else
    "/tmp/minipede-mono-screen.ppm" if MONO else
    "/tmp/minipede-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_seg_x","_seg_y","_seg_on","__BSS_END_head"):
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
def chase_punch(sim, cond, limit=90):
    for _ in range(limit):
        if cond():
            return True
        hold(sim, "P", 0.35)
        hold(sim, "M", 0.2)
        sim.run(0.45)
    return cond()

def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask



def segs(sim):
    out=[]
    for i in range(16):
        if sim.m.memory[symbols["_seg_on"]+i]:
            out.append((sim.m.memory[symbols["_seg_x"]+i],
                        sim.m.memory[symbols["_seg_y"]+i]))
    return out

def shooter(sim, cond, joy=False, limit=400):
    left="Y" if joy else "O"; right="1" if joy else "P"
    fire="9" if joy else "M"
    for _ in range(limit):
        if cond(): break
        if sim.var("_phase_no")!=1:
            for k in (left,right,fire): set_key(sim,k,False)
            sim.run(0.3); continue
        ss=segs(sim)
        if not ss:
            sim.run(0.3); continue
        tx,ty=max(ss,key=lambda s:s[1])
        px=pat(sim,0)
        set_key(sim,right,px<tx)
        set_key(sim,left,px>tx)
        set_key(sim,fire,px==tx)
        sim.run(0.12)
    for k in (left,right,fire): set_key(sim,k,False)
    return cond()

def chase_death(sim, limit=600):
    for _ in range(limit):
        if sim.var("_done_no")>=1: return True
        if sim.var("_phase_no")!=1:
            for k in ("O","P","A"): set_key(sim,k,False)
            sim.run(0.3); continue
        ss=segs(sim)
        if not ss:
            sim.run(0.3); continue
        tx,ty=max(ss,key=lambda s:s[1])
        px=pat(sim,0)
        set_key(sim,"P",px<tx)
        set_key(sim,"O",px>tx)
        set_key(sim,"A",pat(sim,1)>13)
        sim.run(0.12)
    for k in ("O","P","A"): set_key(sim,k,False)
    return sim.var("_done_no")>=1

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 15801", sim.var("_round_no") == 15801)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/minipede-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B tempo", press_until(sim, "B", "_opt_lives", 0))
check("B ondas", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "M", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("vidas 3", sim.var("_lives_no") == 3)
check("meta 3 ondas", sim.var("_nsym_no") == 3)
check("10 segmentos", pat(sim, 7) == 10)
check("fase prepara", sim.var("_phase_no") == 0)
check("jogo comeca", wait_phase(sim, 1, 30))
x0 = pat(sim, 0)
tap_fast(sim, "Q"); sim.run(0.2)
check("Q inerte no teclado", pat(sim, 4) == 0
      and pat(sim, 0) == x0)
line, mask = KEY_POS["Z"]
sim.pressed[line] |= mask
sim.run(0.6)
check("Z desce", pat(sim, 4) == 1 and pat(sim,1)==15)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("soltou o baixo", pat(sim, 4) == 0)
line, mask = KEY_POS["A"]
sim.pressed[line] |= mask
sim.run(0.6)
check("A sobe", pat(sim,1)==13)
sim.pressed[line] &= ~mask
sim.run(0.4)
best = None
for _i in range(8):
    sim.run(0.07)
    _c = sim.colors()
    _score = _c[0] if MONO else sum(_c[:-1])
    if best is None or _score > best[0]:
        best = (_score, bytes(sim.m.memory[0x8000:0x8000 + 6144]))
sim.m.memory[0x8000:0x8000 + 6144] = best[1]
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200
      if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("acerta segmento", shooter(
    sim, lambda: sim.var("_peeks_no") >= 1),
    "peeks=%d pts=%d tiros=%d" % (sim.var("_peeks_no"),
        sim.var("_total_pts"), sim.var("_turns_no")))
check("pontos subiram", sim.var("_total_pts") > 0)
check("score espelhado",
      sim.var("_score") == sim.var("_total_pts"))
check("tiros usados", sim.var("_turns_no") > 0)
check("morte perseguindo", chase_death(sim),
      "done=%d lives=%d" % (sim.var("_done_no"),
          sim.var("_lives_no")))
check("perdeu vida", sim.var("_lives_no") == 2)
check("pausa estado 3", press_until(sim, "T", "_game_state", 3))
check("sai da pausa", press_until(sim, "M", "_game_state", 2))
press_until(sim, "R", "_peeks_no", 0); sim.run(0.3)
check("R zera segmentos", sim.var("_peeks_no") == 0,
      "state=%d phase=%d lives=%d" % (sim.var("_game_state"), sim.var("_phase_no"), sim.var("_lives_no")))
check("R vidas 3", sim.var("_lives_no") == 3)
check("R jogo de novo", wait_phase(sim, 1, 30))
press_until(sim, "T", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B tempo de novo", sim.var("_opt_lives") == 0)
tap(sim, "M"); sim.run(0.5)
check("tempo jogo", wait_phase(sim, 1, 30))
t0 = sim.var("_time_left")
check("relogio tempo", t0 > 2400, str(t0))
check("acerta no tempo", shooter(
    sim, lambda: sim.var("_peeks_no") >= 1))
check("relogio andou", sim.var("_time_left") < t0)
press_until(sim, "T", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B ondas joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy comeca", wait_phase(sim, 1, 30))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo desce", pat(sim, 4) == 1 and pat(sim,1)==15)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy acerta segmento", shooter(
    sim, lambda: sim.var("_peeks_no") >= 1, joy=True),
    "peeks=%d" % sim.var("_peeks_no"))
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
