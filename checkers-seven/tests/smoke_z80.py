#!/usr/bin/env python3
"""Smoke CHECKERS SEVEN (ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, cursor, selecionar, lance do jogador, resposta do computador, pausa, recomecar, relogio, joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "checkers-seven"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/checkers-seven-sg6-screen.ppm" if SG6 else
    "/tmp/checkers-seven-mono-screen.ppm" if MONO else
    "/tmp/checkers-seven-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_control_joystick_mode","_opt_level","_opt_first","_seconds_no","_total_pts","_cur_x","_cur_y","_sel_x","_sel_y","_cap_player","_cap_cpu","_moves_no","_turn_cpu","_winner","_pieces_player","_pieces_cpu","_last_cap","_ev_char","_ticks","__BSS_END_head"):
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
    hold(sim, ch, 0.45); sim.run(1.7)
def tap_fast(sim, ch):
    hold(sim, ch, 0.35); sim.run(0.6)
def key(sim, ch):
    hold(sim, ch, 0.18); sim.run(0.55)
def until(sim, var, target, k, limit=30):
    for _ in range(limit):
        if sim.var(var) == target: return True
        tap_fast(sim, k)
    return sim.var(var) == target

def hold_until(sim, ch, var, target, ge=True):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(200):
        v = sim.var(var)
        if (v >= target) if ge else (v <= target): break
        sim.run(0.03)
    sim.pressed[line] &= ~mask
    sim.run(0.5)

sim = Sim(); sim.run(4.0)
check("modo de video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200 if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/checkers-seven-title.ppm", PREVIEW_TITLE)
check("padrao nivel 2 voce comeca", sim.var("_opt_level") == 2 and sim.var("_opt_first") == 0)
check("A nivel 3", until(sim, "_opt_level", 3, "A"))
check("A nivel 1", until(sim, "_opt_level", 1, "A"))
check("A nivel 2", until(sim, "_opt_level", 2, "A"))
check("B comp comeca", until(sim, "_opt_first", 1, "B"))
check("B voce comeca", until(sim, "_opt_first", 0, "B"))
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
for _ in range(10):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "M")
sim.run(1.0)
check("teclado comeca jogando", sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 0 and sim.var("_pieces_player") == 7 and sim.var("_pieces_cpu") == 7 and sim.var("_cur_x") == 3 and sim.var("_cur_y") == 5, "cur=%d,%d" % (sim.var("_cur_x"), sim.var("_cur_y")))
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
check("tabuleiro desenhado", (counts[0] > 500 and counts[1] > 500) if MONO else sum(counts[1:]) > 1000, str(counts))
y0 = sim.var("_cur_y")
hold(sim, "Q", 0.5); sim.run(0.3)
check("Q inerte no teclado", sim.var("_cur_y") == y0, "y %d -> %d" % (y0, sim.var("_cur_y")))
key(sim, "O")
check("O cursor esquerda", sim.var("_cur_x") == 2, "x=%d" % sim.var("_cur_x"))
key(sim, "P"); key(sim, "P")
check("P cursor direita peca O", sim.var("_cur_x") == 4 and sim.var("_cur_y") == 5, "cur=%d,%d" % (sim.var("_cur_x"), sim.var("_cur_y")))
key(sim, "M")
check("M seleciona peca", sim.var("_sel_x") == 4 and sim.var("_sel_y") == 5, "sel=%d,%d" % (sim.var("_sel_x"), sim.var("_sel_y")))
hold_until(sim, "A", "_cur_y", 4, ge=False)
check("A cursor sobe", sim.var("_cur_y") == 4, "y=%d" % sim.var("_cur_y"))
key(sim, "O")
check("O cursor destino", sim.var("_cur_x") == 3, "x=%d" % sim.var("_cur_x"))
key(sim, "M"); sim.run(2.5)
check("lance jogador e resposta comp", sim.var("_moves_no") >= 2 and sim.var("_turn_cpu") == 0 and sim.var("_game_state") == 2, "lances=%d cap=%d/%d" % (sim.var("_moves_no"), sim.var("_cap_player"), sim.var("_cap_cpu")))
check("pecas coerentes", sim.var("_pieces_player") + sim.var("_cap_cpu") == 7 and sim.var("_pieces_cpu") + sim.var("_cap_player") == 7)
check("pontos coerentes", sim.var("_score") == sim.var("_total_pts") and sim.var("_total_pts") % 20 == 0)
# cursor foi p/ destino do comp; M em casa sem O nao seleciona
key(sim, "M")
check("M sem peca O nao seleciona", sim.var("_sel_x") == -1, "sel=%d cur=%d,%d" % (sim.var("_sel_x"), sim.var("_cur_x"), sim.var("_cur_y")))
y0 = sim.var("_cur_y")
hold_until(sim, "Z", "_cur_y", min(6, y0 + 1))
check("Z cursor desce", sim.var("_cur_y") == min(6, y0 + 1), "y %d -> %d" % (y0, sim.var("_cur_y")))
check("relogio anda", sim.var("_seconds_no") >= 1, "seg=%d" % sim.var("_seconds_no"))
for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "\n")
sim.run(0.5)
check("pausa volta ao jogo", sim.var("_game_state") == 2)
for _ in range(6):
    if sim.var("_moves_no") == 0: break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca", sim.var("_game_state") == 2 and sim.var("_moves_no") == 0 and sim.var("_cap_player") == 0 and sim.var("_pieces_player") == 7 and sim.var("_pieces_cpu") == 7, "lances=%d" % sim.var("_moves_no"))
check("AY reg7 sem violacao", sim.direction_violations == 0, str(sim.direction_violations))

sim2 = Sim(); sim2.run(4.0)
for _ in range(10):
    if sim2.var("_game_state") == 2: break
    tap_fast(sim2, "9")
sim2.run(0.6)
check("joystick comeca jogando", sim2.var("_game_state") == 2 and sim2.var("_control_joystick_mode") == 1 and sim2.var("_pieces_player") == 7)
key(sim2, "I")
check("joy cima sobe cursor", sim2.var("_cur_y") == 4, "y=%d" % sim2.var("_cur_y"))
key(sim2, "Q")
check("joy baixo desce cursor", sim2.var("_cur_y") == 5, "y=%d" % sim2.var("_cur_y"))
key(sim2, "1")
check("joy direita move cursor", sim2.var("_cur_x") == 4, "x=%d" % sim2.var("_cur_x"))
key(sim2, "Y")
check("joy esquerda move cursor", sim2.var("_cur_x") == 3, "x=%d" % sim2.var("_cur_x"))
key(sim2, "1"); key(sim2, "9")
check("joy fogo seleciona peca", sim2.var("_sel_x") == 4 and sim2.var("_sel_y") == 5, "sel=%d,%d" % (sim2.var("_sel_x"), sim2.var("_sel_y")))
check("AY reg7 joystick sem violacao", sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
