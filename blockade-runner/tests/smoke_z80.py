#!/usr/bin/env python3
"""Smoke BLOCKADE RUNNER (substituto de Everwild, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: velocidade/treino no titulo, ajuda, movimento e tiro no teclado, bot que le minas da memoria e destroi 2, colisao mantendo pontos, R, joystick (Y/1, Q=baixo, I=cima, fogo atira) destroi mina, colisoes levam ao fim."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "blockade-runner"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/blockade-runner-sg6-screen.ppm" if SG6 else
    "/tmp/blockade-runner-mono-screen.ppm" if MONO else
    "/tmp/blockade-runner-screen.ppm")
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
             "_player_x", "_player_y", "_deaths",
             "_end_reason", "_players_mode",
             "_control_joystick_mode",
             "_ship_x", "_ship_y", "_speed_no",
             "_distance_no", "_sector_len",
             "_ships_no", "_shots_no", "_hits_no",
             "_destroyed_no", "_passed_no",
             "_retries_no", "_cooldown_no",
             "_obs_x", "_obs_y", "_obs_z",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.3)
    sim.run(0.35)


def wait_state(sim, want, max_sec=90):
    t = 0.0
    while sim.var("_game_state") != want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var("_game_state") == want


def tap_until(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        tap(sim, ch)
        sim.run(0.8)
    return sim.var("_game_state") == want


def hop_tap(sim, ch):
    hold(sim, ch, 0.4)
    sim.run(0.5)


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value




def set_keys(sim, chars):
    sim.pressed = {line: 0 for line in range(8)}
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def hold_until(sim, ch, fn, attempts=8):
    for _ in range(attempts):
        if fn():
            return True
        hold(sim, ch, 0.6)
        sim.run(0.4)
    return fn()



def settle_frame(sim):
    f0 = sim.var("_frame_no")
    for _ in range(40000):
        sim.m.ticks_to_stop = 1500
        sim.m.run()
        sim.m.on_handle_active_int()
        if sim.var("_frame_no") != f0:
            return



def wait_frames(sim, n=1):
    for _ in range(n):
        f0 = sim.var("_frame_no")
        for _ in range(200):
            sim.run(0.01)
            if sim.var("_frame_no") != f0:
                break


def hold_frames(sim, ch, n):
    set_keys(sim, [ch])
    wait_frames(sim, n)
    set_keys(sim, [])
    wait_frames(sim, 1)


def hold_until_state(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        hold_frames(sim, ch, 8)
    return sim.var("_game_state") == want


def bot(sim, fire_ch, until_destroyed, max_iter=900):
    """Mira na mina mais perto (le da
    memoria) e atira quando alinhado e
    no alcance; sincronizado ao quadro."""
    left = "O" if fire_ch == "M" else "Y"
    right = "P" if fire_ch == "M" else "1"
    firing = False
    for _ in range(max_iter):
        if sim.var("_destroyed_no") >= until_destroyed:
            set_keys(sim, [])
            return True
        if sim.var("_game_state") != 2:
            set_keys(sim, [])
            return False
        obs = sorted((arr(sim, "_obs_z", i),
                      arr(sim, "_obs_x", i),
                      arr(sim, "_obs_y", i))
                     for i in range(5))
        z, ox, oy = obs[0]
        dx = ox - sim.var("_ship_x")
        dy = oy - sim.var("_ship_y")
        keys = []
        if dx < -3:
            keys.append(left)
        elif dx > 3:
            keys.append(right)
        if dy < -3:
            keys.append("I")
        elif dy > 3:
            keys.append("Q")
        if (abs(dx) <= 12 and abs(dy) <= 10
                and 5 <= z <= 85
                and sim.var("_cooldown_no") == 0
                and not firing):
            keys = [fire_ch]
            firing = True
        else:
            firing = False
        set_keys(sim, keys)
        wait_frames(sim, 1)
    set_keys(sim, [])
    return sim.var("_destroyed_no") >= until_destroyed


def wait_deaths(sim, want, max_sec=60):
    t = 0.0
    while sim.var("_deaths") < want and t < max_sec:
        sim.run(0.5)
        t += 0.5
    return sim.var("_deaths") >= want


def main():
    sim = Sim()
    sim.run(1.2)
    check("boot no titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "modo=%s esperado=%s" % (sim.video_mode,
                                   EXPECT_PORT))
    check("BSS < $4000",
          symbols["__BSS_END_head"] < 0x4000,
          "BSS_END=$%04X" % symbols["__BSS_END_head"])
    cols = sim.colors()
    if MONO:
        check("mono preto sobre branco",
              cols[1] > cols[0] and cols[0] > 500,
              "preto=%d branco=%d" % (cols[0], cols[1]))
    elif SG6:
        check("SG6 com blocos coloridos",
              sum(1 for c in cols[:4] if c > 20) >= 2,
              "cores=%s" % cols)
    else:
        check("CG6 colorido",
              sum(1 for c in cols if c > 500) >= 3,
              "cores=%s" % cols)
    tap(sim, "A")
    check("A gira velocidade inicial",
          sim.var("_skill_mode") == 2,
          "vel=%d" % sim.var("_skill_mode"))
    tap(sim, "A")
    tap(sim, "A")
    check("A volta a velocidade 1",
          sim.var("_skill_mode") == 1)
    tap(sim, "2")
    check("2 liga treino", sim.var("_players_mode") == 2)
    tap_until(sim, "M", 2)
    check("treino: casco 9 e setor 250",
          sim.var("_lives") == 9
          and sim.var("_sector_len") == 250,
          "casco=%d setor=%d" % (sim.var("_lives"),
                                 sim.var("_sector_len")))
    check("T volta ao titulo", hold_until_state(sim, "T", 0))
    tap(sim, "2")
    check("2 volta normal", sim.var("_players_mode") == 1)
    check("H mostra ajuda", tap_until(sim, "H", 1))
    check("M volta ao titulo", tap_until(sim, "M", 0))
    wait_frames(sim, 3)
    save_images(sim, PPM + ".title", PREVIEW_TITLE)
    tap_until(sim, "M", 2)
    check("M comeca teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("normal: casco 3, setor 400, vel 1",
          sim.var("_lives") == 3
          and sim.var("_sector_len") == 400
          and sim.var("_speed_no") == 1,
          "casco=%d setor=%d vel=%d"
          % (sim.var("_lives"), sim.var("_sector_len"),
             sim.var("_speed_no")))
    x0 = sim.var("_ship_x")
    hold_frames(sim, "P", 4)
    check("P move a nave a direita",
          sim.var("_ship_x") > x0,
          "x %d->%d" % (x0, sim.var("_ship_x")))
    x0 = sim.var("_ship_x")
    hold_frames(sim, "O", 4)
    check("O move a nave a esquerda",
          sim.var("_ship_x") < x0,
          "x %d->%d" % (x0, sim.var("_ship_x")))
    y0 = sim.var("_ship_y")
    hold_frames(sim, "I", 4)
    check("I sobe a nave",
          sim.var("_ship_y") < y0,
          "y %d->%d" % (y0, sim.var("_ship_y")))
    y0 = sim.var("_ship_y")
    hold_frames(sim, "Q", 4)
    check("Q desce a nave",
          sim.var("_ship_y") > y0,
          "y %d->%d" % (y0, sim.var("_ship_y")))
    check("bot teclado destroi 1a mina",
          bot(sim, "M", 1) and sim.var("_lives") == 3
          and sim.var("_score") >= 50,
          "pts=%d minas=%d casco=%d"
          % (sim.var("_score"), sim.var("_destroyed_no"),
             sim.var("_lives")))
    wait_frames(sim, 4)
    save_images(sim, PPM, PREVIEW)
    check("bot teclado destroi 2a mina",
          bot(sim, "M", 2) and sim.var("_lives") == 3
          and sim.var("_hits_no") >= 2,
          "pts=%d minas=%d tiros=%d"
          % (sim.var("_score"), sim.var("_destroyed_no"),
             sim.var("_shots_no")))
    d0 = sim.var("_deaths")
    s0 = sim.var("_score")
    check("ficar parado bate e mantem pontos",
          wait_deaths(sim, d0 + 1)
          and sim.var("_lives") == 2
          and sim.var("_score") >= s0
          and sim.var("_game_state") == 2,
          "mortes=%d casco=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_score")))
    lives0 = sim.var("_lives")
    for _ in range(5):
        if sim.var("_lives") != lives0:
            break
        hold_frames(sim, "R", 6)
    check("R recomeca setor custando casco",
          sim.var("_lives") == lives0 - 1
          and sim.var("_retries_no") >= 1
          and sim.var("_game_state") == 2,
          "casco %d->%d" % (lives0, sim.var("_lives")))
    check("T volta ao titulo", hold_until_state(sim, "T", 0))
    tap_until(sim, "9", 2)
    check("fogo comeca joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    x0 = sim.var("_ship_x")
    hold_frames(sim, "1", 4)
    ok = sim.var("_ship_x") > x0
    x0 = sim.var("_ship_x")
    hold_frames(sim, "Y", 4)
    ok = ok and sim.var("_ship_x") < x0
    check("joystick direita/esquerda move", ok,
          "x=%d" % sim.var("_ship_x"))
    y0 = sim.var("_ship_y")
    hold_frames(sim, "Q", 4)
    ok = sim.var("_ship_y") > y0
    y0 = sim.var("_ship_y")
    hold_frames(sim, "I", 4)
    ok = ok and sim.var("_ship_y") < y0
    check("joystick Q=baixo e cima move", ok,
          "y=%d" % sim.var("_ship_y"))
    check("bot joystick destroi mina (fogo)",
          bot(sim, "9", 1) and sim.var("_lives") == 3,
          "pts=%d minas=%d casco=%d"
          % (sim.var("_score"), sim.var("_destroyed_no"),
             sim.var("_lives")))
    t = 0.0
    while sim.var("_game_state") != 5 and t < 120:
        sim.run(0.5)
        t += 0.5
    check("colisoes levam ao fim de jogo",
          sim.var("_game_state") == 5
          and sim.var("_lives") == 0
          and sim.var("_deaths") >= 3,
          "estado=%d casco=%d mortes=%d"
          % (sim.var("_game_state"), sim.var("_lives"),
             sim.var("_deaths")))
    check("recorde guardado",
          sim.var("_hi_score") >= 100,
          "rec=%d" % sim.var("_hi_score"))
    check("AY reg7 sempre reescrito (sem violacao)",
          sim.direction_violations == 0,
          "violacoes=%d" % sim.direction_violations)
    print("SMOKE %s: %d/%d verificacoes"
          % (BIN, sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
