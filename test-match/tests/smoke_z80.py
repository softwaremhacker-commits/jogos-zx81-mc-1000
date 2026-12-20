#!/usr/bin/env python3
"""Smoke test do binario do TEST MATCH num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (test-match, porta 0x98), fiel monocromatica RG6/HGR
256x192 (test-match-mono, porta 0x9E) e blocos SG6 64x48
(test-match-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, escolha de overs, inicio
pelo teclado, escolha de tacada, seis bolas, pausa,
partida completa de 5 overs por entrada (1a entrada,
intervalo, defesa, resultado conferido), posicao montada
de ultima bola e perseguicao, abandono com 0 e, em
maquina fresca, fogo do joystick movendo a escolha nas
quatro direcoes e lancando a bola.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "test-match"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/test-match-sg6-screen.ppm" if SG6 else
    "/tmp/test-match-mono-screen.ppm" if MONO else
    "/tmp/test-match-screen.ppm")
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
for name in ("_game_state", "_overs_limit", "_innings_no",
             "_choice", "_paused", "_runs0", "_runs1",
             "_wkts0", "_wkts1", "_balls0", "_balls1",
             "_target", "_deliveries", "_last_code",
             "_last_runs", "_result_code", "_margin",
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



def bowl(sim, key="M"):
    """Pressiona a tecla de bola ate o lance sair (o som do
    lance anterior pode segurar o loop; a borda da tecla
    precisa ser vista pela varredura)."""
    d0 = sim.var("_deliveries")
    line, mask = KEY_POS[key]
    for _ in range(12):
        sim.pressed[line] = mask
        for _ in range(10):
            sim.run(0.2)
            if sim.var("_deliveries") > d0:
                break
        sim.pressed[line] = 0
        sim.run(0.3)
        if sim.var("_deliveries") > d0:
            return True
    return False


def press_until(sim, key, fn):
    """Segura a tecla ate o efeito aparecer (redesenhos de
    tela cheia demoram e uma tecla curta se perde)."""
    line, mask = KEY_POS[key]
    for _ in range(10):
        if fn():
            return True
        sim.pressed[line] = mask
        for _ in range(16):
            sim.run(0.25)
            if fn():
                break
        sim.pressed[line] = 0
        sim.run(0.4)
        if fn():
            return True
    return fn()


def result_consistent(sim):
    runs1, wkts1 = sim.var("_runs1"), sim.var("_wkts1")
    target, code = sim.var("_target"), sim.var("_result_code")
    margin = sim.var("_margin")
    if code == 2:
        return runs1 >= target and margin == 10 - wkts1
    if code == 3:
        return runs1 == target - 1 and margin == 0
    if code == 1:
        return runs1 < target - 1 and margin == target - 1 - runs1
    return False


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sim.var("_overs_limit") == 10
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "1", lambda: sim.var("_overs_limit") == 5)
check("tecla 1 escolhe 5 overs", sim.var("_overs_limit") == 5)
press_until(sim, "2", lambda: sim.var("_overs_limit") == 10)
ok10 = sim.var("_overs_limit") == 10
press_until(sim, "1", lambda: sim.var("_overs_limit") == 5)
check("tecla 2 escolhe 10 e volta a 5",
      ok10 and sim.var("_overs_limit") == 5)
press_until(sim, "M", lambda: sim.var("_game_state") == 2); sim.run(1.0)
check("inicio teclado 1a entrada",
      sim.var("_game_state") == 2 and sim.var("_innings_no") == 1
      and sim.var("_runs0") == 0 and sim.var("_wkts0") == 0
      and sim.var("_balls0") == 0 and sim.var("_choice") == 1
      and sim.var("_control_joystick_mode") == 0)
# escolha da tacada por teclas 1-4 e O/P
press_until(sim, "4", lambda: sim.var("_choice") == 3)
c4 = sim.var("_choice")
press_until(sim, "1", lambda: sim.var("_choice") == 0)
c1 = sim.var("_choice")
press_until(sim, "P", lambda: sim.var("_choice") == 1)
cp = sim.var("_choice")
press_until(sim, "O", lambda: sim.var("_choice") == 0)
check("tacada 4/1/P/O move a escolha",
      c4 == 3 and c1 == 0 and cp == 1
      and sim.var("_choice") == 0,
      "c4=%d c1=%d cp=%d co=%d" % (c4, c1, cp,
                                   sim.var("_choice")))
press_until(sim, "3", lambda: sim.var("_choice") == 2)  # ataque
# seis bolas de verdade
ok_bowls = True
for _ in range(6):
    if not bowl(sim):
        ok_bowls = False
        break
check("seis bolas lancadas",
      ok_bowls and sim.var("_deliveries") == 6
      and sim.var("_balls0") <= 6
      and sim.var("_wkts0") <= 6
      and sim.var("_last_code") in (0, 1, 2, 3, 4, 5),
      "runs=%d wkts=%d balls=%d last=%d/%d"
      % (sim.var("_runs0"), sim.var("_wkts0"),
         sim.var("_balls0"), sim.var("_last_code"),
         sim.var("_last_runs")))
sim.run(2.5)   # espera som+redesenho p/ a previa
save_images(sim, PPM, PREVIEW)
# pausa congela os lancamentos
press_until(sim, "\n", lambda: sim.var("_paused") == 1)
check("ENTER pausa", sim.var("_paused") == 1)
d0 = sim.var("_deliveries")
sim.press("M", 0.4); sim.run(0.5)
check("pausa ignora bola", sim.var("_deliveries") == d0)
press_until(sim, "\n", lambda: sim.var("_paused") == 0)
check("ENTER retoma", sim.var("_paused") == 0)
# completa a 1a entrada (5 overs ou 10 wickets)
for _ in range(90):
    if sim.var("_game_state") != 2:
        break
    bowl(sim)
sim.run(1.5)
check("1a entrada completa ate o intervalo",
      sim.var("_game_state") == 3
      and sim.var("_target") == sim.var("_runs0") + 1
      and sim.var("_wkts0") <= 10
      and sim.var("_balls0") <= 30
      and (sim.var("_wkts0") == 10 or sim.var("_balls0") == 30),
      "VOCE %d/%d em %d bolas, alvo %d"
      % (sim.var("_runs0"), sim.var("_wkts0"),
         sim.var("_balls0"), sim.var("_target")))
press_until(sim, "M", lambda: sim.var("_innings_no") == 2); sim.run(1.0)
check("intervalo continua p/ 2a entrada",
      sim.var("_game_state") == 2 and sim.var("_innings_no") == 2
      and sim.var("_runs1") == 0 and sim.var("_wkts1") == 0)
# escolha do arremesso
press_until(sim, "4", lambda: sim.var("_choice") == 3)
yorker = sim.var("_choice") == 3
press_until(sim, "2", lambda: sim.var("_choice") == 1)
check("arremesso 4 yorker, 2 swing",
      yorker and sim.var("_choice") == 1)
d0 = sim.var("_deliveries")
ok_bowls = True
for _ in range(6):
    if not bowl(sim):
        ok_bowls = False
        break
check("seis bolas defendendo",
      ok_bowls and sim.var("_deliveries") == d0 + 6
      and sim.var("_balls1") <= 6,
      "CPU %d/%d em %d bolas"
      % (sim.var("_runs1"), sim.var("_wkts1"),
         sim.var("_balls1")))
# completa a partida
for _ in range(90):
    if sim.var("_game_state") != 2:
        break
    bowl(sim)
sim.run(2.0)
check("partida completa com resultado coerente",
      sim.var("_game_state") == 4
      and result_consistent(sim)
      and sim.var("_wkts1") <= 10
      and sim.var("_balls1") <= 30,
      "VOCE %d/%d CPU %d/%d alvo %d resultado %d margem %d"
      % (sim.var("_runs0"), sim.var("_wkts0"),
         sim.var("_runs1"), sim.var("_wkts1"),
         sim.var("_target"), sim.var("_result_code"),
         sim.var("_margin")))
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
# posicao montada: fim de entrada com 9 wickets e 29 bolas,
# depois perseguicao a 2 corridas do alvo no ultimo lance
press_until(sim, "M", lambda: sim.var("_game_state") == 2); sim.run(1.0)
sim.poke("_runs0", 50)
sim.poke("_wkts0", 9)
sim.poke("_balls0", 29)
for _ in range(15):
    if sim.var("_game_state") != 2:
        break
    bowl(sim)
sim.run(1.0)
check("ultima bola fecha a 1a entrada montada",
      sim.var("_game_state") == 3
      and sim.var("_target") == sim.var("_runs0") + 1
      and sim.var("_runs0") >= 50,
      "VOCE %d/%d alvo %d" % (sim.var("_runs0"),
                              sim.var("_wkts0"),
                              sim.var("_target")))
press_until(sim, "M", lambda: sim.var("_innings_no") == 2); sim.run(1.0)
sim.poke("_runs1", sim.var("_target") - 2)
sim.poke("_wkts1", 9)
sim.poke("_balls1", 29)
for _ in range(15):
    if sim.var("_game_state") != 2:
        break
    bowl(sim)
sim.run(2.0)
check("perseguicao montada decide a partida",
      sim.var("_game_state") == 4
      and result_consistent(sim),
      "CPU %d/%d alvo %d resultado %d margem %d"
      % (sim.var("_runs1"), sim.var("_wkts1"),
         sim.var("_target"), sim.var("_result_code"),
         sim.var("_margin")))
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2); sim.run(1.0)
press_until(sim, "0", lambda: sim.var("_game_state") == 0)
check("0 abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e lanca
sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2); sim2.run(1.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_choice") == 1)
exp = 1
for key, name, delta in (("1", "direita", 1), ("Q", "baixo", 2),
                         ("Y", "esquerda", 3), ("I", "cima", 2)):
    exp = (exp + delta) & 3
    press_until(sim2, key, lambda e=exp: sim2.var("_choice") == e)
    check("joystick %s move a escolha" % name,
          sim2.var("_choice") == exp,
          "choice=%d esperado=%d" % (sim2.var("_choice"), exp))
check("fogo lanca a bola", bowl(sim2, "9")
      and sim2.var("_deliveries") == 1,
      "deliveries=%d" % sim2.var("_deliveries"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
