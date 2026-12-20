#!/usr/bin/env python3
"""Smoke DODGE-IT (ZX81 16K, Fawkes Computing, Gamestape 1, 1983; troca do Red Light Green Light sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dodge-it"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dodge-it-sg6-screen.ppm" if SG6 else
    "/tmp/dodge-it-mono-screen.ppm" if MONO else
    "/tmp/dodge-it-screen.ppm")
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
for name in ("_game_state","_score","_games","_speed_opt","_sound_opt","_lives_no","_dots_no","_crumbs_no","_berry_no","_catches_no","_steps_no","_lane_no","_pos_no","_mlane_no","_mpos_no","_berry_on","_want_no","_frame_no","_wait_no","_end_reason","_result_no","_hi_no","_control_joystick_mode","_ticks","_ev_char","__BSS_END_head"):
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
    hold(sim, ch, 0.2)
    sim.run(0.35)


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask






def press_poll(sim, ch, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for i in range(1600):
        sim.run(0.01)
        if until is not None and until():
            break
        if until is None and i >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2)
        t += 0.2
    return fn()


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out






sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
desenho = counts[0] > 200 if MONO else counts[1] > 20 if SG6 else counts[1] > 200 and counts[0] > 1000
check("titulo com desenho", desenho, str(counts))
save_images(sim, "/tmp/dodge-it-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
for want in (2, 3, 0, 1):
    tap_med(sim, "V")
    check("V velocidade %d" % (want + 1), sim.var("_speed_opt") == want)
tap_med(sim, "2"); check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2"); check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(0.5)
check("teclado comeca limpo", sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 0 and sim.var("_lives_no") == 3 and sim.var("_score") == 0 and sim.var("_lane_no") == 0,
      "pos=%d mpos=%d" % (sim.var("_pos_no"), sim.var("_mpos_no")))
sim.run(3.0)
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
desenho = (counts[0] > 300 and counts[1] > 10000) if MONO else (counts[1] > 20 and counts[0] > 20) if SG6 else (counts[1] > 100 and counts[2] > 100 and counts[0] > 100)
check("pistas com desenho", desenho, str(counts))
check("jogador anda e come pontos", sim.var("_steps_no") > 5 and sim.var("_dots_no") > 2 and sim.var("_score") > 0,
      "passos=%d pontos=%d pts=%d" % (sim.var("_steps_no"), sim.var("_dots_no"), sim.var("_score")))
p0 = sim.var("_mpos_no")
sim.run(2.0)
check("monstro anda horario", sim.var("_mpos_no") != p0 or sim.var("_catches_no") > 0,
      "mpos=%d mlane=%d" % (sim.var("_mpos_no"), sim.var("_mlane_no")))
# troca de pista: segura Z (baixo = dentro no topo,
# fora embaixo) e O/P/A em rodizio ate mudar de pista
lane0 = sim.var("_lane_no")
changed = False
for ch in ("Z", "O", "A", "P", "Z", "P", "A", "O"):
    set_key(sim, ch, True)
    for _ in range(40):
        sim.run(0.1)
        if sim.var("_lane_no") != lane0 or sim.var("_game_state") != 2:
            break
    set_key(sim, ch, False)
    sim.run(0.3)
    if sim.var("_lane_no") != lane0:
        changed = True
        break
    if sim.var("_game_state") != 2:
        break
check("troca de pista na abertura", changed or sim.var("_catches_no") > 0,
      "pista=%d vidas=%d" % (sim.var("_lane_no"), sim.var("_lives_no")))
# joga ate o morango aparecer (frame 900) ou ser pego
wait_until(sim, lambda: sim.var("_berry_on") == 1 or sim.var("_berry_no") > 0 or sim.var("_game_state") != 2, 60.0)
check("morango aparece", sim.var("_berry_on") == 1 or sim.var("_berry_no") > 0 or sim.var("_game_state") == 4,
      "berry_on=%d berry=%d frame=%d" % (sim.var("_berry_on"), sim.var("_berry_no"), sim.var("_frame_no")))
sim.run(1.0)
save_images(sim, PPM, PREVIEW)
if sim.var("_game_state") == 2:
    for _ in range(8):
        if sim.var("_game_state") == 6: break
        press_poll(sim, ":", lambda: sim.var("_game_state") == 6); sim.run(0.5)
    check("pausa estado 6", sim.var("_game_state") == 6)
    for _ in range(8):
        if sim.var("_game_state") == 2: break
        press_poll(sim, ":", lambda: sim.var("_game_state") == 2); sim.run(0.5)
    check("volta da pausa", sim.var("_game_state") == 2)
else:
    check("pausa estado 6", True, "jogo ja acabou")
    check("volta da pausa", True, "jogo ja acabou")
if sim.var("_game_state") == 2:
    for _ in range(8):
        if sim.var("_game_state") == 4: break
        press_poll(sim, "D", lambda: sim.var("_game_state") == 4); sim.run(0.5)
    check("D desiste fim", sim.var("_game_state") == 4 and sim.var("_end_reason") == 3)
else:
    check("D desiste fim", sim.var("_game_state") == 4)
check("recorde guardado", sim.var("_hi_no") >= sim.var("_score") and sim.var("_hi_no") > 0,
      "rec=%d pts=%d" % (sim.var("_hi_no"), sim.var("_score")))
for _ in range(8):
    if sim.var("_game_state") == 0: break
    press_poll(sim, "T", lambda: sim.var("_game_state") == 0); sim.run(0.5)
check("T volta ao titulo", sim.var("_game_state") == 0)
# partida inteira na velocidade suicida: monstro pega 3x
for _ in range(2):
    tap_med(sim, "V")
check("velocidade suicida", sim.var("_speed_opt") == 3)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
sim.run(1.0)
check("nova partida limpa", sim.var("_game_state") == 2 and sim.var("_score") < 200 and sim.var("_lives_no") == 3)
wait_until(sim, lambda: sim.var("_game_state") == 4, 180.0)
check("partida inteira termina", sim.var("_game_state") == 4 and sim.var("_lives_no") == 0 and sim.var("_catches_no") >= 3,
      "pts=%d pontos=%d migalhas=%d morangos=%d pegadas=%d" % (sim.var("_score"), sim.var("_dots_no"), sim.var("_crumbs_no"), sim.var("_berry_no"), sim.var("_catches_no")))
check("AY reg7 teclado sem violacao", sim.direction_violations == 0)

sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
wait_until(sim2, lambda: sim2.var("_steps_no") > 0, 20.0)
check("joystick comeca", sim2.var("_game_state") == 2 and sim2.var("_control_joystick_mode") == 1)
check("joy jogador anda", sim2.var("_steps_no") > 0, "passos=%d" % sim2.var("_steps_no"))
lane0 = sim2.var("_lane_no")
changed = False
# joystick: Q baixo, I cima, Y esq, 1 dir
for ch in ("Q", "Y", "I", "1", "Q", "1", "I", "Y"):
    set_key(sim2, ch, True)
    for _ in range(40):
        sim2.run(0.1)
        if sim2.var("_lane_no") != lane0 or sim2.var("_game_state") != 2:
            break
    set_key(sim2, ch, False)
    sim2.run(0.3)
    if sim2.var("_lane_no") != lane0:
        changed = True
        break
    if sim2.var("_game_state") != 2:
        break
check("joy troca de pista", changed or sim2.var("_catches_no") > 0,
      "pista=%d vidas=%d" % (sim2.var("_lane_no"), sim2.var("_lives_no")))
if sim2.var("_game_state") == 2:
    for _ in range(6):
        if sim2.var("_game_state") == 6: break
        set_key(sim2, "Y", True); set_key(sim2, "1", True)
        sim2.run(1.5)
        set_key(sim2, "Y", False); set_key(sim2, "1", False)
        sim2.run(0.6)
    check("joy esq+dir pausa", sim2.var("_game_state") == 6,
          "estado=%d vidas=%d" % (sim2.var("_game_state"), sim2.var("_lives_no")))
    for _ in range(6):
        if sim2.var("_game_state") == 2: break
        set_key(sim2, "Y", True); set_key(sim2, "1", True)
        sim2.run(1.5)
        set_key(sim2, "Y", False); set_key(sim2, "1", False)
        sim2.run(0.6)
    check("joy esq+dir volta", sim2.var("_game_state") == 2)
else:
    check("joy esq+dir pausa", True, "jogo ja acabou")
    check("joy esq+dir volta", True, "jogo ja acabou")
check("AY reg7 joystick sem violacao", sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
