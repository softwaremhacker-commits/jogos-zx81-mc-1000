#!/usr/bin/env python3
"""Smoke test do binario do NAMTIR RAIDERS num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (namtir-raiders, porta 0x98), fiel monocromatica
RG6/HGR 256x192 (namtir-raiders-mono, porta 0x9E) e blocos
SG6 64x48 (namtir-raiders-sg6, porta 0x60; renderizado aqui
pelo datasheet do MC6847, pois o EMU1000 nao renderiza SG6).
Variaveis lidas pelos enderecos do .map. A simulacao do AY
impoe a direcao do registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado, escolha
do ritmo 1-3 (sobe, trava, desce), partida na frota 1 com
18 invasores e 5 bases, movimentos livres 5/8/7/6, diagonal,
borda, tiro valendo 100, bomba custando base, invulneravel,
contato custando base, ritmo 3 mais rapido, frota limpa
avancando, base extra na frota 4, ciclo completo voltando a
frota 1, frota escapada regenerando, pausa com ENTER,
abandono com T, fim sem bases e, em maquina fresca, joystick
(fogo comeca, direita sobe o ritmo, quatro direcoes com Q
descendo, fogo atira e derruba, ENTER pausa/retoma).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "namtir-raiders"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/namtir-raiders-sg6-screen.ppm" if SG6 else
    "/tmp/namtir-raiders-mono-screen.ppm" if MONO else
    "/tmp/namtir-raiders-screen.ppm")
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
for name in ("_game_state", "_diff_sel", "_difficulty",
             "_fleet", "_level", "_lives", "_score",
             "_hi_score", "_px", "_py", "_form_x",
             "_form_y", "_alien_cols", "_alien_rows",
             "_alien_w", "_alien_h", "_aliens_left",
             "_kills", "_deaths", "_shots", "_escapes",
             "_completed", "_bullet_active", "_paused",
             "_frame_no", "_alien_timer", "_bomb_timer",
             "_invuln", "_alien_period", "_alien_alive",
             "_bomb_x", "_bomb_y", "_bomb_on",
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


def poke16(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def freeze(sim):
    sim.poke("_alien_timer", 9999)
    sim.poke("_bomb_timer", 9999)
    sim.poke("_invuln", 9999)


def place(sim, x, y):
    sim.poke("_px", x)
    sim.poke("_py", y)


def only_first_alien(sim):
    for i in range(18):
        sim.poke_idx("_alien_alive", i, 1 if i == 0 else 0)
    sim.poke("_aliens_left", 1)


def kill_first(sim, fire="M"):
    # base sob o primeiro invasor da formacao, tiro de verdade
    freeze(sim)
    fx = sim.var("_form_x")
    place(sim, fx - 1, 100)
    hold(sim, fire, 0.3)
    sim.run(2.0)


def wait_game(sim):
    for _ in range(80):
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
sim.press("M"); sim.run(1.0)
check("teclado comeca: escolha do ritmo",
      sim.var("_game_state") == 5
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_diff_sel") == 1)
sim.press("8"); sim.run(0.5)
check("8 sobe o ritmo para 2", sim.var("_diff_sel") == 2)
sim.press("8"); sim.run(0.5)
check("8 sobe o ritmo para 3", sim.var("_diff_sel") == 3)
sim.press("8"); sim.run(0.5)
check("ritmo trava no 3", sim.var("_diff_sel") == 3)
sim.press("5"); sim.run(0.5)
sim.press("5"); sim.run(0.5)
check("5 volta ao ritmo 1", sim.var("_diff_sel") == 1)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("partida: frota 1, 18 invasores, 5 bases, placar 0",
      sim.var("_game_state") == 2 and sim.var("_fleet") == 1
      and sim.var("_aliens_left") == 18
      and sim.var("_lives") == 5
      and sim.var("_score") == 0
      and sim.var("_difficulty") == 1,
      "inv=%d" % sim.var("_aliens_left"))
# previa com a base subindo entre os invasores e tiro no ar
freeze(sim)
hold(sim, "7", 0.6)
hold(sim, "M", 0.15)
save_images(sim, PPM, PREVIEW)
sim.run(1.0)
# movimentos livres 8/5/7/6 e diagonal
freeze(sim); place(sim, 58, 100)
hold(sim, "8", 0.4)
check("8 move para a direita", sim.var("_px") > 58,
      "px=%d" % sim.var("_px"))
freeze(sim); place(sim, 58, 100)
hold(sim, "5", 0.4)
check("5 move para a esquerda", sim.var("_px") < 58,
      "px=%d" % sim.var("_px"))
freeze(sim); place(sim, 58, 100)
hold(sim, "7", 0.4)
check("7 sobe entre os invasores", sim.var("_py") < 100,
      "py=%d" % sim.var("_py"))
freeze(sim); place(sim, 58, 100)
hold(sim, "6", 0.4)
check("6 desce", sim.var("_py") > 100,
      "py=%d" % sim.var("_py"))
freeze(sim); place(sim, 58, 100)
hold2(sim, "8", "7", 0.4)
check("diagonal 8+7 move nos dois eixos",
      sim.var("_px") > 58 and sim.var("_py") < 100,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
freeze(sim); place(sim, 2, 100)
hold(sim, "5", 0.5)
check("borda esquerda segura a base", sim.var("_px") == 2,
      "px=%d" % sim.var("_px"))
# tiro derruba invasor da frota 1: 100 pontos
freeze(sim)
sim.poke("_form_x", 25); sim.poke("_form_y", 28)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
left0 = sim.var("_aliens_left"); shots0 = sim.var("_shots")
kill_first(sim)
check("tiro derruba invasor e vale 100",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 100
      and sim.var("_aliens_left") == left0 - 1
      and sim.var("_shots") > shots0,
      "score=%d/%d" % (sim.var("_score"), score0))
# bomba acerta a base: perde uma das 5
freeze(sim); place(sim, 58, 140)
sim.poke("_invuln", 0)
poke16(sim, "_bomb_on", 0, 1)
poke16(sim, "_bomb_x", 0, 62)
poke16(sim, "_bomb_y", 0, 140)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(2.5); wait_game(sim)
check("bomba acerta e custa uma base",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2,
      "lives=%d" % sim.var("_lives"))
# base nova invulneravel: bomba nao mata
freeze(sim); place(sim, 58, 140)
poke16(sim, "_bomb_on", 0, 1)
poke16(sim, "_bomb_x", 0, 62)
poke16(sim, "_bomb_y", 0, 140)
lives0 = sim.var("_lives")
sim.run(1.0)
check("invulneravel nao perde base para bomba",
      sim.var("_lives") == lives0)
# encostar num invasor custa base
freeze(sim)
sim.poke("_form_x", 25); sim.poke("_form_y", 28)
place(sim, 25, 28)
sim.poke("_invuln", 0)
lives0 = sim.var("_lives")
sim.run(2.5); wait_game(sim)
check("contato com invasor custa uma base",
      sim.var("_lives") == lives0 - 1,
      "lives=%d" % sim.var("_lives"))
# ritmo maior, marcha mais rapida
freeze(sim); place(sim, 58, 150)
sim.poke("_difficulty", 1); sim.run(0.4)
period1 = sim.var("_alien_period")
sim.poke("_difficulty", 3); sim.run(0.4)
check("ritmo 3 marcha mais rapido que o 1",
      sim.var("_alien_period") < period1,
      "periodo %d -> %d" % (period1, sim.var("_alien_period")))
sim.poke("_difficulty", 1)
# limpar a frota 1 avanca para a 2, navios maiores
freeze(sim)
sim.poke("_fleet", 1)
sim.poke("_alien_cols", 6); sim.poke("_alien_rows", 3)
sim.poke("_alien_w", 8); sim.poke("_alien_h", 8)
sim.poke("_form_x", 25); sim.poke("_form_y", 28)
only_first_alien(sim)
score0 = sim.var("_score")
kill_first(sim); wait_game(sim)
check("frota limpa avanca: frota 2 com 15 navios maiores",
      sim.var("_fleet") == 2
      and sim.var("_aliens_left") == 15
      and sim.var("_alien_w") == 10
      and sim.var("_score") == score0 + 100
      and sim.var("_game_state") == 2,
      "frota=%d inv=%d" % (sim.var("_fleet"),
                           sim.var("_aliens_left")))
# chegar a frota 4 rende base extra; navio vale 600 na 3
freeze(sim)
sim.poke("_fleet", 3)
sim.poke("_alien_cols", 5); sim.poke("_alien_rows", 2)
sim.poke("_alien_w", 12); sim.poke("_alien_h", 10)
sim.poke("_form_x", 22); sim.poke("_form_y", 28)
sim.poke("_lives", 5)
only_first_alien(sim)
score0 = sim.var("_score")
kill_first(sim); wait_game(sim)
check("frota 4: base extra e 4 naves-mae de 1000",
      sim.var("_fleet") == 4
      and sim.var("_lives") == 6
      and sim.var("_aliens_left") == 4
      and sim.var("_alien_w") == 18
      and sim.var("_score") == score0 + 600,
      "lives=%d score=%d/%d" % (sim.var("_lives"),
                                sim.var("_score"), score0))
# limpar a frota 4 fecha o ciclo e volta a 1 mais rapido
freeze(sim)
sim.poke("_form_x", 43); sim.poke("_form_y", 28)
only_first_alien(sim)
score0 = sim.var("_score"); level0 = sim.var("_level")
comp0 = sim.var("_completed")
kill_first(sim); wait_game(sim)
check("ciclo completo volta a frota 1 no nivel seguinte",
      sim.var("_fleet") == 1
      and sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1
      and sim.var("_score") == score0 + 1000,
      "level=%d score=%d/%d" % (sim.var("_level"),
                                sim.var("_score"), score0))
# frota que escapa se regenera igual
freeze(sim); place(sim, 58, 100)
sim.poke("_form_y", 170)
sim.poke("_alien_timer", 1)
esc0 = sim.var("_escapes")
sim.run(2.0); wait_game(sim)
check("frota escapada regenera a mesma frota",
      sim.var("_escapes") == esc0 + 1
      and sim.var("_fleet") == 1
      and sim.var("_aliens_left") == 18
      and sim.var("_form_y") == 28,
      "escapes=%d form_y=%d" % (sim.var("_escapes"),
                                sim.var("_form_y")))
# pausa, retomada e abandono
freeze(sim)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
# fim de jogo sem bases
sim.press("M"); sim.run(0.8)
sim.press("M"); sim.run(1.0); wait_game(sim)
freeze(sim); place(sim, 58, 140)
sim.poke("_lives", 1)
sim.poke("_invuln", 0)
poke16(sim, "_bomb_on", 0, 1)
poke16(sim, "_bomb_x", 0, 62)
poke16(sim, "_bomb_y", 0, 140)
sim.run(3.0)
check("ultima base perdida encerra a partida",
      sim.var("_game_state") == 3
      and sim.var("_lives") == 0,
      "state=%d" % sim.var("_game_state"))
sim.run(2.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca, escolhe ritmo, move, atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 5
      and sim2.var("_control_joystick_mode") == 1)
sim2.press("1"); sim2.run(0.5)
check("joystick direita sobe o ritmo",
      sim2.var("_diff_sel") == 2)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("partida pelo joystick no ritmo 2",
      sim2.var("_game_state") == 2
      and sim2.var("_difficulty") == 2
      and sim2.var("_aliens_left") == 18
      and sim2.var("_lives") == 5)
freeze(sim2); place(sim2, 58, 100)
hold(sim2, "Y", 0.4)
check("joystick esquerda", sim2.var("_px") < 58,
      "px=%d" % sim2.var("_px"))
freeze(sim2); place(sim2, 58, 100)
hold(sim2, "1", 0.4)
check("joystick direita", sim2.var("_px") > 58,
      "px=%d" % sim2.var("_px"))
freeze(sim2); place(sim2, 58, 100)
hold(sim2, "I", 0.4)
check("joystick sobe", sim2.var("_py") < 100,
      "py=%d" % sim2.var("_py"))
freeze(sim2); place(sim2, 58, 100)
hold(sim2, "Q", 0.4)
check("joystick desce (Q)", sim2.var("_py") > 100,
      "py=%d" % sim2.var("_py"))
freeze(sim2)
sim2.poke("_form_x", 25); sim2.poke("_form_y", 28)
score0 = sim2.var("_score"); kills0 = sim2.var("_kills")
kill_first(sim2, fire="9")
check("fogo do joystick atira e derruba invasor",
      sim2.var("_kills") == kills0 + 1
      and sim2.var("_score") == score0 + 100)
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick",
      sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
