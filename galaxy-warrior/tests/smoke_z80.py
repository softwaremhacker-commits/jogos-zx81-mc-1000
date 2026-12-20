#!/usr/bin/env python3
"""Smoke test do GALAXY WARRIOR num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, configuracao S/K, ajuda, inicio pelo teclado
com Klingons parados, foguete matando o Klingon acima
da nave, giro e propulsao, piloto (so observa
variaveis e aperta teclas, sem pokes) destruindo
todos, portal abrindo e nave entrando nele para a
galaxia 2, abandono com T e joystick em maquina
fresca com Klingons se movendo (Q = baixo/re)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "galaxy-warrior"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/galaxy-warrior-sg6-screen.ppm" if SG6 else
    "/tmp/galaxy-warrior-mono-screen.ppm" if MONO else
    "/tmp/galaxy-warrior-screen.ppm")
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
             "_level", "_lives", "_games", "_ship_x",
             "_ship_y", "_ship_dir", "_klingons_left",
             "_wormhole_active", "_wormhole_x",
             "_wormhole_y", "_speed_cfg",
             "_klingon_move_cfg", "_freeze_timer",
             "_freeze_kind", "_msg_id", "_banner_id",
             "_frame_no", "_enemy_x", "_enemy_y",
             "_enemy_alive", "_rocket_active",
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


def ship(sim):
    return (sim.var("_ship_x"), sim.var("_ship_y"))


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


DIRS = [(0, -1), (1, -1), (1, 0), (1, 1),
        (0, 1), (-1, 1), (-1, 0), (-1, -1)]


def enemies(sim):
    out = []
    for i in range(8):
        if sim.m.memory[symbols["_enemy_alive"] + 2 * i]:
            out.append((sim.m.memory[symbols["_enemy_x"] + 2 * i],
                        sim.m.memory[symbols["_enemy_y"] + 2 * i]))
    return out


def rotate_to(sim, want):
    for _ in range(8):
        cur = sim.var("_ship_dir")
        if cur == want:
            return True
        cw = (want - cur) % 8
        tap_until(sim, "P" if cw <= 4 else "O",
                  lambda: sim.var("_ship_dir") != cur)
    return sim.var("_ship_dir") == want


def step_toward(sim, tx, ty):
    """um passo de propulsao na direcao 8-vias do alvo"""
    sx, sy = ship(sim)
    dx = (tx > sx) - (tx < sx)
    dy = (ty > sy) - (ty < sy)
    if dx == 0 and dy == 0:
        return True
    want = DIRS.index((dx, dy))
    if not rotate_to(sim, want):
        return False
    before = ship(sim)
    tap_until(sim, "I", lambda: ship(sim) != before)
    return True


def pilot(sim, goal, timeout_steps=400):
    """destroi Klingons parados e entra no portal:
    so observa variaveis e aperta teclas na matriz"""
    for _ in range(timeout_steps):
        if goal():
            return True
        if sim.var("_game_state") != 2:
            return goal()
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        sx, sy = ship(sim)
        if sim.var("_wormhole_active"):
            tx, ty = sim.var("_wormhole_x"), sim.var("_wormhole_y")
            if (sx, sy) == (tx, ty):
                sim.run(0.3)
                continue
            step_toward(sim, tx, ty)
            continue
        foes = enemies(sim)
        if not foes:
            sim.run(0.3)
            continue
        tx, ty = min(foes, key=lambda e: abs(e[0] - sx)
                     + abs(e[1] - sy))
        dx, dy = tx - sx, ty - sy
        dist = max(abs(dx), abs(dy))
        aligned = dx == 0 or dy == 0 or abs(dx) == abs(dy)
        if aligned and dist >= 2:
            want = DIRS.index(((dx > 0) - (dx < 0),
                               (dy > 0) - (dy < 0)))
            if rotate_to(sim, want):
                before = sim.var("_klingons_left")
                tap_until(sim, "M", lambda:
                          sim.var("_klingons_left") < before
                          or sim.var("_msg_id") == 16)
                wait_until(sim, lambda:
                           sim.var("_klingons_left") < before
                           or sim.var("_wormhole_active"),
                           4.0)
            continue
        if dist == 1:
            # perto demais: re para ganhar distancia
            want = DIRS.index(((dx > 0) - (dx < 0),
                               (dy > 0) - (dy < 0)))
            if rotate_to(sim, want):
                before = ship(sim)
                tap_until(sim, "A",
                          lambda: ship(sim) != before)
            continue
        # anda ate alinhar: mira uma casa alinhada ao alvo
        # (mesma coluna, a 3 casas) sem pisar no Klingon
        gx = tx
        gy = ty + 3 if ty + 3 < 15 else ty - 3
        if (sx, sy) == (gx, gy):
            step_toward(sim, tx, ty)
        else:
            step_toward(sim, gx, gy)
    return goal()


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo: vel 2, Klingons se movem",
      sim.var("_game_state") == 0
      and sim.var("_speed_cfg") == 2
      and sim.var("_klingon_move_cfg") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("S", 0.7); sim.run(0.8)
check("S configura a velocidade (2->3)",
      sim.var("_speed_cfg") == 3
      and sim.var("_game_state") == 0)
sim.press("S", 0.7); sim.run(0.8)
sim.press("S", 0.7); sim.run(0.8)
check("S gira a velocidade de volta a 2",
      sim.var("_speed_cfg") == 2)
sim.press("K", 0.7); sim.run(0.8)
check("K configura Klingons parados",
      sim.var("_klingon_move_cfg") == 0
      and sim.var("_game_state") == 0)
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 naves, 4 Klingons, nave no lugar",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_klingons_left") == 4
      and ship(sim) == (10, 11)
      and sim.var("_ship_dir") == 0
      and sim.var("_control_joystick_mode") == 0,
      "nave=%s klingons=%s" % (ship(sim), enemies(sim)))
wait_until(sim, lambda: sim.var("_freeze_timer") == 0, 6.0)
sim.run(1.2)  # desenho do rodape assenta
# foguete para cima mata o Klingon da mesma coluna
tap_until(sim, "M", lambda: sim.var("_msg_id") == 16)
ok = wait_until(sim, lambda: sim.var("_klingons_left") == 3,
                6.0)
check("foguete destroi Klingon (+100)",
      ok and sim.var("_score") == 100
      and sim.var("_lives") == 3,
      "pts=%d restantes=%d" % (sim.var("_score"),
      sim.var("_klingons_left")))
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# giro e propulsao pelo teclado
tap_until(sim, "P", lambda: sim.var("_ship_dir") == 1)
check("P gira a nave para nordeste",
      sim.var("_ship_dir") == 1,
      "dir=%d" % sim.var("_ship_dir"))
tap_until(sim, "O", lambda: sim.var("_ship_dir") == 0)
check("O gira de volta para cima",
      sim.var("_ship_dir") == 0)
tap_until(sim, "I", lambda: ship(sim) == (10, 10))
check("I propulsao anda uma casa para cima",
      ship(sim) == (10, 10), "nave=%s" % (ship(sim),))
tap_until(sim, "A", lambda: ship(sim) == (10, 11))
check("A re volta uma casa",
      ship(sim) == (10, 11), "nave=%s" % (ship(sim),))
# piloto destroi os restantes; portal abre
ok = pilot(sim, lambda: sim.var("_wormhole_active") == 1)
check("todos destruidos: portal abre",
      ok and sim.var("_klingons_left") == 0
      and sim.var("_score") == 400
      and sim.var("_lives") == 3,
      "pts=%d portal=(%d,%d) vidas=%d"
      % (sim.var("_score"), sim.var("_wormhole_x"),
         sim.var("_wormhole_y"), sim.var("_lives")))
# piloto entra no portal: galaxia 2 com 5 Klingons
ok = pilot(sim, lambda: sim.var("_level") == 2
           and sim.var("_freeze_timer") == 0)
check("entrou no portal: galaxia 2 (+500, 5 Klingons)",
      ok and sim.var("_score") == 900
      and sim.var("_klingons_left") == 5
      and sim.var("_lives") == 3
      and ship(sim) == (10, 11),
      "nivel=%d pts=%d klingons=%d nave=%s"
      % (sim.var("_level"), sim.var("_score"),
         sim.var("_klingons_left"), ship(sim)))
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("T", 0.7)
    wait_until(sim, lambda: sim.var("_game_state") == 0, 3.0)
check("T abandona para o titulo",
      sim.var("_game_state") == 0,
      "estado=%d" % sim.var("_game_state"))

# joystick em maquina fresca: Klingons se movem (padrao)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and joy.var("_klingon_move_cfg") == 1
      and ship(joy) == (10, 11))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0, 6.0)
before = enemies(joy)
ok = wait_until(joy, lambda: enemies(joy) != before, 10.0)
check("Klingons se movem na configuracao padrao",
      ok, "antes=%s depois=%s" % (before, enemies(joy)))
tap_until(joy, "1", lambda: joy.var("_ship_dir") == 1)
check("joystick 1 gira para a direita",
      joy.var("_ship_dir") == 1,
      "dir=%d" % joy.var("_ship_dir"))
tap_until(joy, "Y", lambda: joy.var("_ship_dir") == 0)
check("joystick Y gira para a esquerda",
      joy.var("_ship_dir") == 0)
tap_until(joy, "I", lambda: ship(joy) == (10, 10))
check("joystick cima e propulsao",
      ship(joy) == (10, 10), "nave=%s" % (ship(joy),))
tap_until(joy, "Q", lambda: ship(joy) == (10, 11))
check("Q e o baixo do joystick 1 (re)",
      ship(joy) == (10, 11), "nave=%s" % (ship(joy),))
tap_until(joy, "9", lambda: joy.var("_msg_id") == 16)
ok = wait_until(joy, lambda:
                joy.var("_klingons_left") < 4
                or any(joy.m.memory[symbols["_rocket_active"]
                                    + 2 * i]
                       for i in range(3)), 4.0)
check("fogo do joystick dispara foguete", ok,
      "klingons=%d pts=%d" % (joy.var("_klingons_left"),
      joy.var("_score")))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
