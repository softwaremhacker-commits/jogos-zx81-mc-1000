#!/usr/bin/env python3
"""Smoke WARLORD (substituto de Sekiro, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: o piloto so observa variaveis e aperta teclas/joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "warlord"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/warlord-sg6-screen.ppm" if SG6 else
    "/tmp/warlord-mono-screen.ppm" if MONO else
    "/tmp/warlord-screen.ppm")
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
             "_jump_timer", "_climb_timer",
             "_screens_done", "_chain", "_dots_eaten",
             "_ghosts_eaten", "_year_no", "_pop_no",
             "_food_no", "_gold_no", "_troops_no",
             "_samurai_no", "_ships_no", "_farm_pct",
             "_morale_no", "_rivals_left", "_cursor_no",
             "_step_no", "_phase_no", "_battles_no",
             "_pirate_wins", "_end_reason",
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


def tap(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.45)
    sim.pressed[line] &= ~mask
    sim.run(0.85)


# teclas: sobe, desce, esquerda, direita, fogo
KB = ("K", "S", "A", "L", "M")
JOY = ("I", "Q", "Y", "1", "9")


def goto(sim, item, keys):
    for _ in range(12):
        cur = sim.var("_cursor_no")
        if cur == item:
            return True
        down = (item - cur) % 10
        tap(sim, keys[1] if down <= 5 else keys[0])
    return sim.var("_cursor_no") == item


def set_step(sim, target, keys):
    for _ in range(4):
        step = sim.var("_step_no")
        if step == target:
            return True
        tap(sim, keys[3] if step < target else keys[2])
    return sim.var("_step_no") == target


def act(sim, item, step, keys, times=1):
    goto(sim, item, keys)
    set_step(sim, step, keys)
    for _ in range(times):
        tap(sim, keys[4])


def power(sim):
    return sim.var("_troops_no") + sim.var("_samurai_no") * 10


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
    tap(sim, "A"); s2 = sim.var("_skill_mode")
    tap(sim, "A"); s3 = sim.var("_skill_mode")
    tap(sim, "A")
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.5)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(2.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(2.0)
    check("inicio pelo teclado, ano 1201",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_year_no") == 1201
          and sim.var("_pop_no") == 200
          and sim.var("_rivals_left") == 4,
          "pop=%d comida=%d ouro=%d"
          % (sim.var("_pop_no"), sim.var("_food_no"),
             sim.var("_gold_no")))
    save_images(sim, PPM, PREVIEW)
    tap(sim, "S")
    c1 = sim.var("_cursor_no")
    tap(sim, "K")
    check("S desce e K sobe o cursor",
          c1 == 1 and sim.var("_cursor_no") == 0)
    tap(sim, "L")
    st1 = sim.var("_step_no")
    tap(sim, "A")
    check("L/A ajustam o passo",
          st1 == 5 and sim.var("_step_no") == 1)
    # primeiro ano: campos, tropas, samurai, piratas, invasao
    act(sim, 3, 10, KB, times=2)
    check("mais camponeses nos campos",
          sim.var("_farm_pct") == 60,
          "campo=%d" % sim.var("_farm_pct"))
    act(sim, 0, 10, KB, times=3)
    check("treinar tropas custa ouro/comida",
          sim.var("_troops_no") == 80,
          "tropas=%d ouro=%d" % (sim.var("_troops_no"),
                                 sim.var("_gold_no")))
    act(sim, 1, 1, KB)
    check("contratar samurai",
          sim.var("_samurai_no") == 3,
          "samurai=%d" % sim.var("_samurai_no"))
    g0 = sim.var("_gold_no")
    act(sim, 7, 1, KB)
    check("atacar piratas da saque",
          sim.var("_pirate_wins") == 1
          and sim.var("_gold_no") > g0,
          "ouro %d->%d" % (g0, sim.var("_gold_no")))
    act(sim, 0, 10, KB, times=2)
    act(sim, 8, 1, KB)
    check("invadir subjuga o primeiro rival",
          sim.var("_screens_done") == 1
          and sim.var("_rivals_left") == 3,
          "subjugados=%d forca=%d"
          % (sim.var("_screens_done"), power(sim)))
    f0, g0 = sim.var("_food_no"), sim.var("_gold_no")
    act(sim, 6, 10, KB)
    check("exportar comida vira ouro",
          sim.var("_food_no") == f0 - 200
          and sim.var("_gold_no") == g0 + 80,
          "comida=%d ouro=%d" % (sim.var("_food_no"),
                                 sim.var("_gold_no")))
    f0 = sim.var("_food_no")
    act(sim, 5, 10, KB)
    check("importar comida",
          sim.var("_food_no") == f0 + 200,
          "comida=%d ouro=%d" % (sim.var("_food_no"),
                                 sim.var("_gold_no")))
    # joga o reinado ate subjugar todos ou 30 anos
    challenges = 0
    acts_year = 0
    last_dist = sim.var("_dist_no")
    for _ in range(600):
        if sim.var("_game_state") != 2:
            break
        phase = sim.var("_phase_no")
        if phase == 1:
            tap(sim, "M")
        elif phase == 2:
            challenges += 1
            if power(sim) < 90:
                tap(sim, "S")       # pagar tributo
            tap(sim, "M")
        else:
            if sim.var("_dist_no") != last_dist:
                last_dist = sim.var("_dist_no")
                acts_year = 0
            acts_year += 1
            if acts_year > 7:
                act(sim, 9, 1, KB)
            elif sim.var("_farm_pct") < 70:
                act(sim, 3, 10, KB)
            elif sim.var("_food_no") < 300 and \
                    sim.var("_gold_no") >= 60:
                act(sim, 5, 10, KB)
            elif sim.var("_rivals_left") > 0 and \
                    power(sim) >= 130 + sim.var("_screens_done") * 40:
                act(sim, 8, 1, KB)
            elif sim.var("_gold_no") >= 160 and \
                    sim.var("_samurai_no") < 8:
                act(sim, 1, 1, KB)
            elif sim.var("_gold_no") >= 120:
                act(sim, 0, 10, KB)
            elif sim.var("_gold_no") < 80:
                act(sim, 7, 1, KB)
            else:
                act(sim, 9, 1, KB)
    check("reinado termina em vitoria",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") in (2, 3)
          and sim.var("_score") > 0,
          "motivo=%d anos=%d subjugados=%d pts=%d desafios=%d"
          % (sim.var("_end_reason"), sim.var("_dist_no"),
             sim.var("_screens_done"), sim.var("_score"),
             challenges))
    check("desafio rival aconteceu", challenges >= 1,
          "desafios=%d" % challenges)
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    for _ in range(6):
        if sim.var("_game_state") == 0:
            break
        tap(sim, "M")
    check("fim volta ao titulo", sim.var("_game_state") == 0)
    # derrota: esvaziar campos e comida e encerrar anos
    tap(sim, "M")
    act(sim, 4, 10, KB, times=2)
    act(sim, 6, 10, KB, times=3)
    for _ in range(200):
        if sim.var("_game_state") != 2:
            break
        if sim.var("_phase_no") == 1:
            tap(sim, "M")
        elif sim.var("_phase_no") == 2:
            tap(sim, "S")
            tap(sim, "M")
        else:
            act(sim, 9, 1, KB)
    check("fome e moral zerada matam o senhor",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 1,
          "anos=%d pop=%d moral=%d"
          % (sim.var("_dist_no"), sim.var("_pop_no"),
             sim.var("_morale_no")))
    # joystick: fogo comeca, Q desce, I sobe, 1/Y passo
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(2.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_year_no") == 1201
          and sim.var("_troops_no") == 50)
    tap(sim, "Q")                   # Q = baixo do joystick 1
    c1 = sim.var("_cursor_no")
    tap(sim, "I")
    check("Q desce e I sobe o cursor",
          c1 == 1 and sim.var("_cursor_no") == 0)
    tap(sim, "1")
    st1 = sim.var("_step_no")
    tap(sim, "Y")
    check("joystick direita/esquerda ajusta passo",
          st1 == 5 and sim.var("_step_no") == 1)
    act(sim, 3, 10, JOY, times=2)
    check("joystick poe camponeses no campo",
          sim.var("_farm_pct") == 60)
    act(sim, 7, 1, JOY)
    check("joystick ataca piratas",
          sim.var("_pirate_wins") == 1,
          "ouro=%d" % sim.var("_gold_no"))
    act(sim, 9, 1, JOY); sim.run(2.0)
    check("joystick encerra o ano (relato)",
          sim.var("_phase_no") == 1
          and sim.var("_dist_no") == 1
          and sim.var("_year_no") == 1202,
          "ano=%d comida=%d" % (sim.var("_year_no"),
                                sim.var("_food_no")))
    tap(sim, "9"); sim.run(2.0)
    check("fogo confirma o relato e volta ao menu",
          sim.var("_phase_no") == 0
          and sim.var("_game_state") == 2)
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
