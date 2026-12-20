#!/usr/bin/env python3
"""Smoke KASINO KRAPS (substituto de Persona 5, sem edicao ZX81). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes: ajuda, ficha D, pausa, cursor, apostas em todas as categorias, rolagem ate marcar e resolver ponto, titulo e joystick completo (Q = baixo)."""
import os
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "kasino-kraps"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
TMP = os.environ.get("SMOKE_TMP", "/tmp")
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    TMP + "/kasino-kraps-sg6-screen.ppm" if SG6 else
    TMP + "/kasino-kraps-mono-screen.ppm" if MONO else
    TMP + "/kasino-kraps-screen.ppm")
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
for name in ("_game_state", "_chip", "_bankroll",
             "_cursor_cat", "_point", "_bet",
             "_die1", "_die2", "_rolls", "_wins",
             "_losses", "_last_total", "_msg",
             "_paused", "_frame_no", "_demo_t",
             "_control_joystick_mode",
             "_frame_wait", "_ticks", "__BSS_END_head"):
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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







def idle_snapshot(sim):
    # avanca em passos finos ate o PC entrar no frame_wait:
    # nesse ponto o desenho do quadro ja terminou (importa
    # no SG6, que desenha devagar elemento a elemento)
    fw = symbols["_frame_wait"]
    for _ in range(40000):
        sim.m.ticks_to_stop = 3000
        sim.m.run()
        if fw <= sim.m.pc < fw + 0x60:
            sim.m.on_handle_active_int()
            return True
        sim.m.on_handle_active_int()
    return False


def go(sim, ch, cond):
    return press_until(sim, ch, cond, tries=14)



def bet(i):
    return arr(sim, "_bet", i)


def total_bets():
    return sum(bet(i) for i in range(8))


def move_cursor(target, down="6", up="7"):
    for _ in range(20):
        if sim.var("_cursor_cat") == target:
            return True
        cur = sim.var("_cursor_cat")
        tap(sim, down if (target - cur) % 8 <= 4 else up)
    return sim.var("_cursor_cat") == target


def do_roll(key="M"):
    before = sim.var("_rolls")
    ok = press_until(sim, key,
                     lambda: sim.var("_rolls") > before,
                     tries=16)
    sim.run(0.6)
    return ok


sim = Sim()
sim.run(2.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0)
cols = sim.colors()
check("titulo desenhado", sum(1 for c in cols if c > 50) >= 2,
      str(cols))
sim.run(1.0)
idle_snapshot(sim)
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

check("ajuda", go(sim, "H",
      lambda: sim.var("_game_state") == 1))
check("volta ao titulo", go(sim, "M",
      lambda: sim.var("_game_state") == 0))
c0 = sim.var("_chip")
check("D troca ficha",
      go(sim, "D", lambda: sim.var("_chip") != c0),
      str(sim.var("_chip")))
while sim.var("_chip") != 5:
    cur = sim.var("_chip")
    go(sim, "D", lambda c=cur: sim.var("_chip") != c)

check("inicio teclado",
      go(sim, "M", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 0))
sim.run(0.8)
check("saldo inicial 200", sim.var("_bankroll") == 200,
      "saldo=%d" % sim.var("_bankroll"))

check("pausa P", pause(sim))
check("retoma P", resume(sim))

check("6 desce o cursor",
      tap_until(sim, "6",
                lambda: sim.var("_cursor_cat") == 1))
check("7 sobe o cursor",
      tap_until(sim, "7",
                lambda: sim.var("_cursor_cat") == 0))
check("8 aposta no PASS",
      tap_until(sim, "8", lambda: bet(0) == 5),
      "saldo=%d" % sim.var("_bankroll"))
check("saldo debitado", sim.var("_bankroll") == 195)
check("5 retira a aposta",
      tap_until(sim, "5", lambda: bet(0) == 0))
check("saldo devolvido", sim.var("_bankroll") == 200)
tap_until(sim, "8", lambda: bet(0) == 5)

# aposta nas outras sete categorias
all_bets = True
for i in range(1, 8):
    if not move_cursor(i):
        all_bets = False
    if not tap_until(sim, "8", lambda i=i: bet(i) == 5):
        all_bets = False
check("apostas nas 8 categorias", all_bets
      and total_bets() == 40,
      "mesa=%d saldo=%d" % (total_bets(),
                            sim.var("_bankroll")))
idle_snapshot(sim)
save_images(sim, PPM, PREVIEW)

check("M rola os dados", do_roll("M"),
      "dados=%d+%d" % (sim.var("_die1"), sim.var("_die2")))
check("dados validos",
      1 <= sim.var("_die1") <= 6
      and 1 <= sim.var("_die2") <= 6
      and sim.var("_last_total")
      == sim.var("_die1") + sim.var("_die2"))
check("apostas de um tiro resolvidas",
      bet(2) == 0 and bet(3) == 0 and bet(4) == 0,
      "field=%d any7=%d craps=%d"
      % (bet(2), bet(3), bet(4)))

# campanha: rola ate marcar um ponto e resolve-lo
saw_point = sim.var("_point") != 0
point_resolved = False
for _ in range(80):
    if saw_point and point_resolved:
        break
    if sim.var("_game_state") != 2:
        break
    if sim.var("_point") == 0 and bet(0) == 0 \
            and bet(1) == 0 and sim.var("_bankroll") >= 5:
        move_cursor(0)
        tap_until(sim, "8", lambda: bet(0) == 5)
    if total_bets() == 0 and sim.var("_bankroll") >= 5:
        move_cursor(2)
        tap_until(sim, "8", lambda: bet(2) == 5)
    if total_bets() == 0:
        break
    was_point = sim.var("_point") != 0
    if not do_roll("M"):
        break
    if sim.var("_point") != 0:
        saw_point = True
    if was_point and sim.var("_point") == 0:
        point_resolved = True
    print("  rolagem", sim.var("_rolls"),
          "dados", sim.var("_die1"), sim.var("_die2"),
          "ponto", sim.var("_point"),
          "saldo", sim.var("_bankroll"),
          "mesa", total_bets())
check("ponto marcado", saw_point)
check("ponto resolvido", point_resolved)
check("premios e perdas registrados",
      sim.var("_wins") + sim.var("_losses") > 0,
      "v=%d d=%d" % (sim.var("_wins"), sim.var("_losses")))
check("saldo coerente", sim.var("_bankroll") >= 0
      and total_bets() % 5 == 0,
      "saldo=%d mesa=%d" % (sim.var("_bankroll"),
                            total_bets()))

check("X volta ao titulo",
      go(sim, "X", lambda: sim.var("_game_state") == 0))

# joystick: fogo comeca, Q desce, I sobe, 1 aposta,
# Y retira, fogo rola, fogo+baixo pausa
check("inicio joystick",
      go(sim, "9", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 1))
sim.run(0.5)
check("Q desce o cursor (baixo joy1)",
      tap_until(sim, "Q",
                lambda: sim.var("_cursor_cat") == 1))
check("I sobe o cursor",
      tap_until(sim, "I",
                lambda: sim.var("_cursor_cat") == 0))
check("1 aposta (direita joy)",
      tap_until(sim, "1", lambda: bet(0) == 5))
check("Y retira (esquerda joy)",
      tap_until(sim, "Y", lambda: bet(0) == 0))
tap_until(sim, "1", lambda: bet(0) == 5)
check("fogo rola os dados", do_roll("9"),
      "dados=%d+%d saldo=%d" % (sim.var("_die1"),
                                sim.var("_die2"),
                                sim.var("_bankroll")))
check("fogo+baixo pausa", pause(sim))
check("fogo+baixo retoma", resume(sim))

check("sem violacao de direcao AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

failed = checks.count(False)
print("SMOKE TEST:", "OK" if failed == 0 else
      "FALHOU (%d de %d)" % (failed, len(checks)),
      BIN, "checks=%d" % len(checks))
sys.exit(1 if failed else 0)
