#!/usr/bin/env python3
"""Smoke DETECTIVE (ZX81; troca do Wink Murder). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, cursor, perguntar, acusar certo e errado, pausa, recomecar, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "detective"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/detective-sg6-screen.ppm" if SG6 else
    "/tmp/detective-mono-screen.ppm" if MONO else
    "/tmp/detective-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_questions","_opt_suspects","_case_no","_solved_no","_total_pts","_questions_left","_cursor_no","_q_cursor","_murderer_no","_accused_no","_known_no","_last_result","_ev_char","_ticks","__BSS_END_head"):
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


def hold_until(sim, key, var, target, ge=True, limit=4000):
    line, mask = KEY_POS[key]
    sim.pressed[line] |= mask
    ok = False
    for _ in range(limit):
        v = sim.var(var)
        if (v >= target) if ge else (v <= target):
            ok = True
            break
        sim.run(0.05)
    sim.pressed[line] &= ~mask
    return ok


def wait_var(sim, var, target, limit=1500):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        sim.run(0.1)
    return sim.var(var) == target


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/detective-title.ppm", PREVIEW_TITLE)
check("padrao 12 perg 8 susp",
      sim.var("_opt_questions") == 12
      and sim.var("_opt_suspects") == 8)
check("A perguntas 16", until(sim, "_opt_questions", 16, "A"))
check("A perguntas 8", until(sim, "_opt_questions", 8, "A"))
check("A volta p/ 12", until(sim, "_opt_questions", 12, "A"))
check("B suspeitos 6", until(sim, "_opt_suspects", 6, "B"))
check("B volta p/ 8", until(sim, "_opt_suspects", 8, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

for _ in range(10):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "M")
sim.run(0.3)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_case_no") == 1
      and sim.var("_questions_left") == 12
      and sim.var("_cursor_no") == 0
      and sim.var("_phase_no") == 0,
      "assassino=%d" % sim.var("_murderer_no"))

hold(sim, "Q", 0.8); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_cursor_no") == 0
      and sim.var("_phase_no") == 0)

tap(sim, "Z"); sim.run(0.3)
check("Z desce cursor", sim.var("_cursor_no") == 1)
tap(sim, "A"); sim.run(0.3)
check("A sobe cursor", sim.var("_cursor_no") == 0)

# perguntar pelo digito do suspeito + digito da pergunta
tap(sim, "1"); sim.run(0.3)
check("digito escolhe suspeito",
      sim.var("_phase_no") == 1
      and sim.var("_cursor_no") == 0)
tap(sim, "P"); sim.run(0.3)
check("P muda pergunta", sim.var("_q_cursor") == 1)
tap(sim, "O"); sim.run(0.3)
check("O volta pergunta", sim.var("_q_cursor") == 0)
tap(sim, "1"); sim.run(0.5)
check("pergunta gasta e revela",
      sim.var("_phase_no") == 0
      and sim.var("_questions_left") == 11
      and sim.var("_known_no") == 1)
save_images(sim, PPM, PREVIEW)

# mais duas perguntas no mesmo suspeito
for q in ("2", "3"):
    tap(sim, "1"); sim.run(0.2)
    tap(sim, q); sim.run(0.4)
check("tres tracos revelados",
      sim.var("_known_no") == 3
      and sim.var("_questions_left") == 9)

# acusar certo: 9 entra na acusacao, digito+M acusa
mur = sim.var("_murderer_no")
tap(sim, "9"); sim.run(0.3)
check("9 entra na acusacao", sim.var("_phase_no") == 2)
tap(sim, str(mur + 1)); sim.run(0.5)
check("acusacao certa resolve",
      sim.var("_game_state") == 5
      and sim.var("_last_result") == 1
      and sim.var("_solved_no") == 1
      and sim.var("_total_pts") == 190,
      "pts=%d" % sim.var("_total_pts"))

tap(sim, "\n"); sim.run(0.5)
check("proximo caso",
      sim.var("_game_state") == 2
      and sim.var("_case_no") == 2
      and sim.var("_questions_left") == 12)

# acusar errado de proposito
mur = sim.var("_murderer_no")
wrong = (mur + 1) % 8
tap(sim, "9"); sim.run(0.3)
tap(sim, str(wrong + 1)); sim.run(0.5)
check("acusacao errada nao pontua",
      sim.var("_game_state") == 5
      and sim.var("_last_result") == 0
      and sim.var("_total_pts") == 190)
tap(sim, "\n"); sim.run(0.5)
check("caso 3 comeca",
      sim.var("_game_state") == 2
      and sim.var("_case_no") == 3)

for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2: break
    tap(sim, "\n")
sim.run(0.5)
check("pausa volta ao jogo", sim.var("_game_state") == 2)
tap(sim, "R"); sim.run(0.5)
check("R novo caso mesmo numero",
      sim.var("_game_state") == 2
      and sim.var("_case_no") == 3
      and sim.var("_questions_left") == 12
      and sim.var("_known_no") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
for _ in range(10):
    if sim2.var("_game_state") == 2: break
    tap(sim2, "9")
sim2.run(0.3)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
hold(sim2, "Q", 1.6); sim2.run(0.3)
check("joy baixo move cursor",
      sim2.var("_cursor_no") >= 1,
      "cursor=%d" % sim2.var("_cursor_no"))
hold(sim2, "I", 1.6); sim2.run(0.3)
check("joy cima move cursor",
      sim2.var("_cursor_no") == 0)
tap(sim2, "9"); sim2.run(0.3)
check("joy fogo escolhe suspeito",
      sim2.var("_phase_no") == 1)
hold(sim2, "1", 1.6); sim2.run(0.3)
check("joy direita muda pergunta",
      sim2.var("_q_cursor") >= 1)
tap(sim2, "9"); sim2.run(0.5)
check("joy fogo pergunta",
      sim2.var("_phase_no") == 0
      and sim2.var("_questions_left") == 11
      and sim2.var("_known_no") == 1)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
