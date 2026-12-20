#!/usr/bin/env python3
"""Smoke test do binario do GROUND ATTACK num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (ground-attack, porta 0x98), fiel monocromatica
RG6/HGR 256x192 (ground-attack-mono, porta 0x9E) e blocos
SG6 64x48 (ground-attack-sg6, porta 0x60; renderizado aqui
pelo datasheet do MC6847, pois o EMU1000 nao renderiza SG6).
Variaveis lidas pelos enderecos do .map. A simulacao do AY
impoe a direcao do registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, velocidade 3 e volta a 2, ajuda e volta,
inicio pelo teclado no setor 1 com alvos a vista e tanque
cheio, movimentos 5/8/7/6, laser derrubando lancador
(+100), bomba em deposito de combustivel (+80 e
reabastece), laser em alienigena (+50), lancador
disparando foguete e laser abatendo foguete (+30), morte
sem combustivel relancando o setor, morte batendo no
terreno, morte por alienigena, setor limpo avancando,
pausa com ENTER, fim de jogo, abandono com T e, em
maquina fresca, joystick (fogo comeca, esquerda, direita,
sobe, desce, fogo laser, baixo+fogo bomba, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ground-attack"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ground-attack-sg6-screen.ppm" if SG6 else
    "/tmp/ground-attack-mono-screen.ppm" if MONO else
    "/tmp/ground-attack-screen.ppm")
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
             "_score", "_hi_score", "_px", "_py",
             "_speed_sel", "_fuel", "_distance",
             "_targets_down", "_kills", "_deaths",
             "_completed", "_paused", "_frame_no",
             "_alien_timer", "_rocket_timer", "_last_spawn",
             "_top_h", "_bot_h", "_tx", "_ty", "_ttype",
             "_talive", "_ax", "_ay", "_aalive",
             "_kx", "_ky", "_kalive", "_sx", "_sy",
             "_salive", "_bx", "_by", "_balive",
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


def flatten(sim):
    for c in range(32):
        sim.poke_idx("_top_h", c, 14)
        sim.poke_idx("_bot_h", c, 170)


def calm(sim):
    """Sem alienigenas/foguetes novos; tanque cheio."""
    sim.poke("_alien_timer", 9999)
    sim.poke("_rocket_timer", 9999)
    sim.poke("_last_spawn", 9999)
    sim.poke("_fuel", 1000)
    for i in range(4):
        sim.poke_idx("_aalive", i, 0)
        sim.poke_idx("_kalive", i, 0)


def clear_targets(sim):
    for i in range(8):
        sim.poke_idx("_talive", i, 0)


def any_alive(sim, name, n):
    return sum(sim.var_idx(name, i) for i in range(n))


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
sim.press("3"); sim.run(0.5)
check("tecla 3 escolhe velocidade 3", sim.var("_speed_sel") == 3)
sim.press("2"); sim.run(0.5)
check("tecla 2 volta a velocidade 2", sim.var("_speed_sel") == 2)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("inicio teclado: setor 1, 3 vidas, alvos, tanque cheio",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3
      and any_alive(sim, "_talive", 8) >= 2
      and sim.var("_fuel") > 900
      and sim.var("_control_joystick_mode") == 0,
      "fuel=%d alvos=%d" % (sim.var("_fuel"),
                            any_alive(sim, "_talive", 8)))
calm(sim)
for _ in range(300):    # captura apos redesenho periodico
    sim.run(0.02)
    if sim.var("_frame_no") % 16 <= 2 \
            and sim.var("_frame_no") % 20 > 2:
        break
save_images(sim, PPM, PREVIEW)
# movimentos da nave (5/8/7/6)
flatten(sim); calm(sim)
sim.poke("_px", 24); sim.poke("_py", 90)
hold(sim, "8", 0.4)
check("8 move a nave para a direita", sim.var("_px") > 24,
      "px=%d" % sim.var("_px"))
sim.poke("_px", 40)
hold(sim, "5", 0.4)
check("5 move a nave para a esquerda", sim.var("_px") < 40,
      "px=%d" % sim.var("_px"))
sim.poke("_py", 90)
hold(sim, "7", 0.4)
check("7 sobe a nave", sim.var("_py") < 90,
      "py=%d" % sim.var("_py"))
sim.poke("_py", 90)
hold(sim, "6", 0.4)
check("6 desce a nave", sim.var("_py") > 90,
      "py=%d" % sim.var("_py"))
# laser derruba lancador no solo (+100)
flatten(sim); calm(sim); clear_targets(sim)
sim.poke_idx("_talive", 0, 1); sim.poke_idx("_ttype", 0, 0)
sim.poke_idx("_tx", 0, 72); sim.poke_idx("_ty", 0, 162)
sim.poke("_px", 24); sim.poke("_py", 162)
score0 = sim.var("_score"); down0 = sim.var("_targets_down")
hold(sim, "M", 1.2)
sim.run(1.0)
check("laser derruba lancador e vale 100",
      sim.var("_targets_down") == down0 + 1
      and sim.var("_score") == score0 + 100
      and sim.var_idx("_talive", 0) == 0,
      "score=%d/%d" % (sim.var("_score"), score0))
# bomba em deposito de combustivel (+80 e reabastece)
score0 = sim.var("_score"); down0 = sim.var("_targets_down")
for _tentativa in range(4):
    flatten(sim); calm(sim); clear_targets(sim)
    sim.poke_idx("_talive", 0, 1); sim.poke_idx("_ttype", 0, 1)
    sim.poke_idx("_tx", 0, 76); sim.poke_idx("_ty", 0, 162)
    sim.poke("_px", 24); sim.poke("_py", 128)
    sim.poke("_fuel", 500)
    hold(sim, "B", 0.8)
    sim.run(3.0)
    if sim.var("_targets_down") == down0 + 1:
        break
check("bomba em combustivel vale 80 e reabastece",
      sim.var("_targets_down") == down0 + 1
      and sim.var("_score") == score0 + 80
      and sim.var("_fuel") > 650,
      "score=%d/%d fuel=%d" % (sim.var("_score"), score0,
                               sim.var("_fuel")))
# laser abate alienigena (+50)
flatten(sim); calm(sim); clear_targets(sim)
sim.poke_idx("_aalive", 0, 1)
sim.poke_idx("_ax", 0, 72); sim.poke_idx("_ay", 0, 90)
sim.poke("_px", 24); sim.poke("_py", 90)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
hold(sim, "M", 0.8)
sim.run(1.5)
check("laser abate alienigena e vale 50",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 50
      and sim.var_idx("_aalive", 0) == 0,
      "score=%d/%d" % (sim.var("_score"), score0))
# lancador dispara foguete; laser abate foguete (+30)
flatten(sim); calm(sim); clear_targets(sim)
sim.poke_idx("_talive", 0, 1); sim.poke_idx("_ttype", 0, 0)
sim.poke_idx("_tx", 0, 90); sim.poke_idx("_ty", 0, 162)
sim.poke("_px", 24); sim.poke("_py", 90)
for _tentativa in range(4):
    sim.poke_idx("_talive", 0, 1); sim.poke_idx("_ttype", 0, 0)
    sim.poke_idx("_tx", 0, 90); sim.poke_idx("_ty", 0, 162)
    sim.poke("_rocket_timer", 1)
    sim.run(0.6)
    if any_alive(sim, "_kalive", 4) >= 1:
        break
check("lancador dispara foguete",
      any_alive(sim, "_kalive", 4) >= 1,
      "foguetes=%d" % any_alive(sim, "_kalive", 4))
calm(sim); clear_targets(sim)
sim.poke_idx("_kalive", 0, 1)
sim.poke_idx("_kx", 0, 44); sim.poke_idx("_ky", 0, 98)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
hold(sim, "M", 0.8)
sim.run(1.5)
check("laser abate foguete e vale 30",
      sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 30,
      "score=%d/%d" % (sim.var("_score"), score0))
# sem combustivel: perde vida e relanca o setor
flatten(sim); calm(sim)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.poke("_fuel", 2)
sim.run(2.0); wait_game(sim)
check("sem combustivel perde vida e relanca",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2
      and sim.var("_fuel") > 900
      and sim.var("_distance") < 30,
      "lives=%d fuel=%d" % (sim.var("_lives"), sim.var("_fuel")))
# bater no terreno mata
flatten(sim); calm(sim)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.poke("_px", 24); sim.poke("_py", 180)
sim.run(2.0); wait_game(sim)
check("bater no terreno perde vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2)
# alienigena na nave mata (com vida extra p/ seguir)
flatten(sim); calm(sim)
sim.poke("_lives", 3)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.poke("_px", 24); sim.poke("_py", 90)
sim.poke_idx("_aalive", 0, 1)
sim.poke_idx("_ax", 0, 26); sim.poke_idx("_ay", 0, 90)
sim.run(2.0); wait_game(sim)
check("alienigena na nave perde vida",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_game_state") == 2)
# setor limpo avanca
flatten(sim); calm(sim)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.poke("_distance", 219)
sim.run(1.5)
check("setor limpo anuncia", sim.var("_game_state") == 4
      and sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1,
      "state=%d level=%d" % (sim.var("_game_state"),
                             sim.var("_level")))
sim.run(3.0); wait_game(sim)
check("setor 2 comeca com tanque cheio",
      sim.var("_game_state") == 2 and sim.var("_level") == 2
      and sim.var("_fuel") > 900
      and sim.var("_distance") < 30)
# pausa e retomada com ENTER
calm(sim)
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no"); dist0 = sim.var("_distance")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0
      and sim.var("_distance") == dist0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo sem vidas
flatten(sim); calm(sim)
sim.poke("_lives", 1)
sim.poke("_fuel", 2)
sim.run(3.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca, move, laser e bomba
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and any_alive(sim2, "_talive", 8) >= 2)
flatten(sim2); calm(sim2)
sim2.poke("_px", 40); sim2.poke("_py", 90)
hold(sim2, "Y", 0.4)
check("joystick esquerda", sim2.var("_px") < 40,
      "px=%d" % sim2.var("_px"))
sim2.poke("_px", 24)
hold(sim2, "1", 0.4)
check("joystick direita", sim2.var("_px") > 24,
      "px=%d" % sim2.var("_px"))
sim2.poke("_py", 90)
hold(sim2, "I", 0.4)
check("joystick sobe", sim2.var("_py") < 90,
      "py=%d" % sim2.var("_py"))
sim2.poke("_py", 90)
hold(sim2, "Q", 0.4)
check("joystick desce (Q)", sim2.var("_py") > 90,
      "py=%d" % sim2.var("_py"))
flatten(sim2); calm(sim2); clear_targets(sim2)
sim2.poke("_px", 24); sim2.poke("_py", 90)
hold(sim2, "9", 0.25)
check("fogo do joystick dispara laser (nao pausa)",
      any_alive(sim2, "_salive", 4) >= 1
      and sim2.var("_paused") == 0)
sim2.run(1.0)
hold2(sim2, "Q", "9", 0.25)
check("baixo+fogo solta bomba",
      any_alive(sim2, "_balive", 2) >= 1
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
