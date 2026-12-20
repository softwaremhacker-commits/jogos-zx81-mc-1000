#!/usr/bin/env python3
"""Smoke ROMAN EMPIRE (substituto de IK+, sem edicao ZX81 confirmada). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "roman-empire"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/roman-empire-sg6-screen.ppm" if SG6 else
    "/tmp/roman-empire-mono-screen.ppm" if MONO else
    "/tmp/roman-empire-screen.ppm")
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
             "_turn_no", "_legion_pts", "_conquered",
             "_phase", "_cursor", "_general",
             "_general_l", "_reserve", "_end_reason",
             "_rounds_done", "_freeze_timer",
             "_freeze_kind", "_barbarian_hits",
             "_captures", "_msg_id", "_prov_str",
             "_prov_assign", "_prov_done",
             "_prov_energy", "_control_joystick_mode",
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
    sim.run(sec + 0.4)


def quick(sim, ch):
    """Toque curto na matriz (sem pokes)."""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.5)
    sim.pressed[line] &= ~mask
    sim.run(0.8)


# teclado: O/K/A/L + M ; joystick: I/Q/Y/1 + fogo 9
# (Q e o baixo do joystick 1)
KB = {"up": "O", "down": "K", "left": "A",
      "right": "L", "fire": "M"}
JOY = {"up": "I", "down": "Q", "left": "Y",
       "right": "1", "fire": "9"}


def arr(sim, name, i):
    addr = symbols[name] + i * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def goto_row(sim, keys, row):
    for _ in range(12):
        if sim.var("_cursor") == row:
            return
        quick(sim, keys["down"])


def set_alloc(sim, keys, desired):
    # primeiro reduz excessos, depois aumenta
    for i in range(10):
        cur = arr(sim, "_prov_assign", i)
        want = desired.get(i, 0)
        if cur > want:
            goto_row(sim, keys, i)
            for _ in range(cur - want):
                quick(sim, keys["left"])
    for i in range(10):
        cur = arr(sim, "_prov_assign", i)
        want = desired.get(i, 0)
        if cur < want:
            goto_row(sim, keys, i)
            for _ in range(want - cur):
                quick(sim, keys["right"])


def pick_general(sim, keys, idx):
    for _ in range(idx):
        quick(sim, keys["down"])
    quick(sim, keys["fire"])
    sim.run(2.0)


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
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.6)
    sim.run(2.0)
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.6)
    sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M")
    sim.run(3.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_phase") == 0)
    strs = [arr(sim, "_prov_str", i) for i in range(10)]
    check("estado inicial do imperio",
          sim.var("_turn_no") == 1
          and sim.var("_legion_pts") == 160
          and sim.var("_conquered") == 0
          and all(350 <= s <= 699 for s in strs),
          "turno=%d pts=%d forcas=%s"
          % (sim.var("_turn_no"), sim.var("_legion_pts"),
             strs))
    pick_general(sim, KB, 1)           # ALBINUS L8
    check("general Albinus escolhido",
          sim.var("_general") == 1
          and sim.var("_general_l") == 8
          and sim.var("_phase") == 1
          and sim.var("_reserve") == 16,
          "gen=%d L=%d reserva=%d"
          % (sim.var("_general"), sim.var("_general_l"),
             sim.var("_reserve")))

    # campanha gananciosa pelo teclado: 3 frentes mais
    # fracas, sempre com reserva >= 1, ate conquistar tudo
    preview_done = False
    growth_checked = False
    energy_checked = False
    guard = 0
    while sim.var("_game_state") == 2 and guard < 40:
        guard += 1
        if sim.var("_phase") == 2:
            quick(sim, KB["fire"])     # continua do relatorio
            sim.run(1.5)
            continue
        alive = sim.var("_legion_pts") // 10
        targets = sorted(
            [i for i in range(10)
             if not arr(sim, "_prov_done", i)],
            key=lambda i: arr(sim, "_prov_str", i))[:3]
        desired = {}
        rem = alive - 1                # reserva de 1
        for t in targets:
            a = min(6, rem)
            if a > 0:
                desired[t] = a
                rem -= a
        before = [arr(sim, "_prov_str", i) for i in range(10)]
        set_alloc(sim, KB, desired)
        check_reserve = sim.var("_reserve")
        if not preview_done:
            save_images(sim, PPM, PREVIEW)
            preview_done = True
            check("reserva mantida na alocacao",
                  check_reserve >= 1,
                  "reserva=%d" % check_reserve)
        goto_row(sim, KB, 10)
        quick(sim, KB["fire"])         # FIM DO TURNO
        sim.run(2.0)
        if not growth_checked:
            others = [i for i in range(10)
                      if i not in desired
                      and not arr(sim, "_prov_done", i)]
            grew = any(arr(sim, "_prov_str", i) > before[i]
                       for i in others)
            check("inimigo sem luta cresce", grew,
                  "antes=%s depois=%s"
                  % ([before[i] for i in others],
                     [arr(sim, "_prov_str", i)
                      for i in others]))
            growth_checked = True
        if not energy_checked:
            tired = any(
                arr(sim, "_prov_energy", i) < 100
                for i in range(10)
                if not arr(sim, "_prov_done", i))
            check("luta cansa o exercito (energia cai)",
                  tired or sim.var("_conquered") > 0,
                  "energias=%s"
                  % [arr(sim, "_prov_energy", i)
                     for i in range(10)])
            energy_checked = True
    check("campanha conquista as 10 terras",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 1
          and sim.var("_conquered") == 10
          and sim.var("_rounds_done") == 1
          and sim.var("_legion_pts") > 0,
          "turnos=%d pts=%d capturas=%d pontos=%d"
          % (sim.var("_turn_no"), sim.var("_legion_pts"),
             sim.var("_captures"), sim.var("_score")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("vitoria volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: sem reserva, barbaros atacam
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    pick_general(sim, KB, 0)           # DECIUS
    set_alloc(sim, KB, {0: 16})        # tudo numa frente
    check("alocacao total zera a reserva",
          sim.var("_reserve") == 0
          and arr(sim, "_prov_assign", 0) == 16,
          "reserva=%d" % sim.var("_reserve"))
    goto_row(sim, KB, 10)
    quick(sim, KB["fire"])
    sim.run(2.0)
    check("sem reserva os barbaros atacam",
          sim.var("_barbarian_hits") == 1
          and sim.var("_msg_id") == 1
          and sim.var("_phase") == 2,
          "ataques=%d msg=%d conq=%d pts=%d"
          % (sim.var("_barbarian_hits"), sim.var("_msg_id"),
             sim.var("_conquered"), sim.var("_legion_pts")))

    # maquina fresca: comandar pessoalmente sem reserva
    # depõe o jogador
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    pick_general(sim, KB, 3)           # VOCE L9
    check("general e o proprio jogador",
          sim.var("_general") == 3
          and sim.var("_general_l") == 9)
    set_alloc(sim, KB, {0: 16})
    goto_row(sim, KB, 10)
    quick(sim, KB["fire"])
    sim.run(2.0)
    quick(sim, KB["fire"])             # relatorio -> fim
    sim.run(2.0)
    check("sem reserva o jogador e deposto",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 3,
          "estado=%d motivo=%d"
          % (sim.var("_game_state"), sim.var("_end_reason")))

    # maquina fresca: negligencia por 25 turnos encerra
    sim = Sim()
    sim.run(3.0)
    tap(sim, "M")
    sim.run(3.0)
    pick_general(sim, KB, 0)
    goto_row(sim, KB, 10)
    guard = 0
    while sim.var("_game_state") == 2 and guard < 90:
        guard += 1
        tap(sim, KB["fire"], sec=0.6)  # fim do turno/continua
        sim.run(1.0)
    check("25 turnos sem conquistar encerra",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 4
          and sim.var("_turn_no") == 25
          and sim.var("_conquered") == 0,
          "turno=%d motivo=%d"
          % (sim.var("_turn_no"), sim.var("_end_reason")))
    tap(sim, "M", sec=0.6)
    sim.run(2.0)
    check("derrota volta ao titulo",
          sim.var("_game_state") == 0)

    # maquina fresca: joystick (Q desce, I sobe, 1 direita,
    # fogo confirma)
    sim = Sim()
    sim.run(3.0)
    tap(sim, "9")
    sim.run(3.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1)
    quick(sim, JOY["down"])            # Q: Albinus
    c1 = sim.var("_cursor")
    quick(sim, JOY["up"])              # I: volta a Decius
    check("joystick move o cursor (Q/I)",
          c1 == 1 and sim.var("_cursor") == 0,
          "cursor %d -> %d" % (c1, sim.var("_cursor")))
    quick(sim, JOY["down"])
    quick(sim, JOY["fire"])            # confirma Albinus
    sim.run(2.0)
    for _ in range(3):
        quick(sim, JOY["right"])       # 3 legioes na Galia
    check("joystick aloca legioes",
          arr(sim, "_prov_assign", 0) == 3
          and sim.var("_reserve") == 13,
          "galia=%d reserva=%d"
          % (arr(sim, "_prov_assign", 0),
             sim.var("_reserve")))
    goto_row(sim, JOY, 10)
    quick(sim, JOY["fire"])            # FIM DO TURNO
    sim.run(2.0)
    check("joystick fecha o turno e luta",
          sim.var("_phase") == 2
          and arr(sim, "_prov_energy", 0) == 80,
          "fase=%d energia=%d forca=%d"
          % (sim.var("_phase"), arr(sim, "_prov_energy", 0),
             arr(sim, "_prov_str", 0)))
    quick(sim, JOY["fire"])            # continua
    sim.run(2.0)
    check("turno 2 com alocacao mantida",
          sim.var("_turn_no") == 2
          and sim.var("_phase") == 1
          and arr(sim, "_prov_assign", 0) == 3,
          "turno=%d galia=%d"
          % (sim.var("_turn_no"), arr(sim, "_prov_assign", 0)))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)

    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
