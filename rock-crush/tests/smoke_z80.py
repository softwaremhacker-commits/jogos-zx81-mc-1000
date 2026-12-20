#!/usr/bin/env python3
"""Smoke test do ROCK CRUSH (ZX81 16K, Steven McDonald 1985; troca declarada do Street Fighter II, sem edicao ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo animado com 8 diamantes, ajuda, D dificuldades 1-4, inicio teclado, cavar andando 5/6/7/8, M cava sem andar, coletar diamante, pedra cai, pedra rola, pedra esmaga, B desiste, P pausa, limpar folha avanca, folha 10 vence, e joystick (fogo comeca e cava, Y/Q/1/I anda, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "rock-crush"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/rock-crush-sg6-screen.ppm" if SG6 else
    "/tmp/rock-crush-mono-screen.ppm" if MONO else
    "/tmp/rock-crush-screen.ppm")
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
for name in ("_game_state", "_start_level",
             "_paused", "_frame_no", "_won",
             "_score", "_lives", "_sheet",
             "_player_x", "_player_y", "_facing",
             "_diamonds_left", "_diamonds_got",
             "_dug", "_demo_t", "_grid", "_falling",
             "_control_joystick_mode",
             "_ticks", "__BSS_END_head"):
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
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4                    # preto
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


def wait_until(sim, cond, timeout=12.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def hold_key(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] &= ~mask


def press_until(sim, ch, cond, tries=10):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


def tap_until(sim, ch, cond, tries=12):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.25)
        sim.run(0.25)
    return cond()


def combo_pause(sim, want):
    for _ in range(10):
        if sim.var("_paused") == want:
            return True
        hold_key(sim, "9")
        hold_key(sim, "Q")
        sim.run(0.6)
        release(sim, "9")
        release(sim, "Q")
        sim.run(0.6)
    return sim.var("_paused") == want


def pause(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 1)
    return press_until(sim, "P", lambda: sim.var("_paused") == 1)


def resume(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 0)
    return press_until(sim, "P", lambda: sim.var("_paused") == 0)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def hold_until(sim, keys, cond, timeout=8.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok


def tap(sim, ch):
    # SG6 redesenha mais devagar (blocos): toque mais longo,
    # mesmo roteiro nas tres versoes
    d = 0.6 if SG6 else 0.25
    if SG6:
        sim.run(0.5)   # deixa o redesenho SG6 terminar
    sim.press(ch, d)
    sim.run(d)




def cell(sim, x, y):
    return sim.var_idx("_grid", y * 16 + x)


def set_cell(sim, x, y, v):
    sim.poke_idx("_grid", y * 16 + x, v)
    sim.poke_idx("_falling", y * 16 + x, 0)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo folha 1 com 8 diamantes",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_sheet") == 1
      and sim.var("_diamonds_left") == 8
      and sim.var("_lives") == 3
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "dia=%d cores=%s" % (sim.var("_diamonds_left"),
                           sim.colors()))
d0 = sim.var("_demo_t")
check("titulo anima (demo avanca)",
      wait_until(sim, lambda: sim.var("_demo_t") > d0, 10.0),
      "demo=%d->%d" % (d0, sim.var("_demo_t")))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda dificuldade", sim.var("_start_level") == 2)
press_until(sim, "D", lambda: sim.var("_start_level") == 1,
            tries=20)
check("D gira 1-4 e volta", sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca na folha 1",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_player_x") == 1
      and sim.var("_player_y") == 1
      and sim.var("_sheet") == 1
      and sim.var("_diamonds_left") == 8)
x0 = sim.var("_player_x")
check("8 anda direita cavando terra",
      hold_until(sim, ["8"], lambda: sim.var("_player_x") > x0, 6.0)
      and sim.var("_dug") >= 1 and sim.var("_score") >= 1,
      "cav=%d pont=%d" % (sim.var("_dug"), sim.var("_score")))
x0 = sim.var("_player_x")
check("5 anda esquerda",
      hold_until(sim, ["5"], lambda: sim.var("_player_x") < x0, 6.0))
sim.poke("_player_x", 1)
sim.poke("_player_y", 1)
y0 = sim.var("_player_y")
check("6 anda baixo",
      hold_until(sim, ["6"], lambda: sim.var("_player_y") > y0, 6.0))
y0 = sim.var("_player_y")
check("7 anda cima",
      hold_until(sim, ["7"], lambda: sim.var("_player_y") < y0, 6.0))
# M cava na direcao olhada sem andar
sim.poke("_player_x", 1)
sim.poke("_player_y", 1)
sim.poke("_facing", 0)
set_cell(sim, 2, 1, 1)          # terra a direita
dug0 = sim.var("_dug")
press_until(sim, "M", lambda: sim.var("_dug") > dug0)
check("M cava sem andar",
      sim.var("_dug") > dug0 and sim.var("_player_x") == 1
      and cell(sim, 2, 1) == 0)
# coletar diamante vale 25
sim.poke("_player_x", 5)
sim.poke("_player_y", 5)
set_cell(sim, 5, 5, 0)
set_cell(sim, 6, 5, 3)          # diamante a direita
set_cell(sim, 5, 4, 1)
got0 = sim.var("_diamonds_got")
left0 = sim.var("_diamonds_left")
score0 = sim.var("_score")
hold_until(sim, ["8"],
           lambda: sim.var("_diamonds_got") > got0, 6.0)
check("coleta diamante (+25)",
      sim.var("_diamonds_got") == got0 + 1
      and sim.var("_diamonds_left") == left0 - 1
      and sim.var("_score") >= score0 + 25,
      "pont=%d->%d" % (score0, sim.var("_score")))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
# pedra cai no vazio
sim.poke("_player_x", 1)
sim.poke("_player_y", 1)
set_cell(sim, 8, 3, 2)
set_cell(sim, 8, 4, 0)
set_cell(sim, 8, 5, 0)
set_cell(sim, 8, 6, 1)
check("pedra cai",
      wait_until(sim, lambda: cell(sim, 8, 3) != 2
                 and (cell(sim, 8, 4) == 2
                      or cell(sim, 8, 5) == 2), 10.0))
# pedra rola de cima de outra pedra
set_cell(sim, 10, 3, 2)
set_cell(sim, 10, 4, 2)
set_cell(sim, 10, 5, 1)
set_cell(sim, 9, 3, 0)
set_cell(sim, 9, 4, 0)
set_cell(sim, 9, 5, 1)
set_cell(sim, 11, 3, 0)
set_cell(sim, 11, 4, 0)
set_cell(sim, 11, 5, 1)
check("pedra rola para o lado",
      wait_until(sim, lambda: cell(sim, 9, 3) == 2
                 or cell(sim, 11, 3) == 2
                 or cell(sim, 9, 4) == 2
                 or cell(sim, 11, 4) == 2, 10.0))
# pedra caindo sobre o jogador esmaga
sim.poke("_player_x", 5)
sim.poke("_player_y", 7)
set_cell(sim, 5, 7, 0)
set_cell(sim, 5, 6, 2)
sim.poke_idx("_falling", 6 * 16 + 5, 1)
check("pedra esmaga e tira vida",
      wait_until(sim, lambda: sim.var("_lives") == 2, 10.0),
      "vid=%d" % sim.var("_lives"))
sim.run(2.0)
check("folha reinicia apos esmagar",
      sim.var("_player_x") == 1 and sim.var("_player_y") == 1
      and sim.var("_diamonds_left") == 8)
# B desiste da folha perdendo vida
press_until(sim, "B", lambda: sim.var("_lives") == 1)
check("B desiste e perde vida", sim.var("_lives") == 1)
sim.run(2.0)
# pausa pelo teclado
press_until(sim, "P", lambda: sim.var("_paused") == 1)
check("P pausa", sim.var("_paused") == 1)
press_until(sim, "P", lambda: sim.var("_paused") == 0)
check("P retoma", sim.var("_paused") == 0)
# limpar a folha avanca com bonus
sheet0 = sim.var("_sheet")
score0 = sim.var("_score")
sim.poke("_diamonds_left", 1)
sim.poke("_player_x", 5)
sim.poke("_player_y", 5)
set_cell(sim, 5, 5, 0)
set_cell(sim, 6, 5, 3)
hold_until(sim, ["8"],
           lambda: sim.var("_sheet") > sheet0, 8.0)
check("coletar todos avanca de folha",
      sim.var("_sheet") == sheet0 + 1
      and sim.var("_score") >= score0 + 200,
      "fol=%d pont=%d" % (sim.var("_sheet"), sim.var("_score")))
sim.run(1.0)
# folha 10 limpa vence
sim.poke("_sheet", 10)
sim.poke("_diamonds_left", 1)
sim.poke("_player_x", 5)
sim.poke("_player_y", 5)
set_cell(sim, 5, 5, 0)
set_cell(sim, 6, 5, 3)
hold_until(sim, ["8"],
           lambda: sim.var("_game_state") == 3, 8.0)
check("limpar a folha 10 vence",
      sim.var("_won") == 1 and sim.var("_game_state") == 3,
      "pont=%d" % sim.var("_score"))
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_player_x") == 1)
x0 = sim2.var("_player_x")
check("joystick direita (1) anda",
      hold_until(sim2, ["1"],
                 lambda: sim2.var("_player_x") > x0, 6.0))
x0 = sim2.var("_player_x")
check("joystick esquerda (Y) anda",
      hold_until(sim2, ["Y"],
                 lambda: sim2.var("_player_x") < x0, 6.0))
sim2.poke("_player_x", 1)
sim2.poke("_player_y", 1)
y0 = sim2.var("_player_y")
check("joystick baixo (Q) anda",
      hold_until(sim2, ["Q"],
                 lambda: sim2.var("_player_y") > y0, 6.0))
y0 = sim2.var("_player_y")
check("joystick cima (I) anda",
      hold_until(sim2, ["I"],
                 lambda: sim2.var("_player_y") < y0, 6.0))
# fogo cava na direcao olhada
sim2.poke("_player_x", 1)
sim2.poke("_player_y", 1)
sim2.poke("_facing", 0)
set_cell(sim2, 2, 1, 1)
dug0 = sim2.var("_dug")
press_until(sim2, "9", lambda: sim2.var("_dug") > dug0)
check("fogo cava sem andar",
      sim2.var("_dug") > dug0 and sim2.var("_player_x") == 1)
check("fogo+baixo pausa", combo_pause(sim2, 1))
check("fogo+baixo retoma", combo_pause(sim2, 0))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
