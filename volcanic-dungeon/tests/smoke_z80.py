#!/usr/bin/env python3
"""Smoke test do VOLCANIC DUNGEON MC-1000 (ver roteiro no fim).
Mesma simulacao das sequencias anteriores: binario em 0x0100,
entrada 0x0200, AY com reg7 comecando errado de proposito
(sem reescrever a cada varredura nenhuma tecla aparece),
matriz completa, interrupt 368 Hz, VRAM 0x8000, variantes
CG6/RG6/SG6 detectadas pelo nome (SG6 renderizado pelo
datasheet do MC6847; EMU1000 nao renderiza SG6).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "volcanic-dungeon"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/volcanic-dungeon-sg6-screen.ppm" if SG6 else
    "/tmp/volcanic-dungeon-mono-screen.ppm" if MONO else
    "/tmp/volcanic-dungeon-screen.ppm")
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
for name in ("_game_state", "_room", "_prev_room", "_moves",
             "_score", "_hi_score", "_wins", "_hp", "_water",
             "_carried", "_sel_idx", "_msg", "_dead_reason",
             "_monster", "_combat_phase", "_attack_item",
             "_wave", "_princess", "_flame", "_coffin_open",
             "_kills", "_item_loc", "_inv",
             "_control_joystick_mode", "_ticks",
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

    def press(self, ch, sec=1.1):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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


def press(sim, ch):
    sim.press(ch, sec=1.1)
    sim.run(2.0)


def inv_list(sim):
    return [sim.var_idx("_inv", i)
            for i in range(sim.var("_carried"))]


def select_item(sim, item):
    for _ in range(16):
        if sim.var("_carried") == 0:
            return False
        if inv_list(sim)[sim.var("_sel_idx")] == item:
            return True
        press(sim, "V")
    return False


# arma/defesa certas por monstro (tabela da ajuda)
FIGHT = {1: (0, 0), 2: (1, 10), 3: (6, 8), 4: (7, 9),
         5: (1, 10), 6: (2, 10), 7: (1, 10), 8: (5, 10)}


def fight(sim, atk=None, deff=None):
    """Luta o combate atual (e ondas seguintes) ate sair dele."""
    guard = 0
    while sim.var("_game_state") == 6 and guard < 6:
        guard += 1
        mon = sim.var("_monster")
        a, d = FIGHT.get(mon, (0, 0))
        if atk is not None:
            a = atk
        if deff is not None:
            d = deff
        inv = inv_list(sim)
        if a not in inv:
            a = inv[0]
        if d not in inv:
            d = a
        select_item(sim, a)
        press(sim, "M")
        if sim.var("_game_state") != 6:
            break
        select_item(sim, d)
        press(sim, "M")
    return sim.var("_game_state")


def move(sim, ch):
    press(sim, ch)
    if sim.var("_game_state") == 6:
        fight(sim)


def take(sim):
    press(sim, "T")


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

# --- caminho de vitoria completo, teclado ---
sim = Sim()
sim.run(2.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
press(sim, "H")
check("ajuda abre", sim.var("_game_state") == 3)
press(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press(sim, "M")
check("entrada, HP/agua cheios, faca",
      sim.var("_game_state") == 2 and sim.var("_room") == 18
      and sim.var("_hp") == 300 and sim.var("_water") == 100
      and inv_list(sim) == [0]
      and sim.var("_control_joystick_mode") == 0)
press(sim, "W")
check("sem saida a oeste", sim.var("_room") == 18
      and sim.var("_msg") == 1)
move(sim, "E"); take(sim)                 # pentaculo
check("pega pentaculo", 9 in inv_list(sim))
move(sim, "W"); move(sim, "N"); take(sim)  # porrete
move(sim, "N")                             # fonte
check("fonte repoe agua", sim.var("_room") == 6
      and sim.var("_water") == 100)
move(sim, "N"); take(sim)                  # estaca
move(sim, "S")
press(sim, "E")                            # goblin, sem lutar
check("combate com goblin", sim.var("_game_state") == 6
      and sim.var("_monster") == 1 and sim.var("_room") == 7)
hp_before = sim.var("_hp")
fight(sim)
check("goblin morto repoe HP", sim.var("_game_state") == 2
      and sim.var("_kills") >= 1 and sim.var("_hp") > hp_before)
take(sim)                                  # espada
check("pega espada", 1 in inv_list(sim))
move(sim, "E"); take(sim)                  # tocha
move(sim, "S"); take(sim)                  # cruz
move(sim, "W")                             # lobos (luta auto)
take(sim)                                  # escudo
check("escudo apos lobos", 10 in inv_list(sim)
      and sim.var("_room") == 13)
move(sim, "E"); move(sim, "E")             # fonte funda, lobos
check("fonte funda: agua cheia apos luta",
      sim.var("_room") == 15 and sim.var("_water") == 100)
move(sim, "E"); take(sim)                  # lanca
move(sim, "N"); take(sim)                  # saco magico
move(sim, "S")
press(sim, "E")                            # dragao
check("combate com dragao", sim.var("_game_state") == 6
      and sim.var("_monster") == 7)
save_images(sim, PPM, PREVIEW)
fight(sim)
check("dragao morto, lagrimas no chao",
      sim.var("_game_state") == 2
      and sim.var_idx("_item_loc", 14) == 17)
take(sim)
check("pega lagrimas", 14 in inv_list(sim))
press(sim, "S")                            # Magra: 1a onda
check("Magra conjura goblin", sim.var("_game_state") == 6
      and sim.var("_monster") == 1 and sim.var("_wave") == 0)
fight(sim)                                 # ondas + Magra
check("ondas e Magra vencidas", sim.var("_game_state") == 2
      and sim.var("_room") == 23
      and sim.var_idx("_item_loc", 15) == 23,
      "estado=%d mon=%d" % (sim.var("_game_state"),
                            sim.var("_monster")))
take(sim)                                  # joia (12o objeto)
check("mochila cheia com 12", sim.var("_carried") == 12
      and 15 in inv_list(sim))
move(sim, "N"); move(sim, "N")             # cripta, vampiro
check("vampiro morto com estaca+cruz",
      sim.var("_room") == 11 and sim.var("_game_state") == 2)
take(sim)                                  # prata: sem espaco
check("13o objeto recusado", sim.var("_carried") == 12
      and sim.var("_msg") == 3)
select_item(sim, 9)
press(sim, "D")                            # solta pentaculo
take(sim)                                  # espada prata
check("solta e pega prata", 2 in inv_list(sim)
      and 9 not in inv_list(sim))
move(sim, "W"); move(sim, "N"); move(sim, "E")   # Edora
check("sala da Edora com chama", sim.var("_room") == 5
      and sim.var("_flame") == 1 and sim.var("_princess") == 0)
press(sim, "U")
check("lagrimas apagam a chama", sim.var("_flame") == 0
      and 14 not in inv_list(sim))
hp_before = sim.var("_hp")
press(sim, "U")
check("joia abre caixao por 100 HP",
      sim.var("_princess") == 1 and sim.var("_coffin_open") == 1
      and sim.var("_hp") == hp_before - 100)
water_before = sim.var("_water")
move(sim, "W")
check("fuga gasta agua em dobro",
      sim.var("_water") == water_before - 4)
move(sim, "S"); move(sim, "S"); move(sim, "W")   # fonte funda
check("bebe na fuga", sim.var("_water") == 100)
move(sim, "W"); move(sim, "W"); move(sim, "W"); move(sim, "S")
check("vitoria: Edora fora da masmorra",
      sim.var("_game_state") == 5 and sim.var("_wins") == 1
      and sim.var("_score") > 1000,
      "pts=%d mov=%d hp=%d" % (sim.var("_score"),
                               sim.var("_moves"), sim.var("_hp")))
check("placar espelhado", sim.m.memory[0x0123]
      == min(255, sim.var("_score") // 10))
press(sim, "M")
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# --- mortes: fogo, abismo, arma errada ---
sim = Sim(); sim.run(2.0); press(sim, "M")
move(sim, "E"); press(sim, "E")            # fogo
check("morte no fogo", sim.var("_game_state") == 7
      and sim.var("_dead_reason") == 1)
press(sim, "M"); press(sim, "M")
move(sim, "N"); move(sim, "N"); move(sim, "E")   # goblin
move(sim, "E"); press(sim, "E")            # abismo
check("morte no abismo", sim.var("_game_state") == 7
      and sim.var("_dead_reason") == 2)
sim = Sim(); sim.run(2.0); press(sim, "M")
move(sim, "N"); move(sim, "N"); move(sim, "N")   # estaca
press(sim, "E")                            # aparicao
check("combate com aparicao", sim.var("_monster") == 4)
fight(sim, atk=0, deff=0)                  # faca nao serve
check("arma errada mata", sim.var("_game_state") == 7
      and sim.var("_dead_reason") == 5)

# --- monstros especiais: hidra, gorgona, aparicao, dentes ---
sim = Sim(); sim.run(2.0); press(sim, "M")
move(sim, "E"); take(sim)                  # pentaculo
move(sim, "W"); move(sim, "N"); move(sim, "N"); move(sim, "N")
take(sim)                                  # estaca
move(sim, "S"); move(sim, "E")             # goblin
take(sim)                                  # espada
move(sim, "E"); take(sim)                  # tocha
move(sim, "S"); take(sim)                  # cruz
move(sim, "W"); take(sim)                  # escudo (apos lobos)
move(sim, "E"); move(sim, "E"); move(sim, "E")   # arsenal
move(sim, "S")                             # hidra
check("hidra morta espada+tocha",
      sim.var("_room") == 22 and sim.var("_game_state") == 2
      and sim.var_idx("_item_loc", 12) == 22)
take(sim)                                  # dentes
move(sim, "W"); take(sim)                  # cajado
move(sim, "E"); move(sim, "N"); move(sim, "N")   # ponte
take(sim)                                  # saco
move(sim, "E")                             # vampiro
take(sim)                                  # prata
move(sim, "W"); move(sim, "N"); move(sim, "W")   # gorgona
check("gorgona morta prata+escudo",
      sim.var("_room") == 3 and sim.var("_game_state") == 2
      and sim.var_idx("_item_loc", 13) == 3)
take(sim)                                  # cabeca (no saco)
check("cabeca no saco magico", 13 in inv_list(sim))
move(sim, "E"); move(sim, "S"); move(sim, "S")   # arsenal
move(sim, "W"); move(sim, "W"); move(sim, "N")   # sala tocha
move(sim, "W"); move(sim, "N")                   # aparicao
check("aparicao morta cajado+pentaculo",
      sim.var("_room") == 1 and sim.var("_game_state") == 2)
# errante aparece andando; dentes resolvem
found = False
for _ in range(14):
    if sim.var("_room") == 1:
        press(sim, "S")
    elif sim.var("_room") == 7:
        press(sim, "E")
    else:
        press(sim, "W")
    if sim.var("_game_state") == 6:
        found = True
        break
check("monstro errante aparece", found,
      "sala=%d" % sim.var("_room"))
if found:
    fight(sim, atk=12, deff=10)            # dentes da hidra
    check("dentes vencem e somem",
          sim.var("_game_state") == 2
          and 12 not in inv_list(sim))

# --- joystick: fogo comeca, direcoes andam, fogo pega/luta ---
sim = Sim(); sim.run(2.0)
sim.press("9", sec=1.1); sim.run(2.0)
check("fogo comeca no joystick",
      sim.var("_game_state") == 2 and sim.var("_room") == 18
      and sim.var("_control_joystick_mode") == 1)
sim.press("1", sec=1.1); sim.run(2.0)      # direita
check("joystick direita", sim.var("_room") == 19)
sim.press("9", sec=1.1); sim.run(2.0)      # fogo pega
check("fogo pega pentaculo", 9 in inv_list(sim))
sim.press("Y", sec=1.1); sim.run(2.0)      # esquerda
sim.press("I", sec=1.1); sim.run(2.0)      # sobe
check("joystick esquerda+sobe", sim.var("_room") == 12)
sim.press("Q", sec=1.1); sim.run(2.0)      # desce
check("joystick desce", sim.var("_room") == 18)
sim.press("I", sec=1.1); sim.run(2.0)
sim.press("I", sec=1.1); sim.run(2.0)      # fonte
sim.press("1", sec=1.1); sim.run(2.0)      # goblin
check("combate pelo joystick", sim.var("_game_state") == 6
      and sim.var("_monster") == 1)
select_item(sim, 0)
sim.press("9", sec=1.1); sim.run(2.0)      # confirma ataque
check("fogo confirma ataque", sim.var("_combat_phase") == 1
      and sim.var("_attack_item") == 0)
sim.press("9", sec=1.1); sim.run(2.0)      # confirma defesa
check("goblin morto pelo joystick",
      sim.var("_game_state") == 2 and sim.var("_kills") >= 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
