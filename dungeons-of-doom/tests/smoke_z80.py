#!/usr/bin/env python3
"""Smoke test do binario do DUNGEONS OF DOOM num emulador Z80.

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
versoes: titulo, jogadores, modo fuga/descer, ajuda, inicio
pelo teclado com 2 jogadores e passagem de turno, parede,
status sem gastar turno, tesouro, combate C, magia S, recuo
R, ataque por hesitacao, escada com porta que bate, saida
para o solo, fuga completa, morte pela tecla E, pausa,
abandono e, em maquina fresca, inicio, movimento, combate
e escada pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "dungeons-of-doom"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/dungeons-of-doom-sg6-screen.ppm" if SG6 else
    "/tmp/dungeons-of-doom-mono-screen.ppm" if MONO else
    "/tmp/dungeons-of-doom-screen.ppm")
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
for name in ("_game_state", "_mode_escape", "_n_players",
             "_cur_player", "_score", "_hi_score", "_hp",
             "_spells", "_level_no", "_pos_x", "_pos_y",
             "_in_combat", "_mon_kind", "_turns", "_kills",
             "_treasures", "_deaths", "_completed", "_won",
             "_paused", "_frame_no", "_status_show", "_winner",
             "_pl_x", "_pl_y", "_pl_z", "_pl_hp", "_pl_spells",
             "_pl_alive", "_pl_done", "_pl_score", "_cell_data",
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


def idx(x, y, z):
    return z * 100 + y * 10 + x


def content(sim, x, y, z):
    return (sim.var_idx("_cell_data", idx(x, y, z)) >> 6) & 3


def set_content(sim, x, y, z, v):
    i = idx(x, y, z)
    b = sim.var_idx("_cell_data", i)
    sim.poke_idx("_cell_data", i, (b & 63) | (v << 6))


def exits(sim, x, y, z):
    return sim.var_idx("_cell_data", idx(x, y, z)) & 63


def place(sim, x, y, z, player=0):
    sim.poke_idx("_pl_x", player, x)
    sim.poke_idx("_pl_y", player, y)
    sim.poke_idx("_pl_z", player, z)
    sim.poke("_pos_x", x)
    sim.poke("_pos_y", y)
    sim.poke("_level_no", z + 1)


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
sim.press("2"); sim.run(0.9)
check("tecla 2 escolhe 2 jogadores", sim.var("_n_players") == 2)
sim.press("P"); sim.run(0.9)
check("P gira jogadores", sim.var("_n_players") == 3)
sim.press("O"); sim.run(0.9)
check("O volta jogadores", sim.var("_n_players") == 2)
sim.press("G"); sim.run(0.9)
check("G modo fuga", sim.var("_mode_escape") == 1)
sim.press("G"); sim.run(0.9)
check("G volta a descer", sim.var("_mode_escape") == 0)
sim.press("H"); sim.run(0.9)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(0.9)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado 2 jogadores",
      sim.var("_game_state") == 2 and sim.var("_cur_player") == 0
      and sim.var("_hp") == 100 and sim.var("_spells") == 10
      and sim.var("_level_no") == 1 and sim.var("_pos_x") == 0
      and sim.var("_control_joystick_mode") == 0)
sim.run(0.9)
save_images(sim, PPM, PREVIEW)
sim.press("P", 1.0); sim.run(0.9)
check("P move e passa o turno",
      sim.var_idx("_pl_x", 0) == 1 and sim.var("_cur_player") == 1,
      "cur=%d" % sim.var("_cur_player"))
sim.press("P", 1.0); sim.run(0.9)
check("jogador 2 move e devolve o turno",
      sim.var_idx("_pl_x", 1) == 2 and sim.var("_cur_player") == 0)
sim.press("T"); sim.run(0.9)
check("T abandona para o titulo", sim.var("_game_state") == 0)
sim.press("1"); sim.run(0.9)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio 1 jogador", sim.var("_game_state") == 2
      and sim.var("_n_players") == 1 and sim.var("_hp") == 100)
sim.press("O", 1.0); sim.run(0.9)
check("parede/limite bloqueia", sim.var("_pos_x") == 0)
turns0 = sim.var("_turns")
sim.press("S", 1.0); sim.run(0.9)
check("S mostra status sem gastar turno",
      sim.var("_status_show") == 1
      and sim.var("_turns") == turns0)
sim.press("M", 1.0); sim.run(0.9)
check("status volta ao jogo", sim.var("_status_show") == 0)
# tesouro recolhido ao entrar, sala fica vazia
set_content(sim, 1, 0, 0, 1)
sim.press("P", 1.0); sim.run(0.9)
check("tesouro recolhido",
      sim.var("_pos_x") == 1 and sim.var("_score") > 0
      and sim.var("_treasures") == 1
      and content(sim, 1, 0, 0) == 0,
      "pts=%d" % sim.var("_score"))
sim.run(1.2)
# combate C
set_content(sim, 2, 0, 0, 2)
sim.press("P", 1.0); sim.run(0.9)
check("monstro exige reacao", sim.var("_in_combat") == 1)
kills0 = sim.var("_kills")
for _ in range(10):
    if not sim.var("_in_combat"):
        break
    sim.poke_idx("_pl_hp", 0, 100)
    sim.press("C", 0.9); sim.run(0.9)
check("combate C mata e pontua",
      sim.var("_in_combat") == 0 and sim.var("_kills") > kills0
      and content(sim, 2, 0, 0) == 0)
# magia S
place(sim, 1, 0, 0)
set_content(sim, 2, 0, 0, 2)
sim.poke_idx("_pl_hp", 0, 100)
sim.poke_idx("_pl_spells", 0, 10)
sim.press("P", 1.0); sim.run(0.9)
check("segundo monstro", sim.var("_in_combat") == 1)
sim.press("S", 0.9); sim.run(0.9)
check("magia S consome uma", sim.var_idx("_pl_spells", 0) == 9,
      "mag=%d" % sim.var_idx("_pl_spells", 0))
for _ in range(10):
    if not sim.var("_in_combat"):
        break
    sim.poke_idx("_pl_hp", 0, 100)
    sim.poke_idx("_pl_spells", 0, 10)
    sim.press("S", 0.9); sim.run(0.9)
check("magia mata o monstro", sim.var("_in_combat") == 0
      and content(sim, 2, 0, 0) == 0)
# recuo R volta ao local anterior
place(sim, 1, 0, 0)
set_content(sim, 2, 0, 0, 2)
sim.poke_idx("_pl_hp", 0, 100)
sim.press("P", 1.0); sim.run(0.9)
sim.press("R", 0.9); sim.run(0.9)
check("recuo R volta atras",
      sim.var("_in_combat") == 0 and sim.var("_pos_x") == 1
      and content(sim, 2, 0, 0) == 2)
# hesitar: o monstro ataca
sim.poke_idx("_pl_hp", 0, 100)
sim.press("P", 1.0); sim.run(0.9)
check("terceiro monstro", sim.var("_in_combat") == 1)
sim.run(9.0)
check("hesitar e ser atacado",
      sim.var_idx("_pl_hp", 0) < 100,
      "vida=%d" % sim.var_idx("_pl_hp", 0))
sim.poke_idx("_pl_hp", 0, 100)
sim.press("R", 0.9); sim.run(0.9)
check("recua depois do ataque", sim.var("_in_combat") == 0)
# escada desce e a porta secreta bate atras
place(sim, 0, 0, 0)
sim.press("D", 1.0); sim.run(0.9)
check("D desce ao nivel 2", sim.var("_level_no") == 2,
      "niv=%d" % sim.var("_level_no"))
check("porta bateu: sem volta pela escada",
      (exits(sim, 0, 0, 1) & 16) == 0)
sim.press("U", 1.0); sim.run(0.9)
check("U sem escada nao sobe", sim.var("_level_no") == 2)
# subir do nivel 1 chega ao solo e encerra a expedicao
place(sim, 0, 0, 0)
sim.press("U", 1.0); sim.run(1.0)
check("solo encerra a expedicao",
      sim.var("_game_state") == 3 and sim.var("_won") == 0
      and sim.var_idx("_pl_done", 0) == 1)
sim.press("M"); sim.run(0.9)
# modo fuga: comeca no nivel 10, sair pelo solo vence
sim.press("G"); sim.run(0.9)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("fuga comeca no nivel 10",
      sim.var("_game_state") == 2 and sim.var("_level_no") == 10)
comp0 = sim.var("_completed")
place(sim, 0, 0, 0)
sim.press("U", 1.0); sim.run(1.0)
check("fuga completa vence",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_completed") == comp0 + 1)
sim.press("M"); sim.run(0.9)
sim.press("G"); sim.run(0.9)
# tecla E mata o jogador
sim.press("M"); sim.run(2.0); wait_game(sim)
deaths0 = sim.var("_deaths")
sim.press("E", 1.0); sim.run(2.5)
check("E mata o jogador",
      sim.var("_game_state") == 3
      and sim.var("_deaths") == deaths0 + 1
      and sim.var_idx("_pl_alive", 0) == 0)
sim.press("M"); sim.run(0.9)
# pausa e abandono
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n", 0.9); sim.run(0.9)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(0.9)
check("abandona de novo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move, luta, desce
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0); wait_game(sim2)
set_content(sim2, 1, 0, 0, 0)
set_content(sim2, 0, 1, 0, 0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_level_no") == 1)
sim2.press("1", 0.9); sim2.run(1.0)
check("joystick direita", sim2.var("_pos_x") == 1,
      "x=%d" % sim2.var("_pos_x"))
sim2.press("Y", 0.9); sim2.run(1.0)
check("joystick esquerda", sim2.var("_pos_x") == 0)
sim2.press("I", 0.9); sim2.run(1.0)
check("joystick frente", sim2.var("_pos_y") == 1,
      "y=%d" % sim2.var("_pos_y"))
sim2.press("Q", 0.9); sim2.run(1.0)
check("joystick tras", sim2.var("_pos_y") == 0)
set_content(sim2, 1, 0, 0, 2)
sim2.press("1", 0.9); sim2.run(1.0)
check("monstro no joystick", sim2.var("_in_combat") == 1)
for _ in range(10):
    if not sim2.var("_in_combat"):
        break
    sim2.poke_idx("_pl_hp", 0, 100)
    sim2.press("9", 0.9); sim2.run(0.6)
check("fogo combate", sim2.var("_in_combat") == 0
      and content(sim2, 1, 0, 0) == 0)
place(sim2, 0, 0, 0)
sim2.run(1.0)
sim2.press2("Q", "9", 0.9); sim2.run(1.0)
check("baixo+fogo desce a escada", sim2.var("_level_no") == 2,
      "niv=%d" % sim2.var("_level_no"))
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
