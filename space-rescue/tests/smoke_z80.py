#!/usr/bin/env python3
"""Smoke SPACE RESCUE (substituto de Skyrim, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: piloto automatico em malha fechada le posicao/velocidade e aperta as teclas para pousar, embarcar e atracar."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "space-rescue"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/space-rescue-sg6-screen.ppm" if SG6 else
    "/tmp/space-rescue-mono-screen.ppm" if MONO else
    "/tmp/space-rescue-screen.ppm")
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
             "_player_x", "_player_y", "_ship_vx",
             "_ship_vy", "_pad_x", "_carrying",
             "_rescued_count", "_fuel", "_phase",
             "_deaths", "_boosts", "_frightened",
             "_control_joystick_mode", "_dist_no",
             "_dots_left", "_air_left",
             "_ghosts_eaten", "_ticks", "_ast_x",
             "_ast_y", "_ast_vx",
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


def tap(sim, ch, sec=0.6):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec + 0.55)


def hold(sim, chars, sec=0.12):
    for line in sim.pressed:
        sim.pressed[line] = 0
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for line in sim.pressed:
        sim.pressed[line] = 0


KB = {"up": "K", "down": "S", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def autopilot(sim, keys, want_rescued, max_steps=1400,
              shot=None):
    """Malha fechada: le posicao/velocidade e pilota.
    Sem pokes. Retorna True ao atingir resgates."""
    shot_done = False
    for step in range(max_steps):
        if sim.var("_rescued_count") >= want_rescued:
            return True, shot_done
        if sim.var("_game_state") != 2:
            return False, shot_done
        x = sim.var("_player_x") + 3
        y = sim.var("_player_y")
        vx = sim.var("_ship_vx")
        vy = sim.var("_ship_vy")
        carrying = sim.var("_carrying")
        phase = sim.var("_phase")
        if shot and not shot_done and 16 <= y <= 30:
            save_images(sim, PPM, PREVIEW)
            shot_done = True
        if phase == 1:      # pousado: decola
            hold(sim, [keys["up"]], 0.2)
            continue
        if phase != 0:      # explosao/respawn
            hold(sim, [], 0.3)
            continue
        if carrying:
            tx, ty = 32, 8
        else:
            tx = sim.var("_pad_x") + 5
            ty = 37 if abs(tx - x) <= 5 else 18
        want_vx = max(-7, min(7, (tx - x)))
        if abs(tx - x) <= 1:
            want_vx = 0
        if carrying and y <= 12:
            want_vy = -3 if abs(tx - x) <= 3 else 0
        else:
            want_vy = max(-6, min(7, (ty - y) // 2))
            if not carrying and ty == 37 and y > 30:
                want_vy = 4
        for i in range(5):
            avx = int.from_bytes(sim.m.memory[
                symbols["_ast_vx"] + 2 * i:
                symbols["_ast_vx"] + 2 * i + 2],
                "little", signed=True)
            if avx == 0:
                continue
            ax = int.from_bytes(sim.m.memory[
                symbols["_ast_x"] + 2 * i:
                symbols["_ast_x"] + 2 * i + 2],
                "little", signed=True) >> 4
            ay = int.from_bytes(sim.m.memory[
                symbols["_ast_y"] + 2 * i:
                symbols["_ast_y"] + 2 * i + 2],
                "little", signed=True)
            if abs(ax + 1 - x) < 9 and abs(ay - y) < 4 and y < 32:
                want_vy = -8 if y <= ay else 8
        chars = []
        if vx < want_vx - 1:
            chars.append(keys["right"])
        elif vx > want_vx + 1:
            chars.append(keys["left"])
        if vy > want_vy:
            chars.append(keys["up"])
        elif vy < want_vy - 3:
            chars.append(keys["down"])
        if abs(vx) > 10:
            chars.append(keys["fire"])
        hold(sim, chars, 0.12)
    return sim.var("_rescued_count") >= want_rescued, shot_done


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
    tap(sim, "M", sec=0.4); sim.run(0.3)
    check("inicio pelo teclado, 3 vidas, combustivel",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 3
          and sim.var("_fuel") > 0
          and sim.var("_carrying") == 0,
          "vidas=%d comb=%d pad=%d"
          % (sim.var("_lives"), sim.var("_fuel"),
             sim.var("_pad_x")))
    # direcoes pelo teclado (sobe primeiro p/ ter altura)
    y0 = sim.var("_player_y")
    hold(sim, ["K"], 1.6)
    check("K propulsor sobe",
          sim.var("_player_y") < y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    check("propulsor consome combustivel",
          sim.var("_fuel") < 900,
          "comb=%d" % sim.var("_fuel"))
    hold(sim, ["M"], 0.5)          # freio retro
    x0 = sim.var("_player_x")
    hold(sim, ["L"], 0.7)
    check("L empurra para a direita",
          sim.var("_player_x") > x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    hold(sim, ["M"], 0.7)
    x1 = sim.var("_player_x")
    hold(sim, ["A","K"], 0.7)
    check("A empurra para a esquerda",
          sim.var("_player_x") < x1,
          "x %d->%d" % (x1, sim.var("_player_x")))
    hold(sim, ["M"], 0.5)
    y1 = sim.var("_player_y")
    hold(sim, ["S"], 0.6)
    check("S acelera a descida",
          sim.var("_player_y") > y1,
          "y %d->%d" % (y1, sim.var("_player_y")))
    # resgate completo em malha fechada (com reinicios
    # se os asteroides derrubarem as 3 vidas)
    rescued = False
    shot = False
    for attempt in range(4):
        if sim.var("_game_state") == 5:
            tap(sim, "M", sec=0.4); sim.run(1.0)
            tap(sim, "M", sec=0.4); sim.run(0.3)
        rescued, shot = autopilot(sim, KB, 1, shot=True)
        if rescued:
            break
    check("pousou, embarcou e atracou: 1 resgate",
          rescued and sim.var("_score") >= 300
          and sim.var("_boosts") >= 1
          and sim.var("_dist_no") >= 1,
          "resg=%d pts=%d pousos=%d atrac=%d vidas=%d"
          % (sim.var("_rescued_count"), sim.var("_score"),
             sim.var("_boosts"), sim.var("_dist_no"),
             sim.var("_lives")))
    if not shot:
        save_images(sim, PPM, PREVIEW)
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    # segundo resgate: nova plataforma
    rescued2 = False
    for attempt in range(4):
        if sim.var("_game_state") == 5:
            tap(sim, "M", sec=0.4); sim.run(1.0)
            tap(sim, "M", sec=0.4); sim.run(0.3)
            rescued2, _ = autopilot(sim, KB, 1)
        else:
            rescued2, _ = autopilot(
                sim, KB, sim.var("_rescued_count") + 1)
        if rescued2:
            break
    check("segundo resgate na nova plataforma",
          rescued2,
          "resg=%d pts=%d" % (sim.var("_rescued_count"),
                              sim.var("_score")))
    tap(sim, "T", sec=0.9); sim.run(2.0)
    if sim.var("_game_state") == 5:
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("T volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    # joystick: fogo comeca, Q e o baixo, resgate
    sim = Sim(); sim.run(3.0); tap(sim, "9", sec=0.4)
    sim.run(0.3)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    y0 = sim.var("_player_y")
    hold(sim, ["I"], 2.2)
    check("joystick cima propulsor sobe",
          sim.var("_player_y") < y0,
          "y %d->%d" % (y0, sim.var("_player_y")))
    hold(sim, ["9"], 0.5)          # fogo = freio
    x0 = sim.var("_player_x")
    hold(sim, ["1"], 0.7)
    check("joystick direita empurra",
          sim.var("_player_x") > x0,
          "x %d->%d" % (x0, sim.var("_player_x")))
    hold(sim, ["9"], 0.7)
    x1 = sim.var("_player_x")
    hold(sim, ["Y","I"], 1.1)
    check("joystick esquerda empurra",
          sim.var("_player_x") < x1,
          "x %d->%d" % (x1, sim.var("_player_x")))
    hold(sim, ["9"], 1.2)
    y1 = sim.var("_player_y")
    hold(sim, ["Q"], 1.8)          # Q = baixo do joystick 1
    check("Q (baixo do joystick) desce",
          sim.var("_player_y") > y1,
          "y %d->%d" % (y1, sim.var("_player_y")))
    rescued = False
    for attempt in range(4):
        if sim.var("_game_state") == 5:
            tap(sim, "9", sec=0.4); sim.run(1.0)
            tap(sim, "9", sec=0.4); sim.run(0.3)
        rescued, _ = autopilot(sim, JOY, 1)
        if rescued:
            break
    check("joystick completa um resgate",
          rescued and sim.var("_score") >= 300,
          "resg=%d pts=%d vidas=%d"
          % (sim.var("_rescued_count"), sim.var("_score"),
             sim.var("_lives")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
