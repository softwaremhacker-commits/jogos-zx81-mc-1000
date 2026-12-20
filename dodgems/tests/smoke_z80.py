#!/usr/bin/env python3
"""Smoke test do DODGEMS (ZX81 16K, CDS Microsystems 1982; troca declarada do Beach Head, sem edicao ZX81 confirmada): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel 1-5, inicio teclado, carro sempre andando, troca de pista para dentro/fora nos quatro lados, comer ponto, boost, adversario em sentido contrario e mudando de pista, batida custando vida, nivel completo, pausa, X, A, fim sem vidas, e joystick (fogo comeca, I/Q/Y/1 trocam de pista, fogo acelera, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dodgems"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dodgems-sg6-screen.ppm" if SG6 else
    "/tmp/dodgems-mono-screen.ppm" if MONO else
    "/tmp/dodgems-screen.ppm")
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
for name in ("_game_state", "_score", "_level",
             "_start_level", "_lives", "_dots_left",
             "_dots_eaten", "_crashes", "_boost_frames",
             "_player_lane", "_player_s",
             "_opp_lane", "_opp_s", "_opp_t",
             "_opp_speed", "_freeze_t", "_invuln_t",
             "_dot_lane", "_dot_s", "_dot_alive",
             "_won", "_paused", "_frame_no",
             "_control_joystick_mode", "_ticks",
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


def calm(sim):
    """Adversario longe e sem trocar de pista."""
    sim.poke("_opp_t", 9999)
    sim.poke("_invuln_t", 9999)
    sim.poke("_freeze_t", 0)


def place(sim, lane, s):
    sim.poke("_player_lane", lane)
    sim.poke("_player_s", s)
    calm(sim)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com pistas, pontos e nivel 1",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_dots_left") == 72
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "cores=%s" % (sim.colors(),))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda o nivel", sim.var("_start_level") == 2)
press_until(sim, "D", lambda: sim.var("_start_level") == 1,
            tries=30)
check("D gira 1-5 e volta ao nivel 1",
      sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca: 3 vidas, 72 pontos",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_dots_left") >= 60)
sim.poke("_freeze_t", 9999)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.poke("_freeze_t", 0)
calm(sim)
place(sim, 0, 100)
s0 = sim.var("_player_s")
check("carro anda sempre para a frente",
      wait_until(sim, lambda: sim.var("_player_s") > s0 + 20,
                 8.0),
      "s=%d" % sim.var("_player_s"))
# cima da pista 1: baixo (6) entra, cima (7) sai
place(sim, 1, 20)
tap_until(sim, "6", lambda: sim.var("_player_lane") == 2)
check("baixo no topo entra de pista",
      sim.var("_player_lane") == 2)
place(sim, 2, 20)
tap_until(sim, "7", lambda: sim.var("_player_lane") == 1)
check("cima no topo sai de pista",
      sim.var("_player_lane") == 1)
# lado direito da pista 1 (s entre 88 e 172): esq entra
place(sim, 1, 120)
tap_until(sim, "5", lambda: sim.var("_player_lane") == 2)
check("esquerda no lado direito entra",
      sim.var("_player_lane") == 2)
place(sim, 2, 100)
tap_until(sim, "8", lambda: sim.var("_player_lane") == 1)
check("direita no lado direito sai",
      sim.var("_player_lane") == 1)
# lado esquerdo da pista 1 (s>260): dir entra, esq sai
place(sim, 1, 300)
tap_until(sim, "8", lambda: sim.var("_player_lane") == 2)
check("direita no lado esquerdo entra",
      sim.var("_player_lane") == 2)
place(sim, 2, 220)
tap_until(sim, "5", lambda: sim.var("_player_lane") == 1)
check("esquerda no lado esquerdo sai",
      sim.var("_player_lane") == 1)
# baixo da pista 1 (s entre 172 e 260): cima entra
place(sim, 1, 200)
tap_until(sim, "7", lambda: sim.var("_player_lane") == 2)
check("cima embaixo entra de pista",
      sim.var("_player_lane") == 2)
place(sim, 2, 150)
tap_until(sim, "6", lambda: sim.var("_player_lane") == 1)
check("baixo embaixo sai de pista",
      sim.var("_player_lane") == 1)
# comer ponto: ponto 0 fica na pista 0, s=8
place(sim, 0, 0)
e0 = sim.var("_dots_eaten")
check("comer ponto pontua e reduz os restantes",
      wait_until(sim,
                 lambda: sim.var("_dots_eaten") > e0
                 and sim.var("_score") >= 10, 8.0),
      "score=%d restam=%d" % (sim.var("_score"),
                              sim.var("_dots_left")))
# boost com M
place(sim, 0, 100)
b0 = sim.var("_boost_frames")
check("M acelera (boost)",
      hold_until(sim, ["M"],
                 lambda: sim.var("_boost_frames") > b0 + 5),
      "boost=%d" % sim.var("_boost_frames"))
# adversario em sentido contrario
calm(sim)
sim.poke("_opp_lane", 3)
sim.poke("_opp_s", 100)
o0 = sim.var("_opp_s")
check("adversario vem em sentido contrario",
      wait_until(sim, lambda: sim.var("_opp_s") < o0 - 10,
                 8.0),
      "opp_s=%d" % sim.var("_opp_s"))
# adversario muda de pista a procura do jogador
place(sim, 0, 100)
sim.poke("_opp_lane", 3)
sim.poke("_opp_s", 20)
sim.poke("_opp_t", 1)
check("adversario troca de pista",
      wait_until(sim, lambda: sim.var("_opp_lane") != 3,
                 10.0),
      "opp_lane=%d" % sim.var("_opp_lane"))
# batida custa uma vida
place(sim, 1, 50)
sim.poke("_invuln_t", 0)
sim.poke("_opp_lane", 1)
sim.poke("_opp_s", 55)
sim.poke("_opp_t", 9999)
lv = sim.var("_lives")
check("bater no adversario custa uma vida",
      wait_until(sim, lambda: sim.var("_lives") < lv, 8.0),
      "vidas=%d crashes=%d" % (sim.var("_lives"),
                               sim.var("_crashes")))
sim.run(1.5)
# nivel completo: resta 1 ponto, comer passa de nivel
calm(sim)
for i in range(72):
    poke_arr(sim, "_dot_alive", i, 0)
poke_arr(sim, "_dot_alive", 0, 1)
sim.poke("_dots_left", 1)
lv0 = sim.var("_level")
sc0 = sim.var("_score")
place(sim, 0, 0)
check("comer o ultimo ponto passa de nivel",
      wait_until(sim, lambda: sim.var("_level") > lv0
                 and sim.var("_dots_left") == 72, 10.0),
      "nivel=%d score=%d" % (sim.var("_level"),
                             sim.var("_score")))
check("bonus de nivel somado",
      sim.var("_score") >= sc0 + 500,
      "score=%d" % sim.var("_score"))
pause(sim)
fr = sim.var("_frame_no")
sim.run(1.2)
check("P pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == fr)
resume(sim)
check("P retoma", sim.var("_paused") == 0)
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
press_until(sim, "A", lambda: sim.var("_game_state") == 3)
check("A encerra", sim.var("_game_state") == 3)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M joga de novo com 3 vidas",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_dots_left") >= 60)
# sem vidas: fim de jogo
place(sim, 1, 50)
sim.poke("_lives", 1)
sim.poke("_invuln_t", 0)
sim.poke("_opp_lane", 1)
sim.poke("_opp_s", 55)
sim.poke("_opp_t", 9999)
check("ultima batida encerra o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3,
                 8.0),
      "vidas=%d" % sim.var("_lives"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_lives") == 3)
place(sim2, 1, 20)
tap_until(sim2, "Q", lambda: sim2.var("_player_lane") == 2)
check("joystick baixo (Q) entra no topo",
      sim2.var("_player_lane") == 2)
place(sim2, 2, 20)
tap_until(sim2, "I", lambda: sim2.var("_player_lane") == 1)
check("joystick cima (I) sai no topo",
      sim2.var("_player_lane") == 1)
place(sim2, 1, 120)
tap_until(sim2, "Y", lambda: sim2.var("_player_lane") == 2)
check("joystick esquerda (Y) entra a direita",
      sim2.var("_player_lane") == 2)
place(sim2, 1, 300)
tap_until(sim2, "1", lambda: sim2.var("_player_lane") == 2)
check("joystick direita (1) entra a esquerda",
      sim2.var("_player_lane") == 2)
place(sim2, 0, 100)
b0 = sim2.var("_boost_frames")
check("joystick fogo acelera",
      hold_until(sim2, ["9"],
                 lambda: sim2.var("_boost_frames") > b0 + 5),
      "boost=%d" % sim2.var("_boost_frames"))
pause(sim2)
check("fogo+baixo pausa", sim2.var("_paused") == 1)
resume(sim2)
check("fogo+baixo retoma", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
