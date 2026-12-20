#!/usr/bin/env python3
"""Smoke TIMEBLASTERS (TS1000/ZX81, Calliope 1983; troca de Connect Four ja convertido). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes de nivel/naves, ajuda, Q inerte, tiro errado acelera, abate mirando pelo alvo lido, centro da estacao desacelera, pausa, fim de jogo por colisoes e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "timeblasters"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/timeblasters-sg6-screen.ppm" if SG6 else
    "/tmp/timeblasters-mono-screen.ppm" if MONO else
    "/tmp/timeblasters-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_lives","_kills_no","_shots_no","_hits_no","_missed_no","_passed_no","_station_no","_speed_no","_base_speed","_player_y","_target_x","_target_y","_enemy_no","_bullet_no","_deaths","_diff_opt","_vidas_opt","_control_joystick_mode","_enemy_state","_enemy_type","_enemy_x","_enemy_y","__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)




def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)


def arr(sim, name, i):
    base = symbols[name] + i * 2
    v = sim.m.memory[base] | (sim.m.memory[base + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def enemies(sim):
    out = []
    for i in range(6):
        if arr(sim, "_enemy_state", i):
            out.append((arr(sim, "_enemy_x", i),
                        arr(sim, "_enemy_y", i),
                        arr(sim, "_enemy_type", i)))
    out.sort()
    return out


def steer(sim, bullet_y, keys, tries=60):
    for _ in range(tries):
        cur = sim.var("_player_y") + 2
        if cur == bullet_y:
            return True
        hold(sim, keys["up"] if cur > bullet_y
             else keys["down"], 0.09)
        sim.run(0.03)
    return sim.var("_player_y") + 2 == bullet_y


def hunt(sim, keys, want_type, goal, limit=140):
    """Mira lendo o estado (sem pokes) e atira
    ate goal(sim) ou estourar o limite."""
    for _ in range(limit):
        if goal(sim):
            return True
        sim.sp_before = sim.var("_speed_no")
        if sim.var("_game_state") != 2:
            return goal(sim)
        es = enemies(sim)
        if not es:
            sim.run(0.7)
            continue
        x, y, t = es[0]
        center = y + (3 if t else 2)
        if x < 16 or (want_type == 0 and t != 0):
            # desvia e espera passar
            away = 2 if center > 20 else 34
            steer(sim, away, keys, 25)
            sim.run(0.5)
            continue
        if sim.var("_bullet_no") > 0:
            sim.run(0.3)
            continue
        steer(sim, center, keys)
        hold(sim, keys["fire"], 0.16)
        for _ in range(14):
            sim.sp_before = sim.var("_speed_no")
            sim.run(0.05)
            if goal(sim):
                return True
    return goal(sim)


def crash_hunt(sim, keys, limit=160):
    d0 = sim.var("_deaths")
    for _ in range(limit):
        if sim.var("_deaths") > d0:
            return True
        if sim.var("_game_state") != 2:
            return sim.var("_deaths") > d0
        es = enemies(sim)
        if not es:
            sim.run(0.7)
            continue
        x, y, t = es[0]
        steer(sim, y + (3 if t else 2), keys, 25)
        sim.run(0.45)
    return sim.var("_deaths") > d0


KB = {"right": "P", "left": "O", "up": "A",
      "down": "Z", "fire": "M"}
JOY = {"right": "1", "left": "Y", "up": "I",
       "down": "Q", "fire": "9"}

sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/timeblasters-title.ppm",
            PREVIEW_TITLE)

for lv in range(1, 6):
    tap_fast(sim, "A")
    check("A nivel %d" % (lv + 1),
          sim.var("_diff_opt") == lv)
tap_fast(sim, "A")
check("A volta ao nivel 1", sim.var("_diff_opt") == 0)
tap_fast(sim, "B")
check("B naves 3", sim.var("_vidas_opt") == 1)
tap_fast(sim, "B")
check("B naves 7", sim.var("_vidas_opt") == 2)
tap_fast(sim, "B")
check("B naves 5 (fiel)", sim.var("_vidas_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(0.6)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("padrao fiel 5 naves nivel 1",
      sim.var("_lives") == 5
      and sim.var("_base_speed") == 80
      and sim.var("_kills_no") == 0)
y0 = sim.var("_player_y")
sh0 = sim.var("_shots_no")
tap_fast(sim, "Q")
check("Q inerte no teclado",
      sim.var("_player_y") == y0
      and sim.var("_shots_no") == sh0)
hold(sim, "A", 0.5)
check("A sobe", sim.var("_player_y") < y0,
      "y=%d y0=%d vidas=%d mortes=%d"
      % (sim.var("_player_y"), y0,
         sim.var("_lives"), sim.var("_deaths")))
ya = sim.var("_player_y")
hold(sim, "Z", 0.5)
check("Z desce de volta",
      sim.var("_player_y") > ya,
      str(sim.var("_player_y")))

for _ in range(12):
    if len(enemies(sim)) >= 2:
        break
    sim.run(0.5)
steer(sim, 19, KB, 40)
sim.run(0.3)
save_images(sim, PPM, PREVIEW)

# tiro errado acelera o tempo (antes do
# primeiro inimigo chegar a linha de tiro)
sp0 = sim.var("_speed_no")
mi0 = sim.var("_missed_no")
for _ in range(6):
    if sim.var("_missed_no") > mi0:
        break
    es = enemies(sim)
    away = 3
    for x, y, t in es:
        if abs(y - 1) < 8:
            away = 36
    steer(sim, away, KB, 40)
    hold(sim, "M", 0.16)
    sim.run(2.0)
check("tiro errado acelera",
      sim.var("_shots_no") >= 1
      and sim.var("_missed_no") > mi0
      and sim.var("_speed_no") > sp0,
      "tempo %d->%d" % (sp0, sim.var("_speed_no")))
counts = sim.colors()
check("campo com desenho",
      (counts[3] > 50 if SG6 else
       counts[0] > 200 if MONO else counts[3] > 50),
      str(counts))

ok = hunt(sim, KB, 0,
          lambda s: s.var("_kills_no") >= 1)
check("abate nave inimiga", ok
      and sim.var("_score") >= 10,
      "abates=%d pts=%d" % (sim.var("_kills_no"),
                            sim.var("_score")))
sim.sp_before = sim.var("_speed_no")
st0 = sim.var("_station_no")
ok = hunt(sim, KB, 1,
          lambda s: s.var("_station_no") > st0)
sim.run(0.03)
check("centro da estacao desacelera", ok
      and sim.var("_speed_no") <= sim.sp_before - 15,
      "tempo %d->%d estacoes=%d passaram=%d erros=%d abates=%d"
      % (sim.sp_before, sim.var("_speed_no"),
         sim.var("_station_no"), sim.var("_passed_no"),
         sim.var("_missed_no"), sim.var("_kills_no")))
check("placar acompanha abates",
      sim.var("_score") >= 10 * sim.var("_kills_no")
      and sim.var("_hi_score") >= sim.var("_score"),
      "pts=%d abates=%d recorde=%d"
      % (sim.var("_score"), sim.var("_kills_no"),
         sim.var("_hi_score")))

for _ in range(3):
    if sim.var("_game_state") == 3:
        break
    tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3,
      "estado=%d vidas=%d" % (sim.var("_game_state"),
                              sim.var("_lives")))
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)
tap_fast(sim, "T"); sim.run(0.8)
tap_slow(sim, "T"); sim.run(0.5)
check("pausa T sai p/ titulo",
      sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# fim de jogo: 3 naves, colide ate acabar
tap_fast(sim, "B")
tap(sim, "M"); sim.run(0.6)
check("opcao 3 naves vale",
      sim.var("_lives") == 3
      and sim.var("_game_state") == 2)
ok = True
for _ in range(3):
    if not crash_hunt(sim, KB):
        ok = False
        break
    sim.run(1.0)
check("colisoes acabam o jogo", ok
      and sim.var("_game_state") == 5
      and sim.var("_lives") == 0
      and sim.var("_deaths") == 3,
      "mortes=%d estado=%d" % (sim.var("_deaths"),
                               sim.var("_game_state")))
tap(sim, "M"); sim.run(0.5)
check("fim volta ao titulo",
      sim.var("_game_state") == 0)

sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(0.6)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
y0 = sim2.var("_player_y")
hold(sim2, "I", 0.5)
check("joy cima sobe", sim2.var("_player_y") < y0)
ya = sim2.var("_player_y")
hold(sim2, "Q", 0.5)
check("joy baixo (Q) desce",
      sim2.var("_player_y") > ya)
hold(sim2, "9", 0.16); sim2.run(0.8)
check("fogo atira", sim2.var("_shots_no") >= 1)
ok = hunt(sim2, JOY, 0,
          lambda s: s.var("_kills_no") >= 1)
check("joystick abate inimigo", ok,
      "abates=%d" % sim2.var("_kills_no"))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
