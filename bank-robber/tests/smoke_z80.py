#!/usr/bin/env python3
"""Smoke test do BANK ROBBER num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro: titulo,
densidade 1-3, ajuda, teclado correndo a rua, pausa,
travessia banco->casa duas vezes (nivel sobe), porta
fechada bloqueando, tijolo/pilula/meteorito forcados
por poke para encurtar a queda, morte, fim de jogo e
joystick (Q = baixo). Nas travessias a chuva e limpa
por poke a cada passo para o roteiro ser deterministico;
os objetos sao testados separadamente.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bank-robber"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bank-robber-sg6-screen.ppm" if SG6 else
    "/tmp/bank-robber-mono-screen.ppm" if MONO else
    "/tmp/bank-robber-screen.ppm")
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
             "_lives", "_level", "_cash", "_carrying",
             "_player_x", "_paused", "_frame_no",
             "_density", "_last_input", "_bank_open",
             "_house_open", "_deaths", "_bricks_caught",
             "_pills_caught", "_meteors_hit", "_games",
             "_msg_id", "_shield_hp", "_obj_alive",
             "_obj_type", "_obj_x", "_obj_y",
             "_spawn_timer", "_fall_timer",
             "_freeze_timer", "_bank_timer",
             "_house_timer", "_control_joystick_mode",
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

    def var_idx(self, name, idx):
        return self.m.memory[symbols[name] + idx]


    def poke_idx(self, name, idx, value):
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


def clear_objects(sim):
    for i in range(12):
        sim.poke_idx("_obj_alive", i, 0)
    sim.poke("_spawn_timer", 0)


def hold_until(sim, ch, cond, limit=160):
    line, mask = KEY_POS[ch]
    for _ in range(limit):
        if cond():
            break
        clear_objects(sim)
        sim.pressed[line] |= mask
        sim.run(0.15)
        sim.pressed[line] = 0
    sim.run(0.2)
    return cond()


def force_obj(sim, typ, x, y):
    clear_objects(sim)
    sim.poke_idx("_obj_alive", 0, 1)
    sim.poke_idx("_obj_type", 0, typ)
    sim.poke_idx("_obj_x", 0, x)
    sim.poke_idx("_obj_y", 0, y)
    sim.poke("_fall_timer", 0)
    sim.poke("_freeze_timer", 0)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("1", 0.6); sim.run(0.6)
d1 = sim.var("_density")
sim.press("3", 0.6); sim.run(0.6)
d3 = sim.var("_density")
sim.press("1", 0.6); sim.run(0.6)
check("densidade selecionavel 1 a 3",
      d1 == 1 and d3 == 3 and sim.var("_density") == 1,
      "%d/%d/%d" % (d1, d3, sim.var("_density")))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("inicio teclado: casa, 3 vidas, nivel 1, sem dinheiro",
      sim.var("_game_state") == 2 and sim.var("_lives") == 3
      and sim.var("_level") == 1 and sim.var("_cash") == 0
      and sim.var("_carrying") == 0
      and sim.var("_player_x") == 27
      and sim.var("_control_joystick_mode") == 0,
      "estado=%d vd=%d nv=%d x=%d" % (
          sim.var("_game_state"), sim.var("_lives"),
          sim.var("_level"), sim.var("_player_x")))
check("O corre para a esquerda",
      hold_until(sim, "O", lambda: sim.var("_player_x") <= 20),
      "x=%d" % sim.var("_player_x"))
check("P corre para a direita",
      hold_until(sim, "P", lambda: sim.var("_player_x") >= 24),
      "x=%d" % sim.var("_player_x"))
sim.press("\n", 0.7); sim.run(0.6)
x0 = sim.var("_player_x")
sim.run(0.8)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_player_x") == x0)
sim.press("\n", 0.7); sim.run(0.6)
check("ENTER retoma", sim.var("_paused") == 0)
# travessia completa: banco (porta aberta) -> casa
sim.poke("_bank_open", 1); sim.poke("_bank_timer", 10000)
sim.poke("_house_open", 1); sim.poke("_house_timer", 10000)
check("chega ao banco e pega o dinheiro",
      hold_until(sim, "O", lambda: sim.var("_carrying") == 1),
      "x=%d carregando=%d" % (sim.var("_player_x"),
                              sim.var("_carrying")))
hold_until(sim, "P", lambda: sim.var("_player_x") >= 19)
# objetos forcados so para a foto de jogo
sim.poke_idx("_obj_alive", 0, 1); sim.poke_idx("_obj_type", 0, 0)
sim.poke_idx("_obj_x", 0, 10); sim.poke_idx("_obj_y", 0, 70)
sim.poke_idx("_obj_alive", 1, 1); sim.poke_idx("_obj_type", 1, 1)
sim.poke_idx("_obj_x", 1, 20); sim.poke_idx("_obj_y", 1, 92)
sim.poke_idx("_obj_alive", 2, 1); sim.poke_idx("_obj_type", 2, 2)
sim.poke_idx("_obj_x", 2, 24); sim.poke_idx("_obj_y", 2, 60)
sim.run(0.3)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
check("leva o dinheiro para casa (+100)",
      hold_until(sim, "P", lambda: sim.var("_cash") == 1)
      and sim.var("_score") == 100
      and sim.var("_carrying") == 0,
      "cash=%d sc=%d" % (sim.var("_cash"), sim.var("_score")))
# segunda viagem sobe de nivel
hold_until(sim, "O", lambda: sim.var("_carrying") == 1)
hold_until(sim, "P", lambda: sim.var("_cash") == 2)
check("segunda entrega sobe de nivel",
      sim.var("_cash") == 2 and sim.var("_level") == 2
      and sim.var("_score") == 200,
      "cash=%d nv=%d sc=%d" % (sim.var("_cash"),
                               sim.var("_level"),
                               sim.var("_score")))
# porta fechada nao deixa pegar
sim.poke("_bank_open", 0); sim.poke("_bank_timer", 10000)
hold_until(sim, "O", lambda: sim.var("_player_x") <= 4)
sim.run(0.8)
check("porta do banco fechada bloqueia",
      sim.var("_carrying") == 0 and sim.var("_msg_id") == 94,
      "x=%d msg=%d" % (sim.var("_player_x"), sim.var("_msg_id")))
sim.poke("_bank_open", 1); sim.poke("_bank_timer", 10000)
sim.run(0.8)
check("porta aberta libera o dinheiro",
      sim.var("_carrying") == 1)
hold_until(sim, "P", lambda: sim.var("_player_x") >= 16)
# tijolo repara o escudo mais fraco (forcado)
sim.poke_idx("_shield_hp", 0, 1)
force_obj(sim, 1, sim.var("_player_x"), 138)
sim.run(2.5)
check("tijolo apanhado repara escudo",
      sim.var("_bricks_caught") >= 1
      and sim.var_idx("_shield_hp", 0) == 2,
      "tijolos=%d escudo=%d" % (sim.var("_bricks_caught"),
                                sim.var_idx("_shield_hp", 0)))
# pilula da vida extra (forcada)
vd0 = sim.var("_lives")
force_obj(sim, 2, sim.var("_player_x"), 138)
sim.run(2.5)
check("pilula da vida extra",
      sim.var("_pills_caught") >= 1
      and sim.var("_lives") == vd0 + 1,
      "vd %d->%d" % (vd0, sim.var("_lives")))
# meteorito bate no escudo (forcado)
hp0 = sim.var_idx("_shield_hp", 0)
force_obj(sim, 0, 10, 110)
sim.run(3.5)
check("meteorito danifica o escudo",
      sim.var_idx("_shield_hp", 0) == hp0 - 1,
      "escudo %d->%d" % (hp0, sim.var_idx("_shield_hp", 0)))
# meteorito na cabeca tira vida (forcado; fora do escudo)
hold_until(sim, "P", lambda: sim.var("_player_x") >= 19)
vd0 = sim.var("_lives")
force_obj(sim, 0, sim.var("_player_x"), 138)
sim.run(2.5)
check("meteorito tira vida e larga o dinheiro",
      sim.var("_lives") == vd0 - 1 and sim.var("_deaths") >= 1
      and sim.var("_carrying") == 0
      and sim.var("_player_x") == 27,
      "vd %d->%d x=%d" % (vd0, sim.var("_lives"),
                          sim.var("_player_x")))
sim.run(1.5)
sim.poke("_lives", 1)
force_obj(sim, 0, sim.var("_player_x"), 138)
sim.run(2.5)
check("sem vidas e fim de jogo com classificacao",
      sim.var("_game_state") == 4 and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "sc=%d recorde=%d cash=%d" % (sim.var("_score"),
                                    sim.var("_hi_score"),
                                    sim.var("_cash")))
for _ in range(6):
    sim.press("M", 0.5); sim.run(0.5)
    if sim.var("_game_state") == 0:
        break
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("nova partida", sim.var("_game_state") == 2
      and sim.var("_lives") == 3 and sim.var("_cash") == 0
      and sim.var("_level") == 1)
sim.press("T", 0.7); sim.run(0.8)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.2)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3)
check("joystick esquerda",
      hold_until(joy, "Y", lambda: joy.var("_player_x") <= 20),
      "x=%d" % joy.var("_player_x"))
check("joystick direita",
      hold_until(joy, "1", lambda: joy.var("_player_x") >= 24),
      "x=%d" % joy.var("_player_x"))
line, mask = KEY_POS["Q"]
joy.pressed[line] |= mask
joy.run(0.5)
down_bit = joy.var("_last_input") & 4
joy.pressed[line] = 0
joy.run(0.3)
check("joystick desce (Q) lido na matriz", down_bit != 0,
      "input=%d" % joy.var("_last_input"))
line, mask = KEY_POS["I"]
joy.pressed[line] |= mask
joy.run(0.5)
up_bit = joy.var("_last_input") & 8
joy.pressed[line] = 0
joy.run(0.3)
check("joystick sobe lido na matriz", up_bit != 0)
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
