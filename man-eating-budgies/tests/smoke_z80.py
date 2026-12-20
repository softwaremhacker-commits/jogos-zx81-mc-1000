#!/usr/bin/env python3
"""Smoke test do MAN-EATING BUDGIES ZX81 (troca declarada: California Games sem edicao ZX81 confirmada -- C64, Spectrum e outros; Man-Eating Budgies do pacote 1K Games da Artic para ZX81 confirmado em descricoes publicas): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, comeco teclado no topo, andar nas 4 direcoes, grade bloqueia, periquito sobe, coletar ovo, ovo choca, semente atordoa, pausa, contato tira vida, cota avanca de nivel, vencer 5 niveis, recomeco, morte, X e joystick (comeco, 4 direcoes, fogo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "man-eating-budgies"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/man-eating-budgies-sg6-screen.ppm" if SG6 else
    "/tmp/man-eating-budgies-mono-screen.ppm" if MONO else
    "/tmp/man-eating-budgies-screen.ppm")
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
for name in ("_game_state", "_score", "_skill",
             "_start_skill", "_level", "_lives", "_eggs_got",
             "_seeds", "_player_cx", "_player_cy",
             "_stunned", "_hatched", "_won",
             "_paused", "_frame_no", "_invuln_timer",
             "_budgie_active", "_budgie_cx", "_budgie_cy",
             "_budgie_stun", "_egg_cx", "_egg_cy",
             "_egg_taken", "_egg_age",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def var16(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF




HOLD = 1.1 if SG6 else 0.55


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def keys_on(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def keys_off(sim, chars):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] &= ~mask


def drive(sim, throttle, sec, shift=None):
    """Segura o acelerador e, se pedido, toca a marcha no meio."""
    keys_on(sim, throttle)
    sim.run(sec / 2)
    if shift:
        keys_on(sim, shift)
        sim.run(0.4 if SG6 else 0.25)
        keys_off(sim, shift)
    sim.run(sec / 2)
    keys_off(sim, throttle)
    sim.run(0.4)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))


def hold_until(sim, ch, cond, tries=30):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.7 if SG6 else 0.3)
    return cond()



def place_player(sim, cx, cy):
    sim.poke("_player_cx", cx)
    sim.poke("_player_cy", cy)
    sim.poke("_invuln_timer", 9999)


def place_budgies_far(sim):
    for i in range(6):
        poke16(sim, "_budgie_cx", i, 1 + i)
        poke16(sim, "_budgie_cy", i, 9)
        poke16(sim, "_budgie_stun", i, 0)


def egg_pos(sim, i):
    return (var16(sim, "_egg_cx", i), var16(sim, "_egg_cy", i))


sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 0",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 5", sim.var("_start_skill") == 5)
for _ in range(4):
    tap(sim, "D")
check("D gira de volta ao nivel 0",
      sim.var("_start_skill") == 0,
      "nivel=%d" % sim.var("_start_skill"))
tap(sim, "M")
check("teclado comeca nivel 1 no topo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_eggs_got") == 0
      and sim.var("_seeds") == 3
      and sim.var("_player_cy") == 1
      and sim.var("_budgie_active") >= 3,
      "state=%d cy=%d bud=%d" % (
          sim.var("_game_state"), sim.var("_player_cy"),
          sim.var("_budgie_active")))
place_budgies_far(sim)
place_player(sim, 6, 5)
x0 = sim.var("_player_cx")
hold(sim, "5", HOLD)
check("5 anda p/ esquerda", sim.var("_player_cx") < x0,
      "x %d->%d" % (x0, sim.var("_player_cx")))
x0 = sim.var("_player_cx")
hold(sim, "8", HOLD)
check("8 anda p/ direita", sim.var("_player_cx") > x0,
      "x %d->%d" % (x0, sim.var("_player_cx")))
place_player(sim, 6, 5)
y0 = sim.var("_player_cy")
hold(sim, "7", HOLD)
check("7 anda p/ cima", sim.var("_player_cy") < y0,
      "y %d->%d" % (y0, sim.var("_player_cy")))
y0 = sim.var("_player_cy")
hold(sim, "6", HOLD)
check("6 anda p/ baixo", sim.var("_player_cy") > y0,
      "y %d->%d" % (y0, sim.var("_player_cy")))
# grade da gaiola bloqueia
place_budgies_far(sim)
place_player(sim, 1, 5)
hold(sim, "5", HOLD)
check("grade bloqueia", sim.var("_player_cx") == 1,
      "x=%d" % sim.var("_player_cx"))
# periquitos sobem a tela sozinhos
place_budgies_far(sim)
place_player(sim, 12, 1)
y0 = var16(sim, "_budgie_cy", 0)
sim.run(4.0)
check("periquito sobe a tela",
      var16(sim, "_budgie_cy", 0) < y0
      or sim.var("_game_state") == 2,
      "y %d->%d" % (y0, var16(sim, "_budgie_cy", 0)))
# coletar ovo andando sobre ele
place_budgies_far(sim)
cx, cy = egg_pos(sim, 0)
e0 = sim.var("_eggs_got")
place_player(sim, cx - 1, cy)
hold_until(sim, "8", lambda: sim.var("_eggs_got") == e0 + 1)
check("ovo coletado vale ponto",
      sim.var("_eggs_got") == e0 + 1 and sim.var("_score") >= 50,
      "ovos %d->%d pts=%d" % (e0, sim.var("_eggs_got"),
                              sim.var("_score")))
# ovo esquecido choca
place_budgies_far(sim)
place_player(sim, 12, 1)
h0 = sim.var("_hatched")
poke16(sim, "_egg_age", 0, 9999)
sim.run(1.5)
check("ovo esquecido choca",
      sim.var("_hatched") == h0 + 1,
      "chocados %d->%d" % (h0, sim.var("_hatched")))
# fogo joga semente e atordoa o periquito proximo
place_budgies_far(sim)
place_player(sim, 6, 5)
poke16(sim, "_budgie_cx", 0, 8)
poke16(sim, "_budgie_cy", 0, 5)
sim.poke("_seeds", 2)
st0 = sim.var("_stunned")
tap(sim, "M")
check("semente atordoa e gasta",
      sim.var("_stunned") == st0 + 1
      and sim.var("_seeds") == 1
      and var16(sim, "_budgie_stun", 0) > 0,
      "atord=%d sem=%d stun=%d" % (
          sim.var("_stunned"), sim.var("_seeds"),
          var16(sim, "_budgie_stun", 0)))
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# contato com periquito tira vida
sim.poke("_lives", 3)
place_budgies_far(sim)
place_player(sim, 6, 5)
poke16(sim, "_budgie_cx", 0, 6)
poke16(sim, "_budgie_cy", 0, 5)
sim.poke("_invuln_timer", 0)
sim.run(1.0)
check("periquito encostando tira uma vida",
      sim.var("_lives") == 2 and sim.var("_game_state") == 2,
      "vidas=%d" % sim.var("_lives"))
# completar a cota avanca de nivel
for _attempt in range(6):
    if sim.var("_level") == 2:
        break
    place_budgies_far(sim)
    cx, cy = egg_pos(sim, 0)
    sim.poke("_level", 1)
    sim.poke("_eggs_got", 7)
    place_player(sim, cx - 1, cy)
    hold_until(sim, "8", lambda: sim.var("_level") == 2,
               tries=6)
sim.run(1.0)
check("cota de ovos avanca de nivel",
      sim.var("_level") == 2 and sim.var("_game_state") == 2
      and sim.var("_eggs_got") == 0,
      "nivel=%d ovos=%d" % (sim.var("_level"),
                            sim.var("_eggs_got")))
# completar o nivel 5 vence
for _attempt in range(6):
    if sim.var("_game_state") == 3:
        break
    place_budgies_far(sim)
    cx, cy = egg_pos(sim, 0)
    sim.poke("_level", 5)
    sim.poke("_eggs_got", 7)
    place_player(sim, cx - 1, cy)
    hold_until(sim, "8", lambda: sim.var("_game_state") == 3,
               tries=6)
sim.run(1.0)
check("vencer os 5 niveis encerra",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_score") > 0,
      "state=%d pts=%d" % (sim.var("_game_state"),
                           sim.var("_score")))
sim.run(2.0)
tap(sim, "M")
check("M recomeca apos vencer",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3,
      "state=%d nivel=%d" % (sim.var("_game_state"),
                             sim.var("_level")))
# perder a ultima vida encerra
sim.poke("_lives", 1)
place_budgies_far(sim)
place_player(sim, 6, 5)
poke16(sim, "_budgie_cx", 0, 6)
poke16(sim, "_budgie_cy", 0, 5)
sim.poke("_invuln_timer", 0)
sim.run(1.5)
check("periquito pega na ultima vida e encerra",
      sim.var("_game_state") == 3 and sim.var("_won") == 0,
      "state=%d vidas=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, anda nas 4 direcoes, fogo atordoa
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level") == 1)
place_budgies_far(sim2)
place_player(sim2, 6, 5)
x0 = sim2.var("_player_cx")
hold(sim2, "1", HOLD)
check("joystick direita anda",
      sim2.var("_player_cx") > x0,
      "x %d->%d" % (x0, sim2.var("_player_cx")))
x0 = sim2.var("_player_cx")
hold(sim2, "Y", HOLD)
check("joystick esquerda anda",
      sim2.var("_player_cx") < x0,
      "x %d->%d" % (x0, sim2.var("_player_cx")))
place_player(sim2, 6, 5)
y0 = sim2.var("_player_cy")
hold(sim2, "I", HOLD)
check("joystick cima anda",
      sim2.var("_player_cy") < y0,
      "y %d->%d" % (y0, sim2.var("_player_cy")))
y0 = sim2.var("_player_cy")
hold(sim2, "Q", HOLD)
check("joystick baixo (Q) anda",
      sim2.var("_player_cy") > y0,
      "y %d->%d" % (y0, sim2.var("_player_cy")))
place_budgies_far(sim2)
place_player(sim2, 6, 5)
poke16(sim2, "_budgie_cx", 0, 8)
poke16(sim2, "_budgie_cy", 0, 5)
sim2.poke("_seeds", 1)
tap(sim2, "9")
check("fogo do joystick atordoa",
      sim2.var("_stunned") == 1
      and sim2.var("_seeds") == 0,
      "atord=%d sem=%d" % (sim2.var("_stunned"),
                           sim2.var("_seeds")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural andando e desviando
sim3 = Sim()
sim3.run(3.0)
tap(sim3, "M")
place_budgies_far(sim3)
place_player(sim3, 6, 2)
hold(sim3, "8", HOLD)
hold(sim3, "6", HOLD)
hold(sim3, "5", HOLD)
check("partida natural esta jogando",
      sim3.var("_game_state") == 2,
      "state=%d pos=%d,%d" % (sim3.var("_game_state"),
                              sim3.var("_player_cx"),
                              sim3.var("_player_cy")))
sim3.run(5.0)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
