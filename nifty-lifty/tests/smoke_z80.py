#!/usr/bin/env python3
"""Smoke test do NIFTY LIFTY num emulador Z80.
Troca declarada da sequencia 57: Wonder Boy nao tem
edicao ZX81 confirmada (arcade/SG-1000/Master
System/Game Gear/C64/CPC/ZX Spectrum, Activision
1987) e entra Nifty Lifty (Currys, 1983, ZX81):
correr de borda a borda subindo andares, evitando
elevadores cada vez mais numerosos no meio,
coletando itens, bonus de tempo. Mesmo harness das
sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta $80 simulados,
IRQ 368 Hz, matriz digitada de verdade, mesmo
roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, ajuda, inicio pelo teclado, esquerda/
direita, item, subir andar, elevador tira vida,
topo sobe de nivel, tempo esgotado, fim de jogo;
joystick em maquina fresca (fogo comeca, Q e o
baixo do joystick 1 e nao move - so esq/dir).
Requer z80 e Pillow:
python3 -m venv /tmp/z80venv && pip install z80 pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "nifty-lifty"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/nifty-lifty-sg6-screen.ppm" if SG6 else
    "/tmp/nifty-lifty-mono-screen.ppm" if MONO else
    "/tmp/nifty-lifty-screen.ppm")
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
             "_games", "_lives", "_level",
             "_time_left", "_lift_count", "_px",
             "_floor_no", "_target_dir", "_facing",
             "_last_dir", "_lift_x", "_lift_y",
             "_lift_dir", "_item_x", "_item_on",
             "_items_got", "_floors_climbed",
             "_deaths", "_levels_done",
             "_pause_timer", "_end_reason",
             "_frame_no", "_control_joystick_mode",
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


def hold(sim, ch, sec=0.6):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(0.05)


def tap(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.8)
    sim.pressed[line] &= ~mask
    sim.run(2.2)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF

def park_lifts(sim):
    # elevadores longe do jogador p/ testes dirigidos
    for i in range(5):
        poke_arr(sim, "_lift_x", i, 29)
        poke_arr(sim, "_lift_y", i, 5)
    sim.poke("_pause_timer", 0)


sim = Sim()
sim.run(3.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/nifty-lifty-title.ppm", PREVIEW_TITLE)
tap(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_lives") == 3
      and sim.var("_lift_count") == 2
      and sim.var("_floor_no") == 0,
      "lifts=%d time=%d" % (sim.var("_lift_count"),
                            sim.var("_time_left")))
sim.run(2.0)
park_lifts(sim)
px0 = sim.var("_px")
hold(sim, "P", 1.2)
check("tecla P corre p/ direita",
      sim.var("_px") > px0 + 5
      and sim.var("_last_dir") in (0, 1),
      "px %d->%d" % (px0, sim.var("_px")))
px1 = sim.var("_px")
hold(sim, "O", 1.2)
check("tecla O corre p/ esquerda",
      sim.var("_px") < px1 - 5,
      "px %d->%d" % (px1, sim.var("_px")))
# item do andar: poe o item na frente e anda ate ele
park_lifts(sim)
sim.poke("_px", 10)
poke_arr(sim, "_item_x", 0, 16)
poke_arr(sim, "_item_on", 0, 1)
got0 = sim.var("_items_got")
score0 = sim.var("_score")
hold(sim, "P", 1.0)
check("pega item vale 50",
      sim.var("_items_got") == got0 + 1
      and sim.var("_score") >= score0 + 50,
      "got=%d score=%d" % (sim.var("_items_got"),
                           sim.var("_score")))
# subir de andar chegando na seta da direita
park_lifts(sim)
sim.poke("_px", 54)
sim.poke("_floor_no", 0)
sim.poke("_target_dir", 1)
climb0 = sim.var("_floors_climbed")
hold(sim, "P", 1.0)
sim.run(1.5)
check("chegar na seta sobe andar",
      sim.var("_floor_no") == 1
      and sim.var("_target_dir") == -1
      and sim.var("_floors_climbed") == climb0 + 1,
      "floor=%d target=%d px=%d pause=%d lives=%d"
      % (sim.var("_floor_no"), sim.var("_target_dir"),
         sim.var("_px"), sim.var("_pause_timer"),
         sim.var("_lives")))
# redesenho completo p/ preview limpo (sem rastro
# dos teleportes dirigidos do roteiro)
poke_arr(sim, "_lift_x", 0, 13)
poke_arr(sim, "_lift_y", 0, 20)
poke_arr(sim, "_lift_x", 1, 45)
poke_arr(sim, "_lift_y", 1, 12)
sim.poke("_pause_timer", 1)
sim.run(1.5)
sim.poke("_pause_timer", 9999)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.poke("_pause_timer", 0)
# elevador pega: cabine em cima do jogador
lives0 = sim.var("_lives")
deaths0 = sim.var("_deaths")
for _try in range(8):
    if sim.var("_deaths") > deaths0:
        break
    park_lifts(sim)
    sim.poke("_floor_no", 0)
    sim.poke("_target_dir", 1)
    sim.poke("_px", 30)
    poke_arr(sim, "_lift_x", 0, 29)
    poke_arr(sim, "_lift_y", 0, 40)
    sim.run(1.0)
check("elevador tira vida",
      sim.var("_deaths") == deaths0 + 1
      and sim.var("_lives") == lives0 - 1,
      "lives=%d deaths=%d" % (sim.var("_lives"),
                              sim.var("_deaths")))
# topo: ultimo andar + seta = nivel novo com mais lifts
park_lifts(sim)
sim.poke("_floor_no", 7)
sim.poke("_target_dir", 1)
sim.poke("_px", 54)
level0 = sim.var("_level")
score0 = sim.var("_score")
hold(sim, "P", 1.2)
sim.run(1.5)
check("topo sobe de nivel c/ bonus",
      sim.var("_level") == level0 + 1
      and sim.var("_levels_done") >= 1
      and sim.var("_lift_count") == 3
      and sim.var("_score") > score0 + 500,
      "level=%d lifts=%d score=%d"
      % (sim.var("_level"), sim.var("_lift_count"),
         sim.var("_score")))
# tempo esgotado tira vida
park_lifts(sim)
lives0 = sim.var("_lives")
sim.poke("_time_left", 1)
for _try in range(6):
    if sim.var("_lives") != lives0:
        break
    sim.run(2.0)
check("tempo esgotado tira vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_end_reason") == 2,
      "lives=%d reason=%d" % (sim.var("_lives"),
                              sim.var("_end_reason")))
# fim de jogo na ultima vida
for _try in range(8):
    if sim.var("_game_state") == 4:
        break
    park_lifts(sim)
    sim.poke("_lives", 1)
    sim.poke("_floor_no", 0)
    sim.poke("_target_dir", 1)
    sim.poke("_px", 30)
    poke_arr(sim, "_lift_x", 0, 29)
    poke_arr(sim, "_lift_y", 0, 40)
    sim.run(1.0)
check("fim de jogo", sim.var("_game_state") == 4,
      "state=%d score=%d" % (sim.var("_game_state"),
                             sim.var("_score")))
check("recorde espelhado",
      sim.var("_hi_score") == sim.var("_score"))
tap(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca; so esq/dir
sim = Sim()
sim.run(3.0)
tap(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sim.run(2.0)
park_lifts(sim)
px0 = sim.var("_px")
hold(sim, "1", 1.2)
check("joystick direita", sim.var("_px") > px0 + 5,
      "px %d->%d" % (px0, sim.var("_px")))
px1 = sim.var("_px")
hold(sim, "Y", 1.2)
check("joystick esquerda", sim.var("_px") < px1 - 5,
      "px %d->%d" % (px1, sim.var("_px")))
floor0 = sim.var("_floor_no")
hold(sim, "Q", 0.8)
check("joystick baixo (Q) nao muda andar",
      sim.var("_floor_no") == floor0)
hold(sim, "I", 0.8)
check("joystick cima nao muda andar",
      sim.var("_floor_no") == floor0)
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
