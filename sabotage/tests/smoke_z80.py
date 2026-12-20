#!/usr/bin/env python3
"""Smoke test do binario do SABOTAGE num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (sabotage, porta 0x98), fiel monocromatica RG6/HGR
256x192 (sabotage-mono, porta 0x9E) e blocos SG6 64x48
(sabotage-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao
do registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado, escolha
do lado sabotador, movimentos 5/8/7/6, parede de caixa
bloqueando, plantar carga e explosao em cadeia (+30),
guarda na explosao (+800), pego na propria explosao (-500 e
vida), tiro do guarda alinhado, captura por contato, cargas
esgotadas encerrando, lado guarda (caixa destruida -20,
tiro capturando +500 e rodada seguinte, alvo principal
destruido encerrando), pausa com ENTER, abandono com T e,
em maquina fresca, joystick (fogo comeca, escolhe guarda,
move nas quatro direcoes, fogo atira, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sabotage"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sabotage-sg6-screen.ppm" if SG6 else
    "/tmp/sabotage-mono-screen.ppm" if MONO else
    "/tmp/sabotage-screen.ppm")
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
for name in ("_game_state", "_role", "_role_sel",
             "_level", "_lives", "_score", "_hi_score",
             "_px", "_py", "_ax", "_ay", "_charges",
             "_boxes_left", "_boxes_down", "_captures",
             "_deaths", "_shots", "_guard_down",
             "_completed", "_paused", "_frame_no",
             "_charge_active", "_charge_x", "_charge_y",
             "_charge_timer", "_prime_x", "_prime_y",
             "_prime_down", "_ai_timer", "_stun_timer",
             "_shot_timer", "_grid",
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


GW, GH = 28, 17


def clear_grid(sim):
    for i in range(GW * GH):
        sim.poke_idx("_grid", i, 0)
    sim.poke("_boxes_left", 50)


def set_box(sim, x, y, v=1):
    sim.poke_idx("_grid", y * GW + x, v)


def freeze_ai(sim):
    sim.poke("_ai_timer", 9999)
    sim.poke("_stun_timer", 9999)


def place(sim, px, py, ax, ay):
    sim.poke("_px", px); sim.poke("_py", py)
    sim.poke("_ax", ax); sim.poke("_ay", ay)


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
sim.press("M"); sim.run(1.0)
check("teclado comeca: escolha do lado",
      sim.var("_game_state") == 5
      and sim.var("_control_joystick_mode") == 0)
sim.press("8"); sim.run(0.5)
check("8 escolhe guarda", sim.var("_role_sel") == 1)
sim.press("5"); sim.run(0.5)
check("5 volta ao sabotador", sim.var("_role_sel") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("sabotador: 10 cargas, 3 vidas, caixas, placar 0",
      sim.var("_game_state") == 2 and sim.var("_role") == 0
      and sim.var("_charges") == 10
      and sim.var("_lives") == 3
      and sim.var("_boxes_left") > 40
      and sim.var("_score") == 0,
      "caixas=%d" % sim.var("_boxes_left"))
save_images(sim, PPM, PREVIEW)
# movimentos do sabotador (5/8/7/6) em grade limpa
clear_grid(sim); freeze_ai(sim)
place(sim, 10, 8, 26, 1)
hold(sim, "8", 0.4)
check("8 move para a direita", sim.var("_px") > 10,
      "px=%d" % sim.var("_px"))
place(sim, 10, 8, 26, 1)
hold(sim, "5", 0.4)
check("5 move para a esquerda", sim.var("_px") < 10,
      "px=%d" % sim.var("_px"))
place(sim, 10, 8, 26, 1)
hold(sim, "7", 0.4)
check("7 sobe", sim.var("_py") < 8, "py=%d" % sim.var("_py"))
place(sim, 10, 8, 26, 1)
hold(sim, "6", 0.4)
check("6 desce", sim.var("_py") > 8, "py=%d" % sim.var("_py"))
# caixa bloqueia
clear_grid(sim); freeze_ai(sim)
set_box(sim, 11, 8)
place(sim, 10, 8, 26, 1)
hold(sim, "8", 0.5)
check("caixa bloqueia o passo", sim.var("_px") == 10,
      "px=%d" % sim.var("_px"))
# plantar carga e explosao em cadeia: caixas em fila tocando
clear_grid(sim); freeze_ai(sim)
set_box(sim, 11, 8); set_box(sim, 12, 8); set_box(sim, 13, 8)
place(sim, 10, 8, 26, 1)
score0 = sim.var("_score"); down0 = sim.var("_boxes_down")
hold(sim, "M", 0.3)
check("M planta carga e gasta uma",
      sim.var("_charge_active") == 1
      and sim.var("_charges") == 9
      and sim.var("_charge_x") == 10,
      "charges=%d" % sim.var("_charges"))
sim.poke("_px", 2); sim.poke("_py", 2)
sim.poke("_charge_timer", 3)
sim.run(2.0)
check("cadeia detona as 3 caixas e vale 30",
      sim.var("_boxes_down") == down0 + 3
      and sim.var("_score") == score0 + 30
      and sim.var("_charge_active") == 0,
      "score=%d/%d down=%d" % (sim.var("_score"), score0,
                               sim.var("_boxes_down")))
# guarda pego na explosao: +800
clear_grid(sim); freeze_ai(sim)
set_box(sim, 11, 8)
place(sim, 10, 8, 11, 7)
score0 = sim.var("_score"); gd0 = sim.var("_guard_down")
hold(sim, "M", 0.3)
sim.poke("_px", 2); sim.poke("_py", 2)
sim.poke("_ax", 11); sim.poke("_ay", 7)
freeze_ai(sim)
sim.poke("_charge_timer", 3)
sim.run(2.0)
check("guarda na explosao vale 800",
      sim.var("_guard_down") == gd0 + 1
      and sim.var("_score") == score0 + 800 + 10,
      "score=%d/%d" % (sim.var("_score"), score0))
# pego na propria explosao: -500 e vida
clear_grid(sim); freeze_ai(sim)
set_box(sim, 11, 8)
place(sim, 10, 8, 26, 1)
sim.poke("_score", 600)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
hold(sim, "M", 0.3)
sim.poke("_charge_timer", 3)
sim.run(3.0); wait_game(sim)
check("pego na explosao custa 500 e uma vida",
      sim.var("_score") == 600 + 10 - 500
      and sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2,
      "score=%d lives=%d" % (sim.var("_score"),
                             sim.var("_lives")))
# tiro do guarda alinhado em linha aberta
clear_grid(sim)
place(sim, 10, 8, 16, 8)
sim.poke("_stun_timer", 0)
sim.poke("_ai_timer", 9999)
lives0 = sim.var("_lives"); shots0 = sim.var("_shots")
sim.run(2.5); wait_game(sim)
check("alinhado com o guarda leva tiro e perde vida",
      sim.var("_shots") == shots0 + 1
      and sim.var("_lives") == lives0 - 1,
      "shots=%d lives=%d" % (sim.var("_shots"),
                             sim.var("_lives")))
# captura por contato do guarda
clear_grid(sim); freeze_ai(sim)
sim.poke("_lives", 3)
place(sim, 10, 8, 11, 8)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.poke("_stun_timer", 0)
sim.poke("_ai_timer", 1)
sim.run(2.0); wait_game(sim)
check("guarda encosta e captura: perde vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1,
      "lives=%d" % sim.var("_lives"))
# cargas esgotadas sem carga ativa encerra a missao
sim.poke("_charges", 0)
sim.poke("_charge_active", 0)
sim.run(1.5)
check("sem cargas a missao do sabotador acaba",
      sim.var("_game_state") == 3,
      "state=%d" % sim.var("_game_state"))
sim.run(2.0)   # espera o jingle de fim (sfx bloqueante)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# lado guarda
sim.press("M"); sim.run(0.8)
sim.press("8"); sim.run(0.5)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("guarda: placar 1000, alvo principal marcado",
      sim.var("_game_state") == 2 and sim.var("_role") == 1
      and sim.var("_score") >= 990
      and sim.var_idx("_grid", sim.var("_prime_y") * GW
                      + sim.var("_prime_x")) == 2,
      "score=%d" % sim.var("_score"))
# caixa destruida tira 20 do guarda
clear_grid(sim); freeze_ai(sim)
set_box(sim, 11, 8); set_box(sim, 12, 8)
place(sim, 26, 1, 2, 15)
sim.poke("_charge_active", 1)
sim.poke("_charge_x", 10); sim.poke("_charge_y", 8)
sim.poke("_charge_timer", 3)
score0 = sim.var("_score"); down0 = sim.var("_boxes_down")
sim.run(2.0)
check("caixa destruida tira 20 do guarda",
      sim.var("_boxes_down") == down0 + 2
      and score0 - sim.var("_score") >= 40
      and score0 - sim.var("_score") <= 45,
      "score=%d/%d" % (sim.var("_score"), score0))
# tiro do guarda captura o sabotador alinhado: +500 e rodada
clear_grid(sim); freeze_ai(sim)
place(sim, 10, 8, 16, 8)
score0 = sim.var("_score"); cap0 = sim.var("_captures")
level0 = sim.var("_level")
hold(sim, "M", 0.3)
sim.run(3.5); wait_game(sim)
check("tiro captura sabotador, +500 e nivel seguinte",
      sim.var("_captures") == cap0 + 1
      and sim.var("_score") > score0 + 400
      and sim.var("_level") == level0 + 1
      and sim.var("_game_state") == 2,
      "score=%d/%d level=%d" % (sim.var("_score"), score0,
                                sim.var("_level")))
# alvo principal destruido encerra
clear_grid(sim); freeze_ai(sim)
set_box(sim, 11, 8, 2)
sim.poke("_prime_x", 11); sim.poke("_prime_y", 8)
place(sim, 26, 1, 2, 15)
sim.poke("_charge_active", 1)
sim.poke("_charge_x", 10); sim.poke("_charge_y", 8)
sim.poke("_charge_timer", 3)
sim.run(2.5)
check("alvo principal destruido encerra",
      sim.var("_prime_down") == 1
      and sim.var("_game_state") == 3,
      "state=%d" % sim.var("_game_state"))
sim.run(2.0)
sim.press("M"); sim.run(1.0)
sim.press("M"); sim.run(0.8)
sim.press("M"); sim.run(1.0); wait_game(sim)
# pausa e retomada com ENTER
freeze_ai(sim)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca, escolhe guarda, move, atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 5
      and sim2.var("_control_joystick_mode") == 1)
sim2.press("1"); sim2.run(0.5)
check("joystick direita escolhe guarda",
      sim2.var("_role_sel") == 1)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("guarda pelo joystick em jogo",
      sim2.var("_game_state") == 2
      and sim2.var("_role") == 1
      and sim2.var("_boxes_left") > 40)
clear_grid(sim2); freeze_ai(sim2)
place(sim2, 10, 8, 26, 15)
hold(sim2, "Y", 0.4)
check("joystick esquerda", sim2.var("_px") < 10,
      "px=%d" % sim2.var("_px"))
place(sim2, 10, 8, 26, 15)
hold(sim2, "1", 0.4)
check("joystick direita", sim2.var("_px") > 10,
      "px=%d" % sim2.var("_px"))
place(sim2, 10, 8, 26, 15)
hold(sim2, "I", 0.4)
check("joystick sobe", sim2.var("_py") < 8,
      "py=%d" % sim2.var("_py"))
place(sim2, 10, 8, 26, 15)
hold(sim2, "Q", 0.4)
check("joystick desce (Q)", sim2.var("_py") > 8,
      "py=%d" % sim2.var("_py"))
clear_grid(sim2); freeze_ai(sim2)
place(sim2, 10, 8, 16, 8)
cap0 = sim2.var("_captures")
hold(sim2, "9", 0.3)
sim2.run(3.5); wait_game(sim2)
check("fogo do joystick atira e captura",
      sim2.var("_captures") == cap0 + 1
      and sim2.var("_paused") == 0)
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
