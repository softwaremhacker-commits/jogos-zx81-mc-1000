#!/usr/bin/env python3
"""Smoke test do BIGFLAP ATTACK num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, nivel 5 pela tecla 5, S gira o nivel, tecla 0
nivel 10, nivel 1, ajuda, inicio pelo teclado, tiro
na asa (nao mata, +1, atordoa e empurra para cima),
tiro entre os olhos (+10 no nivel 1), mira O/P/I/A,
piloto (so observa variaveis e aperta teclas, sem
pokes) destruindo o bando, bando novo, em maquina
fresca nivel 10 sem atirar ate as aves atacarem e
acabarem as 3 vidas (fim de jogo), volta ao titulo
e joystick em maquina fresca (Q = baixo do
joystick 1)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bigflap-attack"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bigflap-attack-sg6-screen.ppm" if SG6 else
    "/tmp/bigflap-attack-mono-screen.ppm" if MONO else
    "/tmp/bigflap-attack-screen.ppm")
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
             "_level", "_games", "_cross_x", "_cross_y",
             "_lives", "_shots_fired", "_kills",
             "_enemies_left", "_skill_cfg", "_end_reason",
             "_freeze_timer", "_freeze_kind", "_msg_id",
             "_banner_id", "_frame_no", "_enemy_x",
             "_enemy_y", "_enemy_alive", "_laser_timer",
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


def cross(sim):
    return (sim.var("_cross_x"), sim.var("_cross_y"))


def wait_until(sim, cond, timeout=10.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def tap(sim, ch, sec=0.18):
    """toque curto: uma acao (giro/propulsao/fogo)"""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec)


def tap_until(sim, ch, cond, timeout=3.0):
    """segura ate o efeito aparecer (o desenho do
    rodape/cabecalho pode atrasar a leitura da matriz)
    e solta antes da repeticao automatica"""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while t < timeout and not cond():
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] &= ~mask
    sim.run(0.2)
    return cond()

def enemies(sim):
    out = []
    for i in range(6):
        if sim.m.memory[symbols["_enemy_alive"] + 2 * i]:
            out.append((sim.m.memory[symbols["_enemy_x"] + 2 * i],
                        sim.m.memory[symbols["_enemy_y"] + 2 * i]))
    return out


def move_tap(sim, ch):
    before = cross(sim)
    tap_until(sim, ch, lambda b=before: cross(sim) != b)
    return cross(sim) != before


def fire_tap(sim, ch="M"):
    # espera o tiro anterior apagar: toque com o tiro
    # ativo e consumido sem disparar (borda unica)
    wait_until(sim, lambda: sim.var("_laser_timer") == 0, 5.0)
    if sim.var("_game_state") != 2:
        return False
    before = sim.var("_shots_fired")
    tap_until(sim, ch,
              lambda b=before: sim.var("_shots_fired") > b)
    sim.run(0.9)           # tiro apaga / acerto assenta
    return sim.var("_shots_fired") > before


def pilot(sim, timeout_steps=400):
    """destroi o bando: so observa variaveis e aperta
    teclas na matriz (mira exata na cabeca da ave)"""
    for _ in range(timeout_steps):
        if sim.var("_enemies_left") == 0:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        foes = enemies(sim)
        if not foes:
            sim.run(0.3)
            continue
        cx, cy = cross(sim)
        tx, ty = min(foes, key=lambda e: abs(e[0] - cx)
                     + abs(e[1] - cy))
        if cx != tx:
            move_tap(sim, "P" if tx > cx else "O")
        elif cy != ty:
            move_tap(sim, "A" if ty > cy else "I")
        else:
            fire_tap(sim)
    return sim.var("_enemies_left") == 0


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo: nivel 3 padrao",
      sim.var("_game_state") == 0
      and sim.var("_skill_cfg") == 3
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("5", 0.7); sim.run(0.8)
check("tecla 5 escolhe o nivel 5",
      sim.var("_skill_cfg") == 5
      and sim.var("_game_state") == 0)
sim.press("S", 0.7); sim.run(0.8)
check("S gira o nivel (5->6)", sim.var("_skill_cfg") == 6)
sim.press("0", 0.7); sim.run(0.8)
check("tecla 0 escolhe o nivel 10",
      sim.var("_skill_cfg") == 10)
sim.press("S", 0.7); sim.run(0.8)
check("S gira do 10 ao 1 (lento p/ o piloto)",
      sim.var("_skill_cfg") == 1)
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 vidas, 4 aves, mira na cabeca",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_enemies_left") == 4
      and cross(sim) == (10, 7)
      and (10, 7) in enemies(sim)
      and sim.var("_control_joystick_mode") == 0,
      "mira=%s aves=%s" % (cross(sim), enemies(sim)))
wait_until(sim, lambda: sim.var("_freeze_timer") == 0, 6.0)
tap_until(sim, "P", lambda: cross(sim) == (11, 7))
fire_tap(sim)
check("tiro na asa nao mata (+1, ave sobe atordoada)",
      sim.var("_score") == 1
      and sim.var("_kills") == 0
      and sim.var("_enemies_left") == 4
      and (10, 6) in enemies(sim),
      "pts=%d aves=%s" % (sim.var("_score"), enemies(sim)))
tap_until(sim, "O", lambda: cross(sim) == (10, 7))
tap_until(sim, "I", lambda: cross(sim) == (10, 6))
fire_tap(sim)
check("tiro entre os olhos mata (+10, total 11)",
      sim.var("_score") == 11
      and sim.var("_enemies_left") == 3
      and sim.var("_kills") == 1,
      "pts=%d restantes=%d" % (sim.var("_score"),
      sim.var("_enemies_left")))
sim.run(2.3)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
tap_until(sim, "P", lambda: cross(sim) == (11, 6))
check("P mira para a direita", cross(sim) == (11, 6),
      "mira=%s" % (cross(sim),))
tap_until(sim, "O", lambda: cross(sim) == (10, 6))
check("O mira para a esquerda", cross(sim) == (10, 6))
tap_until(sim, "I", lambda: cross(sim) == (10, 5))
check("I mira para cima", cross(sim) == (10, 5),
      "mira=%s" % (cross(sim),))
tap_until(sim, "A", lambda: cross(sim) == (10, 6))
check("A mira para baixo", cross(sim) == (10, 6))
ok = pilot(sim)
check("piloto destroi o bando (4 abates)",
      ok and sim.var("_kills") == 4
      and sim.var("_score") >= 41
      and sim.var("_lives") > 0,
      "pts=%d abates=%d vidas=%d" % (sim.var("_score"),
      sim.var("_kills"), sim.var("_lives")))
ok = wait_until(sim, lambda: sim.var("_level") == 2
                and sim.var("_freeze_timer") == 0, 8.0)
check("bando novo: 5 aves, mira recentrada",
      ok and sim.var("_enemies_left") == 5
      and cross(sim) == (10, 7),
      "bando=%d aves=%d mira=%s" % (sim.var("_level"),
      sim.var("_enemies_left"), cross(sim)))

hard = Sim()
hard.run(3.0)
hard.press("0", 0.7); hard.run(0.8)
hard.press("M", 0.7); hard.run(0.5)
check("nivel 10 comeca com 3 vidas",
      hard.var("_game_state") == 2
      and hard.var("_skill_cfg") == 10
      and hard.var("_lives") == 3)
ok = wait_until(hard, lambda: hard.var("_lives") < 3, 150.0)
check("ave embaixo ataca e tira vida", ok,
      "vidas=%d aves=%s" % (hard.var("_lives"),
      enemies(hard)))
ok = wait_until(hard, lambda: hard.var("_game_state") == 5,
                240.0)
check("sem vidas: fim de jogo",
      ok and hard.var("_lives") <= 0
      and hard.var("_end_reason") == 1,
      "estado=%d vidas=%d" % (hard.var("_game_state"),
      hard.var("_lives")))
hard.run(2.0)
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

# joystick em maquina fresca (nivel 3 padrao)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and joy.var("_enemies_left") == 4
      and joy.var("_skill_cfg") == 3
      and cross(joy) == (10, 7))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0, 6.0)
before = enemies(joy)
ok = wait_until(joy, lambda: enemies(joy) != before, 10.0)
check("aves se movem e batem asas", ok,
      "antes=%s depois=%s" % (before, enemies(joy)))
tap_until(joy, "1", lambda: cross(joy) == (11, 7))
check("joystick 1 mira para a direita",
      cross(joy) == (11, 7), "mira=%s" % (cross(joy),))
tap_until(joy, "Y", lambda: cross(joy) == (10, 7))
check("joystick Y mira para a esquerda",
      cross(joy) == (10, 7))
tap_until(joy, "I", lambda: cross(joy) == (10, 6))
check("joystick cima mira para cima",
      cross(joy) == (10, 6), "mira=%s" % (cross(joy),))
tap_until(joy, "Q", lambda: cross(joy) == (10, 7))
check("Q e o baixo do joystick 1",
      cross(joy) == (10, 7), "mira=%s" % (cross(joy),))
fire_tap(joy, "9")
check("fogo do joystick dispara",
      joy.var("_shots_fired") == 1,
      "tiros=%d pts=%d" % (joy.var("_shots_fired"),
                           joy.var("_score")))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
