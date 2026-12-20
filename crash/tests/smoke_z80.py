#!/usr/bin/env python3
"""Smoke CRASH (substituto de Clive Barker's Hellraiser: Revival, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: velocidade/treino no titulo, ajuda, direcao nos 4 sentidos no teclado, bot que le a arena da memoria, sobrevive e encurrala a minhoca preta vencendo a rodada, bater perde rodada, R desiste, joystick (Y/1, Q=baixo, I=cima) dirige, desistencias levam ao fim."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "crash"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/crash-sg6-screen.ppm" if SG6 else
    "/tmp/crash-mono-screen.ppm" if MONO else
    "/tmp/crash-screen.ppm")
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
             "_enemy_x", "_enemy_y",
             "_player_dir", "_enemy_dir",
             "_steps_no", "_wins_no",
             "_losses_no", "_draws_no",
             "_target_no", "_retries_no",
             "_speed_no", "_arena_grid",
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



DIRS = [(1, 0), (0, 1), (-1, 0), (0, -1)]
KEYS_KB = ["P", "Q", "O", "I"]      # dir 0..3
KEYS_JOY = ["1", "Q", "Y", "I"]     # Q=baixo joy


def grid(sim):
    base = symbols["_arena_grid"]
    return [sim.m.memory[base + i] for i in range(32 * 18)]


def flood(g, sx, sy, ex=-1, ey=-1, cap=400):
    seen = {(sx, sy)}
    stack = [(sx, sy)]
    count = 0
    enemy_near = False
    while stack and count < cap:
        cx, cy = stack.pop()
        count += 1
        if abs(cx - ex) + abs(cy - ey) == 1:
            enemy_near = True
        for dx, dy in DIRS:
            nx, ny = cx + dx, cy + dy
            if (0 <= nx < 32 and 0 <= ny < 18
                    and (nx, ny) not in seen
                    and g[ny * 32 + nx] == 0):
                seen.add((nx, ny))
                stack.append((nx, ny))
    return count, enemy_near


def bot_dir(sim):
    """Rumo seguro com mais espaco
    livre (le a arena da memoria),
    evitando a frente da preta."""
    g = grid(sim)
    px, py = sim.var("_player_x"), sim.var("_player_y")
    pd = sim.var("_player_dir")
    ex, ey = sim.var("_enemy_x"), sim.var("_enemy_y")
    best, best_sc = pd, -10 ** 9
    for d in range(4):
        if d == (pd + 2) % 4:
            continue
        nx, ny = px + DIRS[d][0], py + DIRS[d][1]
        if not (0 <= nx < 32 and 0 <= ny < 18):
            continue
        if g[ny * 32 + nx] != 0:
            continue
        space, contested = flood(g, nx, ny, ex, ey)
        sc = space * 4
        if not contested:
            sc += space * 2   # zona so do jogador
        if abs(nx - ex) + abs(ny - ey) <= 1:
            sc -= 60
        if d == pd:
            sc += 3
        if sc > best_sc:
            best, best_sc = d, sc
    return best


def bot_steps(sim, want_steps, max_frames=4000):
    for _ in range(max_frames):
        if sim.var("_game_state") != 2:
            break
        if sim.var("_steps_no") >= want_steps:
            break
        set_keys(sim, [KEYS_KB[bot_dir(sim)]])
        wait_frames(sim, 1)
    set_keys(sim, [])
    if (sim.var("_game_state") != 2
            and sim.var("_losses_no") > 0):
        g = grid(sim)
        print("bot morreu em", sim.var("_player_x"),
              sim.var("_player_y"), "dir",
              sim.var("_player_dir"), "preta",
              sim.var("_enemy_x"), sim.var("_enemy_y"))
        for cy in range(18):
            print("".join(".XP#"[g[cy * 32 + cx]]
                          for cx in range(32)))
    return sim.var("_steps_no") >= want_steps


def bot_round(sim, max_frames=9000):
    """Dirige ate a rodada acabar."""
    total0 = (sim.var("_wins_no") + sim.var("_losses_no")
              + sim.var("_draws_no"))
    for _ in range(max_frames):
        if sim.var("_game_state") != 2:
            break
        total = (sim.var("_wins_no")
                 + sim.var("_losses_no")
                 + sim.var("_draws_no"))
        if total > total0:
            break
        set_keys(sim, [KEYS_KB[bot_dir(sim)]])
        wait_frames(sim, 1)
    set_keys(sim, [])
    total = (sim.var("_wins_no") + sim.var("_losses_no")
             + sim.var("_draws_no"))
    return total > total0


def steer(sim, key, want_dir, max_frames=60):
    set_keys(sim, [key])
    ok = False
    for _ in range(max_frames):
        wait_frames(sim, 1)
        if sim.var("_player_dir") == want_dir:
            ok = True
            break
        if sim.var("_game_state") != 2:
            break
    set_keys(sim, [])
    return ok


def wait_steps(sim, n, max_frames=300):
    s0 = sim.var("_steps_no")
    for _ in range(max_frames):
        if sim.var("_steps_no") >= s0 + n:
            return True
        if sim.var("_game_state") != 2:
            return False
        wait_frames(sim, 1)
    return sim.var("_steps_no") >= s0 + n


def concede(sim):
    losses0 = sim.var("_losses_no")
    for _ in range(8):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_game_state") == 3:
            wait_state(sim, 2, 30)
            continue
        if sim.var("_losses_no") > losses0:
            return True
        hold_frames(sim, "R", 8)
    return (sim.var("_losses_no") > losses0
            or sim.var("_game_state") == 5)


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
    for _ in range(6):
        if sim.var("_skill_mode") == 3:
            break
        hold_frames(sim, "A", 6)
    check("A gira velocidade 2->3",
          sim.var("_skill_mode") == 3,
          "vel=%d" % sim.var("_skill_mode"))
    for _ in range(12):
        if sim.var("_skill_mode") == 2:
            break
        hold_frames(sim, "A", 6)
    check("A volta a velocidade 2",
          sim.var("_skill_mode") == 2)
    tap(sim, "2")
    check("2 liga treino", sim.var("_players_mode") == 2)
    tap_until(sim, "M", 2)
    check("treino: meta 3",
          sim.var("_target_no") == 3,
          "meta=%d" % sim.var("_target_no"))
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
    check("normal: meta 5, vel 2",
          sim.var("_target_no") == 5
          and sim.var("_speed_no") == 2,
          "meta=%d vel=%d" % (sim.var("_target_no"),
                              sim.var("_speed_no")))
    x0 = sim.var("_player_x")
    check("minhoca anda sozinha p/ direita",
          wait_steps(sim, 4)
          and sim.var("_player_x") > x0
          and sim.var("_player_dir") == 0,
          "x %d->%d passos=%d"
          % (x0, sim.var("_player_x"),
             sim.var("_steps_no")))
    y0 = sim.var("_player_y")
    ok = steer(sim, "I", 3) and wait_steps(sim, 4)
    check("I dirige p/ cima",
          ok and sim.var("_player_y") < y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x0 = sim.var("_player_x")
    ok = steer(sim, "O", 2) and wait_steps(sim, 4)
    check("O dirige p/ esquerda",
          ok and sim.var("_player_x") < x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    y0 = sim.var("_player_y")
    ok = steer(sim, "Q", 1) and wait_steps(sim, 2)
    check("Q dirige p/ baixo",
          ok and sim.var("_player_y") > y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x0 = sim.var("_player_x")
    ok = steer(sim, "P", 0) and wait_steps(sim, 2)
    check("P dirige p/ direita",
          ok and sim.var("_player_x") > x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    check("bot sobrevive 25 passos",
          bot_steps(sim, 25)
          and sim.var("_game_state") == 2,
          "passos=%d pts=%d"
          % (sim.var("_steps_no"), sim.var("_score")))
    wait_frames(sim, 2)
    save_images(sim, PPM, PREVIEW)
    g = grid(sim)
    check("rastros solidos na arena",
          g.count(1) >= 25 and g.count(2) >= 25,
          "xadrez=%d preta=%d"
          % (g.count(1), g.count(2)))
    for _ in range(3):
        if sim.var("_wins_no") >= 1:
            break
        bot_round(sim)
        if sim.var("_wins_no") < 1:
            wait_state(sim, 2, 30)
    check("bot encurrala a preta e vence rodada",
          sim.var("_wins_no") >= 1,
          "voce=%d preta=%d emp=%d passos=%d"
          % (sim.var("_wins_no"), sim.var("_losses_no"),
             sim.var("_draws_no"), sim.var("_steps_no")))
    check("nova rodada comeca sozinha",
          wait_state(sim, 2, 30)
          and sim.var("_steps_no") < 20,
          "estado=%d passos=%d"
          % (sim.var("_game_state"),
             sim.var("_steps_no")))
    losses0 = sim.var("_losses_no")
    set_keys(sim, ["I"])
    t = 0.0
    while (sim.var("_losses_no") == losses0
           and sim.var("_game_state") == 2 and t < 60):
        sim.run(0.5)
        t += 0.5
    set_keys(sim, [])
    check("bater perde a rodada",
          sim.var("_losses_no") == losses0 + 1
          and sim.var("_deaths") >= 1,
          "preta=%d mortes=%d"
          % (sim.var("_losses_no"), sim.var("_deaths")))
    check("rodada seguinte comeca",
          wait_state(sim, 2, 30))
    losses0 = sim.var("_losses_no")
    check("R desiste da rodada",
          concede(sim)
          and sim.var("_losses_no") == losses0 + 1
          and sim.var("_retries_no") >= 1,
          "preta=%d desist=%d"
          % (sim.var("_losses_no"),
             sim.var("_retries_no")))
    check("T volta ao titulo",
          wait_state(sim, 2, 30)
          and hold_until_state(sim, "T", 0))
    tap_until(sim, "9", 2)
    check("fogo comeca joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    check("joystick: anda p/ direita",
          wait_steps(sim, 4)
          and sim.var("_player_dir") == 0)
    y0 = sim.var("_player_y")
    ok = steer(sim, "Q", 1) and wait_steps(sim, 4)
    check("joystick Q=baixo desce",
          ok and sim.var("_player_y") > y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x0 = sim.var("_player_x")
    ok = steer(sim, "Y", 2) and wait_steps(sim, 4)
    check("joystick esquerda dirige",
          ok and sim.var("_player_x") < x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    y0 = sim.var("_player_y")
    ok = steer(sim, "I", 3) and wait_steps(sim, 2)
    check("joystick cima dirige",
          ok and sim.var("_player_y") < y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    x0 = sim.var("_player_x")
    ok = steer(sim, "1", 0) and wait_steps(sim, 2)
    check("joystick direita dirige",
          ok and sim.var("_player_x") > x0,
          "x %d->%d y=%d dir=%d estado=%d passos=%d"
          % (x0, sim.var("_player_x"),
             sim.var("_player_y"),
             sim.var("_player_dir"),
             sim.var("_game_state"),
             sim.var("_steps_no")))
    for _ in range(12):
        if sim.var("_game_state") == 5:
            break
        concede(sim)
        if sim.var("_game_state") == 3:
            wait_state(sim, 2, 30)
    check("desistencias levam ao fim de jogo",
          sim.var("_game_state") == 5
          and sim.var("_losses_no") >= 5
          and sim.var("_end_reason") == 2,
          "estado=%d voce=%d preta=%d"
          % (sim.var("_game_state"), sim.var("_wins_no"),
             sim.var("_losses_no")))
    check("recorde guardado",
          sim.var("_hi_score") >= 150,
          "rec=%d" % sim.var("_hi_score"))
    check("AY reg7 sempre reescrito (sem violacao)",
          sim.direction_violations == 0,
          "violacoes=%d" % sim.direction_violations)
    print("SMOKE %s: %d/%d verificacoes"
          % (BIN, sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
