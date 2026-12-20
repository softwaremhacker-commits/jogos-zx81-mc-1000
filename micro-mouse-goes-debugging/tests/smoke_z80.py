#!/usr/bin/env python3
"""Smoke test do MICRO MOUSE GOES DE-BUGGING ZX81 (troca declarada: Spy Hunter sem edicao ZX81 confirmada -- Spectrum 48K e outros; Micro Mouse ZX81 16K da MC Lothlorien confirmado em descricoes publicas): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, comeco teclado, andar nas 4 direcoes, deposito entrega letra, reparo na falha, spray elimina bug, bug rouba letra, pausa, contato tira vida, avanco de nivel, vitoria nos 5 niveis, recomeco, crash por corrupcao, X e joystick (comeco, 4 direcoes, spray)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "micro-mouse-goes-debugging"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/micro-mouse-goes-debugging-sg6-screen.ppm" if SG6 else
    "/tmp/micro-mouse-goes-debugging-mono-screen.ppm" if MONO else
    "/tmp/micro-mouse-goes-debugging-screen.ppm")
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
             "_start_skill", "_level", "_lives", "_gaps",
             "_carrying", "_spray_charges", "_player_cx",
             "_player_cy", "_bug_count", "_repairs",
             "_stolen", "_kills", "_won", "_paused",
             "_frame_no", "_invuln_timer", "_crash_flag",
             "_cell_gap", "_bug_cx", "_bug_cy", "_bug_alive",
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

CODE = ["10LET A=0     ", "20FOR I=1TO9  ", "30PRINT A+I   ",
        "40NEXT I      ", "50GOTO 20     "]

def gap_at(sim, cx, cy):
    return sim.m.memory[symbols["_cell_gap"] + cy * 14 + cx]

def set_gap(sim, cx, cy, v):
    sim.m.memory[symbols["_cell_gap"] + cy * 14 + cx] = v

def clear_gaps(sim):
    for cy in range(11):
        for cx in range(14):
            set_gap(sim, cx, cy, 0)

def find_gap(sim):
    for cy in (1, 3, 5, 7, 9):
        for cx in range(14):
            if gap_at(sim, cx, cy):
                return cx, cy
    return None

def find_intact(sim):
    for cy in (1, 3, 5, 7, 9):
        for cx in range(14):
            if CODE[(cy - 1) // 2][cx] != " " and not gap_at(sim, cx, cy):
                return cx, cy
    return None

def bug_pos(sim, i):
    return (var16(sim, "_bug_cx", i), var16(sim, "_bug_cy", i))

def poke_bug(sim, i, cx, cy):
    poke16(sim, "_bug_cx", i, cx)
    poke16(sim, "_bug_cy", i, cy)
    poke16(sim, "_bug_alive", i, 1)


def hold_until(sim, ch, cond, tries=30):
    for _ in range(tries):
        if cond():
            return True
        hold(sim, ch, 0.7 if SG6 else 0.3)
    return cond()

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
check("teclado comeca nivel 1 com falhas e spray",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and sim.var("_gaps") >= 5
      and sim.var("_spray_charges") == 5
      and sim.var("_bug_count") >= 3,
      "state=%d faltam=%d bugs=%d" % (
          sim.var("_game_state"), sim.var("_gaps"),
          sim.var("_bug_count")))
sim.poke("_invuln_timer", 9999)
x0 = sim.var("_player_cx")
hold(sim, "5", HOLD)
check("5 anda p/ esquerda", sim.var("_player_cx") < x0,
      "x %d->%d" % (x0, sim.var("_player_cx")))
x0 = sim.var("_player_cx")
hold(sim, "8", HOLD)
check("8 anda p/ direita", sim.var("_player_cx") > x0,
      "x %d->%d" % (x0, sim.var("_player_cx")))
y0 = sim.var("_player_cy")
hold(sim, "7", HOLD)
check("7 anda p/ cima", sim.var("_player_cy") < y0,
      "y %d->%d" % (y0, sim.var("_player_cy")))
y0 = sim.var("_player_cy")
hold(sim, "6", HOLD)
check("6 anda p/ baixo", sim.var("_player_cy") > y0,
      "y %d->%d" % (y0, sim.var("_player_cy")))
# deposito do canto entrega a letra
sim.poke("_invuln_timer", 9999)
sim.poke("_carrying", 0)
sim.poke("_bug_count", 0)
sim.poke("_player_cx", 1)
sim.poke("_player_cy", 10)
hold_until(sim, "5", lambda: sim.var("_carrying") == 1)
check("deposito do canto entrega letra",
      sim.var("_carrying") == 1,
      "carrying=%d pos=%d,%d" % (sim.var("_carrying"),
          sim.var("_player_cx"), sim.var("_player_cy")))
# levar a letra ate uma falha repara
g = find_gap(sim)
check("ha falha piscando no programa", g is not None, str(g))
if g:
    gx, gy = g
    gaps0 = sim.var("_gaps")
    rep0 = sim.var("_repairs")
    sim.poke("_invuln_timer", 9999)
    sim.poke("_bug_count", 0)
    sim.poke("_player_cx", gx)
    sim.poke("_player_cy", gy + 1)
    hold_until(sim, "7",
               lambda: sim.var("_repairs") == rep0 + 1)
    check("letra na falha repara a linha",
          sim.var("_repairs") == rep0 + 1
          and sim.var("_gaps") == gaps0 - 1
          and sim.var("_carrying") == 0,
          "reparos=%d faltam %d->%d" % (sim.var("_repairs"),
              gaps0, sim.var("_gaps")))
# spray data-kill elimina bug perto
sim.poke("_invuln_timer", 9999)
sim.poke("_bug_count", 3)
sim.poke("_player_cx", 7)
sim.poke("_player_cy", 10)
poke_bug(sim, 0, 8, 10)
k0 = sim.var("_kills")
sp0 = sim.var("_spray_charges")
tap(sim, "M")
check("spray elimina bug perto e gasta carga",
      sim.var("_kills") == k0 + 1
      and sim.var("_spray_charges") == sp0 - 1,
      "kills=%d spray %d->%d" % (sim.var("_kills"), sp0,
          sim.var("_spray_charges")))
# bug rouba letra (reposiciona o bug numa celula intacta)
st0 = sim.var("_stolen")
for _ in range(48 if SG6 else 24):
    if sim.var("_stolen") > st0:
        break
    cell = find_intact(sim)
    if cell:
        poke_bug(sim, 1, cell[0], cell[1])
    sim.poke("_invuln_timer", 9999)
    sim.poke("_player_cx", 7)
    sim.poke("_player_cy", 10)
    sim.run(0.5)
check("bug rouba letra do programa",
      sim.var("_stolen") > st0,
      "roubadas %d->%d faltam=%d" % (st0, sim.var("_stolen"),
          sim.var("_gaps")))
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# contato com bug tira vida
sim.poke("_lives", 3)
sim.poke("_player_cx", 7)
sim.poke("_player_cy", 10)
poke_bug(sim, 0, 7, 10)
sim.poke("_invuln_timer", 0)
sim.run(1.0)
check("bug encostando tira uma vida",
      sim.var("_lives") == 2 and sim.var("_game_state") == 2,
      "vidas=%d" % sim.var("_lives"))
# reparar a ultima falha avanca de nivel
for _attempt in range(6):
    if sim.var("_level") == 2:
        break
    clear_gaps(sim)
    set_gap(sim, 6, 1, 1)
    sim.poke("_gaps", 1)
    sim.poke("_carrying", 1)
    sim.poke("_level", 1)
    sim.poke("_bug_count", 0)
    sim.poke("_invuln_timer", 9999)
    sim.poke("_player_cx", 6)
    sim.poke("_player_cy", 2)
    sim.run(0.5)
    hold_until(sim, "7", lambda: sim.var("_level") == 2,
               tries=6)
sim.run(1.0)
check("reparar tudo avanca de nivel",
      sim.var("_level") == 2 and sim.var("_game_state") == 2
      and sim.var("_gaps") >= 5,
      "nivel=%d faltam=%d pos=%d,%d carrying=%d state=%d" % (sim.var("_level"), sim.var("_gaps"), sim.var("_player_cx"), sim.var("_player_cy"), sim.var("_carrying"), sim.var("_game_state")))
# salvar o nivel 5 vence
for _attempt in range(6):
    if sim.var("_game_state") == 3:
        break
    clear_gaps(sim)
    set_gap(sim, 6, 1, 1)
    sim.poke("_gaps", 1)
    sim.poke("_carrying", 1)
    sim.poke("_level", 5)
    sim.poke("_bug_count", 0)
    sim.poke("_invuln_timer", 9999)
    sim.poke("_player_cx", 6)
    sim.poke("_player_cy", 2)
    sim.run(0.5)
    hold_until(sim, "7", lambda: sim.var("_game_state") == 3,
               tries=6)
sim.run(1.0)
check("salvar os 5 niveis vence",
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
# corrupcao demais = crash
sim.poke("_gaps", 18)
for _ in range(24):
    if sim.var("_game_state") == 3:
        break
    cell = find_intact(sim)
    if cell:
        poke_bug(sim, 0, cell[0], cell[1])
    sim.poke("_invuln_timer", 9999)
    sim.poke("_gaps", 18)
    sim.run(0.5)
check("programa corrompido demais da crash",
      sim.var("_game_state") == 3 and sim.var("_won") == 0
      and sim.var("_crash_flag") == 1,
      "state=%d crash=%d" % (sim.var("_game_state"),
          sim.var("_crash_flag")))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, anda nas 4 direcoes, fogo usa spray
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level") == 1)
sim2.poke("_invuln_timer", 9999)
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
sim2.poke("_invuln_timer", 9999)
sp0 = sim2.var("_spray_charges")
tap(sim2, "9")
check("fogo do joystick usa spray",
      sim2.var("_spray_charges") == sp0 - 1,
      "spray %d->%d" % (sp0, sim2.var("_spray_charges")))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural andando
sim3 = Sim()
sim3.run(3.0)
tap(sim3, "M")
sim3.poke("_invuln_timer", 9999)
hold(sim3, "5", HOLD)
hold(sim3, "7", HOLD)
hold(sim3, "8", HOLD)
check("partida natural esta jogando",
      sim3.var("_game_state") == 2
      and sim3.var("_gaps") >= 5
      and sim3.var("_bug_count") >= 3,
      "state=%d faltam=%d pos=%d,%d" % (
          sim3.var("_game_state"), sim3.var("_gaps"),
          sim3.var("_player_cx"), sim3.var("_player_cy")))
sim3.run(0.5)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
