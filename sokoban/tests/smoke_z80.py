#!/usr/bin/env python3
"""Smoke test do SOKOBAN num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro: titulo,
escolha de fase O/P, ajuda, inicio pelo teclado,
movimento nos quatro sentidos, parede que bloqueia,
empurrao, desfazer, caixa no ponto completando a fase
com pontos, recomecar, pular fase, caixa presa em
canto com aviso, abandono e joystick (Q = baixo,
fogo desfaz, cima+fogo recomeca). Sem pokes: tudo
jogado de verdade na matriz simulada.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sokoban"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sokoban-sg6-screen.ppm" if SG6 else
    "/tmp/sokoban-mono-screen.ppm" if MONO else
    "/tmp/sokoban-screen.ppm")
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
             "_level", "_games", "_board_w", "_board_h",
             "_moves", "_pushes", "_player_x", "_player_y",
             "_crates_total", "_crates_on", "_won",
             "_msg_id", "_banner_id", "_frame_no",
             "_control_joystick_mode", "_grid", "_goal",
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



def crate_at(sim, x, y):
    w = sim.var("_board_w")
    return sim.byte("_grid", y * w + x) == 2


def player(sim):
    return (sim.var("_player_x"), sim.var("_player_y"))


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sim.var("_level") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("P", 0.6); sim.run(0.6)
lv2 = sim.var("_level")
sim.press("O", 0.6); sim.run(0.6)
check("O/P escolhem a fase no titulo",
      lv2 == 2 and sim.var("_level") == 1
      and sim.var("_game_state") == 0,
      "P->%d O->%d" % (lv2, sim.var("_level")))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("inicio teclado: fase 1, zelador e caixa no lugar",
      sim.var("_game_state") == 2
      and sim.var("_level") == 1
      and player(sim) == (2, 2)
      and crate_at(sim, 3, 2)
      and sim.var("_crates_total") == 1
      and sim.var("_crates_on") == 0
      and sim.var("_moves") == 0
      and sim.var("_control_joystick_mode") == 0,
      "jogador=%s" % (player(sim),))
# movimento nos quatro sentidos e parede que bloqueia
sim.press("O", 0.3); sim.run(0.3)
x1 = sim.var("_player_x")
sim.press("O", 0.3); sim.run(0.5)
blocked = (player(sim) == (1, 2) and sim.var("_msg_id") == 30
           and sim.var("_moves") == 1)
sim.press("P", 0.3); sim.run(0.3)
sim.press("I", 0.3); sim.run(0.3)
y1 = sim.var("_player_y")
sim.press("A", 0.3); sim.run(0.3)
check("O/P/I/A move e parede bloqueia sem contar movimento",
      x1 == 1 and blocked and y1 == 1
      and player(sim) == (2, 2) and sim.var("_moves") == 4,
      "jogador=%s mov=%d" % (player(sim), sim.var("_moves")))
# empurrao: caixa anda, zelador ocupa o lugar dela
sim.press("P", 0.4); sim.run(0.8)
check("P empurra a caixa uma casa",
      player(sim) == (3, 2) and crate_at(sim, 4, 2)
      and sim.var("_moves") == 5 and sim.var("_pushes") == 1
      and sim.var("_crates_on") == 0)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# desfazer devolve caixa e zelador
sim.press("U", 0.5); sim.run(0.8)
check("U desfaz o empurrao",
      player(sim) == (2, 2) and crate_at(sim, 3, 2)
      and sim.var("_moves") == 4 and sim.var("_pushes") == 0
      and sim.var("_msg_id") == 14)
# dois empurroes poem a caixa no ponto e completam a fase
sim.press("P", 0.4); sim.run(0.8)
sim.press("P", 0.4); sim.run(2.0)
check("caixa no ponto completa a fase e pontua",
      sim.var("_level") == 2 and sim.var("_game_state") == 2
      and sim.var("_score") == 1000 - 6 - 2 * 2
      and sim.var("_hi_score") >= sim.var("_score")
      and sim.var("_moves") == 0 and sim.var("_pushes") == 0
      and sim.var("_crates_total") == 2,
      "fase=%d pontos=%d" % (sim.var("_level"),
                             sim.var("_score")))
# recomecar e pular fase
sim.press("P", 0.3); sim.run(0.5)
sim.press("R", 0.6); sim.run(1.0)
check("R recomeca a fase",
      sim.var("_level") == 2 and sim.var("_moves") == 0
      and player(sim) == (2, 3))
sim.press("N", 0.6); sim.run(1.0)
check("N pula para a fase seguinte",
      sim.var("_level") == 3 and sim.var("_game_state") == 2
      and sim.var("_moves") == 0)
sim.press("T", 0.7); sim.run(0.8)
check("T abandona para o titulo", sim.var("_game_state") == 0)
# caixa presa em canto avisa (fase 1 de novo, jogando)
sim.press("O", 0.6); sim.run(0.5)
sim.press("O", 0.6); sim.run(0.5)
sim.press("M", 0.7); sim.run(1.0)
for key in ("I", "P", "A", "O", "A", "P", "P", "P"):
    sim.press(key, 0.35); sim.run(0.6)
check("caixa em canto sem marca avisa que prendeu",
      sim.var("_level") == 1 and crate_at(sim, 6, 3)
      and sim.var("_crates_on") == 0
      and sim.var("_banner_id") == 2
      and sim.var("_msg_id") == 32
      and sim.var("_game_state") == 2,
      "jogador=%s msg=%d" % (player(sim), sim.var("_msg_id")))
sim.press("U", 0.5); sim.run(0.8)
check("U tira a caixa do canto",
      crate_at(sim, 5, 3) and player(sim) == (4, 3))
sim.press("R", 0.6); sim.run(1.0)
check("R restaura a fase 1",
      player(sim) == (2, 2) and crate_at(sim, 3, 2)
      and sim.var("_moves") == 0 and sim.var("_pushes") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.2)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_level") == 1
      and player(joy) == (2, 2)
      and joy.var("_moves") == 0)
joy.press("Q", 0.3); joy.run(0.3)
qy = joy.var("_player_y")
joy.press("I", 0.3); joy.run(0.3)
joy.press("Y", 0.3); joy.run(0.3)
jx = joy.var("_player_x")
joy.press("1", 0.3); joy.run(0.3)
check("joystick Q/I/Y/1 move e volta ao inicio",
      qy == 3 and jx == 1 and player(joy) == (2, 2),
      "qy=%d jx=%d jogador=%s" % (qy, jx, player(joy)))
joy.press("1", 0.4); joy.run(0.8)
check("joystick empurra a caixa",
      player(joy) == (3, 2) and crate_at(joy, 4, 2)
      and joy.var("_pushes") == 1)
joy.press("9", 0.5); joy.run(0.8)
check("fogo do joystick desfaz",
      player(joy) == (2, 2) and crate_at(joy, 3, 2)
      and joy.var("_pushes") == 0)
joy.press("1", 0.4); joy.run(0.8)
joy.press2("I", "9", 0.6); joy.run(1.0)
check("cima+fogo recomeca a fase",
      joy.var("_moves") == 0 and joy.var("_pushes") == 0
      and player(joy) == (2, 2) and crate_at(joy, 3, 2))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
