#!/usr/bin/env python3
"""Smoke test do BATTLESHIPS (substituto do Time Gate, sem edicao ZX81) num emulador Z80.

Mesmo harness das sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta 0x80 simulados, IRQ de 368 Hz,
VRAM em 0x8000. Variantes CG6 (0x98), RG6/HGR mono (0x9E) e SG6
(0x60, renderizado pelo datasheet do MC6847; EMU1000 nao renderiza
SG6). Variaveis pelos enderecos do .map; a direcao do reg7 do AY
comeca errada de proposito.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda, inicio pelo teclado, botao GIRA, colocacao manual
da frota 4-3-3-2-2 com sobreposicao recusada, batalha lendo a
frota escondida da memoria para mirar (acerto, tiro repetido sem
gastar turno, agua, afundar um navio de 2), previa, partida nova
com AUTO e vitoria atirando so em navios, derrota com a frota a
1 casa da morte, pausa, abandono e, em maquina fresca, inicio,
GIRA/AUTO/movimento/tiro pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "battleships"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/battleships-sg6-screen.ppm" if SG6 else
    "/tmp/battleships-mono-screen.ppm" if MONO else
    "/tmp/battleships-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score", "_pos_x",
             "_pos_y", "_phase", "_orient", "_ships_placed",
             "_shots", "_player_hits", "_cpu_shots", "_cpu_hits",
             "_fleet_left", "_own_left", "_own_cells_left",
             "_enemy_cells_left", "_won", "_deaths", "_completed",
             "_paused", "_frame_no", "_moves", "_own_board",
             "_enemy_board", "_enemy_ship_id",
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

    def press(self, ch, sec=1.2):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=1.2):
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


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.9)


def go(sim, keys):
    for k in keys:
        sim.press(k, 0.7)
        sim.run(0.7)


def move_to(sim, x, y):
    cx, cy = sim.var("_pos_x"), sim.var("_pos_y")
    while cx < x:
        go(sim, "P"); cx += 1
    while cx > x:
        go(sim, "O"); cx -= 1
    while cy < y:
        go(sim, "Q"); cy += 1
    while cy > y:
        go(sim, "I"); cy -= 1


def board_cells(sim, name, value):
    return [(i % 8, i // 8) for i in range(64)
            if sim.var_idx(name, i) == value]


def shoot_at(sim, x, y):
    move_to(sim, x, y)
    go(sim, "M")
    sim.run(0.6)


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
sim.press("H"); sim.run(0.9)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(0.9)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado na colocacao",
      sim.var("_game_state") == 2 and sim.var("_phase") == 0
      and sim.var("_ships_placed") == 0
      and sim.var("_control_joystick_mode") == 0)
check("frota inimiga escondida tem 14 casas",
      len(board_cells(sim, "_enemy_board", 1)) == 14)
# botao GIRA: desce ate a fileira de botoes e aciona
go(sim, "QQQQQQQQ")
check("cursor na fileira de botoes", sim.var("_pos_y") == 8
      and sim.var("_pos_x") == 0)
go(sim, "M")
check("botao GIRA poe vertical", sim.var("_orient") == 1)
go(sim, "M")
check("botao GIRA volta horizontal", sim.var("_orient") == 0)
go(sim, "IIIIIIII")
check("cursor de volta ao tabuleiro", sim.var("_pos_y") == 0)
# coloca a frota 4-3-3-2-2 nas fileiras 0..4
go(sim, "M")
check("coloca o navio de 4", sim.var("_ships_placed") == 1)
go(sim, "M")
check("sobreposicao recusada", sim.var("_ships_placed") == 1)
go(sim, "QM")
check("coloca o primeiro de 3", sim.var("_ships_placed") == 2)
go(sim, "QM")
check("coloca o segundo de 3", sim.var("_ships_placed") == 3)
go(sim, "QM")
check("coloca o primeiro de 2", sim.var("_ships_placed") == 4)
go(sim, "QM")
check("frota completa abre a batalha",
      sim.var("_ships_placed") == 5 and sim.var("_phase") == 1
      and sim.var("_pos_x") == 0 and sim.var("_pos_y") == 0)
check("frota propria tem 14 casas",
      len(board_cells(sim, "_own_board", 1)) == 14)
# batalha: mira lendo a frota escondida da memoria
ship = board_cells(sim, "_enemy_board", 1)[0]
shoot_at(sim, ship[0], ship[1])
check("acerto pontua e CPU responde",
      sim.var("_player_hits") == 1 and sim.var("_shots") == 1
      and sim.var("_cpu_shots") == 1
      and sim.var("_score") >= 100,
      "pts=%d pos=%d,%d alvo=%s tiros=%d cpu=%d phase=%d" % (sim.var("_score"), sim.var("_pos_x"), sim.var("_pos_y"), ship, sim.var("_shots"), sim.var("_cpu_shots"), sim.var("_phase")))
shoot_at(sim, ship[0], ship[1])
check("tiro repetido nao gasta turno",
      sim.var("_shots") == 1 and sim.var("_cpu_shots") == 1)
water = board_cells(sim, "_enemy_board", 0)[0]
shoot_at(sim, water[0], water[1])
check("agua e CPU atira de novo",
      sim.var("_shots") == 2 and sim.var("_cpu_shots") == 2
      and sim.var("_player_hits") == 1)
# afunda um navio de 2 (id 4 ou 5) mirando nas casas dele
target = None
for sid in (4, 5):
    cells = [(i % 8, i // 8) for i in range(64)
             if sim.var_idx("_enemy_ship_id", i) == sid
             and sim.var_idx("_enemy_board", i) == 1]
    if len(cells) == 2:
        target = cells
        break
fleet0 = sim.var("_fleet_left")
score0 = sim.var("_score")
for (x, y) in target:
    shoot_at(sim, x, y)
check("afunda um navio de 2 com bonus",
      sim.var("_fleet_left") == fleet0 - 1
      and sim.var("_score") >= score0 + 400,
      "pts=%d frota=%d" % (sim.var("_score"),
                           sim.var("_fleet_left")))
sim.run(0.9)
save_images(sim, PPM, PREVIEW)
# partida nova: AUTO coloca, vitoria atirando so em navios
sim.press("T"); sim.run(0.9)
check("abandona para o titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
go(sim, "QQQQQQQQP")
check("cursor no botao AUTO", sim.var("_pos_y") == 8
      and sim.var("_pos_x") == 1)
go(sim, "M")
check("AUTO coloca e abre a batalha",
      sim.var("_ships_placed") == 5 and sim.var("_phase") == 1)
comp0 = sim.var("_completed")
guard = 0
while sim.var("_game_state") == 2 and guard < 20:
    cells = board_cells(sim, "_enemy_board", 1)
    if not cells:
        break
    shoot_at(sim, cells[0][0], cells[0][1])
    guard += 1
sim.run(2.5)
check("vitoria afundando a frota inteira",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_enemy_cells_left") == 0
      and sim.var("_fleet_left") == 0
      and sim.var("_completed") == comp0 + 1
      and sim.var("_score") == 14 * 100 + 5 * 200 + 500,
      "pts=%d tiros=%d" % (sim.var("_score"), sim.var("_shots")))
sim.press("M"); sim.run(0.9)
check("volta ao titulo", sim.var("_game_state") == 0)
# derrota: frota a 1 casa da morte, atira na agua ate a CPU acertar
sim.press("M"); sim.run(2.0); wait_game(sim)
go(sim, "QQQQQQQQPM")
check("AUTO de novo para a derrota", sim.var("_phase") == 1)
sim.poke("_own_cells_left", 1)
deaths0 = sim.var("_deaths")
guard = 0
while sim.var("_game_state") == 2 and guard < 64:
    cells = board_cells(sim, "_enemy_board", 0)
    if not cells:
        break
    shoot_at(sim, cells[0][0], cells[0][1])
    guard += 1
sim.run(2.5)
check("derrota quando a frota afunda",
      sim.var("_game_state") == 3 and sim.var("_won") == 0
      and sim.var("_deaths") == deaths0 + 1,
      "cpu_tiros=%d" % sim.var("_cpu_shots"))
sim.press("M"); sim.run(0.9)
# pausa e abandono
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(0.9)
check("abandona de novo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, GIRA/AUTO e tiro
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_phase") == 0)
for _ in range(8):
    sim2.press("Q", 0.45); sim2.run(0.9)
check("joystick desce ate os botoes", sim2.var("_pos_y") == 8, "pos=%d,%d phase=%d" % (sim2.var("_pos_x"), sim2.var("_pos_y"), sim2.var("_phase")))
sim2.press("9", 0.4); sim2.run(0.8)
check("fogo no GIRA poe vertical", sim2.var("_orient") == 1)
sim2.press("1", 0.45); sim2.run(0.9)
check("joystick direita ate o AUTO", sim2.var("_pos_x") == 1)
sim2.press("9", 0.4); sim2.run(1.0)
check("fogo no AUTO abre a batalha",
      sim2.var("_phase") == 1 and sim2.var("_ships_placed") == 5)
sim2.press("1", 0.45); sim2.run(0.9)
check("joystick direita na batalha", sim2.var("_pos_x") == 1)
sim2.press("Y", 0.45); sim2.run(0.9)
check("joystick esquerda na batalha", sim2.var("_pos_x") == 0)
sim2.press("Q", 0.45); sim2.run(0.9)
check("joystick baixo na batalha", sim2.var("_pos_y") == 1)
sim2.press("I", 0.45); sim2.run(0.9)
check("joystick cima na batalha", sim2.var("_pos_y") == 0)
sim2.press("9", 0.4); sim2.run(1.0)
check("fogo atira e CPU responde",
      sim2.var("_shots") == 1 and sim2.var("_cpu_shots") == 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
