#!/usr/bin/env python3
"""Smoke test do binario do SPACE PANIC num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (space-panic, porta 0x98), fiel monocromatica RG6/HGR
256x192 (space-panic-mono, porta 0x9E) e blocos SG6 64x48
(space-panic-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado no
nivel 1 com 3 alienigenas, movimentos O/P, escada sobe e
desce, cavar e tampar buraco, ultimo chao incavavel,
alienigena que cai no buraco e fica preso, pancada que
mata forca 1, forte que sobrevive a queda de um andar,
buracos alinhados que matam forca 2, preso que escapa
mais forte, queda do mineiro pelo buraco, contato que
mata, oxigenio que acaba e mata, nivel limpo avancando,
pausa, fim de jogo, abandono com T e, em maquina fresca,
inicio pelo fogo com rumos, escada e pa do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "space-panic"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/space-panic-sg6-screen.ppm" if SG6 else
    "/tmp/space-panic-mono-screen.ppm" if MONO else
    "/tmp/space-panic-screen.ppm")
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
for name in ("_game_state", "_level", "_lives",
             "_score", "_hi_score", "_px", "_py", "_prow",
             "_facing", "_pstate", "_kills",
             "_deaths", "_completed", "_paused",
             "_digs", "_hits", "_oxygen",
             "_aliens_alive", "_aliens_initial",
             "_holes_dug", "_grace_timer", "_frame_no",
             "_ax", "_ay", "_arow", "_aalive", "_astate",
             "_astrength", "_atimer", "_hole",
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


FLOOR_Y = [44, 76, 108, 140, 172]


def poke_timer(sim, i, value):
    addr = symbols["_atimer"] + i * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def timer(sim, i):
    addr = symbols["_atimer"] + i * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)


def place(sim, x, row, facing=1):
    sim.poke("_px", x)
    sim.poke("_py", FLOOR_Y[row])
    sim.poke("_prow", row)
    sim.poke("_facing", facing)
    sim.poke("_pstate", 0)


def set_alien(sim, i, x, row, state, strength):
    sim.poke_idx("_aalive", i, 1)
    sim.poke_idx("_ax", i, x)
    sim.poke_idx("_ay", i, FLOOR_Y[row])
    sim.poke_idx("_arow", i, row)
    sim.poke_idx("_astate", i, state)
    sim.poke_idx("_astrength", i, strength)
    poke_timer(sim, i, 30000)


def calm(sim):
    """Alienigenas presos longe, oxigenio cheio, tregua longa."""
    for i in range(6):
        set_alien(sim, i, 100 + i * 3, 0, 1, 1)
        sim.poke_idx("_hole", i, 0)
    for i in range(80):
        sim.poke_idx("_hole", i, 0)
    sim.poke("_grace_timer", 999)
    sim.poke("_oxygen", 2700)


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
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado nivel 1 com 3 alienigenas",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_px") == 24 and sim.var("_prow") == 4
      and sim.var("_aliens_initial") == 3
      and sim.var("_aliens_alive") == 3
      and sim.var("_control_joystick_mode") == 0,
      "px=%d aliens=%d" % (sim.var("_px"),
                           sim.var("_aliens_alive")))
sim.poke("_grace_timer", 999)  # previa sem captura no meio do quadro
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
calm(sim)
place(sim, 64, 4)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 64 and sim.var("_facing") == -1,
      "px=%d" % sim.var("_px"))
place(sim, 64, 4)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 64 and sim.var("_facing") == 1,
      "px=%d" % sim.var("_px"))
# escada: vao entre andares 3 e 4 nas colunas 5 e 10
place(sim, 44, 4)
sim.press("I", 0.3); sim.run(1.0)
check("I sobe escada", sim.var("_prow") == 3
      and sim.var("_py") == FLOOR_Y[3],
      "prow=%d py=%d" % (sim.var("_prow"), sim.var("_py")))
sim.press("Q", 0.3); sim.run(1.0)
check("Q desce escada", sim.var("_prow") == 4
      and sim.var("_py") == FLOOR_Y[4],
      "prow=%d" % sim.var("_prow"))
# cavar e tampar na casa a frente
calm(sim)
place(sim, 64, 3, 1)
digs0 = sim.var("_digs")
sim.press("M", 0.3); sim.run(0.5)
check("M cava buraco a frente",
      sim.var_idx("_hole", 3 * 16 + 9) == 1
      and sim.var("_digs") == digs0 + 1
      and sim.var("_holes_dug") >= 1,
      "digs=%d" % sim.var("_digs"))
sim.press("M", 0.3); sim.run(0.5)
check("M tampa buraco vazio",
      sim.var_idx("_hole", 3 * 16 + 9) == 0)
place(sim, 64, 4, 1)
digs0 = sim.var("_digs")
sim.press("M", 0.3); sim.run(0.5)
check("ultimo chao nao se cava",
      sim.var_idx("_hole", 4 * 16 + 9) == 0
      and sim.var("_digs") == digs0)
# alienigena pisa no buraco e fica preso
calm(sim)
place(sim, 20, 3, 1)
sim.poke_idx("_hole", 3 * 16 + 9, 1)
set_alien(sim, 0, 88, 3, 0, 1)
sim.poke("_grace_timer", 0)
sim.run(2.0)
check("alienigena cai no buraco e fica preso",
      sim.var_idx("_astate", 0) == 1
      and sim.var_idx("_arow", 0) == 3
      and timer(sim, 0) > 0,
      "state=%d timer=%d" % (sim.var_idx("_astate", 0),
                             timer(sim, 0)))
# pancada mata forca 1 com queda de um andar: 100
place(sim, 68, 3, 1)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
hits0 = sim.var("_hits")
sim.press("M", 0.3); sim.run(2.0)
check("pancada derruba e mata forca 1 por 100",
      sim.var_idx("_aalive", 0) == 0
      and sim.var("_kills") == kills0 + 1
      and sim.var("_hits") == hits0 + 1
      and sim.var("_score") == score0 + 100
      and sim.var_idx("_hole", 3 * 16 + 9) == 0,
      "score=%d" % sim.var("_score"))
# forca 2 sobrevive a queda de um andar
calm(sim)
place(sim, 68, 2, 1)
sim.poke_idx("_hole", 2 * 16 + 9, 1)
set_alien(sim, 0, 76, 2, 1, 2)
score0 = sim.var("_score")
sim.press("M", 0.3); sim.run(1.2)
check("forca 2 sobrevive a queda de um andar",
      sim.var_idx("_aalive", 0) == 1
      and sim.var_idx("_astate", 0) == 0
      and sim.var_idx("_arow", 0) == 3
      and sim.var("_score") == score0,
      "arow=%d score=%d" % (sim.var_idx("_arow", 0),
                            sim.var("_score")))
# buracos alinhados: forca 2 cai dois andares e morre (250)
calm(sim)
place(sim, 68, 1, 1)
sim.poke_idx("_hole", 1 * 16 + 9, 1)
sim.poke_idx("_hole", 2 * 16 + 9, 1)
set_alien(sim, 0, 76, 1, 1, 2)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
sim.press("M", 0.3); sim.run(2.0)
check("buracos alinhados matam forca 2 por 250",
      sim.var_idx("_aalive", 0) == 0
      and sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 250,
      "score=%d" % sim.var("_score"))
# preso escapa, tampa o buraco e fica mais forte
calm(sim)
place(sim, 20, 4, 1)
sim.poke_idx("_hole", 2 * 16 + 9, 1)
set_alien(sim, 0, 76, 2, 1, 1)
poke_timer(sim, 0, 5)
sim.run(1.0)
check("preso escapa mais forte e tampa o buraco",
      sim.var_idx("_astate", 0) == 0
      and sim.var_idx("_astrength", 0) == 2
      and sim.var_idx("_hole", 2 * 16 + 9) == 0,
      "forca=%d" % sim.var_idx("_astrength", 0))
# mineiro cai pelo proprio buraco (atalho)
calm(sim)
sim.poke_idx("_hole", 2 * 16 + 8, 1)
place(sim, 68, 2, 1)
sim.run(1.5)
check("mineiro cai pelo buraco", sim.var("_prow") == 3
      and sim.var("_py") == FLOOR_Y[3],
      "prow=%d" % sim.var("_prow"))
# contato com alienigena solto mata e relanca o nivel
calm(sim)
place(sim, 40, 4, 1)
set_alien(sim, 0, 40, 4, 0, 1)
sim.poke("_grace_timer", 0)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(2.0); wait_game(sim)
check("contato mata e relanca o nivel",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_level") == 1 and sim.var("_prow") == 4
      and sim.var("_aliens_alive") == 3,
      "lives=%d" % sim.var("_lives"))
# oxigenio acabando mata
calm(sim)
sim.poke("_oxygen", 5)
lives0 = sim.var("_lives")
sim.run(2.0); wait_game(sim)
check("sem oxigenio morre", sim.var("_lives") == lives0 - 1
      and sim.var("_oxygen") > 2000,
      "lives=%d o2=%d" % (sim.var("_lives"), sim.var("_oxygen")))
# limpar o nivel avanca
calm(sim)
for i in range(1, 6):
    sim.poke_idx("_aalive", i, 0)
place(sim, 68, 3, 1)
sim.poke_idx("_hole", 3 * 16 + 9, 1)
set_alien(sim, 0, 76, 3, 1, 1)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.press("M", 0.3); sim.run(2.0)
check("nivel limpo anuncia", sim.var("_game_state") == 4
      and sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1,
      "state=%d level=%d" % (sim.var("_game_state"),
                             sim.var("_level")))
sim.run(3.0); wait_game(sim)
check("nivel 2 com 4 alienigenas", sim.var("_game_state") == 2
      and sim.var("_level") == 2
      and sim.var("_aliens_alive") == 4)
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
sim.poke("_lives", 1)
sim.poke("_oxygen", 5)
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

# maquina fresca: fogo do joystick comeca, move, escada e cava
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_aliens_alive") == 3)
calm(sim2)
place(sim2, 64, 4)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 64,
      "px=%d" % sim2.var("_px"))
place(sim2, 64, 4)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 64,
      "px=%d" % sim2.var("_px"))
place(sim2, 44, 4)
sim2.press("I", 0.3); sim2.run(1.0)
check("joystick sobe escada", sim2.var("_prow") == 3,
      "prow=%d" % sim2.var("_prow"))
sim2.press("Q", 0.3); sim2.run(1.0)
check("joystick desce escada", sim2.var("_prow") == 4,
      "prow=%d" % sim2.var("_prow"))
place(sim2, 64, 3, 1)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick cava",
      sim2.var_idx("_hole", 3 * 16 + 9) == 1
      and sim2.var("_digs") >= 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
