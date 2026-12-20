#!/usr/bin/env python3
"""Smoke CASSE-BRIQUES (substituto de NIGHTFLITE, Hewson 1982, ZX Spectrum 16K sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: opcoes A/Z/2, ajuda, teclado OP/IQ e M solta a bola, bot segue a bola, quebra tijolos e pega a capsula, pausa, parede limpa no normal com raquete larga, bot foge da bola e perde as 3 vidas ate o fim, e o mesmo pelo joystick 1 (Q=baixo, fogo solta)."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "casse-briques"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/casse-briques-sg6-screen.ppm" if SG6 else
    "/tmp/casse-briques-mono-screen.ppm" if MONO else
    "/tmp/casse-briques-screen.ppm")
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
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x", "_guard_x",
             "_treasure_y", "_treasure_state", "__BSS_END_head"):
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


def dir_keys(joy):
    return {"up": "I", "down": "Q",
            "left": "Y" if joy else "O",
            "right": "1" if joy else "P",
            "fire": "9" if joy else "M"}


def set_dirs(sim, joy, want):
    k = dir_keys(joy)
    for name, ch in k.items():
        set_key(sim, ch, name in want)


def goto_x(sim, tx, joy=False, tol=4, seconds=25):
    waited = 0.0
    while waited < seconds:
        if sim.var("_game_state") != 2:
            return False
        px = sim.var("_player_x")
        if abs(px - tx) <= tol:
            set_dirs(sim, joy, set())
            return True
        set_dirs(sim, joy,
                 {"right"} if tx > px else {"left"})
        sim.run(0.02)
        waited += 0.02
    set_dirs(sim, joy, set())
    return abs(sim.var("_player_x") - tx) <= tol + 4


def wait_until(sim, cond, seconds):
    waited = 0.0
    while waited < seconds:
        if cond(sim):
            return True
        if sim.var("_game_state") != 2:
            return cond(sim)
        sim.run(0.25)
        waited += 0.25
    return cond(sim)


def follow(sim, joy=False, seconds=120, cond=None):
    """Bot sem pokes: segue a bola com a
    raquete (prioriza a capsula quando ela
    cai) e solta a bola quando esta presa."""
    waited = 0.0
    while waited < seconds:
        if cond is not None and cond(sim):
            set_dirs(sim, joy, set())
            return True
        if sim.var("_game_state") != 2:
            set_dirs(sim, joy, set())
            return cond(sim) if cond else False
        if sim.var("_phase_no") == 1:
            set_dirs(sim, joy, set())
            tap_fast(sim, dir_keys(joy)["fire"])
            waited += 0.6
            continue
        pad = sim.var("_holes_no")
        if sim.var("_trapped_no") > 0 and \
                sim.var("_ball_dy") < 0:
            tx = sim.var("_exit_x") + 3 - pad // 2
        else:
            # mira fora do centro p/ dar angulo
            # a bola e alcancar os tijolos das
            # pontas; alterna o lado a cada tijolo
            bx = sim.var("_target_x")
            # preve onde a bola cruza a raquete
            # (rebatendo nas paredes) e espera la
            if sim.var("_ball_dy") > 0:
                px_ = bx
                py_ = sim.var("_target_y")
                dx_ = sim.var("_ball_dx")
                dy_ = sim.var("_ball_dy")
                guard = 0
                while py_ < 124 and guard < 200:
                    px_ += dx_
                    py_ += dy_
                    if px_ <= 7:
                        px_ = 7
                        dx_ = abs(dx_)
                    if px_ >= 117:
                        px_ = 117
                        dx_ = -abs(dx_)
                    guard += 1
                bx = px_
            # varia a mira a cada rebote p/ nao
            # repetir a mesma trajetoria p/ sempre
            rel = (4, -4, 8, -8, 0, 6, -6, 2)[
                sim.var("_digs_no") % 8]
            if sim.var("_quota_no") <= 4:
                # mira no tijolo restante exposto
                gx = sim.var("_guard_x")
                mag = (0, 4, 8, 2, 6, 10, 3, 7)[sim.var("_digs_no") % 8]
                rel = mag if gx >= bx else -mag
            if bx < 40 and rel < 0:
                rel = -rel
            if bx > 88 and rel > 0:
                rel = -rel
            tx = bx + 2 - pad // 2 - rel
        px = sim.var("_player_x")
        if tx > px + 2:
            set_dirs(sim, joy, {"right"})
        elif tx < px - 2:
            set_dirs(sim, joy, {"left"})
        else:
            set_dirs(sim, joy, set())
        sim.run(0.02)
        waited += 0.02
    set_dirs(sim, joy, set())
    return cond(sim) if cond else True


# ---------- titulo, opcoes, ajuda ----------
sim = Sim()
sim.run(2.0)
check("boot no titulo, modo de video", sim.var("_game_state") == 0
      and sim.video_mode == EXPECT_PORT,
      "estado=%d porta=%s" % (sim.var("_game_state"),
                              hex(sim.video_mode or 0)))
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/casse-briques-title.ppm", PREVIEW_TITLE)
tap(sim, "A")
check("A gira p/ dificil", sim.var("_skill_mode") == 2)
tap(sim, "A")
check("A gira p/ facil", sim.var("_skill_mode") == 0)
tap(sim, "A")
check("A volta p/ normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("Z poe raquete larga", sim.var("_players_mode") == 1)
tap(sim, "Z")
check("Z volta p/ raquete normal", sim.var("_players_mode") == 0)
tap(sim, "2")
tap(sim, "M")
check("2 vale no jogo (velocidade 3, 40 tijolos, bola presa)",
      sim.var("_game_state") == 2 and sim.var("_lamp_left") == 3
      and sim.var("_quota_no") == 40 and sim.var("_bullet_no") == 3
      and sim.var("_lives") == 3
      and sim.var("_holes_no") == 20
      and sim.var("_phase_no") == 1,
      "vel=%d tij=%d raq=%d" % (sim.var("_lamp_left"),
                                sim.var("_quota_no"),
                                sim.var("_holes_no")))
sim.run(0.37)
save_images(sim, PPM, PREVIEW)
cols = sim.colors()
if MONO:
    check("fiel mono: preto sobre branco",
          cols[0] > 1000 and cols[1] > cols[0], str(cols))
elif SG6:
    check("SG6 com blocos coloridos",
          cols[0] > 20 and cols[1] > 20 and cols[3] > 20, str(cols))
else:
    check("CG6 colorida", cols[0] > 200 and cols[1] > 200
          and cols[2] > 2000 and cols[3] > 200, str(cols))
tap(sim, "T")
check("T volta ao titulo", sim.var("_game_state") == 0)
for _ in range(3):
    tap(sim, "2")
tap(sim, "H")
check("H mostra ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("M sai da ajuda", sim.var("_game_state") == 0)

# ---------- teclado: mover, subir/descer, soltar ----------
tap(sim, "A")
tap(sim, "A")
tap(sim, "Z")
tap(sim, "2")
tap(sim, "M")
check("facil com raquete larga comeca (40 tijolos, raquete 28)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_skill_mode") == 0
      and sim.var("_quota_no") == 40
      and sim.var("_holes_no") == 28
      and sim.var("_bullet_no") == 2,
      "tij=%d raq=%d" % (sim.var("_quota_no"),
                         sim.var("_holes_no")))
x0 = sim.var("_player_x")
hold(sim, "P", 0.9); sim.run(0.3)
check("P vai p/ direita", sim.var("_player_x") > x0 + 6,
      "x %d->%d" % (x0, sim.var("_player_x")))
x1 = sim.var("_player_x")
hold(sim, "O", 0.9); sim.run(0.3)
check("O vai p/ esquerda", sim.var("_player_x") < x1 - 6,
      "x %d->%d" % (x1, sim.var("_player_x")))
hold(sim, "I", 0.9); sim.run(0.3)
check("I sobe a raquete", sim.var("_player_y") <= 127,
      "y=%d" % sim.var("_player_y"))
hold(sim, "Q", 0.9); sim.run(0.3)
check("Q desce a raquete", sim.var("_player_y") >= 137,
      "y=%d" % sim.var("_player_y"))
hold(sim, "I", 0.35); sim.run(0.3)
tap_fast(sim, "M")
check("M solta a bola", sim.var("_shots_no") >= 1
      and sim.var("_phase_no") == 0,
      "soltas=%d" % sim.var("_shots_no"))
ok = follow(sim, seconds=180,
            cond=lambda s: s.var("_hits_no") >= 8)
check("bot quebra 8 tijolos e pontua", ok
      and sim.var("_score") > 0
      and sim.var("_digs_no") >= 1,
      "pts=%d tij=%d rebotes=%d" % (sim.var("_score"),
                                    sim.var("_quota_no"),
                                    sim.var("_digs_no")))
ok = follow(sim, seconds=300,
            cond=lambda s: s.var("_bottle_no") >= 1)
follow(sim, seconds=6,
       cond=lambda s: s.var("_holes_no") == 32)
check("capsula cai e alarga a raquete", ok
      and sim.var("_holes_no") == 32,
      "capsulas=%d raq=%d vidas=%d" % (sim.var("_bottle_no"),
                                       sim.var("_holes_no"),
                                       sim.var("_lives")))
hold(sim, "\n", 1.2); sim.run(1.0)
check("ENTER pausa", sim.var("_game_state") == 3)
hold(sim, "\n", 1.2); sim.run(1.0)
check("ENTER retoma", sim.var("_game_state") == 2)

# ---------- normal + raquete larga: limpa a parede ----------
hold(sim, "T", 1.0); sim.run(1.0)
tap(sim, "A")
tap(sim, "2")
tap(sim, "M")
check("normal com raquete larga recomeca",
      sim.var("_game_state") == 2
      and sim.var("_skill_mode") == 1
      and sim.var("_quota_no") == 40
      and sim.var("_holes_no") == 28
      and sim.var("_lamp_left") == 4)
ok = follow(sim, seconds=900,
            cond=lambda s: s.var("_level_no") >= 2)
check("limpar a parede sobe de nivel", ok
      and sim.var("_kills_no") >= 1,
      "nivel=%d fases=%d vidas=%d pts=%d tij=%d"
      % (sim.var("_level_no"), sim.var("_kills_no"),
         sim.var("_lives"), sim.var("_score"),
         sim.var("_quota_no")))

# ---------- fim de jogo: foge da bola ----------
sim = Sim()
sim.run(2.0)
tap(sim, "M")
ok = True
for life in (2, 1, 0):
    waited = 0.0
    while sim.var("_lives") > life \
            and sim.var("_game_state") != 5 \
            and waited < 300:
        if sim.var("_phase_no") == 1:
            tap_fast(sim, "M")
            waited += 0.6
            continue
        tx = 8 if sim.var("_target_x") > 64 else 100
        goto_x(sim, tx, tol=4, seconds=4)
        sim.run(0.2)
        waited += 1.0
    if sim.var("_lives") > life \
            and sim.var("_game_state") != 5:
        ok = False
        break
    sim.run(1.0)
check("tres bolas perdidas encerram o jogo",
      ok and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "estado=%d vidas=%d mortes=%d"
      % (sim.var("_game_state"), sim.var("_lives"),
         sim.var("_deaths")))
tap(sim, "M")
check("M do fim volta ao titulo", sim.var("_game_state") == 0)

# ---------- joystick 1: Q=baixo, fogo solta ----------
sim = Sim()
sim.run(2.0)
tap(sim, "A")
tap(sim, "A")
tap(sim, "9")
check("fogo comeca no joystick (facil)",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_quota_no") == 40)
x0 = sim.var("_player_x")
hold(sim, "1", 0.9); sim.run(0.3)
check("joystick direita move",
      sim.var("_player_x") > x0 + 6)
x1 = sim.var("_player_x")
hold(sim, "Y", 0.9); sim.run(0.3)
check("joystick esquerda move",
      sim.var("_player_x") < x1 - 6)
hold(sim, "Q", 0.9); sim.run(0.3)
check("Q=baixo do joystick desce a raquete",
      sim.var("_player_y") >= 137,
      "y=%d" % sim.var("_player_y"))
hold(sim, "I", 0.9); sim.run(0.3)
check("joystick sobe a raquete de volta",
      sim.var("_player_y") <= 127,
      "y=%d" % sim.var("_player_y"))
hold(sim, "Q", 0.35); sim.run(0.3)
ok = follow(sim, joy=True, seconds=180,
            cond=lambda s: s.var("_hits_no") >= 3)
check("fogo do joystick solta e quebra tijolos",
      ok and sim.var("_score") > 0
      and sim.var("_shots_no") >= 1,
      "pts=%d quebrados=%d" % (sim.var("_score"),
                               sim.var("_hits_no")))
check("sem violacao de direcao AY", sim.direction_violations == 0)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "%d/%d verificacoes" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
