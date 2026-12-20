#!/usr/bin/env python3
"""Smoke test do binario do PHARAOH'S TOMB num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (porta 0x98), fiel monocromatica RG6/HGR 256x192
(-mono, porta 0x9E) e blocos SG6 64x48 (-sg6, porta 0x60;
renderizado aqui pelo datasheet do MC6847, pois o EMU1000
nao renderiza SG6). Variaveis lidas pelos enderecos do .map.
A simulacao do AY impoe a direcao do registrador 7 (comeca
errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda, inicio pelo teclado no oasis,
fosforos, pedra bloqueando e empurrada com M, sala de
fogo queimando os fosforos sem gelo, fosforos novos,
gelo derretendo e salvando os fosforos, porta trancada,
tunel ventoso e poco bloqueados sem ventilador/escada,
porta guardada ferindo sem manto, manto/anel/vela
acesa/escada, passagem invisivel, tesouro, alavanca e
passagem secreta, limite de 2 tesouros, deposito no
oasis andando, poco com escada ate o ventilador, tunel
com ventilador, chave mestra, escuro e maldicao na
camara mortuaria, tesouros dela, ultimos tesouros e
vitoria com 200, morte pelo guarda, pausa, abandono e,
em maquina fresca, inicio, movimento e empurrar a pedra
pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pharaohs-tomb"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pharaohs-tomb-sg6-screen.ppm" if SG6 else
    "/tmp/pharaohs-tomb-mono-screen.ppm" if MONO else
    "/tmp/pharaohs-tomb-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score", "_hp",
             "_pos_x", "_pos_y", "_items_found",
             "_has_matches", "_has_ice", "_has_cloak",
             "_has_ring", "_has_candle", "_candle_lit",
             "_has_key", "_has_ladder", "_has_fan",
             "_rock_pushed", "_lever_pulled",
             "_treasures_carried", "_treasures_deposited",
             "_won", "_deaths", "_completed",
             "_paused", "_frame_no", "_moves", "_map_tiles",
             "_item_taken", "_control_joystick_mode", "_ticks",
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

    def press(self, ch, sec=1.2):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=1.2):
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


def place(sim, x, y):
    sim.poke("_pos_x", x)
    sim.poke("_pos_y", y)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.9)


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
sim.press("H"); sim.run(0.9)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(0.9)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado no oasis",
      sim.var("_game_state") == 2 and sim.var("_hp") == 100
      and sim.var("_pos_x") == 1 and sim.var("_pos_y") == 5
      and sim.var("_control_joystick_mode") == 0)
sim.run(0.9)
save_images(sim, PPM, PREVIEW)
# parede a oeste; fosforos a leste; pedra bloqueia
sim.press("O", 1.0); sim.run(0.9)
check("parede bloqueia", sim.var("_pos_x") == 1)
sim.press("P", 1.0); sim.run(0.9)
check("pega os fosforos", sim.var("_has_matches") == 1
      and sim.var("_score") == 5)
sim.press("P", 1.0); sim.run(0.9)
sim.press("P", 1.0); sim.run(0.9)
check("pedra bloqueia a tumba", sim.var("_pos_x") == 3
      and sim.var("_rock_pushed") == 0)
sim.press("M", 1.0); sim.run(0.9)
check("M empurra a pedra", sim.var("_rock_pushed") == 1)
# sala de fogo sem gelo queima os fosforos
sim.press("P", 1.0); sim.run(0.9)
sim.press("P", 1.0); sim.run(0.9)
check("fogo queima fosforos sem gelo",
      sim.var("_pos_x") == 5 and sim.var("_has_matches") == 0)
# volta, fosforos novos (sem pontuar de novo), gelo ao norte
for _ in range(3):
    sim.press("O", 1.0); sim.run(0.9)
check("fosforos novos no oasis", sim.var("_has_matches") == 1
      and sim.var("_score") == 5 and sim.var("_items_found") == 1)
sim.press("O", 1.0); sim.run(0.9)
for _ in range(4):
    sim.press("I", 1.0); sim.run(0.9)
check("pega o gelo", sim.var("_has_ice") == 1
      and sim.var("_pos_y") == 1)
for _ in range(4):
    sim.press("Q", 1.0); sim.run(0.9)
for _ in range(4):
    sim.press("P", 1.0); sim.run(0.9)
check("gelo derrete e salva os fosforos",
      sim.var("_pos_x") == 5 and sim.var("_has_ice") == 0
      and sim.var("_has_matches") == 1)
# bloqueios sem o objeto certo
place(sim, 11, 7)
sim.press("P", 1.0); sim.run(0.9)
check("porta trancada sem chave", sim.var("_pos_x") == 11)
place(sim, 10, 5)
sim.press("Q", 1.0); sim.run(0.9)
check("tunel ventoso sem ventilador fere -10",
      sim.var("_pos_y") == 5 and sim.var("_hp") == 90)
place(sim, 7, 6)
sim.press("Q", 1.0); sim.run(0.9)
check("poco sem escada bloqueia", sim.var("_pos_y") == 6)
place(sim, 7, 3)
sim.press("P", 1.0); sim.run(0.9)
check("pega a chave mestra", sim.var("_has_key") == 1)
sim.press("P", 1.0); sim.run(0.9)
check("guarda fere -25 sem manto",
      sim.var("_pos_x") == 8 and sim.var("_hp") == 65)
# manto, anel, vela (acende), escada
for (x, y), key in [((5, 2), "I"), ((8, 2), "I"),
                    ((5, 4), "I"), ((5, 5), "Q")]:
    place(sim, x, y)
    sim.press(key, 1.0); sim.run(0.9)
check("manto anel vela escada recolhidos",
      sim.var("_items_found") == 7 and sim.var("_score") == 35
      and sim.var("_has_cloak") == 1 and sim.var("_has_ring") == 1
      and sim.var("_has_ladder") == 1,
      "pts=%d" % sim.var("_score"))
check("vela acesa com fosforos", sim.var("_candle_lit") == 1)
# invisivel pela porta guardada ate o tesouro do corredor
place(sim, 8, 3)
for _ in range(4):
    sim.press("P", 1.0); sim.run(0.9)
check("invisivel passa o guarda e pega tesouro",
      sim.var("_pos_x") == 12 and sim.var("_treasures_carried") == 1)
# alavanca abre a passagem secreta; segundo tesouro
place(sim, 10, 2)
sim.press("I", 1.0); sim.run(0.9)
check("alavanca puxada", sim.var("_lever_pulled") == 1)
for _ in range(4):
    sim.press("P", 1.0); sim.run(0.9)
check("passagem secreta e segundo tesouro",
      sim.var("_pos_x") == 14 and sim.var("_treasures_carried") == 2)
place(sim, 11, 3)
sim.press("I", 1.0); sim.run(0.9)
check("limite de 2 tesouros por viagem",
      sim.var("_treasures_carried") == 2)
# volta andando e deposita no oasis
sim.press("Q", 1.0); sim.run(0.9)
for _ in range(3):
    sim.press("O", 1.0); sim.run(0.9)
for _ in range(2):
    sim.press("Q", 1.0); sim.run(0.9)
for _ in range(7):
    sim.press("O", 1.0); sim.run(0.9)
check("deposita 2 tesouros no oasis",
      sim.var("_pos_x") == 1 and sim.var("_treasures_deposited") == 2
      and sim.var("_treasures_carried") == 0
      and sim.var("_score") == 75, "pts=%d" % sim.var("_score"))
# poco com escada ate o ventilador
place(sim, 7, 6)
sim.press("Q", 1.0); sim.run(0.9)
sim.press("Q", 1.0); sim.run(0.9)
sim.press("O", 1.0); sim.run(0.9)
sim.press("O", 1.0); sim.run(0.9)
sim.press("Q", 1.0); sim.run(0.9)
check("poco com escada e ventilador",
      sim.var("_has_fan") == 1 and sim.var("_items_found") == 8
      and sim.var("_score") == 80)
# tunel com ventilador, chave abre a camara mortuaria
place(sim, 10, 5)
sim.press("Q", 1.0); sim.run(0.9)
sim.press("Q", 1.0); sim.run(0.9)
sim.press("P", 1.0); sim.run(0.9)
sim.press("P", 1.0); sim.run(0.9)
check("tunel com ventilador e porta aberta com chave",
      sim.var("_pos_x") == 12 and sim.var("_pos_y") == 7)
sim.poke("_candle_lit", 0)
sim.press("P", 1.0); sim.run(0.9)
check("camara escura sem vela bloqueia", sim.var("_pos_x") == 12)
sim.poke("_candle_lit", 1)
sim.poke("_has_ring", 0)
sim.press("P", 1.0); sim.run(0.9)
check("maldicao sem anel bloqueia", sim.var("_pos_x") == 12)
sim.poke("_has_ring", 1)
sim.press("P", 1.0); sim.run(0.9)
sim.press("I", 1.0); sim.run(0.9)
sim.press("I", 1.0); sim.run(0.9)
sim.press("P", 1.0); sim.run(0.9)
check("tesouro da camara mortuaria",
      sim.var("_treasures_carried") == 1)
for _ in range(4):
    sim.press("Q", 1.0); sim.run(0.9)
sim.press("O", 1.0); sim.run(0.9)
check("segundo tesouro da camara",
      sim.var("_treasures_carried") == 2)
place(sim, 2, 5)
sim.press("O", 1.0); sim.run(0.9)
check("deposita os da camara",
      sim.var("_treasures_deposited") == 4
      and sim.var("_score") == 120, "pts=%d" % sim.var("_score"))
# ultimos dois tesouros e vitoria
place(sim, 11, 3)
sim.press("I", 1.0); sim.run(0.9)
place(sim, 11, 8)
sim.press("Q", 1.0); sim.run(0.9)
check("ultimos tesouros carregados",
      sim.var("_treasures_carried") == 2)
comp0 = sim.var("_completed")
place(sim, 2, 5)
sim.press("O", 1.0); sim.run(1.2)
check("seis tesouros no oasis vencem com 200",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_score") == 200
      and sim.var("_completed") == comp0 + 1,
      "pts=%d" % sim.var("_score"))
sim.press("M"); sim.run(0.9)
check("volta ao titulo", sim.var("_game_state") == 0)
# morte pelo guarda sem manto
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.poke("_hp", 20)
place(sim, 8, 3)
deaths0 = sim.var("_deaths")
sim.press("P", 1.0); sim.run(1.2)
check("guarda mata sem manto", sim.var("_game_state") == 3
      and sim.var("_won") == 0
      and sim.var("_deaths") == deaths0 + 1)
sim.press("M"); sim.run(0.9)
# pausa e abandono
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(0.9)
check("abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e empurra
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_pos_x") == 1)
sim2.press("1", 0.5); sim2.run(1.0)
check("joystick direita pega fosforos", sim2.var("_pos_x") == 2
      and sim2.var("_has_matches") == 1)
sim2.press("Y", 0.5); sim2.run(1.0)
check("joystick esquerda", sim2.var("_pos_x") == 1)
sim2.press("I", 0.5); sim2.run(1.0)
check("joystick norte", sim2.var("_pos_y") == 4)
sim2.press("Q", 0.5); sim2.run(1.0)
check("joystick sul", sim2.var("_pos_y") == 5)
place(sim2, 3, 5)
sim2.press("9", 0.5); sim2.run(1.0)
check("fogo do joystick empurra a pedra",
      sim2.var("_rock_pushed") == 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
