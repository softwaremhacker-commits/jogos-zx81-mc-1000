#!/usr/bin/env python3
"""Smoke test do binario do GALAXY JAILBREAK num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (galaxy-jailbreak, porta 0x98), fiel monocromatica
RG6/HGR 256x192 (galaxy-jailbreak-mono, porta 0x9E) e blocos
SG6 64x48 (galaxy-jailbreak-sg6, porta 0x60; renderizado aqui
pelo datasheet do MC6847, pois o EMU1000 nao renderiza SG6).
Variaveis lidas pelos enderecos do .map. A simulacao do AY
impoe a direcao do registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado com 4
generais presos e muro inteiro (26 tijolos), base O/P/5/8,
missil que mata soldado por 20, rajada com fogo segurado,
tijolo que bloqueia sem quebrar, soldado que roe tijolo e
general que escapa, bomba do general solto que mata a base,
general morto por 50 virando soldados, onda limpa avancando
de nivel com prisao reconstruida, pausa, fim de jogo,
abandono com T e, em maquina fresca, inicio pelo fogo com
esquerda/direita e tiro do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "galaxy-jailbreak"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/galaxy-jailbreak-sg6-screen.ppm" if SG6 else
    "/tmp/galaxy-jailbreak-mono-screen.ppm" if MONO else
    "/tmp/galaxy-jailbreak-screen.ppm")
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
             "_hi_score", "_px", "_paused", "_shots_fired",
             "_deaths", "_completed", "_kills_soldiers",
             "_kills_generals", "_escaped_total",
             "_generals_alive", "_soldiers_alive",
             "_bricks_left", "_frame_no", "_grace_timer",
             "_spawn_timer", "_gx", "_gy", "_galive", "_gesc", "_gdx", "_gdy",
             "_sx", "_sy", "_salive", "_stx", "_sty", "_mactive", "_bactive",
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


def calm(sim):
    for i in range(8):
        sim.poke_idx("_salive", i, 0)
    for i in range(5):
        sim.poke_idx("_mactive", i, 0)
    for i in range(4):
        sim.poke_idx("_bactive", i, 0)
    sim.poke("_spawn_timer", 9999)
    sim.poke("_grace_timer", 999)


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
sim.press("M"); sim.run(1.0); wait_game(sim)
check("inicio teclado: 4 generais presos, muro inteiro",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_px") == 64
      and sim.var("_generals_alive") == 4
      and sim.var("_bricks_left") == 26
      and sim.var("_control_joystick_mode") == 0,
      "px=%d bricks=%d" % (sim.var("_px"),
                           sim.var("_bricks_left")))
save_images(sim, PPM, PREVIEW)
calm(sim)
sim.poke("_px", 64)
sim.press("O", 0.3)
check("O move base a esquerda", sim.var("_px") < 64,
      "px=%d" % sim.var("_px"))
sim.poke("_px", 64)
sim.press("P", 0.3)
check("P move base a direita", sim.var("_px") > 64,
      "px=%d" % sim.var("_px"))
sim.poke("_px", 64)
sim.press("5", 0.3)
check("5 move a esquerda", sim.var("_px") < 64)
sim.poke("_px", 64)
sim.press("8", 0.3)
check("8 move a direita", sim.var("_px") > 64)
# missil acerta soldado: 20 pontos
calm(sim)
sim.poke("_px", 64)
sim.poke_idx("_sx", 0, 64); sim.poke_idx("_sy", 0, 120)
sim.poke_idx("_stx", 0, 64); sim.poke_idx("_sty", 0, 24)
sim.poke_idx("_salive", 0, 1)
score0 = sim.var("_score"); kills0 = sim.var("_kills_soldiers")
sim.press("M", 0.4); sim.run(1.5)
check("missil mata soldado por 20",
      sim.var("_kills_soldiers") == kills0 + 1
      and sim.var("_score") == score0 + 20
      and sim.var_idx("_salive", 0) == 0
      and sim.var("_shots_fired") >= 1,
      "score=%d" % sim.var("_score"))
# ate cinco misseis por vez: segurar fogo dispara varios
calm(sim)
sim.poke("_px", 20)
shots0 = sim.var("_shots_fired")
sim.press("M", 3.0)
check("fogo segurado dispara rajada",
      sim.var("_shots_fired") >= shots0 + 3,
      "shots=%d" % sim.var("_shots_fired"))
# tijolo bloqueia missil sem quebrar
calm(sim)
sim.run(2.0)
bricks0 = sim.var("_bricks_left")
sim.poke("_px", 64)
sim.press("M", 0.3); sim.run(2.5)
check("tijolo bloqueia e nao quebra",
      sim.var("_bricks_left") == bricks0
      and sim.var("_generals_alive") == 4,
      "bricks=%d" % sim.var("_bricks_left"))
# soldado roe tijolo e general escapa
calm(sim)
sim.poke("_grace_timer", 999)
bricks0 = sim.var("_bricks_left")
esc0 = sim.var("_escaped_total")
sim.poke_idx("_sx", 0, 64); sim.poke_idx("_sy", 0, 78)
sim.poke_idx("_stx", 0, 64); sim.poke_idx("_sty", 0, 60)
sim.poke_idx("_salive", 0, 1)
sim.run(25.0)
check("soldado remove tijolo", sim.var("_bricks_left") == bricks0 - 1,
      "bricks=%d" % sim.var("_bricks_left"))
check("general escapa pela brecha",
      sim.var("_escaped_total") == esc0 + 1
      and any(sim.var_idx("_gesc", i) for i in range(4)))
# general solto solta bomba que mata a base
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_lives", 3)
# general 0 solto bem acima da base, forcando bomba
for i in range(4):
    sim.poke_idx("_galive", i, 1 if i == 0 else 0)
    sim.poke_idx("_gesc", i, 1 if i == 0 else 0)
sim.poke_idx("_gx", 0, 64); sim.poke_idx("_gy", 0, 100)
sim.poke_idx("_gdx", 0, 0); sim.poke_idx("_gdy", 0, 0)
sim.poke("_px", 64)
deaths0 = sim.var("_deaths")
for _ in range(40):
    sim.run(0.5)
    if sim.var("_deaths") > deaths0:
        break
check("bomba do general mata a base",
      sim.var("_deaths") == deaths0 + 1
      and sim.var("_lives") == 2
      and sim.var("_game_state") == 2,
      "lives=%d deaths=%d" % (sim.var("_lives"),
                              sim.var("_deaths")))
# missil mata general solto: 50 e vira soldados
sim.run(3.0)   # deixa o die_player (som + redesenho) terminar
calm(sim)
sim.poke("_grace_timer", 999)
for i in range(4):
    sim.poke_idx("_galive", i, 1 if i == 0 else 0)
    sim.poke_idx("_gesc", i, 1 if i == 0 else 0)
sim.poke_idx("_gx", 0, 64); sim.poke_idx("_gy", 0, 110)
sim.poke_idx("_gdx", 0, 0); sim.poke_idx("_gdy", 0, 0)
sim.poke("_px", 64)
score0 = sim.var("_score"); kg0 = sim.var("_kills_generals")
sim.press("M", 0.4); sim.run(1.5)
check("general vale 50 e vira soldados",
      sim.var("_kills_generals") == kg0 + 1
      and sim.var("_score") >= score0 + 50
      and sim.var("_soldiers_alive") >= 3,
      "score=%d soldiers=%d shots=%d galive=%d g=%d,%d px=%d state=%d grace=%d" % (
          sim.var("_score"), sim.var("_soldiers_alive"),
          sim.var("_shots_fired"), sim.var_idx("_galive", 0),
          sim.var_idx("_gx", 0), sim.var_idx("_gy", 0),
          sim.var("_px"), sim.var("_game_state"),
          sim.var("_grace_timer")))
# limpar a onda avanca de nivel e reconstroi a prisao
calm(sim)
for i in range(4):
    sim.poke_idx("_galive", i, 0)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.run(1.0)
check("onda limpa entra em transicao",
      sim.var("_completed") == comp0 + 1
      and sim.var("_level") == level0 + 1)
sim.run(4.0); wait_game(sim)
check("nivel seguinte com prisao nova",
      sim.var("_game_state") == 2
      and sim.var("_generals_alive") == 4
      and sim.var("_bricks_left") == 26,
      "level=%d bricks=%d" % (sim.var("_level"),
                              sim.var("_bricks_left")))
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima vida perdida para bomba
calm(sim)
sim.poke("_lives", 1)
sim.poke("_grace_timer", 0)
for i in range(4):
    sim.poke_idx("_galive", i, 1 if i == 0 else 0)
    sim.poke_idx("_gesc", i, 1 if i == 0 else 0)
sim.poke_idx("_gx", 0, 64); sim.poke_idx("_gy", 0, 100)
sim.poke_idx("_gdx", 0, 0); sim.poke_idx("_gdy", 0, 0)
sim.poke("_px", 64)
for _ in range(40):
    sim.run(0.5)
    if sim.var("_game_state") == 3:
        break
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.run(3.0)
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
      and sim2.var("_generals_alive") == 4)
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
