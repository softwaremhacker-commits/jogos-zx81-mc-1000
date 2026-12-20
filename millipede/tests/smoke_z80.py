#!/usr/bin/env python3
"""Smoke test do MILLIPEDE num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, inicio pelo teclado (3 vidas, cadeia
de 12, 4 bombas de DDT, jardim de cogumelos),
arqueiro O/P/I/A, tiro, piloto (so observa variaveis
e aperta teclas, sem pokes) explodindo um DDT e
destruindo segmento da cadeia, inseto especial
(aranha) aparecendo, em maquina fresca piloto
suicida perseguindo a cadeia ate acabarem as 3
vidas (fim de jogo), volta ao titulo e joystick em
maquina fresca (Q = baixo do joystick 1)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "millipede"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/millipede-sg6-screen.ppm" if SG6 else
    "/tmp/millipede-mono-screen.ppm" if MONO else
    "/tmp/millipede-screen.ppm")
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
             "_wave", "_games", "_player_x", "_player_y",
             "_lives", "_shots_fired", "_kills",
             "_seg_left", "_special_type", "_ddt_count",
             "_mushroom_count", "_ddt_used", "_end_reason",
             "_freeze_timer", "_freeze_kind", "_msg_id",
             "_frame_no", "_seg_x", "_seg_y", "_seg_alive",
             "_sp_x", "_sp_y", "_bullet_active", "_field",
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



def player(sim):
    return (sim.var("_player_x"), sim.var("_player_y"))


def wait_until(sim, cond, timeout=10.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def tap(sim, ch, sec=0.18):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec)


def tap_until(sim, ch, cond, timeout=3.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while t < timeout and not cond():
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] &= ~mask
    sim.run(0.2)
    return cond()


def segments(sim):
    out = []
    for i in range(12):
        if sim.m.memory[symbols["_seg_alive"] + 2 * i]:
            out.append((sim.m.memory[symbols["_seg_x"] + 2 * i],
                        sim.m.memory[symbols["_seg_y"] + 2 * i]))
    return out


def field_at(sim, x, y):
    return sim.m.memory[symbols["_field"] + y * 20 + x]


def move_tap(sim, ch):
    before = player(sim)
    tap_until(sim, ch, lambda b=before: player(sim) != b)
    return player(sim) != before


def fire_tap(sim, ch="M"):
    wait_until(sim, lambda: sim.var("_bullet_active") == 0,
               5.0)
    if sim.var("_game_state") != 2:
        return False
    if sim.var("_freeze_timer") > 0:
        wait_until(sim,
                   lambda: sim.var("_freeze_timer") == 0,
                   6.0)
    before = sim.var("_shots_fired")
    tap_until(sim, ch,
              lambda b=before: sim.var("_shots_fired") > b)
    wait_until(sim, lambda: sim.var("_bullet_active") == 0,
               5.0)
    sim.run(0.3)
    return sim.var("_shots_fired") > before


special_seen = [0]


def note_special(sim):
    if sim.var("_special_type") != 0:
        special_seen[0] = sim.var("_special_type")


def pilot_ddt(sim, steps=250):
    """alinha com um barril de DDT e atira ate explodir"""
    for _ in range(steps):
        note_special(sim)
        if sim.var("_ddt_used") >= 1:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        ddts = [(x, y) for y in range(19) for x in range(20)
                if field_at(sim, x, y) == 7]
        if not ddts:
            return sim.var("_ddt_used") >= 1
        px, py = player(sim)
        tx, ty = min(ddts, key=lambda d: abs(d[0] - px))
        if py < 17:
            move_tap(sim, "A")
        elif px != tx:
            move_tap(sim, "P" if tx > px else "O")
        else:
            fire_tap(sim)
    return sim.var("_ddt_used") >= 1


def pilot_segment(sim, steps=250):
    """alinha com o segmento mais baixo e atira nele"""
    start_left = sim.var("_seg_left")
    start_kills = sim.var("_kills")
    for _ in range(steps):
        note_special(sim)
        if sim.var("_seg_left") < start_left:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        segs = segments(sim)
        if not segs:
            return True
        px, py = player(sim)
        tx, ty = max(segs, key=lambda e: e[1])
        if py < 17:
            move_tap(sim, "A")
        elif px != tx:
            move_tap(sim, "P" if tx > px else "O")
        else:
            fire_tap(sim)
    return (sim.var("_seg_left") < start_left
            or sim.var("_kills") > start_kills)


def pilot_suicide(sim, steps=900):
    """persegue a cadeia na faixa do jogador ate morrer"""
    for _ in range(steps):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        segs = segments(sim)
        px, py = player(sim)
        # sobe para o topo da faixa e persegue em x
        if py > 14:
            if not move_tap(sim, "I"):
                sim.run(0.3)
            continue
        if segs:
            tx, ty = max(segs, key=lambda e: e[1])
            if px != tx:
                if not move_tap(sim,
                                "P" if tx > px else "O"):
                    sim.run(0.3)
                continue
        sim.run(0.4)
    return sim.var("_game_state") == 5


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 vidas, cadeia 12, 4 DDT, jardim",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_wave") == 1
      and sim.var("_seg_left") == 12
      and sim.var("_ddt_count") == 4
      and sim.var("_mushroom_count") >= 38
      and player(sim) == (10, 17)
      and sim.var("_control_joystick_mode") == 0,
      "seg=%d ddt=%d cog=%d jogador=%s"
      % (sim.var("_seg_left"), sim.var("_ddt_count"),
         sim.var("_mushroom_count"), player(sim)))
wait_until(sim, lambda: sim.var("_freeze_timer") == 0, 6.0)
sim.run(1.5)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
before = segments(sim)
ok = wait_until(sim, lambda: segments(sim) != before, 10.0)
check("cadeia se move", ok,
      "antes=%s depois=%s" % (before[:3], segments(sim)[:3]))
tap_until(sim, "P", lambda: player(sim) == (11, 17))
check("P arqueiro para a direita", player(sim) == (11, 17),
      "jogador=%s" % (player(sim),))
tap_until(sim, "O", lambda: player(sim) == (10, 17))
check("O arqueiro para a esquerda", player(sim) == (10, 17))
tap_until(sim, "I", lambda: player(sim) == (10, 16))
check("I arqueiro para cima", player(sim) == (10, 16),
      "jogador=%s" % (player(sim),))
tap_until(sim, "A", lambda: player(sim) == (10, 17))
check("A arqueiro para baixo", player(sim) == (10, 17))
ok = fire_tap(sim)
check("tiro dispara", ok and sim.var("_shots_fired") >= 1,
      "tiros=%d pts=%d" % (sim.var("_shots_fired"),
                           sim.var("_score")))
ok = pilot_ddt(sim)
check("piloto explode DDT (+800, nuvem)",
      ok and sim.var("_ddt_used") >= 1
      and sim.var("_score") >= 800,
      "ddt=%d pts=%d seg=%d vidas=%d"
      % (sim.var("_ddt_used"), sim.var("_score"),
         sim.var("_seg_left"), sim.var("_lives")))
seg_before = sim.var("_seg_left")
ok = pilot_segment(sim)
check("piloto destroi segmento (vira cogumelo)",
      ok and sim.var("_seg_left") < seg_before
      and sim.var("_kills") >= 1,
      "seg %d->%d abates=%d pts=%d cog=%d"
      % (seg_before, sim.var("_seg_left"),
         sim.var("_kills"), sim.var("_score"),
         sim.var("_mushroom_count")))
ok = wait_until(sim,
                lambda: (note_special(sim),
                         special_seen[0] != 0)[1], 30.0)
check("inseto especial aparece (aranha primeiro)",
      ok and special_seen[0] == 1,
      "tipo=%d" % special_seen[0])
check("sobreviveu ao roteiro", sim.var("_lives") >= 1
      and sim.var("_game_state") == 2,
      "vidas=%d pts=%d" % (sim.var("_lives"),
                           sim.var("_score")))

hard = Sim()
hard.run(3.0)
hard.press("M", 0.7); hard.run(0.5)
check("maquina fresca comeca com 3 vidas",
      hard.var("_game_state") == 2
      and hard.var("_lives") == 3)
ok = pilot_suicide(hard)
check("cadeia/aranha mata: fim de jogo sem vidas",
      ok and hard.var("_lives") <= 0
      and hard.var("_end_reason") == 1,
      "estado=%d vidas=%d onda=%d"
      % (hard.var("_game_state"), hard.var("_lives"),
         hard.var("_wave")))
hard.run(2.0)
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and joy.var("_seg_left") == 12
      and player(joy) == (10, 17))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0, 6.0)
tap_until(joy, "1", lambda: player(joy) == (11, 17))
check("joystick 1 arqueiro para a direita",
      player(joy) == (11, 17), "jogador=%s" % (player(joy),))
tap_until(joy, "Y", lambda: player(joy) == (10, 17))
check("joystick Y arqueiro para a esquerda",
      player(joy) == (10, 17))
tap_until(joy, "I", lambda: player(joy) == (10, 16))
check("joystick cima arqueiro para cima",
      player(joy) == (10, 16), "jogador=%s" % (player(joy),))
tap_until(joy, "Q", lambda: player(joy) == (10, 17))
check("Q e o baixo do joystick 1",
      player(joy) == (10, 17), "jogador=%s" % (player(joy),))
fire_tap(joy, "9")
check("fogo do joystick dispara",
      joy.var("_shots_fired") >= 1,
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
