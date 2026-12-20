#!/usr/bin/env python3
"""Smoke test do binario do JOUST num emulador Z80.

Mesmo harness da sequencia 24: carrega o binario em 0x0100,
entra em 0x0200 (gaming/TLOAD), simula AY-3-8910 e porta
0x80, interrupt de 368 Hz, VRAM 0x8000. Variantes CG6
(joust, 0x98), RG6/HGR (joust-mono, 0x9E) e SG6 (joust-sg6,
0x60; EMU1000 nao renderiza SG6, decodificado aqui).
Variaveis pelos enderecos do .map; reg7 comeca errado.

Roteiro na matriz, mesmo nas tres versoes: titulo, ajuda,
inicio pelo teclado, correr O/P, bater asas, gravidade,
pouso em plataforma, volta pela borda, duelo vencido pela
lanca alta com ovo, recolher ovo, ovo que choca, empate
que rebate, duelo perdido, lava, pterodactilo que surge,
morre para a lanca e mata por baixo, onda limpa, pausa,
fim de jogo, abandono com T e, em maquina fresca,
joystick (fogo comeca, esquerda, direita, fogo e cima
batem asas).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "joust"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/joust-sg6-screen.ppm" if SG6 else
    "/tmp/joust-mono-screen.ppm" if MONO else
    "/tmp/joust-screen.ppm")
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
             "_hi_score", "_px", "_py", "_vx", "_vy",
             "_facing", "_grounded", "_kills", "_deaths",
             "_completed", "_paused", "_flaps",
             "_eggs_collected", "_enemies_alive",
             "_enemies_initial", "_spawn_queue",
             "_invuln_timer", "_ptero_active", "_ptero_x",
             "_ptero_y", "_ptero_vx", "_ptero_timer",
             "_frame_no", "_ex", "_ey", "_ealive", "_etype",
             "_evx", "_evy", "_ecool", "_egg_active",
             "_egg_x", "_egg_y", "_egg_timer",
             "_egg_grounded", "_joust_cool", "_flap_cool",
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
    for i in range(4):
        sim.poke_idx("_ealive", i, 0)
        sim.poke_idx("_egg_active", i, 0)
        sim.poke_idx("_ecool", i, 99)
    sim.poke("_spawn_queue", 1)   # segura a onda sem respawn ja
    sim.poke("_frame_no", 1)
    sim.poke("_ptero_timer", 9999)
    sim.poke("_ptero_active", 0)
    sim.poke("_invuln_timer", 999)
    sim.poke("_joust_cool", 0)
    sim.poke("_flap_cool", 0)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def place(sim, x, y, vx=0, vy=0, grounded=0, facing=1):
    sim.poke("_px", x); sim.poke("_py", y)
    sim.poke("_vx", vx); sim.poke("_vy", vy)
    sim.poke("_grounded", grounded); sim.poke("_facing", facing)


def enemy(sim, i, x, y, vx=0, vy=0, etype=0):
    sim.poke_idx("_ex", i, x); sim.poke_idx("_ey", i, y)
    sim.poke_idx("_evx", i, vx & 0xFF)
    sim.poke_idx("_evy", i, vy & 0xFF)
    sim.poke_idx("_etype", i, etype)
    sim.poke_idx("_ecool", i, 99)
    sim.poke_idx("_ealive", i, 1)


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
check("inicio teclado onda 1 com 3 inimigos",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_px") == 64 and sim.var("_py") == 86
      and sim.var("_enemies_initial") == 3
      and sim.var("_enemies_alive") == 3
      and sim.var("_spawn_queue") == 0
      and sim.var("_control_joystick_mode") == 0,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
sim.poke("_invuln_timer", 0); sim.run(0.3)
save_images(sim, PPM, PREVIEW)
calm(sim)
place(sim, 64, 86, grounded=1)
sim.press("O", 0.3)
check("O corre para a esquerda", sim.var("_facing") == -1
      and sim.var("_px") < 64, "px=%d" % sim.var("_px"))
calm(sim); place(sim, 64, 86, grounded=1)
sim.press("P", 0.3)
check("P corre para a direita", sim.var("_facing") == 1
      and sim.var("_px") > 64, "px=%d" % sim.var("_px"))
calm(sim); place(sim, 64, 86, grounded=1)
flaps0 = sim.var("_flaps")
sim.press("M", 0.15)
check("M bate asas e sobe", sim.var("_flaps") > flaps0
      and sim.var("_py") < 86,
      "py=%d flaps=%d" % (sim.var("_py"), sim.var("_flaps")))
calm(sim); place(sim, 64, 40)
sim.run(0.5)
check("gravidade puxa para baixo", sim.var("_py") > 40
      and sim.var("_vy") > 0, "py=%d vy=%d"
      % (sim.var("_py"), sim.var("_vy")))
calm(sim); place(sim, 64, 70, vy=2)
sim.run(1.0)
check("pousa na plataforma central", sim.var("_py") == 86
      and sim.var("_grounded") == 1,
      "py=%d gr=%d" % (sim.var("_py"), sim.var("_grounded")))
calm(sim); place(sim, 2, 40, vx=-2, facing=-1)
sim.run(0.5)
check("borda lateral da a volta", sim.var("_px") > 100,
      "px=%d" % sim.var("_px"))
# duelo vencido pela lanca mais alta: 500 e ovo
calm(sim); sim.poke("_invuln_timer", 0)
sim.poke("_score", 0); sim.poke("_kills", 0)
eggs0 = sim.var("_eggs_collected")
place(sim, 64, 71, vy=-1)
enemy(sim, 0, 64, 76)
sim.run(0.4)
check("lanca alta vence por 500 e vira ovo",
      sim.var("_kills") == 1
      and sim.var("_score") in (500, 750)
      and sim.var_idx("_ealive", 0) == 0
      and (sim.var_idx("_egg_active", 0) == 1
           or sim.var("_eggs_collected") == eggs0 + 1),
      "score=%d" % sim.var("_score"))
# recolher o ovo: 250
calm(sim)
sim.poke_idx("_egg_active", 0, 1)
sim.poke_idx("_egg_x", 0, 64); sim.poke_idx("_egg_y", 0, 86)
sim.poke_idx("_egg_timer", 0, 200)
sim.poke_idx("_egg_grounded", 0, 1)
place(sim, 64, 86, grounded=1)
score0 = sim.var("_score"); eggs0 = sim.var("_eggs_collected")
sim.run(0.5)
check("recolher ovo vale 250",
      sim.var("_score") == score0 + 250
      and sim.var("_eggs_collected") == eggs0 + 1
      and sim.var_idx("_egg_active", 0) == 0,
      "score=%d" % sim.var("_score"))
# ovo esquecido choca cavaleiro novo (hunter)
calm(sim)
sim.poke_idx("_egg_active", 0, 1)
sim.poke_idx("_egg_x", 0, 26); sim.poke_idx("_egg_y", 0, 126)
sim.poke_idx("_egg_timer", 0, 2)
sim.poke_idx("_egg_grounded", 0, 1)
place(sim, 64, 86, grounded=1)
sim.run(0.5)
check("ovo esquecido choca hunter",
      sim.var_idx("_egg_active", 0) == 0
      and sim.var_idx("_ealive", 0) == 1
      and sim.var_idx("_etype", 0) == 1)
# empate de altura rebate os dois
calm(sim); sim.poke("_invuln_timer", 0)
lives0 = sim.var("_lives")
place(sim, 60, 70, vx=1)
enemy(sim, 0, 64, 70)
sim.run(0.3)
check("empate rebate sem morte",
      sim.var("_lives") == lives0
      and sim.var_idx("_ealive", 0) == 1
      and sim.var("_vx") == -2,
      "vx=%d px=%d" % (sim.var("_vx"), sim.var("_px")))
# duelo perdido pela lanca mais baixa
calm(sim); sim.poke("_invuln_timer", 0)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
place(sim, 64, 76)
enemy(sim, 0, 64, 70)
sim.run(2.0)
check("lanca baixa perde vida e renasce",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2,
      "lives=%d de %d px=%d py=%d" % (sim.var("_lives"),
      lives0, sim.var("_px"), sim.var("_py")))
# lava mata
calm(sim); sim.poke("_invuln_timer", 0)
lives0 = sim.var("_lives")
place(sim, 64, 178, vy=3)
sim.run(3.0)
check("lava mata e renasce", sim.var("_lives") == lives0 - 1
      and sim.var("_py") == 86, "lives=%d" % sim.var("_lives"))
# pterodactilo surge com o tempo
calm(sim); place(sim, 64, 86, grounded=1)
sim.poke("_ptero_timer", 1)
sim.run(0.5)
check("pterodactilo surge", sim.var("_ptero_active") == 1)
# lanca alinhada e nao mais baixa mata o pterodactilo: 1000
calm(sim); sim.poke("_invuln_timer", 0)
place(sim, 64, 70, facing=1)
sim.poke("_ptero_active", 1)
sim.poke("_ptero_x", 72); sim.poke("_ptero_y", 72)
sim.poke("_ptero_vx", -2)
score0 = sim.var("_score")
sim.run(0.5)
check("lanca mata pterodactilo por 1000",
      sim.var("_ptero_active") == 0
      and sim.var("_score") == score0 + 1000,
      "score=%d" % sim.var("_score"))
# por baixo, o pterodactilo mata
calm(sim); sim.poke("_invuln_timer", 0)
sim.poke("_lives", 3)
lives0 = sim.var("_lives")
place(sim, 64, 86, grounded=1, facing=1)
sim.poke("_ptero_active", 1)
sim.poke("_ptero_x", 72); sim.poke("_ptero_y", 80)
sim.poke("_ptero_vx", -2)
sim.run(2.0)
check("pterodactilo mata por baixo",
      sim.var("_lives") == lives0 - 1,
      "lives=%d de %d px=%d py=%d ptero=%d,%d" % (
          sim.var("_lives"), lives0, sim.var("_px"),
          sim.var("_py"), sim.var("_ptero_x"),
          sim.var("_ptero_y")))
# onda limpa avanca para a onda 2 com 4 inimigos
calm(sim); place(sim, 64, 86, grounded=1)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.poke("_spawn_queue", 0)
sim.run(1.0)
check("onda limpa avanca", sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1,
      "level=%d state=%d" % (sim.var("_level"),
                             sim.var("_game_state")))
sim.run(3.0); wait_game(sim)
check("onda 2 entra com 4 inimigos",
      sim.var("_game_state") == 2
      and sim.var("_enemies_initial") == 4
      and sim.var("_enemies_alive") == 4,
      "alive=%d" % sim.var("_enemies_alive"))
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0, py0 = sim.var("_px"), sim.var("_py")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0 and sim.var("_py") == py0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim); sim.poke("_lives", 1); sim.poke("_invuln_timer", 0)
place(sim, 64, 178, vy=3)
sim.run(2.5)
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

# maquina fresca: fogo do joystick comeca, move e bate asas
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_enemies_alive") == 3)
calm(sim2); place(sim2, 64, 86, grounded=1)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_facing") == -1
      and sim2.var("_px") < 64, "px=%d" % sim2.var("_px"))
calm(sim2); place(sim2, 64, 86, grounded=1)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_facing") == 1
      and sim2.var("_px") > 64, "px=%d" % sim2.var("_px"))
calm(sim2); place(sim2, 64, 86, grounded=1)
flaps0 = sim2.var("_flaps")
sim2.press("9", 0.3)
check("fogo do joystick bate asas",
      sim2.var("_flaps") > flaps0,
      "py=%d" % sim2.var("_py"))
calm(sim2); place(sim2, 64, 86, grounded=1)
flaps0 = sim2.var("_flaps")
sim2.press("I", 0.3)
check("cima do joystick bate asas",
      sim2.var("_flaps") > flaps0,
      "py=%d" % sim2.var("_py"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
