#!/usr/bin/env python3
"""Smoke QUACK! (substituto de Judas, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: velocidade/treino no titulo, ajuda, asa/movimento/mergulho no teclado, bot que le canos da memoria e passa 2 canos, morte mantendo pontos, R, joystick (Y/1, Q=baixo mergulha, fogo e cima batem asa) passa cano, quedas levam ao fim."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "quack"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/quack-sg6-screen.ppm" if SG6 else
    "/tmp/quack-mono-screen.ppm" if MONO else
    "/tmp/quack-screen.ppm")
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
             "_duck_x", "_duck_y", "_vy_no",
             "_speed_no", "_gap_h", "_flaps_no",
             "_passed_no", "_retries_no",
             "_medal_no", "_pipe_x", "_gap_y",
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



def target_y(sim):
    """Topo alvo do pato: centro do vao do
    proximo cano; perto de passar, ja mira
    o vao seguinte dentro da faixa segura."""
    duck_x = sim.var("_duck_x")
    gap_h = sim.var("_gap_h")
    pipes = sorted((arr(sim, "_pipe_x", i),
                    arr(sim, "_gap_y", i))
                   for i in range(3)
                   if arr(sim, "_pipe_x", i) + 14 > duck_x)
    if not pipes:
        return 88
    px, gy = pipes[0]
    target = gy + gap_h // 2 - 4
    if px + 14 - duck_x < 36 and len(pipes) > 1:
        nxt = pipes[1][1] + gap_h // 2 - 4
        lo = gy + 8
        hi = gy + gap_h - 20
        target = max(lo, min(hi, nxt))
    return target


def wait_frames(sim, n=1):
    for _ in range(n):
        f0 = sim.var("_frame_no")
        for _ in range(200):
            sim.run(0.01)
            if sim.var("_frame_no") != f0:
                break


def flap(sim, ch):
    set_keys(sim, [ch])
    wait_frames(sim, 2)
    set_keys(sim, [])
    wait_frames(sim, 1)


def bot(sim, ch, until_score, max_iter=900):
    """Bate a asa quando o pato cai abaixo
    do centro do vao; le tudo da memoria.
    Sincronizado com o quadro do jogo para
    nenhuma batida se perder entre leituras.
    Recua e mergulha se o vao esta longe."""
    held = False
    left = "O" if ch == "M" else "Y"
    for _ in range(max_iter):
        if sim.var("_score") >= until_score:
            set_keys(sim, [])
            return True
        if sim.var("_game_state") != 2:
            set_keys(sim, [])
            return False
        tgt = target_y(sim)
        need = ((sim.var("_duck_y") > tgt + 6
                 and sim.var("_vy_no") >= -5)
                or sim.var("_duck_y") > tgt + 12)
        if need and not held:
            held = True
        elif held:
            held = False
        keys = []
        if held:
            keys.append(ch)
        duck_x = sim.var("_duck_x")
        near = min(arr(sim, "_pipe_x", i)
                   for i in range(3)
                   if arr(sim, "_pipe_x", i) + 14 > duck_x)
        if near < 72 and abs(sim.var("_duck_y") - tgt) > 14:
            keys.append(left)
        if near < 72 and sim.var("_duck_y") < tgt - 14:
            keys.append("Q")
        set_keys(sim, keys)
        wait_frames(sim, 1)
    set_keys(sim, [])
    return sim.var("_score") >= until_score


def hold_until_state(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        hold_frames(sim, ch, 8)
    return sim.var("_game_state") == want


def hold_frames(sim, ch, n):
    set_keys(sim, [ch])
    wait_frames(sim, n)
    set_keys(sim, [])
    wait_frames(sim, 1)


def hover(sim, ch, iters=12):
    for _ in range(iters):
        if (sim.var("_duck_y") > target_y(sim) + 6
                and sim.var("_vy_no") >= -5):
            flap(sim, ch)
        else:
            sim.run(0.05)


def wait_deaths(sim, want, max_sec=40):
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
    flap(sim, "M")
    check("treino: 9 vidas e vao 60",
          sim.var("_lives") == 9
          and sim.var("_gap_h") == 60,
          "vidas=%d vao=%d" % (sim.var("_lives"),
                                sim.var("_gap_h")))
    check("T volta ao titulo", hold_until_state(sim, "T", 0))
    tap(sim, "2")
    check("2 volta normal", sim.var("_players_mode") == 1)
    check("H mostra ajuda", tap_until(sim, "H", 1))
    check("M volta ao titulo", tap_until(sim, "M", 0))
    wait_frames(sim, 3)
    save_images(sim, PPM + ".title", PREVIEW_TITLE)
    tap_until(sim, "M", 2)
    flap(sim, "M")
    check("M comeca teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    check("normal: 3 vidas, vao 50, vel 1",
          sim.var("_lives") == 3
          and sim.var("_gap_h") == 50
          and sim.var("_speed_no") == 1,
          "vidas=%d vao=%d vel=%d"
          % (sim.var("_lives"), sim.var("_gap_h"),
             sim.var("_speed_no")))
    x0 = sim.var("_duck_x")
    hold_frames(sim, "P", 4)
    check("P move o pato a direita",
          sim.var("_duck_x") > x0,
          "x %d->%d" % (x0, sim.var("_duck_x")))
    x0 = sim.var("_duck_x")
    hold_frames(sim, "O", 4)
    check("O move o pato a esquerda",
          sim.var("_duck_x") < x0,
          "x %d->%d" % (x0, sim.var("_duck_x")))
    hover(sim, "M")
    sim.run(0.25)
    f0 = sim.var("_flaps_no")
    flap(sim, "M")
    check("M bate a asa e sobe",
          sim.var("_flaps_no") == f0 + 1
          and sim.var("_vy_no") < 0,
          "asas=%d vy=%d" % (sim.var("_flaps_no"),
                             sim.var("_vy_no")))
    vy0 = sim.var("_vy_no")
    hold_frames(sim, "Q", 6)
    check("Q mergulha",
          sim.var("_vy_no") >= vy0 + 8,
          "vy=%d y=%d" % (sim.var("_vy_no"),
                          sim.var("_duck_y")))
    hover(sim, "M", 14)
    check("bot teclado passa o 1o cano",
          bot(sim, "M", 1) and sim.var("_lives") == 3,
          "pts=%d vidas=%d" % (sim.var("_score"),
                               sim.var("_lives")))
    wait_frames(sim, 3)
    save_images(sim, PPM, PREVIEW)
    check("bot teclado passa o 2o cano",
          bot(sim, "M", 2) and sim.var("_passed_no") >= 2
          and sim.var("_lives") == 3,
          "pts=%d canos=%d vidas=%d"
          % (sim.var("_score"), sim.var("_passed_no"),
             sim.var("_lives")))
    d0 = sim.var("_deaths")
    check("parar de bater custa vida e mantem pontos",
          wait_deaths(sim, d0 + 1)
          and sim.var("_lives") == 2
          and sim.var("_score") >= 2
          and sim.var("_game_state") == 2,
          "mortes=%d vidas=%d pts=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_score")))
    lives0 = sim.var("_lives")
    for _ in range(5):
        if sim.var("_lives") != lives0:
            break
        hold_frames(sim, "R", 6)
    check("R recomeca custando vida",
          sim.var("_lives") == lives0 - 1
          and sim.var("_retries_no") >= 1
          and sim.var("_game_state") == 2,
          "vidas %d->%d" % (lives0, sim.var("_lives")))
    check("T volta ao titulo", hold_until_state(sim, "T", 0))
    tap_until(sim, "9", 2)
    flap(sim, "9")
    check("fogo comeca joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    x0 = sim.var("_duck_x")
    hold_frames(sim, "1", 4)
    ok = sim.var("_duck_x") > x0
    x0 = sim.var("_duck_x")
    hold_frames(sim, "Y", 4)
    ok = ok and sim.var("_duck_x") < x0
    check("joystick direita/esquerda move", ok,
          "x=%d" % sim.var("_duck_x"))
    flap(sim, "9")
    vy0 = sim.var("_vy_no")
    hold_frames(sim, "Q", 6)
    check("joystick Q=baixo mergulha",
          sim.var("_vy_no") >= vy0 + 8,
          "vy=%d" % sim.var("_vy_no"))
    hover(sim, "9", 8)
    wait_frames(sim, 2)
    f0 = sim.var("_flaps_no")
    flap(sim, "9")
    check("fogo bate a asa",
          sim.var("_flaps_no") == f0 + 1
          and sim.var("_vy_no") < 0,
          "asas=%d vy=%d" % (sim.var("_flaps_no"),
                             sim.var("_vy_no")))
    wait_frames(sim, 2)
    f0 = sim.var("_flaps_no")
    flap(sim, "I")
    check("joystick cima bate a asa",
          sim.var("_flaps_no") == f0 + 1,
          "asas=%d" % sim.var("_flaps_no"))
    check("bot joystick passa cano",
          bot(sim, "9", 1) and sim.var("_lives") == 3,
          "pts=%d vidas=%d" % (sim.var("_score"),
                               sim.var("_lives")))
    t = 0.0
    while sim.var("_game_state") != 5 and t < 90:
        sim.run(0.5)
        t += 0.5
    check("quedas levam ao fim de jogo",
          sim.var("_game_state") == 5
          and sim.var("_lives") == 0
          and sim.var("_deaths") >= 3,
          "estado=%d vidas=%d mortes=%d"
          % (sim.var("_game_state"), sim.var("_lives"),
             sim.var("_deaths")))
    check("recorde guardado",
          sim.var("_hi_score") >= 2,
          "rec=%d" % sim.var("_hi_score"))
    check("AY reg7 sempre reescrito (sem violacao)",
          sim.direction_violations == 0,
          "violacoes=%d" % sim.direction_violations)
    print("SMOKE %s: %d/%d verificacoes"
          % (BIN, sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
