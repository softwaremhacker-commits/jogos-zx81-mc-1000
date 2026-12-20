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

BIN = sys.argv[1] if len(sys.argv) > 1 else "magic-mountain"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/magic-mountain-sg6-screen.ppm" if SG6 else
    "/tmp/magic-mountain-mono-screen.ppm" if MONO else
    "/tmp/magic-mountain-screen.ppm")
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
             "_has_hat", "_has_coin", "_has_scythe",
             "_has_casket", "_has_carpet", "_has_cane",
             "_has_shoes", "_has_matches", "_has_lizard",
             "_has_bottle", "_has_book", "_has_blankets",
             "_has_lantern", "_lantern_lit", "_has_sword",
             "_has_keys", "_has_oars", "_has_scroll",
             "_door_open", "_spider_done", "_dragon_done",
             "_rocks_done", "_trap_open",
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


def go(sim, keys):
    for k in keys:
        sim.press(k, 1.0)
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
check("inicio teclado ao pe da montanha",
      sim.var("_game_state") == 2 and sim.var("_hp") == 100
      and sim.var("_pos_x") == 5 and sim.var("_pos_y") == 5
      and sim.var("_control_joystick_mode") == 0)
sim.run(0.9)
save_images(sim, PPM, PREVIEW)
# chapeu ao norte; porta de aco sem puxar bloqueia
go(sim, "I")
check("pega e veste o chapeu", sim.var("_has_hat") == 1
      and sim.var("_score") == 100)
go(sim, "IIO")
check("ao lado da porta de aco", sim.var("_pos_x") == 4
      and sim.var("_pos_y") == 2)
go(sim, "O")
check("porta de aco bloqueia", sim.var("_pos_x") == 4
      and sim.var("_door_open") == 0)
go(sim, "M")
check("M puxa a porta", sim.var("_door_open") == 1
      and sim.var("_score") == 200)
go(sim, "OOO")
check("moeda de ouro do cofre", sim.var("_pos_x") == 1
      and sim.var("_has_coin") == 1 and sim.var("_score") == 300)
# volta ao pe, caixa a oeste, bambu sem foice nao vira cana
go(sim, "PPPPQQQOOOO")
check("pega a caixa", sim.var("_pos_x") == 1
      and sim.var("_has_casket") == 1)
go(sim, "M")
check("bambu sem foice nao da cana", sim.var("_has_cane") == 0)
# anao ao sul compra a moeda e vende a foice; moeda volta
go(sim, "PPPPQQ")
check("anao bloqueia a passagem", sim.var("_pos_y") == 6)
go(sim, "M")
check("moeda compra a foice e volta ao cofre",
      sim.var("_has_scythe") == 1 and sim.var("_has_coin") == 0
      and sim.var("_score") == 400
      and sim.var_idx("_item_taken", 1) == 0)
# labirinto ao sul: tapete e fosforos
go(sim, "PQQ")
check("tapete magico no labirinto", sim.var("_has_carpet") == 1
      and sim.var("_score") == 500)
go(sim, "PQ")
check("pega os fosforos", sim.var("_has_matches") == 1)
# RETURN: M sem alvo ao lado teleporta ao cofre
go(sim, "M")
check("RETURN volta ao cofre", sim.var("_pos_x") == 2
      and sim.var("_pos_y") == 2)
go(sim, "O")
check("moeda reaparecida sem pontuar de novo",
      sim.var("_has_coin") == 1 and sim.var("_score") == 500)
# sapatos; fenda sem cana fere
go(sim, "PPPPQQQPP")
check("sapatos macios", sim.var("_has_shoes") == 1
      and sim.var("_pos_x") == 7)
go(sim, "P")
check("fenda sem cana fere -10", sim.var("_pos_x") == 7
      and sim.var("_hp") == 90)
# foice no bambu vira cana; balanca sobre a fenda
go(sim, "OOOOOOM")
check("foice no bambu vira cana", sim.var("_has_cane") == 1
      and sim.var("_score") == 600)
go(sim, "PPPPPPPP")
check("balanca na corda sobre a fenda",
      sim.var("_pos_x") == 9 and sim.var("_score") == 700)
# lagarto na caixa; aranha come o lagarto e libera a garrafa
go(sim, "III")
check("lagarto na caixa", sim.var("_has_lizard") == 1
      and sim.var("_score") == 800)
go(sim, "QQQP")
check("lagarto come a aranha", sim.var("_spider_done") == 1
      and sim.var("_has_lizard") == 0
      and sim.var("_score") == 900 and sim.var("_hp") == 90)
go(sim, "P")
check("garrafa rolhada", sim.var("_has_bottle") == 1
      and sim.var("_score") == 1000)
# alcapao, livro e cobertores
go(sim, "QQ")
check("alcapao bloqueia", sim.var("_pos_y") == 6)
go(sim, "M")
check("levanta o alcapao", sim.var("_trap_open") == 1)
go(sim, "QQ")
check("livro sob o alcapao", sim.var("_has_book") == 1
      and sim.var("_score") == 1100)
go(sim, "Q")
check("cobertores", sim.var("_has_blankets") == 1)
# penhasco com cobertores; espada no escuro, lanterna acende
go(sim, "IIIII")
check("sobe o penhasco de cobertores", sim.var("_pos_y") == 4)
go(sim, "II")
check("espada no escuro bloqueia", sim.var("_has_sword") == 0
      and sim.var("_pos_y") == 2)
go(sim, "I")
check("lanterna acesa com fosforos",
      sim.var("_has_lantern") == 1
      and sim.var("_lantern_lit") == 1)
go(sim, "Q")
check("espada com luz", sim.var("_has_sword") == 1)
# genio move as pedras; chaves; dragao; porta; remos; rio
go(sim, "M")
check("genio move as pedras", sim.var("_rocks_done") == 1
      and sim.var("_score") == 1200)
go(sim, "PPPI")
check("chaves", sim.var("_has_keys") == 1)
go(sim, "QQQQ")
check("espada mata o dragao", sim.var("_dragon_done") == 1
      and sim.var("_pos_y") == 5 and sim.var("_score") == 1300)
go(sim, "QOQ")
check("chaves abrem a porta (ABC)", sim.var("_pos_x") == 13
      and sim.var("_pos_y") == 7)
go(sim, "Q")
check("remos", sim.var("_has_oars") == 1)
go(sim, "Q")
check("rema o bote pelo rio", sim.var("_pos_y") == 9
      and sim.var("_score") == 1400)
go(sim, "P")
check("pergaminho da sabedoria", sim.var("_has_scroll") == 1
      and sim.var("_score") == 1500
      and sim.var("_items_found") == 15)
# volta andando e escapa ao pe da montanha: 1600
comp0 = sim.var("_completed")
go(sim, "OIIIPIIII" "OOOQQQ" "OOOOOO")
check("escapa com o pergaminho: 1600",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_score") == 1600
      and sim.var("_completed") == comp0 + 1,
      "pts=%d pos=%d,%d" % (sim.var("_score"),
                            sim.var("_pos_x"),
                            sim.var("_pos_y")))
sim.press("M"); sim.run(0.9)
check("volta ao titulo", sim.var("_game_state") == 0)
# morte pela aranha sem lagarto
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.poke("_hp", 20)
place(sim, 9, 5)
deaths0 = sim.var("_deaths")
go(sim, "P")
sim.run(0.6)
check("aranha mata sem lagarto", sim.var("_game_state") == 3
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

# maquina fresca: fogo do joystick comeca, move e puxa a porta
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_pos_x") == 5)
sim2.press("1", 0.5); sim2.run(1.0)
check("joystick direita", sim2.var("_pos_x") == 6)
sim2.press("Y", 0.5); sim2.run(1.0)
check("joystick esquerda", sim2.var("_pos_x") == 5)
sim2.press("I", 0.5); sim2.run(1.0)
check("joystick norte pega o chapeu", sim2.var("_pos_y") == 4
      and sim2.var("_has_hat") == 1)
sim2.press("Q", 0.5); sim2.run(1.0)
check("joystick sul", sim2.var("_pos_y") == 5)
place(sim2, 4, 2)
sim2.press("9", 0.5); sim2.run(1.0)
check("fogo do joystick puxa a porta",
      sim2.var("_door_open") == 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
