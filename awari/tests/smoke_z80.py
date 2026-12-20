#!/usr/bin/env python3
"""Smoke AWARI (substituto de The Witcher 3: Wild Hunt, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "awari"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/awari-sg6-screen.ppm" if SG6 else
    "/tmp/awari-mono-screen.ppm" if MONO else
    "/tmp/awari-screen.ppm")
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
             "_deaths", "_boosts",
             "_frightened", "_control_joystick_mode",
             "_dist_no", "_dots_left", "_air_left",
             "_bowls", "_cursor_pit", "_turn_cpu",
             "_captures_no", "_extra_no", "_cpu_last",
             "_ghosts_eaten",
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


def tap(sim, ch, sec=0.25):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.9)


KB = {"up": "K", "down": "S", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def bowls(sim):
    out = []
    for i in range(14):
        addr = symbols["_bowls"] + 2 * i
        out.append(int.from_bytes(
            sim.m.memory[addr:addr + 2], "little", signed=True))
    return out


def goto_pit(sim, pit, keys):
    for _ in range(8):
        cur = sim.var("_cursor_pit")
        if cur == pit:
            return True
        tap(sim, keys["right"] if cur < pit else keys["left"],
            sec=0.18)
    return sim.var("_cursor_pit") == pit


def sow_py(b, pit, cpu):
    b = list(b)
    store = 13 if cpu else 6
    skip = 6 if cpu else 13
    stones = b[pit]
    b[pit] = 0
    idx = pit
    last = pit
    while stones:
        idx = (idx + 1) % 14
        if idx == skip:
            continue
        b[idx] += 1
        stones -= 1
        last = idx
    extra = last == store
    if not cpu and 0 <= last <= 5 and b[last] == 1 and b[12 - last]:
        b[store] += b[12 - last] + 1
        b[12 - last] = 0
        b[last] = 0
    if cpu and 7 <= last <= 12 and b[last] == 1 and b[12 - last]:
        b[store] += b[12 - last] + 1
        b[12 - last] = 0
        b[last] = 0
    return b, extra


def terminal(b):
    if any(b[0:6]) and any(b[7:13]):
        return None
    return (b[6] + sum(b[0:6])) - (b[13] + sum(b[7:13]))


def minimax(b, cpu_turn, depth, alpha, beta):
    t = terminal(b)
    if t is not None:
        return t * 100
    if depth == 0:
        return (b[6] - b[13]) * 10 + (sum(b[0:6]) - sum(b[7:13]))
    pits = range(7, 13) if cpu_turn else range(0, 6)
    if cpu_turn:
        val = 10 ** 9
        for p in pits:
            if not b[p]:
                continue
            nb, extra = sow_py(b, p, True)
            val = min(val, minimax(nb, extra, depth - 1,
                                   alpha, beta))
            beta = min(beta, val)
            if beta <= alpha:
                break
        return val
    val = -10 ** 9
    for p in pits:
        if not b[p]:
            continue
        nb, extra = sow_py(b, p, False)
        val = max(val, minimax(nb, not extra, depth - 1,
                               alpha, beta))
        alpha = max(alpha, val)
        if beta <= alpha:
            break
    return val


def best_pit(sim):
    b = bowls(sim)
    best, best_val = None, -10 ** 9
    for p in range(6):
        if not b[p]:
            continue
        nb, extra = sow_py(b, p, False)
        val = minimax(nb, not extra, 8, -10 ** 9, 10 ** 9)
        if val > best_val:
            best, best_val = p, val
    return best


def play_match(sim, keys):
    r0 = sim.var("_round_no")
    l0 = sim.var("_lives")
    moves = 0
    while moves < 160:
        if sim.var("_game_state") != 2:
            break
        if sim.var("_round_no") != r0 or sim.var("_lives") != l0:
            break
        pit = best_pit(sim)
        if pit is None:
            sim.run(1.0)
            continue
        if not goto_pit(sim, pit, keys):
            sim.run(1.0)
            continue
        tap(sim, keys["fire"], sec=0.18)
        sim.run(0.6)
        moves += 1
    return moves


def main():
    sim = Sim()
    sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X"
          % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"),
                PREVIEW_TITLE)
    tap(sim, "A", sec=0.4); sim.run(1.5); s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.5); s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.5)
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.4); sim.run(1.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(0.3)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0)
    b = bowls(sim)
    check("inicio: 4 por tigela, casas vazias, 3 vidas",
          b == [4, 4, 4, 4, 4, 4, 0, 4, 4, 4, 4, 4, 4, 0]
          and sim.var("_lives") == 3
          and sim.var("_round_no") == 1
          and sim.var("_cursor_pit") == 2,
          str(b))
    save_images(sim, PPM, PREVIEW)
    tap(sim, KB["right"])
    check("L move o cursor a tigela 4",
          sim.var("_cursor_pit") == 3)
    tap(sim, KB["left"])
    check("A volta o cursor a tigela 3",
          sim.var("_cursor_pit") == 2)
    tap(sim, KB["fire"]); sim.run(0.6)
    b = bowls(sim)
    check("semear tigela 3 cai na casa e joga de novo",
          b[6] == 1 and b[2] == 0 and sim.var("_turn_cpu") == 0
          and sim.var("_extra_no") == 1 and sim.var("_boosts") == 1,
          str(b))
    tap(sim, KB["fire"]); sim.run(0.3)
    check("tigela vazia e recusada",
          sim.var("_frightened") >= 1 and sim.var("_boosts") == 1
          and sim.var("_turn_cpu") == 0,
          "erros=%d" % sim.var("_frightened"))
    goto_pit(sim, 5, KB)
    tap(sim, KB["up"]); sim.run(1.2)
    b = bowls(sim)
    check("K semeia, CPU responde e devolve a vez",
          b[6] == 2 and sim.var("_turn_cpu") == 0
          and sim.var("_cpu_last") >= 7
          and sum(b) == 48,
          str(b))
    pit = best_pit(sim)
    goto_pit(sim, pit, KB)
    m0 = sim.var("_boosts")
    tap(sim, KB["down"]); sim.run(1.2)
    check("S semeia a tigela escolhida",
          sim.var("_boosts") == m0 + 1
          and sum(bowls(sim)) == 48,
          "jogadas=%d" % sim.var("_boosts"))
    moves = play_match(sim, KB)
    check("vence a partida 1 jogando (minimax)",
          sim.var("_round_no") == 2 and sim.var("_lives") == 3
          and sim.var("_ghosts_eaten") == 1
          and sim.var("_score") > 0,
          "rodada=%d vidas=%d pts=%d jogadas=%d"
          % (sim.var("_round_no"), sim.var("_lives"),
             sim.var("_score"), moves))
    check("capturou e jogou de novo na partida",
          sim.var("_captures_no") >= 1
          and sim.var("_extra_no") >= 2,
          "capturas=%d extras=%d"
          % (sim.var("_captures_no"), sim.var("_extra_no")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    sim.run(3.0)
    tap(sim, "T", sec=0.4); sim.run(1.5)
    check("T volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "A", sec=0.4); sim.run(1.0)
    tap(sim, "A", sec=0.4); sim.run(1.0)
    tap(sim, "M"); sim.run(0.3)
    check("inicio na rodada 3",
          sim.var("_game_state") == 2
          and sim.var("_round_no") == 3,
          "rodada=%d" % sim.var("_round_no"))
    moves = play_match(sim, KB)
    check("vence a rodada 3 e o campeonato",
          sim.var("_game_state") == 5
          and sim.var("_ghosts_eaten") >= 1,
          "estado=%d venceu=%d vidas=%d jogadas=%d"
          % (sim.var("_game_state"), sim.var("_ghosts_eaten"),
             sim.var("_lives"), moves))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    tap(sim, JOY["right"])
    check("joystick direita (1) a tigela 4",
          sim.var("_cursor_pit") == 3)
    tap(sim, JOY["left"])
    check("joystick esquerda (Y) a tigela 3",
          sim.var("_cursor_pit") == 2)
    tap(sim, JOY["up"]); sim.run(0.6)
    b = bowls(sim)
    check("joystick sobe (I) semeia e joga de novo",
          b[6] == 1 and sim.var("_turn_cpu") == 0
          and sim.var("_boosts") == 1,
          str(b))
    goto_pit(sim, 5, JOY)
    tap(sim, JOY["down"]); sim.run(1.2)
    b = bowls(sim)
    check("joystick desce (Q = baixo) semeia, CPU responde",
          b[6] == 2 and sim.var("_boosts") == 2
          and sim.var("_turn_cpu") == 0 and sum(b) == 48,
          str(b))
    pit = best_pit(sim)
    goto_pit(sim, pit, JOY)
    tap(sim, JOY["fire"]); sim.run(1.2)
    check("fogo do joystick semeia",
          sim.var("_boosts") == 3 and sum(bowls(sim)) == 48,
          "jogadas=%d" % sim.var("_boosts"))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
