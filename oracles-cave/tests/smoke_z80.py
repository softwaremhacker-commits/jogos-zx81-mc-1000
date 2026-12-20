#!/usr/bin/env python3
"""Smoke test do binario do ORACLES CAVE num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (oracles-cave, porta 0x98), fiel monocromatica RG6/HGR
256x192 (oracles-cave-mono, porta 0x9E) e blocos SG6 64x48
(oracles-cave-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, escolha da missao, ajuda e volta, inicio
pelo teclado, movimentos O/P/I/Q e parede, tesouro, comida,
ataque que fere e mata, monstro que fere, descanso, escada
que desce e sobe, espada, monstro da missao e seu tesouro,
Oraculo selado e desselado, saida e vitoria, prazo de cinco
dias, pausa, fim de jogo, abandono com T e, em maquina
fresca, inicio pelo fogo com rumos e ataque do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "oracles-cave"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/oracles-cave-sg6-screen.ppm" if SG6 else
    "/tmp/oracles-cave-mono-screen.ppm" if MONO else
    "/tmp/oracles-cave-screen.ppm")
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
for name in ("_game_state", "_level", "_score",
             "_hi_score", "_px", "_py", "_facing",
             "_energy", "_wounds", "_weapons", "_treasure",
             "_quest", "_quest_done", "_oracle_dead", "_won",
             "_kills", "_deaths", "_completed", "_paused",
             "_day", "_hour", "_monsters_alive", "_rests",
             "_attacks", "_pickups", "_frame_no",
             "_mx", "_my", "_malive", "_mkind", "_mhp",
             "_cave", "_control_joystick_mode",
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


def place(sim, cx, cy, facing=0):
    sim.poke("_px", cx * 8 + 4)
    sim.poke("_py", 16 + cy * 8 + 4)
    sim.poke("_facing", facing)


def calm(sim):
    for i in range(8):
        sim.poke_idx("_malive", i, 0)
    sim.poke("_monsters_alive", 0)
    sim.poke("_energy", 12)
    sim.poke("_wounds", 0)
    sim.poke("_day", 1)
    sim.poke("_hour", 0)


def set_monster(sim, i, cx, cy, kind, hp):
    sim.poke_idx("_malive", i, 1)
    sim.poke_idx("_mx", i, cx)
    sim.poke_idx("_my", i, cy)
    sim.poke_idx("_mkind", i, kind)
    sim.poke_idx("_mhp", i, hp)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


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
sim.press("2"); sim.run(1.0)
check("tecla 2 escolhe a aranha", sim.var("_quest") == 1)
sim.press("P"); sim.run(1.0)
check("P gira a missao", sim.var("_quest") == 2)
sim.press("O"); sim.run(1.0)
check("O volta a missao", sim.var("_quest") == 1)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado nivel 1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_energy") == 12 and sim.var("_treasure") == 0
      and sim.var("_quest") == 1
      and sim.var("_monsters_alive") >= 3
      and sim.var("_control_joystick_mode") == 0,
      "monstros=%d" % sim.var("_monsters_alive"))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
calm(sim)
place(sim, 5, 2)
px0 = sim.var("_px")
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < px0
      and sim.var("_facing") == 1, "px=%d" % sim.var("_px"))
place(sim, 5, 2)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > px0
      and sim.var("_facing") == 0, "px=%d" % sim.var("_px"))
place(sim, 5, 3)
py0 = sim.var("_py")
sim.press("I", 0.3)
check("I sobe", sim.var("_py") < py0
      and sim.var("_facing") == 2, "py=%d" % sim.var("_py"))
place(sim, 5, 3)
sim.press("Q", 0.3)
check("Q desce", sim.var("_py") > py0
      and sim.var("_facing") == 3, "py=%d" % sim.var("_py"))
place(sim, 1, 1)
sim.press("O", 0.8)
check("parede bloqueia", sim.var("_px") >= 11
      and sim.var("_px") // 8 == 1, "px=%d" % sim.var("_px"))
# tesouro do nivel 1 em (4,2), comida em (7,3)
place(sim, 4, 2); sim.run(1.0)
check("tesouro coletado", sim.var("_treasure") >= 5
      and sim.var("_pickups") >= 1 and sim.var("_score") > 0,
      "tesouro=%d" % sim.var("_treasure"))
sim.poke("_energy", 5)
place(sim, 7, 3); sim.run(1.0)
check("comida restaura energia", sim.var("_energy") == 9,
      "ene=%d" % sim.var("_energy"))
# monstro adjacente fere; ataque fere e mata
calm(sim)
sim.poke("_weapons", 3)
set_monster(sim, 0, 6, 2, 1, 4)
place(sim, 5, 2, 0)
sim.run(1.0)
check("monstro adjacente fere", sim.var("_wounds") >= 1
      and sim.var("_energy") <= 11,
      "fer=%d" % sim.var("_wounds"))
set_monster(sim, 0, 6, 2, 1, 4)
place(sim, 5, 2, 0)
kills0 = sim.var("_kills"); score0 = sim.var("_score")
sim.press("M", 0.3); sim.run(0.5)
check("ataque fere o monstro",
      sim.var_idx("_mhp", 0) < 4 or sim.var_idx("_malive", 0) == 0,
      "hp=%d" % sim.var_idx("_mhp", 0))
for _ in range(3):
    if sim.var_idx("_malive", 0) == 0:
        break
    set_monster(sim, 0, 6, 2, 1, sim.var_idx("_mhp", 0) or 1)
    place(sim, 5, 2, 0)
    sim.press("M", 0.3); sim.run(0.5)
check("ataque mata e pontua", sim.var_idx("_malive", 0) == 0
      and sim.var("_kills") > kills0
      and sim.var("_score") >= score0,
      "kills=%d" % sim.var("_kills"))
# descanso: +energia, -ferimento, +1 hora
calm(sim)
sim.poke("_energy", 5); sim.poke("_wounds", 2)
sim.poke("_hour", 10)
place(sim, 5, 2)
sim.press("R", 0.3); sim.run(0.5)
check("R descansa 1 hora", sim.var("_rests") >= 1
      and sim.var("_energy") >= 7 and sim.var("_wounds") == 1
      and sim.var("_hour") >= 11,
      "ene=%d hora=%d" % (sim.var("_energy"), sim.var("_hour")))
# escada desce ao nivel 2, espada, sobe de volta
calm(sim)
place(sim, 14, 18); sim.run(4.0)
check("escada desce ao nivel 2", sim.var("_level") == 2
      and sim.var("_px") // 8 == 1,
      "nivel=%d" % sim.var("_level"))
calm(sim)
sim.poke("_weapons", 1)
place(sim, 8, 17); sim.run(1.0)
check("espada sobe a arma", sim.var("_weapons") == 3,
      "arm=%d" % sim.var("_weapons"))
calm(sim)
place(sim, 1, 1); sim.run(4.0)
check("escada sobe ao nivel 1", sim.var("_level") == 1
      and sim.var("_px") // 8 == 14,
      "nivel=%d" % sim.var("_level"))
# ate o nivel 3: monstro da missao (aranha) e seu tesouro
calm(sim); place(sim, 5, 2); sim.run(0.5)
place(sim, 14, 18); sim.run(4.0)
calm(sim); place(sim, 14, 18); sim.run(4.0)
check("chega ao nivel 3", sim.var("_level") == 3
      and sim.var_idx("_malive", 6) == 1
      and sim.var_idx("_mkind", 6) == 9,
      "nivel=%d" % sim.var("_level"))
calm(sim)
set_monster(sim, 6, 8, 9, 9, sim.var_idx("_mhp", 6) or 6)
sim.poke("_weapons", 5)
for _ in range(4):
    if sim.var_idx("_malive", 6) == 0:
        break
    set_monster(sim, 6, 8, 9, 9, sim.var_idx("_mhp", 6) or 1)
    place(sim, 7, 9, 0)
    sim.press("M", 0.3); sim.run(0.5)
check("monstro da missao derrotado",
      sim.var_idx("_malive", 6) == 0
      and sim.var_idx("_cave", 9 * 16 + 8) == 8,
      "alive=%d hp=%d mx=%d my=%d px=%d py=%d facing=%d atk=%d"
      % (sim.var_idx("_malive", 6), sim.var_idx("_mhp", 6),
         sim.var_idx("_mx", 6), sim.var_idx("_my", 6),
         sim.var("_px"), sim.var("_py"), sim.var("_facing"),
         sim.var("_attacks")))
place(sim, 8, 9); sim.run(1.0)
check("tesouro da missao recuperado",
      sim.var("_quest_done") == 1)
# nivel 4: Oraculo selado sem 40, desselado com 40+missao
calm(sim); place(sim, 14, 18); sim.run(4.0)
check("chega ao nivel 4 com Oraculo", sim.var("_level") == 4
      and sim.var_idx("_malive", 7) == 1
      and sim.var_idx("_mkind", 7) == 10)
calm(sim)
set_monster(sim, 7, 8, 3, 10, 16)
sim.poke("_treasure", 30)
sim.poke("_quest_done", 1)
sim.poke("_weapons", 5)
place(sim, 7, 3, 0)
sim.press("M", 0.3); sim.run(0.5)
check("Oraculo selado sem 40 de tesouro",
      sim.var_idx("_mhp", 7) == 16
      and sim.var_idx("_malive", 7) == 1)
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.poke("_treasure", 45)
for _ in range(6):
    if sim.var_idx("_malive", 7) == 0:
        break
    set_monster(sim, 7, 8, 3, 10, sim.var_idx("_mhp", 7) or 1)
    place(sim, 7, 3, 0)
    sim.press("M", 0.3); sim.run(0.5)
check("Oraculo derrotado com 40+missao",
      sim.var_idx("_malive", 7) == 0
      and sim.var("_oracle_dead") == 1)
comp0 = sim.var("_completed")
place(sim, 14, 2); sim.run(4.0)
check("saida aberta: vitoria", sim.var("_game_state") == 3
      and sim.var("_won") == 1
      and sim.var("_completed") == comp0 + 1
      and sim.var("_hi_score") >= sim.var("_score"))
sim.press("M"); sim.run(1.0)
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
# prazo de cinco dias
sim.press("M"); sim.run(2.0); wait_game(sim)
calm(sim)
sim.poke("_day", 5); sim.poke("_hour", 23)
deaths0 = sim.var("_deaths")
place(sim, 5, 2)
sim.press("R", 0.3); sim.run(1.0)
check("cinco dias acabam: fim", sim.var("_game_state") == 3
      and sim.var("_won") == 0
      and sim.var("_deaths") == deaths0 + 1,
      "dia=%d" % sim.var("_day"))
sim.press("M"); sim.run(1.0)
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
# morte por ferimentos
sim.press("M"); sim.run(2.0); wait_game(sim)
calm(sim)
sim.poke("_wounds", 7)
set_monster(sim, 0, 6, 2, 1, 4)
place(sim, 5, 2, 0)
sim.run(2.0)
check("oitavo ferimento mata", sim.var("_game_state") == 3
      and sim.var("_won") == 0,
      "fer=%d" % sim.var("_wounds"))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e ataca
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level") == 1)
calm(sim2)
place(sim2, 5, 2)
px0 = sim2.var("_px")
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < px0)
place(sim2, 5, 2)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > px0)
place(sim2, 5, 3)
py0 = sim2.var("_py")
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_py") < py0)
place(sim2, 5, 3)
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_py") > py0)
calm(sim2)
sim2.poke("_weapons", 3)
set_monster(sim2, 0, 6, 2, 1, 4)
place(sim2, 5, 2, 0)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick ataca",
      sim2.var_idx("_mhp", 0) < 4
      or sim2.var_idx("_malive", 0) == 0,
      "hp=%d" % sim2.var_idx("_mhp", 0))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
