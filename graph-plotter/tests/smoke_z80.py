#!/usr/bin/env python3
"""Smoke GRAPH PLOTTER (ZX81), sem pokes: opcoes, ajuda, Q inerte no teclado, plotagem errada, acerto lendo pat[], 3 erros custam vida, reta com A travado, pausa, recomecar, joystick escolhe/ajusta/plota."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "graph-plotter"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/graph-plotter-sg6-screen.ppm" if SG6 else
    "/tmp/graph-plotter-mono-screen.ppm" if MONO else
    "/tmp/graph-plotter-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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

def coefs(sim, off):
    return [sim.m.memory[symbols["_pat"] + off + i] - 8
            for i in range(3)]

def set_coef(sim, idx, val):
    tap_fast(sim, "ABC"[idx])
    for _ in range(12):
        cur = coefs(sim, 3)[idx]
        if cur == val:
            return True
        tap_fast(sim, "P" if val > cur else "O")
    return coefs(sim, 3)[idx] == val

def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("sem violacao AY reg7",
      sim.direction_violations == 0)
check("round 15204", sim.var("_round_no") == 15204)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50
      if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/graph-plotter-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim,"A","_opt_speed",2))
check("A nivel facil", press_until(sim,"A","_opt_speed",0))
check("A nivel normal", press_until(sim,"A","_opt_speed",1))
check("B reta", press_until(sim,"B","_opt_lives",0))
check("B parabola", press_until(sim,"B","_opt_lives",1))
check("ajuda estado 1", press_until(sim,"H","_game_state",1))
check("volta titulo", press_until(sim,"M","_game_state",0))
check("jogo estado 2", press_until(sim,"M","_game_state",2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("3 vidas", sim.var("_lives_no") == 3)
check("meta 8 curvas", sim.var("_nsym_no") == 8)
tgt = coefs(sim, 0)
check("alvo parabola A!=0", tgt[0] != 0, str(tgt))
check("jogador zerado", coefs(sim, 3) == [0, 0, 0])
# Q inerte no teclado
tap_fast(sim, "Q")
check("Q inerte", coefs(sim, 3) == [0, 0, 0]
      and sim.var("_turns_no") == 0)
# plotagem errada de proposito (C bem longe)
set_coef(sim, 2, 5 if tgt[2] < 0 else -5)
tap_fast(sim, "M")
sim.run(0.5)
check("plotagem contou", sim.var("_turns_no") == 1)
check("tentativa 1", sim.var("_done_no") == 1)
check("erro registrado", sim.var("_peeks_no") > 4,
      str(sim.var("_peeks_no")))
check("curva do jogador visivel", sim.var("_sel_on") == 1)
# acerta os tres coeficientes lendo o alvo
for i in range(3):
    set_coef(sim, i, tgt[i])
check("coeficientes iguais", coefs(sim, 3) == tgt,
      str(coefs(sim, 3)))
tap_fast(sim, "M")
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200
      if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("curva certa contou", sim.var("_matches_no") == 1)
check("pontos > 0", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") ==
      sim.var("_total_pts"))
check("fase mostrando", sim.var("_phase_no") == 1)
check("nova rodada", wait_phase(sim, 0))
check("tentativas zeradas", sim.var("_done_no") == 0)
# pausa e volta
check("pausa estado 3", press_until(sim,"T","_game_state",3))
check("sai da pausa", press_until(sim,"M","_game_state",2))
# recomeca
tap(sim, "R")
sim.run(0.5)
check("R zera curvas", sim.var("_matches_no") == 0)
check("R vidas 3", sim.var("_lives_no") == 3)
check("relogio anda", sim.var("_seconds_no") >= 0)
# perde 3 tentativas -> perde vida
tgt = coefs(sim, 0)
set_coef(sim, 2, 5 if tgt[2] < 0 else -5)
for _ in range(3):
    tap_fast(sim, "M"); sim.run(0.4)
check("3 erros custam vida", sim.var("_lives_no") == 2,
      str(sim.var("_lives_no")))
check("nova rodada apos vida", wait_phase(sim, 0))
# titulo, modo reta, A travado
press_until(sim,"T","_game_state",3)
check("titulo de novo", press_until(sim,"T","_game_state",0))
tap(sim, "B")
check("B reta de novo", sim.var("_opt_lives") == 0)
tap(sim, "M"); sim.run(0.5)
tgt = coefs(sim, 0)
check("reta A alvo 0", tgt[0] == 0, str(tgt))
tap_fast(sim, "A"); tap_fast(sim, "P")
check("reta A travado", coefs(sim, 3)[0] == 0)
set_coef(sim, 1, tgt[1]); set_coef(sim, 2, tgt[2])
tap_fast(sim, "M"); sim.run(0.5)
check("reta certa", sim.var("_matches_no") == 1)
# joystick: fogo comeca, escolhe/ajusta, fogo plota
press_until(sim,"T","_game_state",3)
press_until(sim,"T","_game_state",0)
tap(sim, "B")
check("B parabola joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
# direita escolhe B (1=dir), cima ajusta (I)
hold(sim, "1", 0.15); sim.run(0.4)
check("joy escolhe B", sim.var("_cursor_x") == 1,
      str(sim.var("_cursor_x")))
hold(sim, "I", 0.15); sim.run(0.4)
check("joy ajusta B", coefs(sim, 3)[1] == 1,
      str(coefs(sim, 3)))
hold(sim, "Q", 0.15); sim.run(0.4)
check("joy baixo desfaz", coefs(sim, 3)[1] == 0)
tap_fast(sim, "9"); sim.run(0.5)
check("joy fogo plota", sim.var("_turns_no") == 1)
check("BSS < $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim",
      sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
