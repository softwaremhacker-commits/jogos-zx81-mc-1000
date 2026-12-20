#!/usr/bin/env python3
"""Smoke DEATH WORM (ZX81 16K, Sinclair Library; Your Computer set/1983; troca declarada por Worm sem edicao ZX81 de jogo confirmada). Mesmo roteiro nas 3 versoes, sem pokes (so leitura de variaveis): opcoes A/Z/2, ajuda, pausa, comer digito e crescer, quatro direcoes, parede mata e fim de jogo, reinicio, joystick 1 com Q=baixo e fogo=pausa."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "death-worm"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/death-worm-sg6-screen.ppm" if SG6 else
    "/tmp/death-worm-mono-screen.ppm" if MONO else
    "/tmp/death-worm-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_quota_no",
             "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_errors_no", "_speed_opt",
             "_bet_no", "_result_no", "_insurance_no",
             "_doubled_no", "_player_n", "_dealer_n",
             "_wins_no", "_player_cards",
             "_dealer_cards", "_ticks",
             "_cur_word", "_scr_word", "_ans_word",
             "_word_len", "_ans_len", "_time_left",
             "_attempts_no", "_hint_used",
             "_picker_no", "_grid_cells", "_grid_n",
             "_sel_len", "_min_len", "_worm_len", "_worm_dir",
             "_pending_grow", "_food_digit", "_dir_x", "_dir_y",
             "_obst_opt", "_lives_opt", "_move_delay", "_obst_n",
             "__BSS_END_head"):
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




def word_of(sim, name):
    base = symbols[name]
    out = ""
    for i in range(12):
        b = sim.m.memory[base + i]
        if b == 0:
            break
        out += chr(b)
    return out


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def tap_joy(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(0.35)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2); t += 0.2
    return fn()

def steer(sim, ch, axis, delta):
    # segura a tecla ate a cabeca andar delta no eixo
    start = sim.var("_player_x" if axis == "x" else "_player_y")
    set_key(sim, ch, True)
    ok = wait_until(sim, lambda: (
        sim.var("_player_x" if axis == "x" else "_player_y")
        - start) * delta >= 1, 20.0)
    set_key(sim, ch, False)
    sim.run(0.3)
    return ok

sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
save_images(sim, "/tmp/dw-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A"); check("A velocidade 2", sim.var("_speed_opt") == 1)
tap_med(sim, "A"); check("A velocidade 3", sim.var("_speed_opt") == 2)
tap_med(sim, "A"); check("A velocidade 1", sim.var("_speed_opt") == 0)
tap_med(sim, "Z"); check("Z vidas 5", sim.var("_lives") == 5)
tap_med(sim, "Z"); check("Z vidas 1", sim.var("_lives") == 1)
tap_med(sim, "2"); check("2 obstaculos nao", sim.var("_obst_opt") == 0)
tap_med(sim, "2"); check("2 obstaculos sim", sim.var("_obst_opt") == 1)
tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
for _ in range(6):
    if sim.var("_game_state") == 2: break
    tap_med(sim, "M")
check("teclado comeca", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("minhoca inicial", sim.var("_worm_len") >= 4
      and sim.var("_player_y") == 9
      and 1 <= sim.var("_food_digit") <= 9,
      "x=%d" % sim.var("_player_x"))
check("obstaculos nivel 1", sim.var("_obst_n") == 2)
# pausa antes de comer
for _ in range(8):
    if sim.var("_game_state") == 3: break
    tap_fast(sim, ":")
check("pausa estado 3", sim.var("_game_state") == 3)
px = sim.var("_player_x"); sim.run(2.0)
check("pausa congela", sim.var("_player_x") == px)
for _ in range(8):
    if sim.var("_game_state") == 2: break
    tap_fast(sim, ":")
check("pausa volta", sim.var("_game_state") == 2)
# come o primeiro digito (3) a frente
ok = wait_until(sim, lambda: sim.var("_hits_no") >= 1, 40.0)
check("comeu digito", ok and sim.var("_score") >= 30
      and sim.var("_result_no") == 1,
      "score=%d hits=%d" % (sim.var("_score"), sim.var("_hits_no")))
check("crescimento pendente",
      sim.var("_worm_len") + sim.var("_pending_grow") >= 7,
      "len=%d pend=%d" % (sim.var("_worm_len"),
                           sim.var("_pending_grow")))
# quatro direcoes: cima, esquerda, baixo, direita
check("sobe com A", steer(sim, "A", "y", -1)
      and sim.var("_dir_y") == -1)
save_images(sim, PPM, PREVIEW)
ok = wait_until(sim, lambda: sim.var("_worm_len") >= 7, 40.0)
check("cresceu pelo digito", ok,
      "len=%d" % sim.var("_worm_len"))
check("esquerda com O", steer(sim, "O", "x", -1)
      and sim.var("_dir_x") == -1)
check("desce com Z", steer(sim, "Z", "y", 1)
      and sim.var("_dir_y") == 1)
check("direita com P", steer(sim, "P", "x", 1)
      and sim.var("_dir_x") == 1)
# reversao direta recusada: O com direcao direita
set_key(sim, "O", True); sim.run(1.0); set_key(sim, "O", False)
check("sem reversao direta", sim.var("_dir_x") == 1)
# parede a direita mata; vidas=1 -> fim de jogo
ok = wait_until(sim, lambda: sim.var("_game_state") == 5, 60.0)
check("parede mata e fim", ok and sim.var("_deaths") == 1
      and sim.var("_lives") == 0
      and sim.var("_end_reason") == 2)
check("recorde guardado", sim.var("_hi_score") >= 30)
for _ in range(4):
    if sim.var("_game_state") == 0: break
    tap_med(sim, "T")
check("titulo apos fim", sim.var("_game_state") == 0)
check("AY reg7 sem violacao", sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim(); sim2.run(2.0)
tap(sim2, "9"); sim2.run(0.5)
check("joystick comeca", sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
ok = wait_until(sim2, lambda: sim2.var("_hits_no") >= 1, 40.0)
check("joy comeu digito", ok and sim2.var("_score") == 30)
check("joy sobe com I", steer(sim2, "I", "y", -1))
check("joy esquerda com Y", steer(sim2, "Y", "x", -1))
check("joy desce com Q", steer(sim2, "Q", "y", 1)
      and sim2.var("_dir_y") == 1)
check("joy direita com 1", steer(sim2, "1", "x", 1))
# fogo pausa e volta
for _ in range(4):
    if sim2.var("_game_state") == 3: break
    tap_joy(sim2, "9")
check("joy fogo pausa", sim2.var("_game_state") == 3)
for _ in range(4):
    if sim2.var("_game_state") == 2: break
    tap_joy(sim2, "9")
check("joy fogo volta", sim2.var("_game_state") == 2)
# morre na parede (3 vidas: perde uma e renasce)
ok = wait_until(sim2, lambda: sim2.var("_deaths") >= 1, 60.0)
check("joy parede perde vida", ok and sim2.var("_lives") == 2
      and sim2.var("_game_state") == 2
      and sim2.var("_worm_len") == 4)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
