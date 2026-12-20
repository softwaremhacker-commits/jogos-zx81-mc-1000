#!/usr/bin/env python3
"""Smoke test do binario do CARNIVAL num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (carnival, porta 0x98), fiel monocromatica RG6/HGR
256x192 (carnival-mono, porta 0x9E) e blocos SG6 64x48
(carnival-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado na
galeria 1 com 24 alvos e 65 balas, movimentos O/P, coruja
da fileira de cima por 50, coelho da de baixo por 10,
placa de +5 balas, letras B-O-N-U-S na ordem com bonus,
letra fora de ordem cancelando, cachimbo por 90 e par da
mesma cor em tiros seguidos por 4x, erro derrubando o
valor do cachimbo, painel especial de pontos e de balas,
nota ligando/desligando a musica, pato em voo comendo 10
balas e abatido por 0, pato escapando da fileira de
baixo, galeria limpa com sobra de balas a 50 cada, fase
do urso com acerto por 50 invertendo o rumo, urso saindo
e nova galeria com 55 balas, pausa, fim de jogo sem
balas, abandono com T e, em maquina fresca, inicio pelo
fogo com rumos e tiro do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "carnival"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/carnival-sg6-screen.ppm" if SG6 else
    "/tmp/carnival-mono-screen.ppm" if MONO else
    "/tmp/carnival-screen.ppm")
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
for name in ("_game_state", "_level", "_score", "_hi_score",
             "_px", "_py", "_bullets", "_kills", "_deaths",
             "_completed", "_paused", "_shots_fired",
             "_targets_alive", "_targets_initial",
             "_ducks_eaten", "_bonus_next", "_bonus_value",
             "_bonus_dead", "_bonus_awarded", "_pipes_mask",
             "_pipe_value", "_pipe_phase", "_pipe_timer",
             "_last_pipe_color", "_pipe_hits", "_panel_active",
             "_panel_kind", "_panel_sign", "_panel_value",
             "_panel_timer", "_music_on", "_phase",
             "_bears_alive", "_bear_hits", "_bullet_active",
             "_grace_timer", "_frame_no",
             "_tx", "_ty", "_talive", "_ttype", "_trow",
             "_tmode", "_tval", "_tdir", "_pipe_x", "_pipe_y",
             "_bear_x", "_bear_y", "_bear_alive", "_bear_dir",
             "_bear_speed", "_control_joystick_mode",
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
    for i in range(28):
        sim.poke_idx("_talive", i, 0)
        sim.poke_idx("_tmode", i, 0)
    sim.poke("_panel_active", 0)
    sim.poke("_bullet_active", 0)
    sim.poke("_grace_timer", 999)
    sim.poke("_pipe_timer", 30000)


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


def put_target(sim, i, x, y, ttype, row, val=0, mode=0):
    sim.poke_idx("_tx", i, x)
    sim.poke_idx("_ty", i, y)
    sim.poke_idx("_ttype", i, ttype)
    sim.poke_idx("_trow", i, row)
    sim.poke_idx("_tval", i, val)
    sim.poke_idx("_tmode", i, mode)
    sim.poke_idx("_tdir", i, 1)
    sim.poke_idx("_talive", i, 1)


def shoot(sim, x):
    sim.poke("_px", x)
    sim.press("M", 0.3)
    sim.run(1.5)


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
check("inicio teclado galeria 1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_phase") == 0 and sim.var("_score") == 0
      and sim.var("_bullets") == 65 and sim.var("_px") == 64
      and sim.var("_targets_initial") == 24
      and sim.var("_targets_alive") == 24
      and sim.var("_pipes_mask") == 0xFF
      and sim.var("_music_on") == 1
      and sim.var("_control_joystick_mode") == 0,
      "balas=%d alvos=%d" % (sim.var("_bullets"),
                             sim.var("_targets_alive")))
save_images(sim, PPM, PREVIEW)
calm(sim)
sim.poke("_px", 64)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 64, "px=%d" % sim.var("_px"))
sim.poke("_px", 64)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 64, "px=%d" % sim.var("_px"))
# coruja da fileira de cima vale 50 e gasta 1 bala
calm(sim)
put_target(sim, 0, 64, 52, 0, 0)
put_target(sim, 1, 20, 52, 0, 0)
score0 = sim.var("_score"); bal0 = sim.var("_bullets")
shoot(sim, 64)
check("coruja do topo por 50",
      sim.var("_score") == score0 + 50
      and sim.var("_bullets") == bal0 - 1
      and sim.var_idx("_talive", 0) == 0,
      "score=%d balas=%d" % (sim.var("_score"),
                             sim.var("_bullets")))
# coelho da fileira de baixo vale 10
calm(sim)
put_target(sim, 0, 64, 100, 1, 2)
put_target(sim, 1, 20, 52, 0, 0)
score0 = sim.var("_score")
shoot(sim, 64)
check("coelho de baixo por 10",
      sim.var("_score") == score0 + 10
      and sim.var_idx("_talive", 0) == 0,
      "score=%d" % sim.var("_score"))
# placa de balas da +5 (liquido +4)
calm(sim)
put_target(sim, 0, 64, 52, 4, 0, val=5)
put_target(sim, 1, 20, 52, 0, 0)
bal0 = sim.var("_bullets")
shoot(sim, 64)
check("placa da 5 balas", sim.var("_bullets") == bal0 + 4
      and sim.var_idx("_talive", 0) == 0,
      "balas=%d" % sim.var("_bullets"))
# letras BONUS na ordem: B fixa o valor, S paga o bonus
calm(sim)
sim.poke("_bonus_next", 0); sim.poke("_bonus_dead", 0)
sim.poke("_bonus_value", 0)
put_target(sim, 1, 20, 52, 0, 0)
score0 = sim.var("_score")
put_target(sim, 0, 64, 76, 3, 1, val=ord("B"))
shoot(sim, 64)
check("B fixa o valor do bonus",
      sim.var("_bonus_next") == 1
      and sim.var("_bonus_value") > 0
      and sim.var("_score") == score0 + 30,
      "bonus=%d score=%d" % (sim.var("_bonus_value"),
                             sim.var("_score")))
bonus_val = sim.var("_bonus_value")
for letter in "ONU":
    calm(sim)
    put_target(sim, 1, 20, 52, 0, 0)
    put_target(sim, 0, 64, 76, 3, 1, val=ord(letter))
    shoot(sim, 64)
check("O N U avancam o bonus", sim.var("_bonus_next") == 4,
      "next=%d" % sim.var("_bonus_next"))
calm(sim)
put_target(sim, 1, 20, 52, 0, 0)
put_target(sim, 0, 64, 76, 3, 1, val=ord("S"))
score0 = sim.var("_score"); aw0 = sim.var("_bonus_awarded")
shoot(sim, 64)
check("S paga o bonus",
      sim.var("_bonus_next") == 5
      and sim.var("_bonus_awarded") == aw0 + 1
      and sim.var("_score") == score0 + 30 + bonus_val,
      "score=%d" % sim.var("_score"))
# letra fora de ordem cancela
calm(sim)
sim.poke("_bonus_next", 0); sim.poke("_bonus_dead", 0)
sim.poke("_bonus_value", 0)
put_target(sim, 1, 20, 52, 0, 0)
put_target(sim, 0, 64, 76, 3, 1, val=ord("N"))
shoot(sim, 64)
check("letra fora de ordem cancela",
      sim.var("_bonus_dead") == 1
      and sim.var("_bonus_next") == 0)
# cachimbo: primeiro vale o valor, par da cor em seguida 4x
calm(sim)
sim.poke("_pipes_mask", 0xFF); sim.poke("_pipe_value", 90)
sim.poke("_pipe_phase", 0); sim.poke("_last_pipe_color", -1)
sim.run(0.5)
score0 = sim.var("_score")
shoot(sim, 64)          # cachimbo 4 em (64,40)
check("cachimbo pelo valor",
      sim.var("_score") == score0 + 90
      and sim.var("_pipes_mask") == 0xEF
      and sim.var("_pipe_value") == 90,
      "score=%d mask=%02x" % (sim.var("_score"),
                              sim.var("_pipes_mask")))
score0 = sim.var("_score")
shoot(sim, 55)          # cachimbo 5, mesma cor, em (55,36)
check("par da mesma cor vale 4x",
      sim.var("_score") == score0 + 360
      and sim.var("_pipes_mask") == 0xCF,
      "score=%d mask=%02x" % (sim.var("_score"),
                              sim.var("_pipes_mask")))
score0 = sim.var("_score")
shoot(sim, 10); sim.run(2.0)  # erro: valor cai
check("erro derruba valor do cachimbo",
      sim.var("_score") == score0
      and sim.var("_pipe_value") == 89
      and sim.var("_last_pipe_color") == -1,
      "valor=%d" % sim.var("_pipe_value"))
# painel especial: menos pontos (valor parado) e mais balas
calm(sim)
sim.poke("_panel_active", 1); sim.poke("_panel_kind", 0)
sim.poke("_panel_sign", -1); sim.poke("_panel_value", 100)
sim.poke("_panel_timer", 999)
score0 = sim.var("_score")
shoot(sim, 14)
check("painel tira 100 pontos",
      sim.var("_score") == score0 - 100
      and sim.var("_panel_active") == 0,
      "score=%d" % sim.var("_score"))
calm(sim)
sim.poke("_panel_active", 1); sim.poke("_panel_kind", 1)
sim.poke("_panel_sign", 1); sim.poke("_panel_value", 10)
sim.poke("_panel_timer", 999)
bal0 = sim.var("_bullets")
shoot(sim, 14)
check("painel da balas (valor cai com o tempo)",
      sim.var("_bullets") > bal0
      and sim.var("_panel_active") == 0,
      "balas=%d" % sim.var("_bullets"))
# nota musical liga/desliga
calm(sim)
sim.poke("_music_on", 1)
shoot(sim, 116)
check("nota desliga a musica", sim.var("_music_on") == 0)
shoot(sim, 116)
check("nota religa a musica", sim.var("_music_on") == 1)
# pato em voo come 10 balas
calm(sim)
put_target(sim, 0, 30, 150, 2, 2, mode=1)
put_target(sim, 1, 20, 52, 0, 0)
bal0 = sim.var("_bullets"); eat0 = sim.var("_ducks_eaten")
sim.poke("_px", 64)
sim.run(2.5)
check("pato em voo come 10 balas",
      sim.var("_ducks_eaten") == eat0 + 1
      and sim.var("_bullets") == bal0 - 10
      and sim.var_idx("_talive", 0) == 0,
      "balas=%d" % sim.var("_bullets"))
# pato em voo abatido vale 0
calm(sim)
put_target(sim, 0, 64, 100, 2, 2, mode=1)
put_target(sim, 1, 20, 52, 0, 0)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
shoot(sim, 64)
check("pato em voo abatido vale 0",
      sim.var("_score") == score0
      and sim.var("_kills") == kills0 + 1
      and sim.var_idx("_talive", 0) == 0,
      "score=%d" % sim.var("_score"))
# pato escapa ao sair da fileira de baixo
calm(sim)
put_target(sim, 0, 120, 100, 2, 2)
put_target(sim, 1, 20, 52, 0, 0)
sim.run(1.5)
check("pato escapa da fileira de baixo",
      sim.var_idx("_tmode", 0) == 1
      and sim.var_idx("_talive", 0) == 1,
      "mode=%d x=%d" % (sim.var_idx("_tmode", 0),
                        sim.var_idx("_tx", 0)))
# limpar a galeria: sobra de balas a 50 cada, fase do urso
calm(sim)
sim.poke("_pipes_mask", 0)
sim.poke("_bullets", 10)
put_target(sim, 0, 64, 52, 0, 0)
score0 = sim.var("_score"); comp0 = sim.var("_completed")
shoot(sim, 64)
check("galeria limpa paga a sobra",
      sim.var("_game_state") == 4
      and sim.var("_completed") == comp0 + 1
      and sim.var("_score") == score0 + 50 + 9 * 50,
      "score=%d state=%d" % (sim.var("_score"),
                             sim.var("_game_state")))
sim.run(3.0); wait_game(sim)
check("fase do urso com 1 urso",
      sim.var("_game_state") == 2 and sim.var("_phase") == 1
      and sim.var("_bears_alive") == 1,
      "ursos=%d" % sim.var("_bears_alive"))
# acerto no urso: 50, inverte o rumo, municao livre
sim.poke_idx("_bear_x", 0, 64); sim.poke_idx("_bear_y", 0, 56)
sim.poke_idx("_bear_dir", 0, 1); sim.poke_idx("_bear_speed", 0, 1)
sim.poke("_grace_timer", 999)
score0 = sim.var("_score"); bal0 = sim.var("_bullets")
shoot(sim, 64)
check("urso atingido por 50 e inverte",
      sim.var("_bear_hits") == 1
      and sim.var("_score") == score0 + 50
      and sim.var("_bullets") == bal0
      and sim.var_idx("_bear_dir", 0) == 255,
      "score=%d dir=%d" % (sim.var("_score"),
                           sim.var_idx("_bear_dir", 0)))
# urso sai de cena: nova galeria, 55 balas
sim.poke_idx("_bear_x", 0, 8); sim.poke_idx("_bear_dir", 0, 255)
sim.poke_idx("_bear_speed", 0, 3)
sim.run(2.0)
check("urso foi embora anuncia",
      sim.var("_game_state") == 4 and sim.var("_level") == 2,
      "state=%d level=%d" % (sim.var("_game_state"),
                             sim.var("_level")))
sim.run(3.0); wait_game(sim)
check("galeria 2 com 24 alvos e 55 balas",
      sim.var("_game_state") == 2 and sim.var("_phase") == 0
      and sim.var("_level") == 2
      and sim.var("_targets_alive") == 24
      and sim.var("_bullets") == 55
      and sim.var("_pipes_mask") == 0xFF,
      "balas=%d alvos=%d" % (sim.var("_bullets"),
                             sim.var("_targets_alive")))
# pausa e retomada
sim.press("\n"); sim.run(2.0)
px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0,
      "paused=%d px=%d px0=%d frame=%d state=%d" % (
          sim.var("_paused"), sim.var("_px"), px0,
          sim.var("_frame_no"), sim.var("_game_state")))
sim.press("\n"); sim.run(2.0)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima bala errada
calm(sim)
sim.poke("_bullets", 1)
put_target(sim, 0, 100, 52, 0, 0)
shoot(sim, 10)
sim.run(3.0)
check("fim de jogo sem balas",
      sim.var("_game_state") == 3 and sim.var("_bullets") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d balas=%d" % (sim.var("_game_state"),
                             sim.var("_bullets")))
sim.run(2.5)            # espera o som do fim acabar
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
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
      and sim2.var("_targets_alive") == 24
      and sim2.var("_bullets") == 65)
calm(sim2)
sim2.poke("_px", 64)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 64,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 64)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 64,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 64)
bal0 = sim2.var("_bullets")
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick atira",
      sim2.var("_shots_fired") >= 1
      and sim2.var("_bullets") == bal0 - 1,
      "balas=%d" % sim2.var("_bullets"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
