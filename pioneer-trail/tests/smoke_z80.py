#!/usr/bin/env python3
"""Smoke test do PIONEER TRAIL ZX81 (troca declarada: Atic Atac sem edicao ZX81 confirmada -- Spectrum 48K e BBC Micro; Pioneer Trail ZX81 16K da Quicksilva confirmado em descricoes publicas da epoca): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel, inicio teclado, compras e venda na loja, treino nos insetos, semana de viagem, racao, caca ao bufalo, forte, pausa, vitoria no Oregon, recomeco, inverno na semana 40, X e joystick (comprar, partir, mirar, atirar)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pioneer-trail"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pioneer-trail-sg6-screen.ppm" if SG6 else
    "/tmp/pioneer-trail-mono-screen.ppm" if MONO else
    "/tmp/pioneer-trail-screen.ppm")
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
for name in ("_game_state", "_score", "_skill",
             "_start_skill", "_money", "_oxen", "_horses",
             "_food", "_bullets", "_clothes", "_supplies",
             "_miles", "_week", "_health", "_ration",
             "_sel", "_fort_flag", "_fort_mode",
             "_hunt_mode", "_hits", "_rifle",
             "_cross_x", "_cross_y", "_target_x",
             "_target_y", "_target_active", "_target_vx",
             "_hunt_timer", "_travel_timer", "_won",
             "_paused", "_frame_no", "_event_id",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.5)


def press_until(sim, ch, cond, tries=8):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5); sim.run(0.6)
    return cond()


def var16(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF




HOLD = 1.1 if SG6 else 0.55


def tap(sim, ch):
    sim.press(ch, 1.5 if SG6 else 0.9)
    sim.run(1.0 if SG6 else 0.7)


def shoot_target(sim, fire="M"):
    sim.poke("_target_vx", 0)
    sim.poke("_cross_x", sim.var("_target_x") + 6)
    sim.poke("_cross_y", sim.var("_target_y") + 5)
    sim.press(fire, 1.3 if SG6 else 0.35)
    sim.run(1.0 if SG6 else 0.4)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo nivel 0",
      sim.var("_game_state") == 0
      and sim.var("_start_skill") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
tap(sim, "H")
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M")
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "D")
check("D sobe nivel p/ 5", sim.var("_start_skill") == 5)
for _ in range(4):
    tap(sim, "D")
check("D gira de volta ao nivel 0",
      sim.var("_start_skill") == 0,
      "nivel=%d" % sim.var("_start_skill"))
tap(sim, "M")
check("teclado comeca na loja com 700",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_money") == 700
      and sim.var("_horses") == 1,
      "state=%d $" % sim.var("_game_state")
      + str(sim.var("_money")))
tap(sim, "8"); tap(sim, "8")            # 2 bois
tap(sim, "6")                            # comida
for _ in range(4):
    tap(sim, "8")                        # 200 de comida
tap(sim, "6")                            # balas
tap(sim, "8"); tap(sim, "8")             # 100 balas
tap(sim, "6")                            # roupas
tap(sim, "8"); tap(sim, "8")
tap(sim, "6")                            # pecas
tap(sim, "8"); tap(sim, "8")
check("compras na loja",
      sim.var("_oxen") == 2 and sim.var("_food") == 200
      and sim.var("_bullets") == 100
      and sim.var("_clothes") == 2
      and sim.var("_supplies") == 2
      and sim.var("_money") == 520,
      "bois=%d com=%d bal=%d $=%d" % (
          sim.var("_oxen"), sim.var("_food"),
          sim.var("_bullets"), sim.var("_money")))
tap(sim, "5")                            # vende 1 peca
check("5 vende e devolve dinheiro",
      sim.var("_supplies") == 1 and sim.var("_money") == 530)
tap(sim, "8")                            # recompra
tap(sim, "M")                            # parte p/ o treino
check("partida vai ao treino de tiro",
      sim.var("_game_state") == 5
      and sim.var("_hunt_mode") == 0
      and sim.var("_target_active") == 1)
shoot_target(sim)
check("primeiro inseto acertado", sim.var("_hits") == 1,
      "hits=%d" % sim.var("_hits"))
shoot_target(sim)
shoot_target(sim)
check("treino completo parte p/ viagem",
      sim.var("_game_state") == 3
      and sim.var("_rifle") == 3,
      "state=%d rifle=%d" % (sim.var("_game_state"),
                             sim.var("_rifle")))
sim.poke("_travel_timer", 85)
sim.run(2.5 if SG6 else 1.2)
check("semana de viagem avanca milhas",
      sim.var("_game_state") == 4
      and sim.var("_week") == 1
      and sim.var("_miles") > 0
      and sim.var("_food") <= 260,
      "sem=%d mi=%d com=%d ev=%d" % (
          sim.var("_week"), sim.var("_miles"),
          sim.var("_food"), sim.var("_event_id")))
tap(sim, "6"); tap(sim, "6")             # opcao racao
tap(sim, "8")
check("racao sobe p/ 6", sim.var("_ration") == 6)
tap(sim, "5")
check("racao volta p/ 5", sim.var("_ration") == 5)
tap(sim, "7")                            # opcao cacar
food0 = sim.var("_food"); bul0 = sim.var("_bullets")
s0 = sim.var("_score")
tap(sim, "M")
check("escolha cacar abre a caca",
      sim.var("_game_state") == 5
      and sim.var("_hunt_mode") == 1)
shoot_target(sim)
check("bufalo abatido vira comida",
      sim.var("_game_state") == 4
      and sim.var("_food") == food0 + 100
      and sim.var("_bullets") == bul0 - 1
      and sim.var("_score") == s0 + 50,
      "com %d->%d bal=%d" % (food0, sim.var("_food"),
                             sim.var("_bullets")))
# forte: compra comida e volta
sim.poke("_fort_flag", 1)
tap(sim, "6"); tap(sim, "6"); tap(sim, "6")
tap(sim, "M")
check("forte abre a loja",
      sim.var("_game_state") == 2
      and sim.var("_fort_mode") == 1)
food0 = sim.var("_food"); money0 = sim.var("_money")
tap(sim, "6"); tap(sim, "8")
check("compra comida no forte",
      sim.var("_food") == food0 + 50
      and sim.var("_money") == money0 - 10)
tap(sim, "M")
check("sai do forte p/ escolha",
      sim.var("_game_state") == 4
      and sim.var("_fort_mode") == 0
      and sim.var("_fort_flag") == 0)
# pausa com ENTER congela
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
f0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == f0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# seguir viagem e chegar ao Oregon
tap(sim, "M")                            # sel 0: seguir
check("seguir volta a viagem", sim.var("_game_state") == 3)
sim.poke("_miles", 1950)
sim.poke("_week", 20)
sim.poke("_oxen", 8)
sim.poke("_health", 90)
sim.poke("_food", 500)
sim.poke("_travel_timer", 85)
sim.run(3.5 if SG6 else 1.5)
check("2000 milhas vence no Oregon",
      sim.var("_game_state") == 6
      and sim.var("_won") == 1
      and sim.var("_miles") == 2000
      and sim.var("_score") > 0,
      "mi=%d pts=%d" % (sim.var("_miles"), sim.var("_score")))
tap(sim, "M")
check("M recomeca apos vencer",
      sim.var("_game_state") == 2
      and sim.var("_money") == 700
      and sim.var("_miles") == 0
      and sim.var("_week") == 0)
# inverno: semana 40 sem chegar encerra
tap(sim, "6"); tap(sim, "8")             # comida
tap(sim, "M")                            # treino
sim.poke("_hunt_timer", 1)
sim.run(0.6)
check("treino sem acertos parte mesmo assim",
      sim.var("_game_state") == 3
      and sim.var("_rifle") == 0)
sim.poke("_week", 39)
sim.poke("_miles", 100)
sim.poke("_travel_timer", 85)
sim.run(3.0)
check("semana 40 encerra no inverno",
      sim.var("_game_state") == 6
      and sim.var("_won") == 0
      and sim.var("_week") == 40,
      "sem=%d mi=%d" % (sim.var("_week"), sim.var("_miles")))
tap(sim, "X")
check("X volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: comeca, compra, parte, mira e atira
sim2 = Sim()
sim2.run(3.0)
tap(sim2, "9")
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap(sim2, "Q")                           # baixo: comida
check("joystick baixo (Q) desce na loja",
      sim2.var("_sel") == 1, "sel=%d" % sim2.var("_sel"))
tap(sim2, "1")                           # direita: compra
check("joystick direita compra comida",
      sim2.var("_food") == 50 and sim2.var("_money") == 690)
tap(sim2, "I")                           # cima: bois
tap(sim2, "1")
check("joystick compra boi",
      sim2.var("_oxen") == 1 and sim2.var("_money") == 650)
tap(sim2, "Y")                           # esquerda: vende
check("joystick esquerda vende boi",
      sim2.var("_oxen") == 0 and sim2.var("_money") == 690)
tap(sim2, "1")                           # recompra
tap(sim2, "9")                           # fogo: parte
check("fogo parte p/ o treino",
      sim2.var("_game_state") == 5
      and sim2.var("_hunt_mode") == 0)
x0 = sim2.var("_cross_x")
hold(sim2, "1", HOLD)
check("joystick direita move a mira",
      sim2.var("_cross_x") > x0,
      "x %d->%d" % (x0, sim2.var("_cross_x")))
x0 = sim2.var("_cross_x")
hold(sim2, "Y", HOLD)
check("joystick esquerda move a mira",
      sim2.var("_cross_x") < x0,
      "x %d->%d" % (x0, sim2.var("_cross_x")))
y0 = sim2.var("_cross_y")
hold(sim2, "I", HOLD)
check("joystick cima sobe a mira",
      sim2.var("_cross_y") < y0,
      "y %d->%d" % (y0, sim2.var("_cross_y")))
y0 = sim2.var("_cross_y")
hold(sim2, "Q", HOLD)
check("joystick baixo (Q) desce a mira",
      sim2.var("_cross_y") > y0,
      "y %d->%d" % (y0, sim2.var("_cross_y")))
shoot_target(sim2, fire="9")
check("fogo do joystick acerta inseto",
      sim2.var("_hits") == 1, "hits=%d" % sim2.var("_hits"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

# previa de jogo: partida natural ate a viagem
sim3 = Sim()
sim3.run(3.0)
tap(sim3, "M")
tap(sim3, "8"); tap(sim3, "8")           # bois
tap(sim3, "6")
for _ in range(4):
    tap(sim3, "8")                       # comida
tap(sim3, "M")                           # treino
sim3.run(25.0 if SG6 else 15.0)                           # treino expira
check("partida natural chega a viagem",
      sim3.var("_game_state") == 3
      and sim3.var("_oxen") == 2
      and sim3.var("_food") == 200,
      "state=%d bois=%d com=%d" % (
          sim3.var("_game_state"), sim3.var("_oxen"),
          sim3.var("_food")))
# captura fora do meio do quadro (apagar/redesenhar)
for _ in range(250):
    if SG6:
        vis = (sim3.pixel(15, 29) == 1
               and sum(1 for ey in (44, 45, 46)
                       for ex in range(64)
                       if sim3.pixel(ex, ey) == 1) > 35)
    elif MONO:
        vis = sim3.pixel(60, 130) == 0 and sim3.pixel(230, 182) == 1
    else:
        vis = sim3.pixel(30, 130) == 3 and sim3.pixel(115, 182) == 1
    if vis or sim3.var("_game_state") != 3:
        break
    sim3.run(0.02)
save_images(sim3, PPM, PREVIEW)

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
