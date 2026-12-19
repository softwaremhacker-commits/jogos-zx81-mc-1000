#!/usr/bin/env python3
"""Smoke test do binario do SPACE SHUTTLE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(space-shuttle, porta 0x98), fiel monocromatica RG6/HGR
256x192 (space-shuttle-mono, porta 0x9E) e blocos SG6 64x48
elementos (space-shuttle-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro: titulo, ajuda, inicio por M, propulsao Q/P/O, orbita (+200), encontro rapido danificando e captura devagar (+300), pouso suave (400+combustivel), missao 2, detrito (-25 casco), batida fora da pista, renascimento, fim de jogo, recomeco e joystick (fogo, direcoes, fogo propulsa). Encontros exatos por poke.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "space-shuttle"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/space-shuttle-sg6-screen.ppm" if SG6 else
    "/tmp/space-shuttle-mono-screen.ppm" if MONO else
    "/tmp/space-shuttle-screen.ppm")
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
for name in ("_game_state", "_shuttle_x", "_shuttle_y",
             "_x_fp", "_y_fp", "_vx", "_vy", "_sat_x",
             "_sat_y", "_score", "_hi_score", "_lives",
             "_mission", "_phase", "_fuel", "_hull",
             "_wind", "_crashes", "_captures", "_landings",
             "_launches", "_thrusts", "_debris_hits",
             "_debris_x", "_debris_y",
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

    def press(self, ch, sec=0.20):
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.15)


def hold_until(sim, ch, cond, timeout=6.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    t = 0.0
    while t < timeout and not cond(sim):
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] = 0
    sim.run(0.15)
    return cond(sim)


def wait_until(sim, cond, timeout=8.0):
    t = 0.0
    while t < timeout and not cond(sim):
        sim.run(0.1)
        t += 0.1
    return cond(sim)


def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF



def clear_debris(sim):
    for i in range(3):
        poke_idx(sim, "_debris_x", i, 0)
        poke_idx(sim, "_debris_y", i, 24)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo desenhado", sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H")
sim.run(1.5)
check("ajuda abre", sim.var("_game_state") == 2)
sim.press("M")
sim.run(1.5)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)

# inicio por M: fase de lancamento
sim.press("M")
sim.run(1.5)
check("inicio lancamento", sim.var("_game_state") == 1
      and sim.var("_phase") == 0 and sim.var("_mission") == 1
      and sim.var("_lives") == 3 and sim.var("_fuel") == 120
      and sim.var("_hull") == 100
      and sim.var("_control_joystick_mode") == 0)
clear_debris(sim)
y0 = sim.var("_shuttle_y")
hold(sim, "Q", 1.0)
check("Q propulsao sobe e gasta",
      sim.var("_shuttle_y") < y0 - 2
      and sim.var("_thrusts") > 0 and sim.var("_fuel") < 120,
      "y=%d comb=%d" % (sim.var("_shuttle_y"), sim.var("_fuel")))
# captura o preview com a nave desenhada (o harness pode
# parar entre o apagar e o redesenhar do quadro)
_bg = 4 if SG6 else 1 if MONO else 2
for _k in range(60):
    sim.run(0.03)
    if sim.pixel(sim.var("_shuttle_x") + 2,
                 sim.var("_shuttle_y") + 10) != _bg:
        break
save_images(sim, PPM, PREVIEW)
x0 = sim.var("_shuttle_x")
hold(sim, "P", 0.5)
check("P direciona a direita", sim.var("_vx") > 0
      or sim.var("_shuttle_x") > x0)
sim.run(5.0)
wait_until(sim, lambda s: s.var("_game_state") == 1)
clear_debris(sim)
sim.poke("_vx", 0)
sim.poke("_vy", 0)
sim.poke("_x_fp", 56 << 4)
sim.poke("_y_fp", 96 << 4)
hold(sim, "O", 0.8)
check("O direciona a esquerda", sim.var("_vx") < 0)
sim.poke("_vx", 0)

# orbita alcancada: +200 e fase de encontro
sim.run(5.0)
wait_until(sim, lambda s: s.var("_game_state") == 1)
sim.poke("_lives", 3)
sim.poke("_hull", 100)
clear_debris(sim)
sim.poke("_x_fp", 56 << 4)
sim.poke("_y_fp", 32 << 4)
sim.poke("_vy", -32)
wait_until(sim, lambda s: s.var("_launches") >= 1, timeout=10.0)
check("orbita vale 200", sim.var("_launches") == 1
      and sim.var("_score") == 200,
      "lanc=%d pontos=%d estado=%d fase=%d y=%d" % (
      sim.var("_launches"), sim.var("_score"),
      sim.var("_game_state"), sim.var("_phase"),
      sim.var("_shuttle_y")))
check("placar espelhado", sim.m.memory[0x0123] == 20,
      str(sim.m.memory[0x0123]))
wait_until(sim, lambda s: s.var("_phase") == 1
           and s.var("_game_state") == 1, timeout=15.0)
check("fase encontro", sim.var("_game_state") == 1
      and sim.var("_phase") == 1 and sim.var("_fuel") == 80)

# encontro rapido demais danifica; devagar captura (+300)
sim.run(3.5)                      # expira cooldown de detrito
clear_debris(sim)
sim.poke("_x_fp", (sim.var("_sat_x") - 1) << 4)
sim.poke("_y_fp", (sim.var("_sat_y") - 4) << 4)
sim.poke("_vx", 36)
sim.poke("_vy", 0)
sim.run(0.5)
check("encontro rapido danifica", sim.var("_hull") == 75
      and sim.var("_captures") == 0,
      "casco=%d" % sim.var("_hull"))
sim.run(5.0)                      # espera o cooldown
clear_debris(sim)
sim.poke("_x_fp", (sim.var("_sat_x") - 1) << 4)
sim.poke("_y_fp", (sim.var("_sat_y") - 4) << 4)
sim.poke("_vx", 0)
sim.poke("_vy", 0)
wait_until(sim, lambda s: s.var("_captures") >= 1, timeout=10.0)
check("captura vale 300", sim.var("_captures") >= 1
      and sim.var("_score") >= 500,
      "cap=%d pontos=%d estado=%d fase=%d casco=%d" % (
      sim.var("_captures"), sim.var("_score"),
      sim.var("_game_state"), sim.var("_phase"),
      sim.var("_hull")))
wait_until(sim, lambda s: s.var("_phase") == 2
           and s.var("_game_state") == 1, timeout=15.0)
check("fase pouso", sim.var("_game_state") == 1
      and sim.var("_phase") == 2 and sim.var("_wind") == 0)

# pouso suave na pista: 400 + combustivel restante
clear_debris(sim)
sim.poke("_hull", 75)
sim.poke("_fuel", 50)
sim.poke("_x_fp", 56 << 4)
sim.poke("_y_fp", 160 << 4)
sim.poke("_vx", 0)
sim.poke("_vy", 8)
sim.run(1.5)
check("pouso vale 400+comb", sim.var("_landings") == 1
      and sim.var("_score") >= 950
      and sim.var("_hull") == 100,
      "pontos=%d pousos=%d casco=%d estado=%d" % (sim.var("_score"), sim.var("_landings"), sim.var("_hull"), sim.var("_game_state")))
wait_until(sim, lambda s: s.var("_mission") == 2
           and s.var("_game_state") == 1, timeout=15.0)
check("missao 2 lancamento", sim.var("_game_state") == 1
      and sim.var("_mission") == 2 and sim.var("_phase") == 0)

# detrito tira 25 de casco
sim.poke("_hull", 100)
poke_idx(sim, "_debris_x", 0, sim.var("_shuttle_x") + 4)
poke_idx(sim, "_debris_y", 0, sim.var("_shuttle_y") + 4)
poke_idx(sim, "_debris_x", 1, 0)
poke_idx(sim, "_debris_y", 1, 24)
poke_idx(sim, "_debris_x", 2, 0)
poke_idx(sim, "_debris_y", 2, 24)
sim.run(0.6)
check("detrito tira casco", sim.var("_hull") == 75
      and sim.var("_debris_hits") >= 1,
      "casco=%d hits=%d" % (sim.var("_hull"), sim.var("_debris_hits")))

# volta ao pouso e bate fora da pista / rapido demais
clear_debris(sim)
sim.poke("_x_fp", 56 << 4)
sim.poke("_y_fp", 32 << 4)
sim.poke("_vx", 0)
sim.poke("_vy", -32)
sim.run(1.0)
sim.run(6.0)
clear_debris(sim)
sim.poke("_x_fp", (sim.var("_sat_x") - 1) << 4)
sim.poke("_y_fp", (sim.var("_sat_y") - 4) << 4)
sim.poke("_vx", 0)
sim.poke("_vy", 0)
wait_until(sim, lambda s: s.var("_phase") == 2
           and s.var("_game_state") == 1, timeout=20.0)
check("de volta ao pouso", sim.var("_phase") == 2
      and sim.var("_game_state") == 1)
clear_debris(sim)
sim.poke("_x_fp", 8 << 4)
sim.poke("_y_fp", 160 << 4)
sim.poke("_vx", 0)
sim.poke("_vy", 30)
sim.run(1.5)
check("batida custa vida", sim.var("_crashes") >= 1
      and sim.var("_lives") <= 2,
      "batidas=%d vidas=%d estado=%d" % (sim.var("_crashes"),
      sim.var("_lives"), sim.var("_game_state")))
wait_until(sim, lambda s: s.var("_game_state") == 1
           and s.var("_phase") == 2, timeout=15.0)
check("renasce na mesma fase", sim.var("_game_state") == 1
      and sim.var("_phase") == 2 and sim.var("_hull") == 100)

# sem vidas: fim de jogo, recorde e recomeco limpo
sim.poke("_lives", 0)
clear_debris(sim)
sim.poke("_x_fp", 8 << 4)
sim.poke("_y_fp", 160 << 4)
sim.poke("_vx", 0)
sim.poke("_vy", 30)
sim.run(1.5)
sim.run(6.0)
check("fim de jogo", sim.var("_game_state") == 3
      and sim.var("_hi_score") >= 950,
      "recorde=%d" % sim.var("_hi_score"))
sim.press("M", sec=0.5)
sim.run(1.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", sec=0.5)
sim.run(1.5)
check("recomeco limpo", sim.var("_game_state") == 1
      and sim.var("_score") == 0 and sim.var("_mission") == 1
      and sim.var("_phase") == 0 and sim.var("_lives") == 3)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca e propulsa, direcoes guiam
sim = Sim()
sim.run(3.0)
sim.press("9")                          # fogo do joystick
sim.run(1.5)
check("inicio por fogo", sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_phase") == 0)
clear_debris(sim)
y0 = sim.var("_shuttle_y")
hold(sim, "I", 0.8)                     # joystick sobe
check("joystick sobe com propulsao",
      sim.var("_shuttle_y") < y0 - 2
      and sim.var("_thrusts") > 0,
      "y=%d" % sim.var("_shuttle_y"))
hold(sim, "Y", 0.5)                     # joystick esquerda
check("joystick guia a esquerda", sim.var("_vx") < 0)
t0 = sim.var("_thrusts")
sim.press("9", sec=0.6)                 # fogo = propulsao
check("fogo propulsa", sim.var("_thrusts") > t0)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
