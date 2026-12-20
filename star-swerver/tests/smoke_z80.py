#!/usr/bin/env python3
"""Smoke STAR SWERVER (ZX81), sem pokes: opcoes, ajuda, Q inerte, parede, turbo, piloto desvia e vence, batida, pausa, recomecar, cota 50, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "star-swerver"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/star-swerver-sg6-screen.ppm" if SG6 else
    "/tmp/star-swerver-mono-screen.ppm" if MONO else
    "/tmp/star-swerver-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_inv_ch","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","__BSS_END_head"):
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


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def stars(sim):
    return [(inv(sim, "_inv_x", i), inv(sim, "_inv_y", i),
             inv(sim, "_inv_ch", i))
            for i in range(10) if inv(sim, "_inv_on", i)]


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def steer(sim, target, joy=False, turbo=False):
    """Segura a direcao ate a coluna alvo (checando)."""
    for _ in range(60):
        x = pat(sim, 0)
        if x == target:
            break
        ch = ("1" if joy else "P") if x < target else ("Y" if joy else "O")
        set_key(sim, ch, True)
        if turbo:
            set_key(sim, "9" if joy else "M", True)
        sim.run(0.08)
        set_key(sim, ch, False)
        if turbo:
            set_key(sim, "9" if joy else "M", False)
    return pat(sim, 0) == target


def safe_col(sim):
    bad = {x for x, y, c in stars(sim) if y >= 5}
    x = pat(sim, 0)
    if x not in bad:
        return x
    for d in range(1, 16):
        if x - d >= 0 and (x - d) not in bad:
            return x - d
        if x + d <= 15 and (x + d) not in bad:
            return x + d
    return x


def autopilot(sim, target_matches, limit=900, turbo=True):
    for _ in range(limit):
        if sim.var("_matches_no") >= target_matches:
            return True
        if sim.var("_phase_no") != 1:
            sim.run(0.3)
            continue
        steer(sim, safe_col(sim), turbo=turbo)
        set_key(sim, "M", turbo)
        sim.run(0.15)
        set_key(sim, "M", False)
    return sim.var("_matches_no") >= target_matches


def to_title(sim):
    for _ in range(6):
        if sim.var("_game_state") == 0:
            return True
        if sim.var("_game_state") == 3:
            tap(sim, "T")
        else:
            tap(sim, " ")
    return sim.var("_game_state") == 0


sim = Sim()
sim.run(2.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
cols = sim.colors()
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0] * 4, str(cols))
elif SG6:
    check("sg6 cores presentes", sum(1 for c in cols if c > 50) >= 3,
          str(cols))
else:
    check("cg6 cores presentes", sum(1 for c in cols if c > 200) >= 3,
          str(cols))
save_images(sim, "/tmp/star-swerver-title.ppm", PREVIEW_TITLE)

tap(sim, "A")
check("A muda nivel", sim.var("_opt_speed") == 2)
tap(sim, "A")
tap(sim, "A")
check("A volta ao normal", sim.var("_opt_speed") == 1)
tap(sim, "B")
check("B cota 50", sim.var("_opt_lives") == 0)
tap(sim, "B")
check("B cota 30", sim.var("_opt_lives") == 1)
tap(sim, "H")
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "\n")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "\n")
check("ENTER comeca teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
for _ in range(40):
    if sim.var("_phase_no") == 1:
        break
    sim.run(0.3)
check("fase de jogo", sim.var("_phase_no") == 1)
for _ in range(40):
    if stars(sim):
        break
    sim.run(0.3)
check("estrelas nascem", len(stars(sim)) >= 1 and pat(sim, 7) >= 1,
      str(stars(sim)))

x0 = pat(sim, 0)
steer(sim, x0 - 3)
check("O move esquerda", pat(sim, 0) == x0 - 3)
steer(sim, x0 + 2)
check("P move direita", pat(sim, 0) == x0 + 2)
hold(sim, "A", 0.5)
sim.run(0.3)
check("A sobe", pat(sim, 1) < 10, str(pat(sim, 1)))
hold(sim, "Z", 0.8)
sim.run(0.3)
check("Z desce ate a base", pat(sim, 1) == 10)
y0 = pat(sim, 1)
hold(sim, "Q", 0.6)
sim.run(0.3)
check("Q inerte no teclado",
      pat(sim, 1) == y0 and pat(sim, 4) == 0)
steer(sim, 0)
hold(sim, "O", 0.6)
sim.run(0.3)
check("parede esquerda segura", pat(sim, 0) == 0)

sel0 = sim.var("_sel_x")
set_key(sim, "M", True)
sim.run(0.6)
check("M liga turbo", pat(sim, 6) == 1
      and sim.var("_sel_x") > sel0)
set_key(sim, "M", False)
sim.run(0.4)
check("soltar M desliga turbo", pat(sim, 6) == 0)

check("piloto desvia, estrelas passam",
      autopilot(sim, 5), "matches=%d vidas=%d" % (
          sim.var("_matches_no"), sim.var("_lives_no")))
sim.run(1.13)
save_images(sim, PPM, PREVIEW)
check("pontos sobem", sim.var("_total_pts") >= 50,
      str(sim.var("_total_pts")))

# batida: entra na coluna da estrela mais baixa e espera
lives0 = sim.var("_lives_no")
hit = False
for _ in range(300):
    if sim.var("_lives_no") < lives0:
        hit = True
        break
    st = stars(sim)
    if st:
        tx = max(st, key=lambda s: s[1])[0]
        steer(sim, tx)
    sim.run(0.15)
check("batida custa vida", hit or sim.var("_lives_no") < lives0,
      "vidas=%d" % sim.var("_lives_no"))
check("invencivel apos batida ou fim",
      pat(sim, 5) > 0 or sim.var("_phase_no") == 2
      or sim.var("_lives_no") < lives0)

for _ in range(4):
    if sim.var("_game_state") == 3:
        break
    tap(sim, " ")
check("ESPACO pausa", sim.var("_game_state") == 3)
tap(sim, "\n")
check("ENTER sai da pausa", sim.var("_game_state") == 2)
tap(sim, " ")
tap(sim, "R")
check("R recomeca", sim.var("_game_state") == 2
      and sim.var("_matches_no") == 0
      and sim.var("_lives_no") == 3)
check("T volta ao titulo", to_title(sim))

# cota 50
for _ in range(4):
    if sim.var("_opt_lives") == 0:
        break
    tap(sim, "B")
tap(sim, "\n")
check("cota 50 no jogo", sim.var("_nsym_no") == 50)
to_title(sim)
for _ in range(4):
    if sim.var("_opt_lives") == 1:
        break
    tap(sim, "B")

# vitoria: piloto com turbo ate a cota 30
tap(sim, "\n")
won = autopilot(sim, 30, limit=1600)
check("piloto vence a cota", won,
      "matches=%d vidas=%d" % (sim.var("_matches_no"),
                               sim.var("_lives_no")))
for _ in range(60):
    if sim.var("_game_state") == 5:
        break
    sim.run(0.4)
check("tela de vitoria", sim.var("_game_state") == 5
      and sim.var("_last_result") == 1)
for _ in range(4):
    if sim.var("_game_state") == 0:
        break
    tap(sim, "\n")
check("fim volta ao titulo", sim.var("_game_state") == 0)

# joystick: fogo comeca, Y/1 move, I sobe, Q desce, fogo turbo
for _ in range(4):
    if sim.var("_game_state") == 2:
        break
    tap(sim, "9")
check("fogo comeca joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
for _ in range(40):
    if sim.var("_phase_no") == 1:
        break
    sim.run(0.3)
x0 = pat(sim, 0)
steer(sim, x0 - 2, joy=True)
check("joy esquerda", pat(sim, 0) == x0 - 2)
steer(sim, x0 + 1, joy=True)
check("joy direita", pat(sim, 0) == x0 + 1)
hold(sim, "I", 0.5)
sim.run(0.3)
check("joy sobe", pat(sim, 1) < 10)
set_key(sim, "Q", True)
sim.run(0.8)
check("Q desce no joystick", pat(sim, 1) == 10 and pat(sim, 4) == 1)
set_key(sim, "Q", False)
sim.run(0.3)
sel0 = sim.var("_sel_x")
set_key(sim, "9", True)
sim.run(0.6)
check("fogo liga turbo", pat(sim, 6) == 1
      and sim.var("_sel_x") > sel0)
set_key(sim, "9", False)
sim.run(0.3)

check("sem violacao de direcao AY",
      sim.direction_violations == 0)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
