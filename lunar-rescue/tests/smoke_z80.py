#!/usr/bin/env python3
"""Smoke test do binario do LUNAR RESCUE num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (lunar-rescue, porta 0x98), fiel monocromatica RG6/HGR
256x192 (lunar-rescue-mono, porta 0x9E) e blocos SG6 64x48
(lunar-rescue-sg6, porta 0x60; renderizado aqui pelo datasheet
do MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio pelo teclado acoplado com 800 de
combustivel, 6 astronautas, 6 plataformas e 24 asteroides,
soltura com M, movimentos O/P, retrofoguete gastando
combustivel, sem combustivel nao freia, batida em asteroide,
pouso na plataforma de 150 com embarque e subida com 16
discos, tiro em disco pequeno por 50, bomba soltada e bomba
que mata com astronauta a bordo, cometa da onda 2 e batida
nele, acoplagem pela baia, raspao no casco derrubando o
astronauta, erro da nave explodindo, pouso fora da plataforma,
onda completa com bonus de combustivel/resgatados/seis e onda
2 reabastecida, vida extra aos 3000, pausa, fim
de jogo, abandono com T e, em maquina fresca, fogo do joystick
comecando, soltando, rumos e tiro na subida.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "lunar-rescue"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/lunar-rescue-sg6-screen.ppm" if SG6 else
    "/tmp/lunar-rescue-mono-screen.ppm" if MONO else
    "/tmp/lunar-rescue-screen.ppm")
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
             "_px", "_py", "_mx", "_lives", "_fuel",
             "_rescued", "_lost", "_astronauts_left",
             "_aboard", "_deaths", "_completed", "_paused",
             "_shots_fired", "_saucers_killed", "_dockings",
             "_clips", "_crashes", "_launches", "_landings",
             "_phase", "_docked", "_launch_timer",
             "_board_timer", "_fall_timer", "_pads_alive",
             "_entities_alive", "_bombs_alive",
             "_comet_active", "_shot_active", "_shot_x",
             "_shot_y", "_comet_x", "_comet_y", "_astro_x",
             "_astro_y", "_extra_life",
             "_grace_timer", "_frame_no", "_bomb_timer",
             "_comet_timer", "_ex", "_ey", "_ealive",
             "_etype", "_edir", "_erow", "_pad_x", "_pad_y",
             "_pad_w", "_pad_val", "_pad_alive", "_bomb_x",
             "_bomb_y", "_bomb_alive",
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
    for i in range(24):
        sim.poke_idx("_ealive", i, 0)
    for i in range(3):
        sim.poke_idx("_bomb_alive", i, 0)
    sim.poke("_shot_active", 0)
    sim.poke("_comet_active", 0)
    sim.poke("_grace_timer", 999)
    sim.poke("_bomb_timer", 30000)
    sim.poke("_comet_timer", 30000)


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


def poke_arr_int(sim, name, idx, value):
    addr = symbols[name] + 2 * idx
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def put_entity(sim, i, x, y, etype, row=0):
    poke_arr_int(sim, "_ex", i, x)
    poke_arr_int(sim, "_ey", i, y)
    sim.poke_idx("_etype", i, etype)
    sim.poke_idx("_erow", i, row)
    sim.poke_idx("_edir", i, 1)
    sim.poke_idx("_ealive", i, 1)


def setup_descent(sim, x, y):
    sim.poke("_phase", 0)
    sim.poke("_docked", 0)
    sim.poke("_aboard", 0)
    sim.poke("_px", x)
    sim.poke("_py", y)
    sim.poke("_grace_timer", 999)


def setup_ascent(sim, x, y, aboard=1):
    sim.poke("_phase", 1)
    sim.poke("_docked", 0)
    sim.poke("_aboard", aboard)
    sim.poke("_mx", 64)
    sim.poke("_px", x)
    sim.poke("_py", y)
    sim.poke("_grace_timer", 999)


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
check("inicio teclado acoplado onda 1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_phase") == 0 and sim.var("_docked") == 1
      and sim.var("_score") == 0 and sim.var("_lives") == 3
      and sim.var("_fuel") == 800
      and sim.var("_astronauts_left") == 6
      and sim.var("_pads_alive") == 6
      and sim.var("_entities_alive") == 24
      and sim.var_idx("_pad_val", 2) == 150
      and sim.var("_control_joystick_mode") == 0,
      "fuel=%d astros=%d entidades=%d" % (
          sim.var("_fuel"), sim.var("_astronauts_left"),
          sim.var("_entities_alive")))
sim.press("M", 0.3); sim.run(0.3)
check("M solta o modulo",
      sim.var("_docked") == 0 and sim.var("_launches") == 1
      and sim.var("_py") > 30,
      "py=%d" % sim.var("_py"))
save_images(sim, PPM, PREVIEW)
calm(sim)
setup_descent(sim, 64, 80)
sim.press("O", 0.3)
check("O esquerda", sim.var("_px") < 64, "px=%d" % sim.var("_px"))
setup_descent(sim, 64, 80)
sim.press("P", 0.3)
check("P direita", sim.var("_px") > 64, "px=%d" % sim.var("_px"))
# retrofoguete freia e gasta combustivel
calm(sim)
setup_descent(sim, 64, 60)
sim.poke("_fuel", 800)
hold(sim, "M", 0.6)
check("retrofoguete freia e gasta fuel",
      sim.var("_fuel") < 780 and sim.var("_py") <= 74,
      "fuel=%d py=%d" % (sim.var("_fuel"), sim.var("_py")))
setup_descent(sim, 64, 60)
sim.poke("_fuel", 0)
hold(sim, "M", 0.6)
check("sem fuel nao freia",
      sim.var("_fuel") == 0 and sim.var("_py") > 74,
      "py=%d" % sim.var("_py"))
# ejecao automatica
sim.poke("_phase", 0); sim.poke("_docked", 1)
sim.poke("_mx", 64); sim.poke("_px", 64); sim.poke("_py", 27)
sim.poke("_launch_timer", 3)
launch0 = sim.var("_launches")
sim.run(1.0)
check("nave-mae ejeta sozinha",
      sim.var("_docked") == 0
      and sim.var("_launches") == launch0 + 1)
# batida em asteroide custa vida e volta acoplado
calm(sim)
sim.poke("_lives", 3)
setup_descent(sim, 64, 80)
sim.poke("_grace_timer", 0)
put_entity(sim, 0, 64, 80, 0)
death0 = sim.var("_deaths")
sim.run(2.0)
check("asteroide mata e reacopla",
      sim.var("_deaths") == death0 + 1 and sim.var("_lives") == 2
      and sim.var("_docked") == 1 and sim.var("_phase") == 0
      and sim.var("_entities_alive") == 24,
      "vidas=%d" % sim.var("_lives"))
# pouso na plataforma de 150: embarca e sobe com 16 discos
calm(sim)
sim.poke("_fuel", 500)
setup_descent(sim, 61, 150)
score0 = sim.var("_score")
sim.run(4.0)
check("pouso de 150 embarca e sobe",
      sim.var("_score") == score0 + 150
      and sim.var("_landings") == 1
      and sim.var_idx("_pad_alive", 2) == 0
      and sim.var("_astronauts_left") == 5
      and sim.var("_aboard") == 1 and sim.var("_phase") == 1
      and sim.var("_entities_alive") == 16,
      "score=%d fase=%d entidades=%d" % (
          sim.var("_score"), sim.var("_phase"),
          sim.var("_entities_alive")))
# tiro em disco pequeno vale 50
calm(sim)
setup_ascent(sim, 64, 120)
put_entity(sim, 0, 64, 84, 1)
score0 = sim.var("_score")
sim.press("M", 0.3); sim.run(1.0)
check("disco pequeno por 50",
      sim.var("_score") == score0 + 50
      and sim.var("_saucers_killed") == 1
      and sim.var("_shots_fired") >= 1
      and sim.var_idx("_ealive", 0) == 0,
      "score=%d" % sim.var("_score"))
# disco solta bomba
calm(sim)
setup_ascent(sim, 64, 140)
put_entity(sim, 0, 64, 74, 2)
sim.poke("_bomb_timer", 1)
sim.run(0.8)
check("disco solta bomba", sim.var("_bombs_alive") >= 1,
      "bombas=%d" % sim.var("_bombs_alive"))
# bomba mata com astronauta a bordo
calm(sim)
sim.poke("_lives", 3); sim.poke("_lost", 0)
setup_ascent(sim, 64, 100)
sim.poke("_grace_timer", 0)
sim.poke_idx("_bomb_x", 0, 64)
sim.poke_idx("_bomb_y", 0, 100)
sim.poke_idx("_bomb_alive", 0, 1)
death0 = sim.var("_deaths")
sim.run(2.0)
check("bomba mata e perde o astronauta",
      sim.var("_deaths") == death0 + 1 and sim.var("_lives") == 2
      and sim.var("_lost") == 1 and sim.var("_aboard") == 0
      and sim.var("_docked") == 1,
      "vidas=%d perdidos=%d" % (sim.var("_lives"),
                                sim.var("_lost")))
# cometa da onda 2 aparece e mata
calm(sim)
sim.poke("_level", 2); sim.poke("_lives", 3)
setup_ascent(sim, 64, 100)
sim.poke("_comet_timer", 1)
sim.run(0.8)
check("cometa aparece na onda 2", sim.var("_comet_active") == 1)
sim.poke("_comet_x", 64); sim.poke("_comet_y", 100)
sim.poke("_px", 64); sim.poke("_py", 100)
sim.poke("_grace_timer", 0)
death0 = sim.var("_deaths"); lost0 = sim.var("_lost")
sim.run(2.0)
check("cometa mata e perde o astronauta",
      sim.var("_deaths") == death0 + 1 and sim.var("_lives") == 2
      and sim.var("_lost") == lost0 + 1
      and sim.var("_docked") == 1)
sim.poke("_level", 1)
# acoplagem pela baia
calm(sim)
sim.poke("_rescued", 0); sim.poke("_astronauts_left", 5)
setup_ascent(sim, 64, 44)
dock0 = sim.var("_dockings")
sim.run(2.0)
check("acoplagem pela baia resgata",
      sim.var("_dockings") == dock0 + 1
      and sim.var("_rescued") == 1 and sim.var("_aboard") == 0
      and sim.var("_docked") == 1 and sim.var("_phase") == 0
      and sim.var("_entities_alive") == 24)
# raspao no casco derruba o astronauta, sem perder vida
calm(sim)
sim.poke("_lives", 3)
sim.poke("_astronauts_left", 4)
setup_ascent(sim, 84, 44)
clip0 = sim.var("_clips"); lost0 = sim.var("_lost")
sim.run(3.0)
check("raspao derruba o astronauta",
      sim.var("_clips") == clip0 + 1
      and sim.var("_lost") == lost0 + 1
      and sim.var("_rescued") == 1 and sim.var("_lives") == 3
      and sim.var("_docked") == 1 and sim.var("_phase") == 0)
# errar a nave-mae explode o modulo
calm(sim)
sim.poke("_lives", 3)
sim.poke("_astronauts_left", 3)
setup_ascent(sim, 10, 44)
death0 = sim.var("_deaths"); lost0 = sim.var("_lost")
sim.run(2.5)
check("errar a nave explode",
      sim.var("_deaths") == death0 + 1 and sim.var("_lives") == 2
      and sim.var("_lost") == lost0 + 1
      and sim.var("_docked") == 1)
# pouso fora da plataforma quebra o modulo
calm(sim)
sim.poke("_lives", 3)
setup_descent(sim, 30, 160)
crash0 = sim.var("_crashes"); death0 = sim.var("_deaths")
sim.run(3.0)
check("pouso fora da plataforma quebra",
      sim.var("_crashes") == crash0 + 1
      and sim.var("_deaths") == death0 + 1
      and sim.var("_lives") == 2 and sim.var("_docked") == 1)
# onda completa: bonus de fuel, resgatados e dos seis
calm(sim)
sim.poke("_level", 1); sim.poke("_fuel", 200)
sim.poke("_rescued", 5); sim.poke("_lost", 1)
sim.poke("_astronauts_left", 0)
setup_ascent(sim, 64, 44)
score0 = sim.var("_score"); comp0 = sim.var("_completed")
sim.run(2.0)
check("onda completa paga o bonus",
      sim.var("_game_state") == 4
      and sim.var("_completed") == comp0 + 1
      and sim.var("_rescued") == 6
      and sim.var("_score") == score0 + 200 + 300 + 500,
      "score=%d state=%d" % (sim.var("_score"),
                             sim.var("_game_state")))
sim.run(3.0); wait_game(sim)
check("onda 2 reabastecida",
      sim.var("_game_state") == 2 and sim.var("_level") == 2
      and sim.var("_fuel") == 800
      and sim.var("_astronauts_left") == 6
      and sim.var("_pads_alive") == 6
      and sim.var("_docked") == 1
      and sim.var("_entities_alive") == 24,
      "fuel=%d" % sim.var("_fuel"))
# vida extra aos 3000
calm(sim)
sim.poke("_score", 2900); sim.poke("_lives", 2)
sim.poke("_extra_life", 0)
setup_descent(sim, 61, 150)
sim.run(4.0)
check("vida extra aos 3000",
      sim.var("_score") == 3050 and sim.var("_lives") == 3
      and sim.var("_extra_life") == 1 and sim.var("_phase") == 1,
      "score=%d vidas=%d" % (sim.var("_score"),
                             sim.var("_lives")))
# pausa e retomada
sim.press("\n"); sim.run(1.0)
mx0 = sim.var("_mx"); px0 = sim.var("_px")
sim.run(1.0)
check("ENTER pausa e congela",
      sim.var("_paused") == 1 and sim.var("_mx") == mx0
      and sim.var("_px") == px0,
      "paused=%d" % sim.var("_paused"))
sim.press("\n"); sim.run(1.0)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo: ultima vida no asteroide
calm(sim)
sim.poke("_lives", 1)
setup_descent(sim, 64, 80)
sim.poke("_grace_timer", 0)
put_entity(sim, 0, 64, 80, 0)
sim.run(3.0)
check("fim de jogo sem vidas",
      sim.var("_game_state") == 3 and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d" % sim.var("_game_state"))
sim.run(2.5)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, solta, move e atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_docked") == 1
      and sim2.var("_fuel") == 800
      and sim2.var("_entities_alive") == 24)
sim2.press("9", 0.3); sim2.run(0.3)
check("fogo do joystick solta o modulo",
      sim2.var("_docked") == 0 and sim2.var("_launches") == 1)
calm(sim2)
setup_descent(sim2, 64, 80)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_px") < 64,
      "px=%d" % sim2.var("_px"))
setup_descent(sim2, 64, 80)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_px") > 64,
      "px=%d" % sim2.var("_px"))
calm(sim2)
setup_ascent(sim2, 64, 120)
put_entity(sim2, 0, 64, 84, 1)
sim2.press("9", 0.3); sim2.run(1.0)
check("fogo do joystick atira na subida",
      sim2.var("_shots_fired") >= 1
      and sim2.var("_score") == 50
      and sim2.var("_saucers_killed") == 1,
      "score=%d" % sim2.var("_score"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
