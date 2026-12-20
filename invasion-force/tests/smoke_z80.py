#!/usr/bin/env python3
"""Smoke test do binario do INVASION FORCE num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (invasion-force, porta 0x98), fiel monocromatica RG6/HGR
256x192 (invasion-force-mono, porta 0x9E) e blocos SG6 64x48
(invasion-force-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, D alterna o nivel 1/2,
inicio pelo teclado com 6 bombardeiros e nave-mae, campo
deslizando, movimentos O/P, tiro que fura celula solida
por 10, tiro em celula escura que repara a nave-mae, tiro
pelo buraco que abate bombardeiro por 1000 e solta
fragmentos, fragmento abatido por 100, bomba barrada pelo
campo, bomba que mata, fragmento que mata, tiro que fere
a nave-mae, nave-mae destruida fechando a onda com bonus,
onda seguinte, pausa, fim de jogo, abandono com T e, em
maquina fresca, inicio pelo fogo com rumos e tiro do
joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "invasion-force"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/invasion-force-sg6-screen.ppm" if SG6 else
    "/tmp/invasion-force-mono-screen.ppm" if MONO else
    "/tmp/invasion-force-screen.ppm")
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
for name in ("_game_state", "_level", "_difficulty", "_lives",
             "_score", "_hi_score", "_px", "_py", "_kills",
             "_deaths", "_completed", "_paused",
             "_shots_fired", "_bombers_alive",
             "_bombers_initial", "_moth_x", "_moth_dir",
             "_moth_hp", "_moth_hp_max", "_moth_alive",
             "_field_shift", "_field_dir", "_field_holes",
             "_field_blocks", "_repairs", "_frag_kills",
             "_bonus", "_grace_timer", "_frame_no",
             "_bx", "_by", "_balive", "_bvx", "_field_cell",
             "_bomb_active", "_bomb_x", "_bomb_y",
             "_frag_active", "_frag_x", "_frag_y", "_frag_vx",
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


def calm(sim):
    for i in range(6):
        sim.poke_idx("_balive", i, 0)
        sim.poke_idx("_bvx", i, 0)
        sim.poke_idx("_bomb_active", i, 0)
    for i in range(8):
        sim.poke_idx("_frag_active", i, 0)
    sim.poke("_grace_timer", 999)
    sim.poke("_field_dir", 0)
    sim.poke("_field_shift", 0)
    sim.poke("_moth_dir", 0)
    sim.poke("_moth_x", 64)


def hold(sim, chars, sec):
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask
    sim.run(sec)
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] = 0


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def set_field(sim, idx, val):
    sim.poke_idx("_field_cell", idx, val)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sim.var("_difficulty") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("D"); sim.run(1.0)
check("D sobe para nivel 2", sim.var("_difficulty") == 2
      and sim.var("_game_state") == 0)
sim.press("D"); sim.run(1.0)
check("D volta ao nivel 1", sim.var("_difficulty") == 1)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado: 6 bombardeiros e nave-mae",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_px") == 64
      and sim.var("_bombers_initial") == 6
      and sim.var("_bombers_alive") == 6
      and sim.var("_moth_alive") == 1
      and sim.var("_moth_hp") == sim.var("_moth_hp_max")
      and sim.var("_moth_hp_max") == 10
      and sim.var("_bonus") == 2000
      and sim.var("_control_joystick_mode") == 0,
      "hp=%d/%d" % (sim.var("_moth_hp"),
                    sim.var("_moth_hp_max")))
save_images(sim, PPM, PREVIEW)
shift0 = sim.var("_field_shift")
sim.run(4.0)
check("campo desliza", sim.var("_field_shift") != shift0,
      "shift=%d" % sim.var("_field_shift"))
calm(sim)
sim.poke("_px", 64)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 64, "px=%d" % sim.var("_px"))
sim.poke("_px", 64)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 64, "px=%d" % sim.var("_px"))
# tiro fura celula solida por 10 (px=64, shift=0 -> celula 8)
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 1)
score0 = sim.var("_score")
sim.press("M", 0.3); sim.run(4.0)
check("tiro fura o campo por 10",
      sim.var_idx("_field_cell", 8) == 0
      and sim.var("_score") == score0 + 10
      and sim.var("_shots_fired") >= 1,
      "score=%d" % sim.var("_score"))
# tiro em celula escura repara a nave-mae
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 2)
sim.poke("_moth_hp", 5)
rep0 = sim.var("_repairs"); score0 = sim.var("_score")
sim.press("M", 0.3); sim.run(4.0)
check("celula escura repara a nave-mae",
      sim.var("_moth_hp") == 6
      and sim.var("_repairs") == rep0 + 1
      and sim.var_idx("_field_cell", 8) == 1
      and sim.var("_score") == score0,
      "hp=%d" % sim.var("_moth_hp"))
# tiro pelo buraco abate bombardeiro por 1000 e solta fragmentos
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 0)
sim.poke_idx("_bx", 0, 64); sim.poke_idx("_by", 0, 74)
sim.poke_idx("_balive", 0, 1)
sim.poke_idx("_bx", 1, 22); sim.poke_idx("_by", 1, 58)
sim.poke_idx("_balive", 1, 1)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
sim.press("M", 0.3)
frags = 0
for _ in range(20):
    sim.run(0.25)
    frags = max(frags,
                sum(sim.var_idx("_frag_active", i)
                    for i in range(8)))
check("bombardeiro pelo buraco vale 1000",
      sim.var_idx("_balive", 0) == 0
      and sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 1000,
      "score=%d" % sim.var("_score"))
check("fragmentos soltos", frags >= 1, "frags=%d" % frags)
# fragmento abatido vale 100
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 0)
sim.poke_idx("_frag_active", 0, 1)
sim.poke_idx("_frag_x", 0, 64); sim.poke_idx("_frag_y", 0, 130)
sim.poke_idx("_frag_vx", 0, 0)
score0 = sim.var("_score"); fk0 = sim.var("_frag_kills")
sim.press("M", 0.3); sim.run(3.5)
check("fragmento abatido vale 100",
      sim.var_idx("_frag_active", 0) == 0
      and sim.var("_frag_kills") == fk0 + 1
      and sim.var("_score") == score0 + 100,
      "score=%d" % sim.var("_score"))
# bomba barrada pelo campo abre buraco
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 1)
sim.poke_idx("_bomb_active", 0, 1)
sim.poke_idx("_bomb_x", 0, 64); sim.poke_idx("_bomb_y", 0, 80)
lives0 = sim.var("_lives"); blocks0 = sim.var("_field_blocks")
sim.run(2.0)
check("bomba barrada pelo campo",
      sim.var_idx("_bomb_active", 0) == 0
      and sim.var_idx("_field_cell", 8) == 0
      and sim.var("_field_blocks") == blocks0 + 1
      and sim.var("_lives") == lives0)
# bomba pelo buraco mata e relanca a onda
calm(sim)
sim.poke("_px", 64)
sim.poke_idx("_bomb_active", 0, 1)
sim.poke_idx("_bomb_x", 0, 64); sim.poke_idx("_bomb_y", 0, 150)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(2.0); wait_game(sim)
check("bomba mata e relanca a onda",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_level") == 1 and sim.var("_px") == 64
      and sim.var("_bombers_alive") == 6
      and sim.var("_moth_hp") == sim.var("_moth_hp_max"),
      "lives=%d" % sim.var("_lives"))
# fragmento que toca a base mata
calm(sim)
sim.poke("_px", 64)
sim.poke_idx("_frag_active", 0, 1)
sim.poke_idx("_frag_x", 0, 64); sim.poke_idx("_frag_y", 0, 150)
sim.poke_idx("_frag_vx", 0, 0)
lives0 = sim.var("_lives")
sim.run(3.0); wait_game(sim)
check("fragmento mata no contato",
      sim.var("_lives") == lives0 - 1
      and sim.var("_level") == 1,
      "lives=%d" % sim.var("_lives"))
# tiro pelo buraco fere a nave-mae
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 0)
sim.poke("_moth_hp", 3); sim.poke("_moth_hp_max", 10)
sim.press("M", 0.3); sim.run(5.0)
check("tiro fere a nave-mae", sim.var("_moth_hp") == 2
      and sim.var("_moth_alive") == 1,
      "hp=%d" % sim.var("_moth_hp"))
# destruir a nave-mae fecha a onda com bonus
calm(sim)
sim.poke("_px", 64)
set_field(sim, 8, 0)
sim.poke("_moth_hp", 1); sim.poke("_bonus", 1500)
# bombardeiro vivo longe: bonus nao decai durante o tiro
sim.poke_idx("_bx", 1, 22); sim.poke_idx("_by", 1, 58)
sim.poke_idx("_balive", 1, 1)
score0 = sim.var("_score"); comp0 = sim.var("_completed")
level0 = sim.var("_level")
sim.press("M", 0.3); sim.run(5.0)
check("nave-mae destruida fecha a onda com bonus",
      sim.var("_moth_alive") == 0
      and sim.var("_completed") == comp0 + 1
      and sim.var("_score") == score0 + 1500
      and sim.var("_level") == level0 + 1
      and sim.var("_game_state") == 4,
      "score=%d level=%d" % (sim.var("_score"),
                             sim.var("_level")))
sim.run(3.0); wait_game(sim)
check("onda seguinte relanca",
      sim.var("_game_state") == 2
      and sim.var("_bombers_alive") == 6
      and sim.var("_moth_alive") == 1
      and sim.var("_moth_hp_max") == 12,
      "hpmax=%d" % sim.var("_moth_hp_max"))
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim)
sim.poke("_lives", 1); sim.poke("_px", 64)
sim.poke_idx("_bomb_active", 0, 1)
sim.poke_idx("_bomb_x", 0, 64); sim.poke_idx("_bomb_y", 0, 150)
sim.run(3.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_bombers_alive") == 6)
calm(sim2)
sim2.poke("_px", 64)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 64,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 64)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 64,
      "px=%d" % sim2.var("_px"))
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick atira", sim2.var("_shots_fired") >= 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
