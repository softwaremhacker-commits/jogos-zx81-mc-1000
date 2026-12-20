#!/usr/bin/env python3
"""Smoke test do CONCENTRATION (ZX81, International Publishing & Software, 1982; troca declarada do Super Mario 64, sem edicao ZX81): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo animado, ajuda, D dificuldades, T modo 2 jogadores, inicio teclado, bonus decrescente, cursor 5/6/7/8, erro desvira e passa a vez, CPU joga, espiada B, par fica e repete, pausa, fechar o tabuleiro, proximo nivel, e joystick (fogo comeca e vira, I/Q/Y/1 movem, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "concentration"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/concentration-sg6-screen.ppm" if SG6 else
    "/tmp/concentration-mono-screen.ppm" if MONO else
    "/tmp/concentration-screen.ppm")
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
             "_paused", "_frame_no", "_demo_t",
             "_score", "_score2", "_lives", "_level",
             "_bonus", "_cols", "_rows", "_ncads",
             "_pairs_total", "_pairs1", "_pairs2",
             "_matched_pairs", "_moves", "_matches",
             "_mismatches", "_cpu_moves", "_cursor",
             "_turn", "_mode2p", "_flip1", "_flip2",
             "_resolve_timer", "_peek_timer",
             "_hints", "_levels_done", "_wins1",
             "_wins2", "_card_sym", "_card_state",
             "_seen", "_control_joystick_mode",
             "_last_hud", "_frame_wait", "_ticks",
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


def tap(sim, ch):
    # SG6 redesenha mais devagar (blocos): toque mais longo,
    # mesmo roteiro nas tres versoes
    d = 0.6 if SG6 else 0.25
    if SG6:
        sim.run(0.5)   # deixa o redesenho SG6 terminar
    sim.press(ch, d)
    sim.run(d)







def capture(sim, ppm, png):
    for _ in range(80):
        sim.run(0.17)
        if SG6:
            full = sum(1 for ey in range(24, 36)
                       for ex in range(64)
                       if sim.pixel(ex, ey) == 1) > 100
        elif MONO:
            full = sum(1 for y in range(96, 156)
                       for x in range(256)
                       if sim.pixel(x, y) == 1) > 1050
        else:
            full = sum(1 for y in range(96, 156)
                       for x in range(128)
                       if sim.pixel(x, y) == 1) > 1050
        if full:
            break
    save_images(sim, ppm, png)

def idle_snapshot(sim):
    # avanca em passos finos ate o PC entrar no frame_wait:
    # nesse ponto o desenho do quadro ja terminou (importa
    # no SG6, que desenha devagar elemento a elemento)
    fw = symbols["_frame_wait"]
    for _ in range(40000):
        if fw <= sim.m.pc < fw + 0x60:
            return True
        sim.m.ticks_to_stop = 3000
        sim.m.run()
        sim.m.on_handle_active_int()
    return False

check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))


def syms(sim):
    return [sim.var_idx("_card_sym", i)
            for i in range(sim.var("_ncads"))]


def states(sim):
    return [sim.var_idx("_card_state", i)
            for i in range(sim.var("_ncads"))]


def find_pair(sim):
    s, st = syms(sim), states(sim)
    for i in range(len(s)):
        if st[i] != 0:
            continue
        for j in range(i + 1, len(s)):
            if st[j] == 0 and s[j] == s[i]:
                return i, j
    return None


def find_mismatch(sim):
    s, st = syms(sim), states(sim)
    for i in range(len(s)):
        if st[i] != 0:
            continue
        for j in range(i + 1, len(s)):
            if st[j] == 0 and s[j] != s[i]:
                return i, j
    return None


def flip_at(sim, idx, key="M"):
    sim.poke("_cursor", idx)
    before = (sim.var("_flip1"), sim.var("_moves"),
              sim.var("_matched_pairs"))
    press_until(sim, key,
                lambda: (sim.var("_flip1"), sim.var("_moves"),
                         sim.var("_matched_pairs")) != before
                or sim.var("_game_state") == 3)


sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com tabuleiro 4x3 e par de amostra",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sim.var("_cols") == 4
      and sim.var("_rows") == 3
      and sim.var("_ncads") == 12
      and sim.var("_pairs_total") == 6
      and sim.var("_mode2p") == 0
      and states(sim).count(1) == 2
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "cores=%s" % (sim.colors(),))
d0 = sim.var("_demo_t")
check("titulo anima (cursor passeia)",
      wait_until(sim, lambda: sim.var("_demo_t") > d0, 10.0),
      "demo=%d->%d" % (d0, sim.var("_demo_t")))
sim.run(0.6)
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda dificuldade e tabuleiro",
      sim.var("_start_level") == 2
      and sim.var("_ncads") == 16)
press_until(sim, "D", lambda: sim.var("_start_level") == 1,
            tries=20)
check("D gira 1-4 e volta",
      sim.var("_start_level") == 1
      and sim.var("_ncads") == 12)
press_until(sim, "T", lambda: sim.var("_mode2p") == 1)
check("T liga 2 jogadores", sim.var("_mode2p") == 1)
press_until(sim, "T", lambda: sim.var("_mode2p") == 0)
check("T volta para CPU", sim.var("_mode2p") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca o jogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_turn") == 0
      and sim.var("_cursor") == 0
      and sim.var("_matched_pairs") == 0
      and states(sim).count(0) == 12)
check("bonus decresce com o tempo",
      wait_until(sim, lambda: sim.var("_bonus") < 300, 8.0),
      "bon=%d" % sim.var("_bonus"))
press_until(sim, "8", lambda: sim.var("_cursor") == 1)
check("8 move o cursor", sim.var("_cursor") == 1)
press_until(sim, "5", lambda: sim.var("_cursor") == 0)
check("5 volta o cursor", sim.var("_cursor") == 0)
press_until(sim, "6", lambda: sim.var("_cursor") == 4)
check("6 desce o cursor", sim.var("_cursor") == 4)
press_until(sim, "7", lambda: sim.var("_cursor") == 0)
check("7 sobe o cursor", sim.var("_cursor") == 0)
# erro: desvira e passa a vez para a CPU
a, b = find_mismatch(sim)
flip_at(sim, a)
check("primeira carta vira",
      sim.var("_flip1") == a and states(sim)[a] == 1)
flip_at(sim, b)
check("segunda diferente arma o erro",
      sim.var("_mismatches") == 1
      and sim.var("_moves") == 1)
check("erro desvira e passa a vez",
      wait_until(sim, lambda: sim.var("_turn") == 1, 12.0)
      and states(sim)[a] == 0 and states(sim)[b] == 0,
      "vez=%d" % sim.var("_turn"))
# CPU joga sozinha ate devolver a vez
check("CPU vira cartas",
      wait_until(sim, lambda: sim.var("_cpu_moves") >= 1,
                 20.0),
      "cpu=%d" % sim.var("_cpu_moves"))
check("CPU devolve a vez",
      wait_until(sim, lambda: sim.var("_turn") == 0
                 or sim.var("_game_state") == 3, 60.0),
      "vez=%d estado=%d pares=%d-%d"
      % (sim.var("_turn"), sim.var("_game_state"),
         sim.var("_pairs1"), sim.var("_pairs2")))
# espiada B
if sim.var("_game_state") == 2 and sim.var("_turn") == 0:
    press_until(sim, "B", lambda: sim.var("_hints") == 1)
    check("espiada B mostra tudo",
          sim.var("_hints") == 1
          and wait_until(sim,
                         lambda: sim.var("_peek_timer") == 0,
                         12.0))
    # par: fica, pontua e repete a vez
    pair = find_pair(sim)
    p1 = sim.var("_pairs1")
    pon0 = sim.var("_score")
    flip_at(sim, pair[0])
    flip_at(sim, pair[1])
    check("par fica e repete a vez",
          sim.var("_pairs1") == p1 + 1
          and sim.var("_turn") == 0
          and sim.var("_score") >= pon0 + 100
          and states(sim)[pair[0]] == 2
          and states(sim)[pair[1]] == 2,
          "pares=%d pon=%d" % (sim.var("_pairs1"),
                               sim.var("_score")))
else:
    check("espiada B mostra tudo", False, "sem vez do P1")
    check("par fica e repete a vez", False, "sem vez do P1")
sim.run(0.6)
save_images(sim, PPM, PREVIEW)
press_until(sim, "P", lambda: sim.var("_paused") == 1)
check("P pausa", sim.var("_paused") == 1)
press_until(sim, "P", lambda: sim.var("_paused") == 0)
check("P retoma", sim.var("_paused") == 0)
# fechar o tabuleiro: so falta um par
pair = find_pair(sim)
for i in range(sim.var("_ncads")):
    if i not in pair:
        sim.poke_idx("_card_state", i, 2)
sim.poke("_matched_pairs", sim.var("_pairs_total") - 1)
sim.poke("_pairs1", sim.var("_pairs_total") - 1)
sim.poke("_pairs2", 0)
sim.poke("_turn", 0)
sim.poke("_flip1", -1)
sim.poke("_flip2", -1)
sim.poke("_resolve_timer", 0)
sim.poke("_peek_timer", 0)
flip_at(sim, pair[0])
flip_at(sim, pair[1])
check("ultimo par fecha o tabuleiro",
      wait_until(sim, lambda: sim.var("_game_state") == 3,
                 12.0)
      and sim.var("_levels_done") == 1
      and sim.var("_wins1") == 1
      and sim.var("_lives") == 0,
      "estado=%d vitorias=%d" % (sim.var("_game_state"),
                                 sim.var("_wins1")))
press_until(sim, "M", lambda: sim.var("_level") == 2)
check("M comeca o proximo nivel maior",
      sim.var("_level") == 2
      and sim.var("_game_state") == 2
      and sim.var("_ncads") == 16
      and sim.var("_matched_pairs") == 0,
      "cartas=%d" % sim.var("_ncads"))
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_cursor") == 0
      and sim2.var("_turn") == 0)
press_until(sim2, "1", lambda: sim2.var("_cursor") == 1)
check("joystick direita (1) move o cursor",
      sim2.var("_cursor") == 1)
press_until(sim2, "Y", lambda: sim2.var("_cursor") == 0)
check("joystick esquerda (Y) move o cursor",
      sim2.var("_cursor") == 0)
press_until(sim2, "Q", lambda: sim2.var("_cursor") == 4)
check("joystick baixo (Q) desce o cursor",
      sim2.var("_cursor") == 4)
press_until(sim2, "I", lambda: sim2.var("_cursor") == 0)
check("joystick cima (I) sobe o cursor",
      sim2.var("_cursor") == 0)
pair = find_pair(sim2)
flip_at(sim2, pair[0], key="9")
flip_at(sim2, pair[1], key="9")
check("fogo vira o par e pontua",
      sim2.var("_pairs1") == 1
      and sim2.var("_score") >= 100
      and sim2.var("_turn") == 0)
check("fogo+baixo pausa", combo_pause(sim2, 1))
check("fogo+baixo retoma", combo_pause(sim2, 0))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
