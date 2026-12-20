#!/usr/bin/env python3
"""Smoke MURGATROYDS REVENGE (substituto de Animal Crossing: New Horizons, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: piloto observa inimigos/mira e poe mina, cola e isca no caminho, teclado e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "murgatroyds-revenge"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/murgatroyds-sg6-screen.ppm" if SG6 else
    "/tmp/murgatroyds-mono-screen.ppm" if MONO else
    "/tmp/murgatroyds-screen.ppm")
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
             "_time_left", "_target_x", "_end_reason",
             "_enemy_x", "_enemy_y", "_enemy_on",
             "_stuck_no", "_decoy_no", "_base_hits",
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
    hold(sim, ch, 0.45)
    sim.run(0.85)


KB = {"left": "A", "right": "L", "up": "K", "down": "S",
      "fire": "M"}
JOY = {"left": "Y", "right": "1", "up": "I", "down": "Q",
       "fire": "9"}


def var_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def enemies(sim):
    out = []
    for i in range(6):
        if var_at(sim, "_enemy_on", i):
            out.append((var_at(sim, "_enemy_x", i),
                        var_at(sim, "_enemy_y", i)))
    return out


def goto_cell(sim, keys, tx, ty, max_iter=600):
    held = None
    for _ in range(max_iter):
        if sim.var("_game_state") != 2:
            break
        px, py = sim.var("_player_x"), sim.var("_player_y")
        if px == tx and py == ty:
            break
        if px < tx:
            want = keys["right"]
        elif px > tx:
            want = keys["left"]
        elif py < ty:
            want = keys["down"]
        else:
            want = keys["up"]
        if want != held:
            if held:
                line, mask = KEY_POS[held]
                sim.pressed[line] &= ~mask
            held = want
            line, mask = KEY_POS[held]
            sim.pressed[line] |= mask
        sim.run(0.06)
    if held:
        line, mask = KEY_POS[held]
        sim.pressed[line] &= ~mask
    return (sim.var("_player_x") == tx
            and sim.var("_player_y") == ty)


def wait_until(sim, fn, chunks=80):
    for _ in range(chunks):
        if fn(sim):
            return True
        sim.run(0.25)
    return fn(sim)


def place_in_path(sim, keys, offset_x=0, ahead=3):
    """Observa um inimigo vivo e poe a ferramenta
    atual algumas casas abaixo dele (com desvio
    lateral opcional, para a isca)."""
    for _attempt in range(6):
        ok = wait_until(
            sim,
            lambda s: any(y <= 6 for _x, y in enemies(s)),
            chunks=60)
        if not ok:
            return False
        cand = [(x, y) for x, y in enemies(sim) if y <= 6]
        ex, ey = cand[0]
        tx = max(0, min(15, ex + offset_x))
        ty = max(1, min(10, ey + ahead))
        if not goto_cell(sim, keys, tx, ty):
            continue
        # inimigo ainda acima da armadilha?
        if any(x == ex and y < ty for x, y in enemies(sim)):
            before = sim.var("_shots_no")
            tap(sim, keys["fire"])
            if sim.var("_shots_no") > before:
                return True
    return False


def goto_title(sim):
    for _ in range(6):
        if sim.var("_game_state") == 0:
            return True
        hold(sim, "T" if sim.var("_game_state") == 2 else "M", 0.9)
        sim.run(0.6)
    return sim.var("_game_state") == 0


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
    tap(sim, "A"); sim.run(1.0); s2 = sim.var("_skill_mode")
    for _ in range(4):
        tap(sim, "A"); sim.run(0.4)
    check("A gira onda 1-2-...-5-1",
          s2 == 2 and sim.var("_skill_mode") == 1,
          "%d -> %d" % (s2, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.5)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 5
          and sim.var("_level_no") == 1,
          "base=%d" % sim.var("_lives"))

    # mina no caminho do primeiro inimigo (faixa 8)
    ok_spawn = wait_until(sim, lambda s: len(enemies(s)) > 0,
                          chunks=40)
    check("inimigo nasce", ok_spawn, str(enemies(sim)))
    ok_mine = place_in_path(sim, KB, offset_x=0, ahead=3)
    sim.run(0.35)
    save_images(sim, PPM, PREVIEW)
    ok_kill = wait_until(sim, lambda s: s.var("_hits_no") >= 1,
                         chunks=80)
    check("mina explode inimigo (+100)",
          ok_mine and ok_kill and sim.var("_score") >= 100
          and sim.var("_game_state") == 2,
          "armas=%d abatidos=%d pts=%d"
          % (sim.var("_shots_no"), sim.var("_hits_no"),
             sim.var("_score")))

    # supercola: Z troca a ferramenta
    for _ in range(6):
        if sim.var("_target_x") == 1:
            break
        tap(sim, "Z"); sim.run(0.6)
    check("Z troca para cola", sim.var("_target_x") == 1,
          "ferramenta=%d" % sim.var("_target_x"))
    ok_glue = place_in_path(sim, KB, offset_x=0, ahead=3)
    ok_stuck = wait_until(sim, lambda s: s.var("_stuck_no") >= 1,
                          chunks=100)
    check("supercola prende inimigo (+25)",
          ok_glue and ok_stuck and sim.var("_game_state") == 2,
          "presos=%d pts=%d" % (sim.var("_stuck_no"),
                                sim.var("_score")))

    # isca deslocada: atrai o inimigo para o lado
    for _ in range(6):
        if sim.var("_target_x") == 2:
            break
        tap(sim, "Z"); sim.run(0.6)
    check("Z troca para isca", sim.var("_target_x") == 2)
    ok_decoy = place_in_path(sim, KB, offset_x=2, ahead=3)
    ok_attract = wait_until(
        sim, lambda s: s.var("_decoy_no") >= 1, chunks=120)
    check("isca atrai e atordoa (+40)",
          ok_decoy and ok_attract
          and sim.var("_game_state") == 2,
          "iscas=%d pts=%d base=%d"
          % (sim.var("_decoy_no"), sim.var("_score"),
             sim.var("_lives")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    goto_title(sim)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, cima+fogo troca a
    # ferramenta (Q=baixo), mina mata
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.5)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 5)
    sim.press2("I", "9", sec=0.7)
    check("cima+fogo troca a ferramenta",
          sim.var("_target_x") == 1,
          "ferramenta=%d" % sim.var("_target_x"))
    sim.press2("I", "9", sec=0.7)
    sim.press2("I", "9", sec=0.7)
    check("cima+fogo gira ate a mina",
          sim.var("_target_x") == 0)
    ok_jmine = place_in_path(sim, JOY, offset_x=0, ahead=3)
    ok_jkill = wait_until(sim, lambda s: s.var("_hits_no") >= 1,
                          chunks=80)
    check("joystick mina mata inimigo",
          ok_jmine and ok_jkill and sim.var("_score") >= 100,
          "abatidos=%d pts=%d" % (sim.var("_hits_no"),
                                  sim.var("_score")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    goto_title(sim)
    check("volta ao titulo (joystick)",
          sim.var("_game_state") == 0)

    # sem defesa, um inimigo bate na base
    sim = Sim(); sim.run(3.0); tap(sim, "M"); sim.run(1.5)
    goto_cell(sim, KB, 0, 9)
    ok_base = wait_until(sim, lambda s: s.var("_deaths") >= 1,
                         chunks=120)
    check("inimigo bate na base (perde 1)",
          ok_base and sim.var("_lives") == 4
          and sim.var("_base_hits") >= 1,
          "mortes=%d base=%d estado=%d"
          % (sim.var("_deaths"), sim.var("_lives"),
             sim.var("_game_state")))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
