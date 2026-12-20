#!/usr/bin/env python3
"""Smoke do MAZE DEATH RACE (substituto do Dig Dug, sem edicao ZX81) em emulador Z80: mesmo harness/roteiro nas tres versoes (CG6/RG6/SG6), jogando na matriz teclado+joystick. Opcoes C/V/B, ajuda, largada, momentum, freio, bandeira, pedra, oleo, gelo, perseguidor, fase, pausa, fim, T e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "maze-death-race"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/maze-death-race-sg6-screen.ppm" if SG6 else
    "/tmp/maze-death-race-mono-screen.ppm" if MONO else
    "/tmp/maze-death-race-screen.ppm")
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
for name in ("_game_state", "_level", "_lives", "_score",
             "_hi_score", "_px", "_py", "_dir", "_moving",
             "_flags_left", "_flags_got", "_crashes",
             "_traps_hit", "_completed", "_opt_cars",
             "_opt_speed", "_opt_momentum", "_paused",
             "_skid_timer", "_invuln", "_trap_cool", "_cx_car", "_cy_car",
             "_calive", "_flag_x", "_flag_y", "_rock_x",
             "_rock_y", "_oil_x", "_oil_y", "_ice_x",
             "_ice_y", "_grid", "_control_joystick_mode",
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


    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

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
    for i in range(4):
        sim.poke_idx("_calive", i, 0)
def grid_at(sim, cx, cy):
    idx = cy * 47 + cx
    b = sim.m.memory[symbols["_grid"] + (idx >> 1)]
    return (b >> 4) if idx & 1 else (b & 15)
def find_vertical(sim):
    for cy in range(1, 44, 2):
        for cx in range(1, 46, 2):
            if grid_at(sim, cx, cy) != 0 and grid_at(sim, cx, cy - 1) != 0 and grid_at(sim, cx, cy + 1) != 0:
                return cx * 8 + 4, cy * 12 + 6
    return 12, 18

def open_dir(sim, wx, wy):
    cx, cy = wx // 8, wy // 12
    for d, (dx, dy) in enumerate([(0, -1), (1, 0), (0, 1), (-1, 0)], 1):
        if grid_at(sim, cx + dx, cy + dy) != 0:
            return d
    return 2
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim(); sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("titulo opcoes padrao", sim.var("_game_state") == 0
      and sim.var("_opt_cars") == 3 and sim.var("_opt_speed") == 2
      and sim.var("_opt_momentum") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2, str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("C", 0.8)
check("C muda numero de carros", sim.var("_opt_cars") == 4)
sim.press("C", 0.8); sim.press("C", 0.8); sim.press("C", 0.8)
check("C volta a 3 carros", sim.var("_opt_cars") == 3)
sim.press("V", 0.8)
check("V muda velocidade IA", sim.var("_opt_speed") == 3)
sim.press("V", 0.8); sim.press("V", 0.8)
sim.press("B", 0.8)
check("B desliga momentum", sim.var("_opt_momentum") == 0
      and sim.var("_opt_speed") == 2)
sim.press("B", 0.8)
check("B religa momentum", sim.var("_opt_momentum") == 1)
sim.press("H"); sim.run(0.5)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(0.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.5)
check("inicio teclado 10 bandeiras 3 carros",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_flags_left") == 10
      and sim.var("_px") == 12 and sim.var("_py") == 18
      and sim.var_idx("_calive", 0) == 1
      and sim.var_idx("_calive", 2) == 1
      and sim.var_idx("_calive", 3) == 0
      and sim.var("_control_joystick_mode") == 0,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
save_images(sim, PPM, PREVIEW)
calm(sim); sim.poke("_invuln", 9999)
# P direita + momentum continua apos soltar
sim.press("P", 0.3)
px1 = sim.var("_px")
sim.run(0.5)
check("P direita e momentum continua", sim.var("_dir") == 2
      and px1 > 12 and sim.var("_px") > px1
      and sim.var("_moving") == 1,
      "px1=%d px=%d" % (px1, sim.var("_px")))
sim.press("M", 0.3)
px2 = sim.var("_px"); sim.run(0.5)
check("fogo/tecla M freia (sem fumaca)", sim.var("_moving") == 0
      and sim.var("_px") == px2)
# O esquerda (reverso), Q cima e A baixo em corredor vertical
sim.poke("_px", 36); sim.poke("_py", 18); sim.poke("_dir", 2)
sim.press("O", 0.3)
check("O esquerda", sim.var("_dir") == 4 and sim.var("_px") < 36,
      "px=%d" % sim.var("_px"))
vx, vy = find_vertical(sim)
sim.poke("_px", vx); sim.poke("_py", vy); sim.poke("_dir", 2)
sim.poke("_moving", 0)
sim.press("Q", 0.5)
check("Q cima", sim.var("_dir") == 1 and sim.var("_py") < vy,
      "py=%d vy=%d" % (sim.var("_py"), vy))
sim.poke("_px", vx); sim.poke("_py", vy); sim.poke("_dir", 2)
sim.poke("_moving", 0)
sim.press("A", 0.5)
check("A baixo", sim.var("_dir") == 3 and sim.var("_py") > vy,
      "py=%d vy=%d" % (sim.var("_py"), vy))
# bandeira
calm(sim); sim.poke("_moving", 0); sim.poke("_invuln", 9999)
score0 = sim.var("_score")
sim.poke("_px", sim.var_idx("_flag_x", 0))
sim.poke("_py", sim.var_idx("_flag_y", 0))
sim.run(0.8)
check("recolhe bandeira +100", sim.var("_flags_left") == 9
      and sim.var("_flags_got") == 1
      and sim.var("_score") >= score0 + 100,
      "score=%d" % sim.var("_score"))
# pedra: batida custa vida e relanca
calm(sim); sim.poke("_moving", 0); sim.poke("_invuln", 0)
sim.poke("_px", sim.var_idx("_rock_x", 0))
sim.poke("_py", sim.var_idx("_rock_y", 0))
sim.run(2.5)
check("pedra mata e relanca", sim.var("_lives") == 2
      and sim.var("_crashes") == 1 and sim.var("_traps_hit") == 1
      and sim.var("_px") == 12 and sim.var("_py") == 18)
calm(sim); sim.run(4.0)  # expira trap_cool/invuln
# oleo: derrapa, gira, sem controle
calm(sim); sim.poke("_invuln", 9999); sim.poke("_trap_cool", 0)
sim.poke("_px", sim.var_idx("_oil_x", 0))
sim.poke("_py", sim.var_idx("_oil_y", 0))
od = open_dir(sim, sim.var_idx("_oil_x", 0), sim.var_idx("_oil_y", 0))
sim.poke("_dir", od); sim.poke("_moving", 1)
sim.run(1.6)
check("oleo derrapa e gira", sim.var("_traps_hit") == 2
      and (sim.var("_skid_timer") > 0 or sim.var("_dir") != od),
      "dir=%d skid=%d" % (sim.var("_dir"), sim.var("_skid_timer")))
calm(sim); sim.run(4.0)
# gelo: desliza sem virar
calm(sim); sim.poke("_invuln", 9999); sim.poke("_trap_cool", 0)
sim.poke("_px", sim.var_idx("_ice_x", 0))
sim.poke("_py", sim.var_idx("_ice_y", 0))
id_ = open_dir(sim, sim.var_idx("_ice_x", 0), sim.var_idx("_ice_y", 0))
sim.poke("_dir", id_); sim.poke("_moving", 1)
ice_px, ice_py = sim.var("_px"), sim.var("_py")
sim.press("Q" if id_ in (2, 4) else "P", 0.7)
check("gelo desliza sem virar", sim.var("_traps_hit") == 3
      and sim.var("_dir") == id_
      and (sim.var("_px") != ice_px or sim.var("_py") != ice_py),
      "dir=%d px=%d py=%d" % (sim.var("_dir"), sim.var("_px"),
                              sim.var("_py")))
# perseguidor bate
calm(sim); sim.poke("_moving", 0); sim.poke("_invuln", 0)
sim.poke("_px", 36); sim.poke("_py", 18)
sim.poke_idx("_cx_car", 0, 36); sim.poke_idx("_cy_car", 0, 18)
sim.poke_idx("_calive", 0, 1)
sim.run(3.5)
check("perseguidor mata e relanca", sim.var("_lives") == 1
      and sim.var("_crashes") == 2 and sim.var("_px") == 12)
# completa a fase com a ultima bandeira
calm(sim); sim.poke("_moving", 0); sim.poke("_invuln", 9999)
sim.poke("_flags_left", 1)
sim.poke("_px", sim.var_idx("_flag_x", 1))
sim.poke("_py", sim.var_idx("_flag_y", 1))
sim.run(3.5)
check("ultima bandeira completa a fase",
      sim.var("_completed") == 1 and sim.var("_level") == 2
      and sim.var("_game_state") in (2, 4))
sim.run(5.0)
check("fase 2 comeca com 10 bandeiras",
      sim.var("_game_state") == 2 and sim.var("_level") == 2
      and sim.var("_flags_left") == 10 and sim.var("_px") == 12)
# pausa
calm(sim)
sim.press("\n"); sim.run(0.5)
px0, py0 = sim.var("_px"), sim.var("_py")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0 and sim.var("_py") == py0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim); sim.poke("_lives", 1); sim.poke("_invuln", 0)
sim.poke("_moving", 0)
sim.poke_idx("_cx_car", 0, sim.var("_px"))
sim.poke_idx("_cy_car", 0, sim.var("_py"))
sim.poke_idx("_calive", 0, 1)
sim.run(2.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == sim.var("_score"))
sim.press("M"); sim.run(0.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.5)
sim.press("T"); sim.run(0.5)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, str(sim.direction_violations))
# maquina fresca: joystick
sim2 = Sim(); sim2.run(3.0)
sim2.press("9"); sim2.run(1.5)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_flags_left") == 10)
calm(sim2); sim2.poke("_invuln", 9999)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_dir") == 2
      and sim2.var("_px") > 12, "px=%d" % sim2.var("_px"))
sim2.poke("_px", 36); sim2.poke("_py", 18); sim2.poke("_dir", 2)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_dir") == 4
      and sim2.var("_px") < 36, "px=%d" % sim2.var("_px"))
vx, vy = find_vertical(sim2)
sim2.poke("_px", vx); sim2.poke("_py", vy); sim2.poke("_dir", 2)
sim2.poke("_moving", 0)
sim2.press("I", 0.5)
check("joystick cima", sim2.var("_dir") == 1
      and sim2.var("_py") < vy, "py=%d vy=%d" % (sim2.var("_py"), vy))
sim2.poke("_px", vx); sim2.poke("_py", vy); sim2.poke("_dir", 2)
sim2.poke("_moving", 0)
sim2.press("Q", 0.5)
check("joystick baixo", sim2.var("_dir") == 3
      and sim2.var("_py") > vy, "py=%d vy=%d" % (sim2.var("_py"), vy))
sim2.press("9", 0.3)
pxj = sim2.var("_px"); pyj = sim2.var("_py"); sim2.run(0.5)
check("fogo do joystick freia", sim2.var("_moving") == 0
      and sim2.var("_px") == pxj and sim2.var("_py") == pyj)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0, str(sim2.direction_violations))
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
