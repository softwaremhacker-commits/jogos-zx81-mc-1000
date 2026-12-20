#!/usr/bin/env python3
"""Smoke PIN THE TAIL (ZX81 Pocket Book). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, curto, preciso, machuca, pausa, recomecar, partida completa e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pin-the-tail"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pin-the-tail-sg6-screen.ppm" if SG6 else
    "/tmp/pin-the-tail-mono-screen.ppm" if MONO else
    "/tmp/pin-the-tail-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_rodadas_no","_rodadas_opt","_veloc_opt","_round_cur","_target_x","_target_y","_tail_len","_tail_x","_hold_frames","_attempts_no","_hits_no","_misses_no","_overs_no","_wins_no","_best_no","_total_pts","_points_no","_error_no","_last_result","_held_m","_arm_no","_ev_char","_ticks","__BSS_END_head"):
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


def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target


def wait_phase(sim, phase, limit=120):
    for _ in range(limit):
        if sim.var("_phase_no") == phase:
            return True
        sim.run(0.25)
    return sim.var("_phase_no") == phase


def pin(sim, frames, key="M"):
    """Assenta (arma a fase cega), segura
    a tecla ate o rabo atingir ~frames
    (leitura do comprimento, sem poke;
    o ritmo do simulador varia entre as
    versoes) e solta; espera revelar."""
    before = sim.var("_attempts_no")
    for _ in range(120):
        if sim.var("_arm_no") == 1:
            break
        sim.run(0.1)
    line, mask = KEY_POS[key]
    sim.pressed[line] |= mask
    for _ in range(400):
        if sim.var("_attempts_no") > before:
            break
        if sim.var("_tail_len") >= frames:
            break
        sim.run(0.05)
    sim.pressed[line] &= ~mask
    sim.run(0.4)
    return sim.var("_attempts_no") == before + 1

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
save_images(sim, "/tmp/pin-the-tail-title.ppm", PREVIEW_TITLE)
check("padrao 5 rodadas normal",
      sim.var("_rodadas_no") == 5
      and sim.var("_veloc_opt") == 1)
check("A 7 rodadas", until(sim, "_rodadas_no", 7, "A"))
check("A 3 rodadas", until(sim, "_rodadas_no", 3, "A"))
check("A volta p/ 5", until(sim, "_rodadas_no", 5, "A"))
check("B rapida", until(sim, "_veloc_opt", 2, "B"))
check("B lenta", until(sim, "_veloc_opt", 0, "B"))
check("B normal", until(sim, "_veloc_opt", 1, "B"))

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

# partida de 3 rodadas
check("A ate 3 rodadas", until(sim, "_rodadas_no", 3, "A"))
tap(sim, "M"); sim.run(0.5)
check("teclado comeca memorizando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_round_cur") == 1
      and sim.var("_attempts_no") == 0
      and 54 <= sim.var("_target_x") <= 80)
check("chega na tela cega", wait_phase(sim, 1))
tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_phase_no") == 1
      and sim.var("_attempts_no") == 0)

# pausa e recomeco antes de pregar
for _ in range(5):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
for _ in range(5):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, "\n")
sim.run(0.5)
check("pausa volta cega", sim.var("_game_state") == 2
      and sim.var("_phase_no") == 1)
for _ in range(5):
    if sim.var("_phase_no") == 0: break
    tap_fast(sim, "R")
sim.run(0.5)
check("R recomeca", sim.var("_phase_no") == 0
      and sim.var("_attempts_no") == 0
      and sim.var("_round_cur") == 1
      and sim.var("_total_pts") == 0)

# rodada 1: curto demais (segura pouco)
check("cega rodada 1", wait_phase(sim, 1))
check("prega curto", pin(sim, 6))
check("curto sem ponto",
      sim.var("_phase_no") == 3
      and sim.var("_error_no") < -16
      and sim.var("_points_no") == 0
      and sim.var("_hits_no") == 0,
      "err=%d" % sim.var("_error_no"))

# rodada 2: preciso (le o alvo, sem poke)
check("cega rodada 2", wait_phase(sim, 1))
need = sim.var("_target_x") - 8
check("prega preciso", pin(sim, need))
check("preciso acerta",
      abs(sim.var("_error_no")) <= 10
      and sim.var("_points_no") >= 70
      and sim.var("_hits_no") == 1,
      "err=%d pts=%d" % (sim.var("_error_no"),
                         sim.var("_points_no")))
sim.run(2.2)
save_images(sim, PPM, PREVIEW)

# rodada 3: passa e machuca
check("cega rodada 3", wait_phase(sim, 1))
need = sim.var("_target_x") - 8 + 34
check("prega passando", pin(sim, need))
check("machucou vale 10",
      sim.var("_error_no") > 16
      and sim.var("_points_no") == 10
      and sim.var("_overs_no") == 1,
      "err=%d" % sim.var("_error_no"))
for _ in range(120):
    if sim.var("_game_state") == 5:
        break
    sim.run(0.25)
check("partida completa termina",
      sim.var("_game_state") == 5
      and sim.var("_attempts_no") == 3
      and sim.var("_hits_no") == 1
      and sim.var("_total_pts") >= 80
      and sim.var("_best_no") == sim.var("_total_pts"),
      "st=%d pts=%d" % (sim.var("_game_state"),
                         sim.var("_total_pts")))
check("AY reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: fogo segura e solta
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(0.5)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_round_cur") == 1)
check("joy chega na cega", wait_phase(sim2, 1))
hold(sim2, "Q", 0.8); sim2.run(0.5)
check("joy baixo nao prega",
      sim2.var("_phase_no") == 1
      and sim2.var("_attempts_no") == 0)
need = sim2.var("_target_x") - 8
check("joy fogo prega", pin(sim2, need, "9"))
check("joy acerta",
      abs(sim2.var("_error_no")) <= 10
      and sim2.var("_hits_no") == 1,
      "err=%d" % sim2.var("_error_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
