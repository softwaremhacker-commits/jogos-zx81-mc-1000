"""Smoke test do ASTRAL CONVOY ZX81 (troca declarada: Hyper Sports sem edicao ZX81 confirmada -- arcade, Spectrum, C64 e outros; Astral Convoy da Vortex para ZX81 confirmado em descricoes publicas): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, comeco teclado no setor central, mira nas 4 direcoes, rolagem entre setores, borda do mundo, alienigena avancando, laser em alienigena/asteroide/mina, pausa, cargueiro destruido, cota avanca de onda, vencer 5 ondas, recomeco, derrota, X e joystick (comeco, 4 direcoes, fogo)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "astral-convoy"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/astral-convoy-sg6-screen.ppm" if SG6 else
    "/tmp/astral-convoy-mono-screen.ppm" if MONO else
    "/tmp/astral-convoy-screen.ppm")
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
             "_start_skill", "_level", "_lives", "_kills",
             "_quota", "_resolved", "_spawned",
             "_player_cx", "_player_cy",
             "_sector_x", "_sector_y", "_shots", "_hits",
             "_cargo_alive", "_aliens_active", "_won",
             "_paused", "_frame_no", "_invuln_timer",
             "_alien_cx", "_alien_cy", "_alien_on",
             "_ast_cx", "_ast_cy", "_ast_on",
             "_mine_cx", "_mine_cy", "_mine_on",
             "_cargo_on",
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
        hold(sim, ch, 0.16 if SG6 else 0.14)
    return cond()



def clear_entities(sim):
    for i in range(8):
        poke16(sim, "_alien_on", i, 0)
    for i in range(4):
        poke16(sim, "_ast_on", i, 0)
        poke16(sim, "_mine_on", i, 0)
    sim.poke("_invuln_timer", 9999)


def place_sight(sim, cx, cy, sx=1, sy=1):
    sim.poke("_player_cx", cx)
    sim.poke("_player_cy", cy)
    sim.poke("_sector_x", sx)
    sim.poke("_sector_y", sy)
    sim.poke("_invuln_timer", 9999)


def nudge(sim, ch, cond):
    return hold_until(sim, ch, cond, tries=12)


def sight_world(sim):
    return (sim.var("_sector_x") * 12 + sim.var("_player_cx") - 1,
            sim.var("_sector_y") * 9 + sim.var("_player_cy") - 1)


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
check("teclado comeca onda 1 no setor central",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_cargo_alive") == 4
      and sim.var("_quota") == 8
      and sim.var("_sector_x") == 1
      and sim.var("_sector_y") == 1
      and sim.var("_aliens_active") >= 3,
      "state=%d setor=%d,%d alien=%d" % (
          sim.var("_game_state"), sim.var("_sector_x"),
          sim.var("_sector_y"), sim.var("_aliens_active")))
# mira anda nas quatro direcoes
clear_entities(sim)
place_sight(sim, 6, 5)
nudge(sim, "5", lambda: sim.var("_player_cx") < 6)
check("5 mira p/ esquerda",
      sim.var("_player_cx") < 6 and sim.var("_sector_x") == 1,
      "x=%d setor=%d" % (sim.var("_player_cx"),
                         sim.var("_sector_x")))
place_sight(sim, 6, 5)
nudge(sim, "8", lambda: sim.var("_player_cx") > 6)
check("8 mira p/ direita",
      sim.var("_player_cx") > 6 and sim.var("_sector_x") == 1,
      "x=%d setor=%d" % (sim.var("_player_cx"),
                         sim.var("_sector_x")))
place_sight(sim, 6, 5)
nudge(sim, "7", lambda: sim.var("_player_cy") < 5)
check("7 mira p/ cima",
      sim.var("_player_cy") < 5 and sim.var("_sector_y") == 1,
      "y=%d setor=%d" % (sim.var("_player_cy"),
                         sim.var("_sector_y")))
place_sight(sim, 6, 5)
nudge(sim, "6", lambda: sim.var("_player_cy") > 5)
check("6 mira p/ baixo",
      sim.var("_player_cy") > 5 and sim.var("_sector_y") == 1,
      "y=%d setor=%d" % (sim.var("_player_cy"),
                         sim.var("_sector_y")))
# mira rola para o setor vizinho e volta
clear_entities(sim)
place_sight(sim, 1, 5, 1, 1)
hold_until(sim, "5", lambda: sim.var("_sector_x") == 0)
check("mira rola p/ setor da esquerda",
      sim.var("_sector_x") == 0 and sim.var("_player_cx") >= 10,
      "setor=%d cx=%d" % (sim.var("_sector_x"),
                          sim.var("_player_cx")))
place_sight(sim, 12, 5, 0, 1)
hold_until(sim, "8", lambda: sim.var("_sector_x") == 1)
check("mira rola de volta ao centro",
      sim.var("_sector_x") == 1,
      "setor=%d cx=%d" % (sim.var("_sector_x"),
                          sim.var("_player_cx")))
# borda do mundo 3x3 bloqueia
clear_entities(sim)
place_sight(sim, 1, 1, 0, 0)
hold(sim, "5", HOLD)
hold(sim, "7", HOLD)
check("borda do mundo bloqueia",
      sim.var("_sector_x") == 0 and sim.var("_sector_y") == 0
      and sim.var("_player_cx") == 1
      and sim.var("_player_cy") == 1,
      "setor=%d,%d mira=%d,%d" % (
          sim.var("_sector_x"), sim.var("_sector_y"),
          sim.var("_player_cx"), sim.var("_player_cy")))
# alienigena avanca sozinho rumo ao comboio
clear_entities(sim)
place_sight(sim, 6, 2, 1, 1)
poke16(sim, "_alien_cx", 0, 12)
poke16(sim, "_alien_cy", 0, 13)
poke16(sim, "_alien_on", 0, 1)
sim.run(4.0)
check("alienigena avanca p/ o comboio",
      var16(sim, "_alien_cx", 0) > 12
      and sim.var("_game_state") == 2,
      "x 12->%d" % var16(sim, "_alien_cx", 0))
# fogo destroi alienigena na mira
clear_entities(sim)
place_sight(sim, 6, 5, 1, 1)
wx, wy = sight_world(sim)
poke16(sim, "_alien_cx", 0, wx)
poke16(sim, "_alien_cy", 0, wy)
poke16(sim, "_alien_on", 0, 1)
sim.poke("_kills", 0)
sim.poke("_resolved", 0)
sim.poke("_quota", 8)
sim.poke("_spawned", 8)
sim.poke("_frame_no", 1)
s0 = sim.var("_score")
tap(sim, "M")
check("laser destroi alienigena",
      sim.var("_kills") == 1
      and var16(sim, "_alien_on", 0) == 0
      and sim.var("_score") >= s0 + 100
      and sim.var("_shots") >= 1 and sim.var("_hits") >= 1,
      "kills=%d pts=%d tiros=%d" % (
          sim.var("_kills"), sim.var("_score"),
          sim.var("_shots")))
# fogo destroi asteroide na mira
clear_entities(sim)
place_sight(sim, 6, 5, 1, 1)
wx, wy = sight_world(sim)
poke16(sim, "_ast_cx", 0, wx)
poke16(sim, "_ast_cy", 0, wy)
poke16(sim, "_ast_on", 0, 1)
sim.poke("_frame_no", 1)
s0 = sim.var("_score")
tap(sim, "M")
check("laser destroi asteroide",
      var16(sim, "_ast_on", 0) == 0
      and sim.var("_score") >= s0 + 50,
      "pts %d->%d" % (s0, sim.var("_score")))
# fogo destroi mina na mira
clear_entities(sim)
place_sight(sim, 6, 5, 1, 1)
wx, wy = sight_world(sim)
poke16(sim, "_mine_cx", 0, wx)
poke16(sim, "_mine_cy", 0, wy)
poke16(sim, "_mine_on", 0, 1)
s0 = sim.var("_score")
tap(sim, "M")
check("laser destroi mina",
      var16(sim, "_mine_on", 0) == 0
      and sim.var("_score") >= s0 + 25,
      "pts %d->%d" % (s0, sim.var("_score")))
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# alienigena alcancando cargueiro o destroi
clear_entities(sim)
for i in range(4):
    poke16(sim, "_cargo_on", i, 1)
sim.poke("_cargo_alive", 4)
sim.poke("_lives", 4)
sim.poke("_level", 1)
sim.poke("_resolved", 0)
sim.poke("_quota", 8)
place_sight(sim, 6, 2, 1, 1)
poke16(sim, "_alien_cx", 0, 15)
poke16(sim, "_alien_cy", 0, 12)
poke16(sim, "_alien_on", 0, 1)
sim.poke("_invuln_timer", 0)
for _ in range(8):
    if sim.var("_cargo_alive") == 3:
        break
    sim.run(1.0)
check("alienigena destroi um cargueiro",
      sim.var("_cargo_alive") == 3
      and sim.var("_game_state") == 2,
      "carga=%d" % sim.var("_cargo_alive"))
# completar a cota avanca de onda e repara um cargueiro
clear_entities(sim)
place_sight(sim, 6, 5, 1, 1)
wx, wy = sight_world(sim)
poke16(sim, "_alien_cx", 0, wx)
poke16(sim, "_alien_cy", 0, wy)
poke16(sim, "_alien_on", 0, 1)
sim.poke("_level", 1)
sim.poke("_quota", 8)
sim.poke("_resolved", 7)
sim.poke("_kills", 7)
tap(sim, "M")
check("cota completa avanca de onda",
      sim.var("_level") == 2 and sim.var("_game_state") == 2
      and sim.var("_kills") == 0
      and sim.var("_cargo_alive") == 4,
      "onda=%d carga=%d" % (sim.var("_level"),
                            sim.var("_cargo_alive")))
# completar a onda 5 vence
clear_entities(sim)
place_sight(sim, 6, 5, 1, 1)
wx, wy = sight_world(sim)
poke16(sim, "_alien_cx", 0, wx)
poke16(sim, "_alien_cy", 0, wy)
poke16(sim, "_alien_on", 0, 1)
sim.poke("_level", 5)
sim.poke("_quota", 8)
sim.poke("_resolved", 7)
sim.poke("_kills", 7)
tap(sim, "M")
check("vencer as 5 ondas encerra",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_score") > 0,
      "state=%d pts=%d" % (sim.var("_game_state"),
                           sim.var("_score")))
sim.run(2.0)
tap(sim, "M")
check("M recomeca apos vencer",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_cargo_alive") == 4,
      "state=%d onda=%d" % (sim.var("_game_state"),
                            sim.var("_level")))
# perder o ultimo cargueiro encerra
clear_entities(sim)
poke16(sim, "_cargo_on", 0, 1)
for i in range(1, 4):
    poke16(sim, "_cargo_on", i, 0)
sim.poke("_cargo_alive", 1)
sim.poke("_lives", 1)
sim.poke("_resolved", 0)
sim.poke("_quota", 8)
place_sight(sim, 6, 2, 1, 1)
poke16(sim, "_alien_cx", 0, 15)
poke16(sim, "_alien_cy", 0, 12)
poke16(sim, "_alien_on", 0, 1)
sim.poke("_invuln_timer", 0)
for _ in range(8):
    if sim.var("_game_state") == 3:
        break
    sim.run(1.0)
check("ultimo cargueiro perdido encerra",
      sim.var("_game_state") == 3 and sim.var("_won") == 0,
      "state=%d carga=%d" % (sim.var("_game_state"),
                             sim.var("_cargo_alive")))
sim.run(2.0)
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, mira nas 4 direcoes, fogo destroi
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level") == 1)
clear_entities(sim2)
place_sight(sim2, 6, 5)
nudge(sim2, "1", lambda: sim2.var("_player_cx") > 6)
check("joystick direita mira",
      sim2.var("_player_cx") > 6 and sim2.var("_sector_x") == 1,
      "x=%d" % sim2.var("_player_cx"))
place_sight(sim2, 6, 5)
nudge(sim2, "Y", lambda: sim2.var("_player_cx") < 6)
check("joystick esquerda mira",
      sim2.var("_player_cx") < 6 and sim2.var("_sector_x") == 1,
      "x=%d" % sim2.var("_player_cx"))
place_sight(sim2, 6, 5)
nudge(sim2, "I", lambda: sim2.var("_player_cy") < 5)
check("joystick cima mira",
      sim2.var("_player_cy") < 5 and sim2.var("_sector_y") == 1,
      "y=%d" % sim2.var("_player_cy"))
place_sight(sim2, 6, 5)
nudge(sim2, "Q", lambda: sim2.var("_player_cy") > 5)
check("joystick baixo (Q) mira",
      sim2.var("_player_cy") > 5 and sim2.var("_sector_y") == 1,
      "y=%d" % sim2.var("_player_cy"))
clear_entities(sim2)
place_sight(sim2, 6, 5, 1, 1)
wx, wy = sight_world(sim2)
poke16(sim2, "_alien_cx", 0, wx)
poke16(sim2, "_alien_cy", 0, wy)
poke16(sim2, "_alien_on", 0, 1)
sim2.poke("_kills", 0)
sim2.poke("_resolved", 0)
sim2.poke("_quota", 8)
sim2.poke("_spawned", 8)
sim2.poke("_frame_no", 1)
tap(sim2, "9")
check("fogo do joystick destroi alienigena",
      sim2.var("_kills") == 1
      and var16(sim2, "_alien_on", 0) == 0,
      "kills=%d" % sim2.var("_kills"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural protegendo o comboio
sim3 = Sim()
sim3.run(3.0)
tap(sim3, "M")
nudge(sim3, "8", lambda: sim3.var("_player_cx") > 6)
nudge(sim3, "6", lambda: sim3.var("_player_cy") > 5)
check("partida natural esta jogando",
      sim3.var("_game_state") == 2,
      "state=%d mira=%d,%d setor=%d,%d" % (
          sim3.var("_game_state"), sim3.var("_player_cx"),
          sim3.var("_player_cy"), sim3.var("_sector_x"),
          sim3.var("_sector_y")))
sim3.run(1.5)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
