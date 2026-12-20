#!/usr/bin/env python3
"""Smoke test do JETPAC 81 (troca declarada: Columns
nao tem edicao ZX81 confirmada nas descricoes publicas;
JetPac'81, 1983, ZX81 16K, e classico confirmado e nao
convertido). Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD), AY e
porta 0x80 simulados, interrupt de 368 Hz, VRAM
conferida. Tres variantes: CG6 (0x98), RG6/HGR mono
(0x9E) e SG6 (0x60, renderizado aqui pois o EMU1000 nao
renderiza SG6). Roteiro digitado de verdade na matriz,
mesmo nas tres versoes: titulo, ajuda, partida pelo
teclado, andar 5/8, jato 7 subindo e pousando, laser M
matando alien alinhado, pegar peca e entregar no
foguete, completar combustivel, entrar e decolar para
o nivel 2, alien encostando custando vida, pausa,
abandono T, fim de jogo e, em maquina fresca, joystick
(fogo comeca, I jato, Y/1 movem, Q desce, fogo atira,
ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "jetpac"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/jetpac-sg6-screen.ppm" if SG6 else
    "/tmp/jetpac-mono-screen.ppm" if MONO else
    "/tmp/jetpac-screen.ppm")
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
             "_level", "_lives", "_paused", "_frame_no",
             "_player_x", "_player_y", "_player_vx",
             "_player_vy", "_grounded", "_facing",
             "_carrying", "_rocket_parts", "_fuel",
             "_parts_needed", "_fuel_needed", "_substate", "_sub_timer",
             "_kills", "_delivered", "_item_active",
             "_item_kind", "_item_x", "_item_y",
             "_item_falling", "_alien_x", "_alien_y",
             "_alien_alive", "_aliens_alive",
             "_invuln_timer", "_spawn_timer",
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



def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] = 0
    sim.pressed[l2] = 0


def wait_game(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def board_list(sim):
    return [var_arr(sim, "_board", i) for i in range(25)]


def set_board(sim, cells):
    for i in range(25):
        poke_arr(sim, "_board", i, 1 if i in cells else 0)
    sim.poke("_lit", len(cells))


def tap(sim, ch):
    hold(sim, ch, 0.35)
    sim.run(0.35)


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
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca: nivel 1, 3 vidas, no chao, 3 pecas a montar",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_grounded") == 1
      and sim.var("_player_y") == 160
      and sim.var("_parts_needed") == 3
      and sim.var("_rocket_parts") == 0
      and sim.var("_fuel") == 0 and sim.var("_fuel_needed") == 6
      and sim.var("_carrying") == -1,
      "y=%d parts=%d" % (sim.var("_player_y"),
                         sim.var("_parts_needed")))
x0 = sim.var("_player_x")
hold(sim, "8", 0.7); sim.run(0.5)
check("8 anda para a direita e encara a direita",
      sim.var("_player_x") > x0 and sim.var("_facing") == 1,
      "x %d->%d" % (x0, sim.var("_player_x")))
x0 = sim.var("_player_x")
hold(sim, "5", 0.7); sim.run(0.5)
check("5 anda para a esquerda e encara a esquerda",
      sim.var("_player_x") < x0 and sim.var("_facing") == -1,
      "x %d->%d" % (x0, sim.var("_player_x")))
hold(sim, "7", 1.0)
check("7 aciona o jato e sobe", sim.var("_player_y") < 140,
      "y=%d" % sim.var("_player_y"))
sim.run(2.5)
check("sem jato a gravidade pousa de novo",
      sim.var("_grounded") == 1 and sim.var("_player_y") >= 120,
      "y=%d grounded=%d" % (sim.var("_player_y"),
                            sim.var("_grounded")))
sim.poke("_invuln_timer", 2)
for i in range(4):
    poke_arr(sim, "_alien_alive", i, 0)
poke_arr(sim, "_alien_x", 0, 16)
poke_arr(sim, "_alien_y", 0, 60)
poke_arr(sim, "_alien_alive", 0, 1)
sim.poke("_item_active", 0)
sim.run(0.3)
sim.poke("_item_active", 1); sim.poke("_item_kind", 0)
sim.poke("_item_x", 60); sim.poke("_item_y", 80)
sim.poke("_item_falling", 0)
sim.run(0.4)
# pausa via poke: o quadro em curso termina de desenhar
# e a tela fica completa e estavel para a preview
sim.poke("_paused", 1)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.poke("_paused", 0)
sim.poke("_player_x", 30); sim.poke("_player_y", 160)
sim.poke("_player_vy", 0); sim.poke("_facing", 1)
sim.poke("_item_active", 0)
for i in range(4):
    poke_arr(sim, "_alien_alive", i, 0)
poke_arr(sim, "_alien_x", 0, 80)
poke_arr(sim, "_alien_y", 0, 162)
poke_arr(sim, "_alien_alive", 0, 1)
kills0 = sim.var("_kills"); score0 = sim.var("_score")
tap(sim, "M"); sim.run(0.5)
check("M atira o laser e mata o alien alinhado",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") > score0
      and var_arr(sim, "_alien_alive", 0) == 0,
      "kills=%d score=%d alive0=%d" % (sim.var("_kills"), sim.var("_score"), var_arr(sim, "_alien_alive", 0)))
sim.poke("_invuln_timer", 600)
sim.poke("_item_active", 1); sim.poke("_item_kind", 0)
sim.poke("_item_x", sim.var("_player_x"))
sim.poke("_item_y", 164); sim.poke("_item_falling", 0)
sim.run(0.6)
check("encostar na peca recolhe para carregar",
      sim.var("_carrying") == 0,
      "carrying=%d item=%d" % (sim.var("_carrying"), sim.var("_item_active")))
sim.poke("_player_x", 100)
sim.run(0.6)
check("levar a peca ao foguete monta e pontua",
      sim.var("_carrying") == -1
      and sim.var("_rocket_parts") == 1
      and sim.var("_delivered") >= 1,
      "parts=%d delivered=%d" % (sim.var("_rocket_parts"),
                                 sim.var("_delivered")))
sim.poke("_rocket_parts", 3); sim.poke("_fuel", 6)
sim.poke("_player_x", 20); sim.poke("_player_y", 160)
sim.poke("_grounded", 1)
sim.run(0.5)
check("foguete pronto nao decola sozinho longe dele",
      sim.var("_substate") == 0 and sim.var("_level") == 1)
sim.poke("_player_x", 100)
sim.run(1.0)
check("entrar no foguete pronto comeca a decolagem",
      sim.var("_substate") == 2,
      "substate=%d" % sim.var("_substate"))
for _ in range(40):
    if sim.var("_level") == 2:
        break
    sim.run(0.5)
sim.poke("_invuln_timer", 600)
check("decolagem leva ao nivel 2 sem remontar o foguete",
      sim.var("_level") == 2 and sim.var("_substate") == 0
      and sim.var("_parts_needed") == 0
      and sim.var("_rocket_parts") == 3
      and sim.var("_fuel") == 0,
      "level=%d parts_needed=%d" % (sim.var("_level"),
                                    sim.var("_parts_needed")))
lives0 = sim.var("_lives")
sim.poke("_invuln_timer", 0)
sim.poke("_player_x", 30); sim.poke("_player_y", 160)
for i in range(4):
    poke_arr(sim, "_alien_alive", i, 0)
poke_arr(sim, "_alien_x", 0, 32)
poke_arr(sim, "_alien_y", 0, 162)
poke_arr(sim, "_alien_alive", 0, 1)
sim.run(1.0)
check("alien encostando explode o astronauta",
      sim.var("_substate") == 1,
      "substate=%d" % sim.var("_substate"))
for _ in range(30):
    if sim.var("_lives") == lives0 - 1:
        break
    sim.run(0.5)
check("explosao custa uma vida e renasce no chao",
      sim.var("_lives") == lives0 - 1
      and sim.var("_substate") == 0
      and sim.var("_player_y") == 160,
      "lives=%d y=%d" % (sim.var("_lives"), sim.var("_player_y")))
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.2)
check("ENTER pausa e congela o quadro",
      sim.var("_paused") == 1 and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("nova partida restaura nivel, vidas e pecas",
      sim.var("_level") == 1 and sim.var("_lives") == 3
      and sim.var("_score") == 0
      and sim.var("_parts_needed") == 3)
sim.poke("_lives", 1); sim.poke("_invuln_timer", 0)
sim.poke("_player_x", 30); sim.poke("_player_y", 160)
for i in range(4):
    poke_arr(sim, "_alien_alive", i, 0)
poke_arr(sim, "_alien_x", 0, 32)
poke_arr(sim, "_alien_y", 0, 162)
poke_arr(sim, "_alien_alive", 0, 1)
for _ in range(40):
    if sim.var("_game_state") == 3:
        break
    sim.run(0.5)
check("perder a ultima vida encerra o jogo",
      sim.var("_game_state") == 3 and sim.var("_lives") <= 0,
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.run(2.5)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_lives") == 3
      and sim2.var("_grounded") == 1)
hold(sim2, "I", 1.0)
check("joystick cima aciona o jato", sim2.var("_player_y") < 140,
      "y=%d" % sim2.var("_player_y"))
hold(sim2, "Q", 1.2); sim2.run(1.5)
check("joystick baixo (Q) desce e pousa",
      sim2.var("_grounded") == 1,
      "y=%d" % sim2.var("_player_y"))
x0 = sim2.var("_player_x")
hold(sim2, "1", 0.7); sim2.run(0.5)
check("joystick direita anda", sim2.var("_player_x") > x0)
x0 = sim2.var("_player_x")
hold(sim2, "Y", 0.7); sim2.run(0.5)
check("joystick esquerda anda", sim2.var("_player_x") < x0)
sim2.poke("_player_x", 30); sim2.poke("_player_y", 160)
sim2.poke("_facing", 1); sim2.poke("_invuln_timer", 600)
for i in range(4):
    poke_arr(sim2, "_alien_alive", i, 0)
poke_arr(sim2, "_alien_x", 0, 80)
poke_arr(sim2, "_alien_y", 0, 162)
poke_arr(sim2, "_alien_alive", 0, 1)
tap(sim2, "9"); sim2.run(0.5)
check("joystick fogo atira e mata o alien",
      sim2.var("_kills") >= 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick", sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0, str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
