#!/usr/bin/env python3
"""Smoke test do binario do BLACK STAR num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (black-star, porta 0x98), fiel monocromatica RG6/HGR
256x192 (black-star-mono, porta 0x9E) e blocos SG6 64x48
(black-star-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado na
passagem 1, mira O/P, acelerar com 7 e frear com 6,
bomba que destroi duto e pontua conforme a velocidade,
sem bombas nao atira, duto alinhado que bate na nave,
perseguidor do radar que alcanca devagar, combustivel
que gasta mais rapido em velocidade alta, combustivel
zerado e tempo zerado custando potencia e relancando a
passagem, distancia completa fechando a passagem com
bonus, pausa, fim de jogo, abandono com T e, em maquina
fresca, inicio pelo fogo com mira, velocidade (cima/
baixo) e bomba do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "black-star"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/black-star-sg6-screen.ppm" if SG6 else
    "/tmp/black-star-mono-screen.ppm" if MONO else
    "/tmp/black-star-screen.ppm")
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
             "_score", "_hi_score", "_px", "_py", "_kills",
             "_deaths", "_completed", "_paused",
             "_shots_fired", "_speed", "_fuel",
             "_timer_sec", "_bombs", "_distance",
             "_run_len", "_ducts_hit", "_ducts_alive",
             "_pursuer_dist", "_pursuer_active",
             "_grace_timer", "_frame_no", "_speed_cool",
             "_fuel_acc", "_frame_sec",
             "_talive", "_tlane", "_tz",
             "_bomb_active", "_bomb_x", "_bomb_y",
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

    def poke_arr_int(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_arr_int(self, name, idx):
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


def calm(sim):
    # dutos longe e fora da mira, sem perseguidor, com
    # tempo/combustivel de sobra e distancia curta
    for i in range(4):
        sim.poke_idx("_talive", i, 1)
        sim.poke_idx("_tlane", i, 24 if i % 2 == 0 else 232)
        sim.poke_arr_int("_tz", i, 90)
    sim.poke_idx("_bomb_active", 0, 0)
    sim.poke("_bomb_active", 0)
    sim.poke("_pursuer_active", 0)
    sim.poke("_grace_timer", 999)
    sim.poke("_fuel", 100)
    sim.poke("_timer_sec", 999)
    sim.poke("_distance", 0)
    sim.poke("_run_len", 30000)
    sim.poke("_bombs", 20)
    sim.poke("_speed", 3)
    sim.poke("_lives", 5)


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
check("inicio teclado passagem 1",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_px") == 64 and sim.var("_speed") == 3
      and sim.var("_bombs") == 20
      and sim.var("_ducts_alive") == 4
      and sim.var("_control_joystick_mode") == 0,
      "px=%d vel=%d bombas=%d" % (sim.var("_px"),
                                  sim.var("_speed"),
                                  sim.var("_bombs")))
save_images(sim, PPM, PREVIEW)
calm(sim)
sim.poke("_px", 64)
sim.press("O", 0.3)
check("O mira esquerda", sim.var("_px") < 64,
      "px=%d" % sim.var("_px"))
sim.poke("_px", 64)
sim.press("P", 0.3)
check("P mira direita", sim.var("_px") > 64,
      "px=%d" % sim.var("_px"))
calm(sim)
sim.press("7", 0.3)
check("7 acelera", sim.var("_speed") > 3,
      "vel=%d" % sim.var("_speed"))
sim.poke("_speed", 3); sim.poke("_speed_cool", 0)
sim.press("6", 0.3)
check("6 freia", sim.var("_speed") < 3,
      "vel=%d" % sim.var("_speed"))
# bomba destroi duto: 100 + 25*velocidade (vel 3 = 175)
calm(sim)
sim.poke("_px", 64)
sim.poke_idx("_tlane", 0, 0)
sim.poke_arr_int("_tz", 0, 12)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
bombs0 = sim.var("_bombs")
sim.press("M", 0.3); sim.run(1.0)
check("bomba destroi duto por 175",
      sim.var("_kills") == kills0 + 1
      and sim.var("_ducts_hit") >= 1
      and sim.var("_score") == score0 + 175
      and sim.var("_bombs") == bombs0 - 1
      and sim.var("_shots_fired") >= 1,
      "score=%d bombas=%d" % (sim.var("_score"),
                              sim.var("_bombs")))
# sem bombas nao atira
calm(sim)
sim.poke("_bombs", 0)
shots0 = sim.var("_shots_fired")
sim.press("M", 0.3); sim.run(0.5)
check("sem bombas nao atira",
      sim.var("_shots_fired") == shots0
      and sim.var("_bomb_active") == 0)
# duto que passa alinhado bate na nave
calm(sim)
sim.poke("_px", 64); sim.poke("_grace_timer", 0)
sim.poke_idx("_tlane", 0, 0)
sim.poke_arr_int("_tz", 0, 2)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(1.5)
check("duto alinhado bate e tira potencia",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2,
      "lives=%d" % sim.var("_lives"))
sim.run(3.0)   # deixa o som do dano e o redesenho terminarem
# perseguidor alcanca quem vai devagar
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_pursuer_active", 1)
sim.poke("_pursuer_dist", 1)
sim.poke("_speed", 1)
lives0 = sim.var("_lives")
sim.run(4.0)
check("perseguidor alcanca devagar",
      sim.var("_lives") == lives0 - 1
      and sim.var("_pursuer_dist") > 50,
      "lives=%d dist=%d" % (sim.var("_lives"),
                            sim.var("_pursuer_dist")))
# rapido, o perseguidor fica para tras
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_pursuer_active", 1)
sim.poke("_pursuer_dist", 50)
sim.poke("_speed", 5)
sim.run(1.0)
check("rapido escapa do perseguidor",
      sim.var("_pursuer_dist") > 50,
      "dist=%d" % sim.var("_pursuer_dist"))
# combustivel gasta em velocidade alta
calm(sim)
sim.poke("_fuel", 50); sim.poke("_speed", 5)
sim.poke("_fuel_acc", 85)
sim.run(2.0)
check("velocidade alta gasta combustivel",
      sim.var("_fuel") < 50, "fuel=%d" % sim.var("_fuel"))
# combustivel zerado: potencia e relanca a passagem
calm(sim)
sim.poke("_fuel", 1); sim.poke("_speed", 5)
sim.poke("_fuel_acc", 85)
sim.poke("_distance", 500)
lives0 = sim.var("_lives")
sim.run(5.0); wait_game(sim)
check("sem combustivel relanca",
      sim.var("_lives") == lives0 - 1
      and sim.var("_fuel") > 90
      and sim.var("_distance") < 500,
      "lives=%d fuel=%d" % (sim.var("_lives"),
                            sim.var("_fuel")))
# tempo zerado: idem
calm(sim)
sim.poke("_timer_sec", 1); sim.poke("_frame_sec", 29)
sim.poke("_distance", 500)
lives0 = sim.var("_lives")
sim.run(5.0); wait_game(sim)
check("sem tempo relanca",
      sim.var("_lives") == lives0 - 1
      and sim.var("_timer_sec") > 30
      and sim.var("_distance") < 500,
      "lives=%d tempo=%d" % (sim.var("_lives"),
                             sim.var("_timer_sec")))
# distancia completa fecha a passagem com bonus
calm(sim)
sim.poke("_timer_sec", 10)
sim.poke("_run_len", 100)
sim.poke("_distance", 95)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
score0 = sim.var("_score")
sim.run(1.5)
check("passagem feita anuncia e bonifica",
      sim.var("_game_state") == 4
      and sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1
      and sim.var("_score") >= score0 + 500,
      "state=%d level=%d score=%d" % (sim.var("_game_state"),
                                      sim.var("_level"),
                                      sim.var("_score")))
sim.run(3.0); wait_game(sim)
check("nova passagem comeca",
      sim.var("_game_state") == 2
      and sim.var("_level") == level0 + 1
      and sim.var("_bombs") == 20
      and sim.var("_fuel") > 90)
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0 = sim.var("_px"); dist0 = sim.var("_distance")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0
      and sim.var("_distance") == dist0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim)
sim.poke("_lives", 1); sim.poke("_px", 64)
sim.poke("_grace_timer", 0)
sim.poke_idx("_tlane", 0, 0)
sim.poke_arr_int("_tz", 0, 2)
sim.run(2.0)
check("fim de jogo sem potencia", sim.var("_game_state") == 3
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

# maquina fresca: fogo do joystick comeca, mira, velocidade, bomba
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_ducts_alive") == 4)
calm(sim2)
sim2.poke("_px", 64)
sim2.press("Y", 0.3)
check("joystick mira esquerda", sim2.var("_px") < 64,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 64)
sim2.press("1", 0.3)
check("joystick mira direita", sim2.var("_px") > 64,
      "px=%d" % sim2.var("_px"))
sim2.poke("_speed", 3)
sim2.press("I", 0.3)
check("joystick cima acelera", sim2.var("_speed") > 3,
      "vel=%d" % sim2.var("_speed"))
sim2.poke("_speed", 3); sim2.poke("_speed_cool", 0)
sim2.press("Q", 0.3)
check("joystick baixo freia", sim2.var("_speed") < 3,
      "vel=%d" % sim2.var("_speed"))
calm(sim2)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick solta bomba",
      sim2.var("_shots_fired") >= 1
      and sim2.var("_bombs") == 19)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
