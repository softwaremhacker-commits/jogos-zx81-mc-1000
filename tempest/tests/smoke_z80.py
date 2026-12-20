#!/usr/bin/env python3
"""Smoke test do binario do TEMPEST num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (tempest, porta 0x98), fiel monocromatica RG6/HGR
256x192 (tempest-mono, porta 0x9E) e blocos SG6 64x48
(tempest-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, escolha de nivel 1 e 5, ajuda e volta,
inicio pelo teclado, movimentos Q A O P e diagonal, tiro
que abate invasor por 100, spinner que deixa espinho,
tiro que remove espinho por 5, interceptacao de missel
por 10, tanque que se divide em dois, superzapper sem
pontos, invasor que alcanca a borda e persegue, missel
que mata a nave, warp apos limpar o setor (atirar no
espinho, morrer no espinho e repetir, atravessar e
avancar de setor), pausa, fim de jogo, abandono com T
e, em maquina fresca, inicio pelo fogo com rumos,
diagonal e tiro do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "tempest"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/tempest-sg6-screen.ppm" if SG6 else
    "/tmp/tempest-mono-screen.ppm" if MONO else
    "/tmp/tempest-screen.ppm")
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
for name in ("_game_state", "_level", "_skill", "_lives",
             "_score", "_hi_score", "_px", "_py",
             "_kills", "_deaths", "_completed", "_paused",
             "_shots_fired", "_aliens_total",
             "_aliens_to_spawn", "_aliens_active",
             "_aliens_left", "_spike_count", "_zap_used",
             "_warp_timer", "_grace_timer", "_spawn_timer",
             "_missile_timer", "_frame_no",
             "_ex", "_ey", "_etype", "_ealive", "_ecool",
             "_edir", "_mx", "_my", "_mactive",
             "_sx", "_sy", "_sactive", "_bactive",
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
    """Sem spawns, misseis nem warp: 1 alienigena na fila."""
    for i in range(8):
        sim.poke_idx("_ealive", i, 0)
        sim.poke_idx("_ecool", i, 250)
    for i in range(5):
        sim.poke_idx("_mactive", i, 0)
    for i in range(4):
        sim.poke_idx("_bactive", i, 0)
    for i in range(28):
        sim.poke_idx("_sactive", i, 0)
    sim.poke("_aliens_to_spawn", 1)
    sim.poke("_spawn_timer", 9999)
    sim.poke("_missile_timer", 9999)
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
check("titulo nivel 5", sim.var("_game_state") == 0
      and sim.var("_skill") == 5
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("1"); sim.run(0.5)
check("nivel 1 dificil", sim.var("_skill") == 1
      and sim.var("_game_state") == 0)
sim.press("5"); sim.run(0.5)
check("nivel 5 facil", sim.var("_skill") == 5)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado setor 1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_skill") == 5 and sim.var("_lives") == 3
      and sim.var("_score") == 0
      and sim.var("_px") == 12 and sim.var("_py") == 88
      and sim.var("_aliens_total") == 10
      and 9 <= sim.var("_aliens_left") <= 10
      and sim.var("_zap_used") == 0
      and sim.var("_control_joystick_mode") == 0,
      "px=%d py=%d left=%d" % (sim.var("_px"), sim.var("_py"),
                               sim.var("_aliens_left")))
# cena montada para a previa mostrar os elementos
calm(sim)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke("_aliens_to_spawn", 7)
for i, (x, y, tp) in enumerate([(76, 88, 0), (104, 68, 1),
                                (92, 128, 2)]):
    sim.poke_idx("_ex", i, x); sim.poke_idx("_ey", i, y)
    sim.poke_idx("_etype", i, tp); sim.poke_idx("_edir", i, 1)
    sim.poke_idx("_ealive", i, 1)
for i, (x, y) in enumerate([(116, 68), (104, 108)]):
    sim.poke_idx("_sx", i, x); sim.poke_idx("_sy", i, y)
    sim.poke_idx("_sactive", i, 1)
sim.poke_idx("_mx", 0, 84); sim.poke_idx("_my", 0, 48)
sim.poke_idx("_mactive", 0, 1)
sim.press("\n", 0.2)   # pausa
sim.press("\n", 0.2)   # retoma: redesenha a cena montada
sim.run(0.1)
save_images(sim, PPM, PREVIEW)
calm(sim)
sim.poke("_px", 20); sim.poke("_py", 88)
sim.press("O", 0.3)
check("O recua", sim.var("_px") < 20, "px=%d" % sim.var("_px"))
sim.poke("_px", 20); sim.poke("_py", 88)
sim.press("P", 0.3)
check("P avanca", sim.var("_px") > 20, "px=%d" % sim.var("_px"))
sim.poke("_px", 12); sim.poke("_py", 88)
sim.press("Q", 0.3)
check("Q sobe", sim.var("_py") < 88, "py=%d" % sim.var("_py"))
sim.poke("_px", 12); sim.poke("_py", 88)
sim.press("A", 0.3)
check("A desce", sim.var("_py") > 88, "py=%d" % sim.var("_py"))
sim.poke("_px", 12); sim.poke("_py", 88)
sim.press2("Q", "P", 0.3)
check("diagonal Q+P", sim.var("_px") > 12
      and sim.var("_py") < 88,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
# tiro abate invasor por 100
calm(sim)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_ex", 0, 60); sim.poke_idx("_ey", 0, 88)
sim.poke_idx("_etype", 0, 0); sim.poke_idx("_ealive", 0, 1)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
sim.press("M", 0.4); sim.run(1.0)
check("tiro abate invasor por 100",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 100
      and sim.var_idx("_ealive", 0) == 0
      and sim.var("_shots_fired") >= 1,
      "score=%d" % sim.var("_score"))
# spinner atravessa e deixa espinhos atras
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_px", 12); sim.poke("_py", 28)
sim.poke_idx("_ex", 0, 96); sim.poke_idx("_ey", 0, 88)
sim.poke_idx("_etype", 0, 1); sim.poke_idx("_edir", 0, 1)
sim.poke_idx("_ealive", 0, 1)
sim.run(3.0)
check("spinner deixa espinho", sim.var("_spike_count") >= 1
      and sim.var_idx("_ex", 0) < 96,
      "spikes=%d ex=%d" % (sim.var("_spike_count"),
                           sim.var_idx("_ex", 0)))
# tiro remove espinho por 5
calm(sim)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_sx", 0, 48); sim.poke_idx("_sy", 0, 88)
sim.poke_idx("_sactive", 0, 1)
score0 = sim.var("_score")
sim.press("M", 0.4); sim.run(1.0)
check("tiro remove espinho por 5",
      sim.var_idx("_sactive", 0) == 0
      and sim.var("_score") == score0 + 5,
      "score=%d" % sim.var("_score"))
# tiro intercepta missel por 10
calm(sim)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_mx", 0, 64); sim.poke_idx("_my", 0, 88)
sim.poke_idx("_mactive", 0, 1)
score0 = sim.var("_score"); lives0 = sim.var("_lives")
sim.press("M", 0.4); sim.run(1.0)
check("intercepta missel por 10",
      sim.var_idx("_mactive", 0) == 0
      and sim.var("_score") == score0 + 10
      and sim.var("_lives") == lives0,
      "score=%d" % sim.var("_score"))
# tanque se divide em dois invasores
calm(sim)
sim.poke("_level", 3)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_ex", 0, 60); sim.poke_idx("_ey", 0, 88)
sim.poke_idx("_etype", 0, 2); sim.poke_idx("_ealive", 0, 1)
score0 = sim.var("_score")
sim.press("M", 0.4); sim.run(1.0)
check("tanque divide em dois",
      sim.var("_aliens_active") == 2
      and sim.var("_score") == score0 + 100,
      "active=%d score=%d" % (sim.var("_aliens_active"),
                              sim.var("_score")))
# superzapper limpa ativos sem pontos, uma vez por setor
calm(sim)
sim.poke("_zap_used", 0)
sim.poke("_px", 12); sim.poke("_py", 88)
for i, (x, y) in enumerate([(80, 88), (92, 68), (104, 108)]):
    sim.poke_idx("_ex", i, x); sim.poke_idx("_ey", i, y)
    sim.poke_idx("_etype", i, 0); sim.poke_idx("_ealive", i, 1)
score0 = sim.var("_score")
sim.press("Z", 0.3); sim.run(0.5)
check("superzapper sem pontos", sim.var("_zap_used") == 1
      and sim.var("_aliens_active") == 0
      and sim.var("_score") == score0
      and sim.var("_game_state") == 2,
      "active=%d score=%d" % (sim.var("_aliens_active"),
                              sim.var("_score")))
# invasor alcanca a borda e persegue a nave ao longo dela
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_ex", 0, 24); sim.poke_idx("_ey", 0, 48)
sim.poke_idx("_etype", 0, 0); sim.poke_idx("_ealive", 0, 1)
lives0 = sim.var("_lives")
sim.run(2.5)
check("invasor na borda persegue",
      sim.var_idx("_etype", 0) == 3
      and sim.var_idx("_ey", 0) > 48
      and sim.var("_lives") == lives0,
      "etype=%d ey=%d" % (sim.var_idx("_etype", 0),
                          sim.var_idx("_ey", 0)))
# missel mata a nave e relanca o setor
calm(sim)
sim.poke("_lives", 3)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_mx", 0, 40); sim.poke_idx("_my", 0, 88)
sim.poke_idx("_mactive", 0, 1)
deaths0 = sim.var("_deaths")
sim.run(3.0); wait_game(sim)
check("missel mata e relanca", sim.var("_lives") == 2
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2
      and sim.var("_px") == 12 and sim.var("_py") == 88,
      "lives=%d" % sim.var("_lives"))
# setor limpo: janela de warp
calm(sim)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_sx", 0, 64); sim.poke_idx("_sy", 0, 88)
sim.poke_idx("_sactive", 0, 1)
sim.poke("_aliens_to_spawn", 0)
sim.run(1.0)
check("setor limpo abre warp", sim.var("_game_state") == 4
      and sim.var("_warp_timer") > 0,
      "state=%d warp=%d" % (sim.var("_game_state"),
                            sim.var("_warp_timer")))
score0 = sim.var("_score")
sim.press("M", 0.4); sim.run(1.0)
check("atira no espinho antes do warp",
      sim.var_idx("_sactive", 0) == 0
      and sim.var("_score") == score0 + 5
      and sim.var("_game_state") == 4,
      "score=%d state=%d" % (sim.var("_score"),
                             sim.var("_game_state")))
# espinho na faixa mata no warp e repete a janela
sim.poke_idx("_sx", 0, 64); sim.poke_idx("_sy", 0, 88)
sim.poke_idx("_sactive", 0, 1)
sim.poke("_warp_timer", 1)
lives0 = sim.var("_lives")
sim.run(3.0)
check("espinho mata no warp e repete",
      sim.var("_lives") == lives0 - 1
      and sim.var("_game_state") == 4
      and sim.var("_px") == 12,
      "lives=%d state=%d px=%d" % (sim.var("_lives"),
                                   sim.var("_game_state"),
                                   sim.var("_px")))
# faixa livre: atravessa, bonus e proximo setor
sim.poke_idx("_sactive", 0, 0)
sim.poke("_warp_timer", 1)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.run(5.0); wait_game(sim)
check("warp avanca de setor", sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1
      and sim.var("_game_state") == 2
      and sim.var("_px") == 12,
      "level=%d state=%d" % (sim.var("_level"),
                             sim.var("_game_state")))
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0, py0 = sim.var("_px"), sim.var("_py")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0 and sim.var("_py") == py0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim)
sim.poke("_lives", 1)
sim.poke("_px", 12); sim.poke("_py", 88)
sim.poke_idx("_mx", 0, 36); sim.poke_idx("_my", 0, 88)
sim.poke_idx("_mactive", 0, 1)
sim.run(4.0)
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

# maquina fresca: fogo do joystick comeca, move e atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and 9 <= sim2.var("_aliens_left") <= 10,
      "state=%d mode=%d left=%d lives=%d" % (
          sim2.var("_game_state"),
          sim2.var("_control_joystick_mode"),
          sim2.var("_aliens_left"), sim2.var("_lives")))
calm(sim2)
sim2.poke("_px", 20); sim2.poke("_py", 88)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 20,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 20); sim2.poke("_py", 88)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 20,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 12); sim2.poke("_py", 88)
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_py") < 88,
      "py=%d" % sim2.var("_py"))
sim2.poke("_px", 12); sim2.poke("_py", 88)
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_py") > 88,
      "py=%d" % sim2.var("_py"))
sim2.poke("_px", 12); sim2.poke("_py", 88)
sim2.press2("I", "1", 0.3)
check("joystick diagonal", sim2.var("_px") > 12
      and sim2.var("_py") < 88)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick atira", sim2.var("_shots_fired") >= 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
