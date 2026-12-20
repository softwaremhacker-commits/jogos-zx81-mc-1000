#!/usr/bin/env python3
"""Smoke test do binario do Q*BERT num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (qbert, porta 0x98), fiel monocromatica RG6/HGR
256x192 (qbert-mono, porta 0x9E) e blocos SG6 64x48
(qbert-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado,
pulos nas quatro diagonais mudando cubos, queda para
fora, disco com Coily caindo, ovo chocando, perseguicao,
Sam desfazendo e sendo pego, bola verde congelando,
bola vermelha matando, piramide completa com bonus,
nivel 2 de dois pousos, Ugg/Wrongway, pausa, fim de
jogo, abandono com T e, em maquina fresca, inicio pelo
fogo com pulos do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "qbert"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/qbert-sg6-screen.ppm" if SG6 else
    "/tmp/qbert-mono-screen.ppm" if MONO else
    "/tmp/qbert-screen.ppm")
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
             "_hi_score", "_pr", "_pc", "_cube_state",
             "_pattern", "_needed", "_discs_left", "_disc_l",
             "_disc_r", "_deaths", "_falls", "_completed",
             "_hops", "_color_changes", "_sam_caught",
             "_green_caught", "_coily_defeated", "_paused",
             "_frozen_timer", "_invuln_timer", "_en_type",
             "_en_r", "_en_c", "_enemy_timer", "_spawn_timer",
             "_spawn_count", "_control_joystick_mode",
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
        sim.poke_idx("_en_type", i, 0)
    sim.poke("_spawn_timer", 9999)
    sim.poke("_enemy_timer", 9999)
    sim.poke("_frozen_timer", 0)


def set_player(sim, r, c):
    sim.poke("_pr", r)
    sim.poke("_pc", c)
    sim.poke("_invuln_timer", 0)


def set_enemy(sim, i, typ, r, c):
    sim.poke_idx("_en_type", i, typ)
    sim.poke_idx("_en_r", i, r)
    sim.poke_idx("_en_c", i, c)


def cube(sim, r, c):
    return sim.var_idx("_cube_state", r * (r + 1) // 2 + c)


def set_cube(sim, r, c, v):
    sim.poke_idx("_cube_state", r * (r + 1) // 2 + c, v)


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
sim.press("M"); sim.run(2.0)
check("inicio teclado nivel1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_pr") == 0 and sim.var("_pc") == 0
      and sim.var("_pattern") == 1 and sim.var("_needed") == 1
      and sim.var("_discs_left") == 2 and cube(sim, 0, 0) == 1
      and sim.var("_control_joystick_mode") == 0,
      "pr=%d pc=%d" % (sim.var("_pr"), sim.var("_pc")))
calm(sim)
sim.press("A", 0.35)
check("A baixo-esquerda muda cubo",
      sim.var("_pr") == 1 and sim.var("_pc") == 0
      and cube(sim, 1, 0) == 1 and sim.var("_score") == 25
      and sim.var("_color_changes") == 1,
      "score=%d" % sim.var("_score"))
sim.press("P", 0.35)
check("P baixo-direita", sim.var("_pr") == 2
      and sim.var("_pc") == 1 and cube(sim, 2, 1) == 1
      and sim.var("_score") == 50)
save_images(sim, PPM, PREVIEW)
sim.press("Q", 0.35)
check("Q cima-direita", sim.var("_pr") == 1
      and sim.var("_pc") == 1 and cube(sim, 1, 1) == 1
      and sim.var("_score") == 75)
sim.press("O", 0.35)
check("O cima-esquerda ao topo", sim.var("_pr") == 0
      and sim.var("_pc") == 0 and sim.var("_score") == 75)
# queda para fora da piramide
calm(sim); set_player(sim, 6, 3)
sim.press("A", 0.4); sim.run(2.5)
check("pular fora custa vida e renasce no topo",
      sim.var("_lives") == 2 and sim.var("_falls") == 1
      and sim.var("_deaths") == 1 and sim.var("_pr") == 0
      and sim.var("_game_state") == 2)
# disco com Coily perseguindo de perto
calm(sim); set_player(sim, 3, 0)
set_enemy(sim, 0, 3, 3, 1)          # EN_SNAKE
score0 = sim.var("_score")
sim.press("O", 0.5); sim.run(2.0)
check("disco leva ao topo e Coily cai",
      sim.var("_pr") == 0 and sim.var("_pc") == 0
      and sim.var("_disc_l") == 0
      and sim.var("_discs_left") == 1
      and sim.var("_coily_defeated") == 1
      and sim.var("_score") == score0 + 500
      and sim.var_idx("_en_type", 0) == 0,
      "score=%d" % sim.var("_score"))
# ovo choca Coily na base e a cobra persegue
calm(sim); set_player(sim, 6, 6)
sim.poke("_invuln_timer", 999)
set_enemy(sim, 0, 2, 5, 2)          # EN_EGG
sim.poke("_enemy_timer", 1)
sim.run(1.0)
check("ovo choca Coily na base",
      sim.var_idx("_en_type", 0) == 3
      and sim.var_idx("_en_r", 0) == 6,
      "type=%d r=%d c=%d" % (sim.var_idx("_en_type", 0),
                             sim.var_idx("_en_r", 0),
                             sim.var_idx("_en_c", 0)))
calm(sim); set_player(sim, 3, 3)
sim.poke("_invuln_timer", 999)
set_enemy(sim, 0, 3, 3, 0)
sim.poke("_enemy_timer", 1)
sim.run(1.0)
check("Coily persegue o jogador",
      sim.var_idx("_en_r", 0) == 4
      and sim.var_idx("_en_c", 0) == 1,
      "r=%d c=%d" % (sim.var_idx("_en_r", 0),
                     sim.var_idx("_en_c", 0)))
# Sam desfaz cor ao descer e vale 300 ao ser pego
calm(sim); set_player(sim, 6, 0)
sim.poke("_invuln_timer", 999)
set_cube(sim, 3, 1, 1); set_cube(sim, 3, 2, 1)
set_enemy(sim, 0, 4, 2, 1)          # EN_SAM
sim.poke("_enemy_timer", 1)
sim.run(1.0)
check("Sam desfaz uma cor",
      cube(sim, 3, 1) + cube(sim, 3, 2) == 1,
      "c31=%d c32=%d" % (cube(sim, 3, 1), cube(sim, 3, 2)))
calm(sim); set_player(sim, 1, 0)
set_cube(sim, 2, 1, 0)
set_enemy(sim, 0, 4, 2, 1)
score0 = sim.var("_score")
sim.press("P", 0.5); sim.run(0.8)
check("pegar Sam vale 300",
      sim.var("_sam_caught") == 1
      and sim.var("_score") == score0 + 325
      and sim.var_idx("_en_type", 0) == 0,
      "score=%d" % sim.var("_score"))
# bola verde congela inimigos
sim.run(0.8)
calm(sim); set_player(sim, 1, 1)
set_cube(sim, 2, 2, 0)
set_enemy(sim, 0, 5, 2, 2)          # EN_GREEN
score0 = sim.var("_score")
sim.press("P", 0.5); sim.run(0.5)
check("bola verde vale 100 e congela",
      sim.var("_green_caught") == 1
      and sim.var("_score") == score0 + 125
      and sim.var("_frozen_timer") > 50,
      "frozen=%d" % sim.var("_frozen_timer"))
# bola vermelha mata
calm(sim); set_player(sim, 2, 1)
set_enemy(sim, 0, 1, 3, 2)          # EN_RED
sim.press("P", 0.4); sim.run(2.5)
check("bola vermelha custa vida",
      sim.var("_lives") == 1 and sim.var("_deaths") == 2
      and sim.var("_game_state") == 2)
# completar a piramide avanca de nivel com bonus
sim.run(1.5)
calm(sim); set_player(sim, 1, 0)
sim.poke("_lives", 3)
for idx in range(28):
    sim.poke_idx("_cube_state", idx, 1)
set_cube(sim, 2, 1, 0)
score0 = sim.var("_score")
sim.press("P", 0.5); sim.run(3.5)
check("piramide completa avanca com bonus",
      sim.var("_completed") == 1 and sim.var("_level") == 2
      and sim.var("_game_state") == 4
      and sim.var("_score") == score0 + 25 + 1000 + 50,
      "score=%d state=%d level=%d completed=%d cubes=%s"
      % (sim.var("_score"), sim.var("_game_state"),
         sim.var("_level"), sim.var("_completed"),
         [cube(sim, r, c) for r in range(7)
          for c in range(r + 1)]))
sim.run(4.0)
check("nivel 2 pede dois pousos",
      sim.var("_game_state") == 2 and sim.var("_pattern") == 2
      and sim.var("_needed") == 2 and sim.var("_pr") == 0
      and cube(sim, 0, 0) == 2 and sim.var("_discs_left") == 2)
calm(sim)
score0 = sim.var("_score")
sim.press("A", 0.35)
check("nivel2 primeiro pouso intermediaria 15",
      cube(sim, 1, 0) == 1
      and sim.var("_score") == score0 + 15)
sim.press("P", 0.35)
sim.press("O", 0.35)
check("nivel2 segundo pouso alvo 25",
      sim.var("_pr") == 1 and sim.var("_pc") == 0
      and cube(sim, 1, 0) == 2
      and sim.var("_score") == score0 + 15 + 15 + 25,
      "score=%d" % sim.var("_score"))
# Ugg/Wrongway aparecem do nivel 2
calm(sim)
sim.poke("_spawn_count", 5)
sim.poke("_spawn_timer", 1)
sim.run(1.0)
check("Ugg ou Wrongway surge no nivel 2",
      sim.var_idx("_en_type", 0) in (6, 7),
      "type=%d" % sim.var_idx("_en_type", 0))
# pausa e retomada
calm(sim); set_player(sim, 2, 1)
sim.press("\n"); sim.run(0.5)
sim.press("A", 0.35)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_pr") == 2 and sim.var("_pc") == 1)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim); set_player(sim, 2, 1)
sim.poke("_lives", 1)
set_enemy(sim, 0, 1, 3, 2)
sim.press("P", 0.4); sim.run(1.5)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") == sim.var("_score"),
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

# maquina fresca: fogo do joystick comeca e pula nas diagonais
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_pr") == 0)
calm(sim2); set_player(sim2, 2, 1)
sim2.press("Y", 0.35)
check("joystick esquerda cima-esq",
      sim2.var("_pr") == 1 and sim2.var("_pc") == 0)
calm(sim2); set_player(sim2, 2, 1)
sim2.press("1", 0.35)
check("joystick direita baixo-dir",
      sim2.var("_pr") == 3 and sim2.var("_pc") == 2)
calm(sim2); set_player(sim2, 2, 1)
sim2.press("I", 0.35)
check("joystick cima cima-dir",
      sim2.var("_pr") == 1 and sim2.var("_pc") == 1)
sim2.run(0.8)
calm(sim2); set_player(sim2, 2, 1)
sim2.press("Q", 0.5); sim2.run(0.5)
check("joystick baixo baixo-esq",
      sim2.var("_pr") == 3 and sim2.var("_pc") == 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
