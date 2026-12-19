#!/usr/bin/env python3
"""Smoke test do BLACK CRYSTAL num emulador Z80 generico.

Carrega o binario em 0x0100, entra em 0x0200 (gaming/TLOAD),
simula AY-3-8910 (reg7 comeca errado de proposito) e a porta
0x80, dispara o interrupt de 368 Hz e confere a VRAM. Roda nas
duas variantes: CG6 (black-crystal, 0x98) e mono RG6
(black-crystal-mono, 0x9E). Roteiro: titulo; inicio teclado;
mapa cap.1 e movimento nas 4 direcoes (fugindo de encontros
aleatorios se surgirem); parede bloqueia; inventario; tesouro;
vila (comprar pocao e sair); guardiao da caverna e fragmento;
portoes ate o cap.4; torre e cristal (vitoria); recomeco e
morte para o guardiao; recomeco pelo fogo do joystick.
Matriz: Y1 A=01 Q=04 fogo=20; Y0 P=04; Y5 M=02; Y7 O=02.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "black-crystal"
MONO = "mono" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/black-crystal-mono-screen.ppm" if MONO
    else "/tmp/black-crystal-screen.ppm")
PREVIEW = "preview-mono.png" if MONO else "preview.png"
PREVIEW_TITLE = ("preview-title-mono.png" if MONO
                 else "preview-title.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_chapter", "_player_x", "_player_y", "_hp",
             "_max_hp", "_mp", "_gold", "_potions", "_level",
             "_xp", "_sword", "_armor", "_shards", "_treasures",
             "_slain", "_moves", "_score", "_hi_score",
             "_game_state", "_ending_code", "_has_crystal",
             "_enemy_hp", "_guardian_flag",
             "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)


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
        self.reg7_writes = 0
        self.latches_seen = set()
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
            if reg == 7:
                self.reg7_writes += 1
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
                    self.latches_seen.add(value)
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

    def press(self, line, mask, sec=0.35):
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(0.35)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def colors(self):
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

    def pixel(self, x, y):
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png):
    if MONO:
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
    img = img.resize((512, 384), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def key_m(sim):
    sim.press(5, 0x02)


def key_down(sim):
    sim.press(1, 0x01, 0.8)             # A


def key_up(sim):
    sim.press(1, 0x04, 0.8)             # Q (teclado)


def key_left(sim):
    sim.press(7, 0x02, 0.8)             # O


def key_right(sim):
    sim.press(0, 0x04, 0.8)             # P


def key_fire(sim):
    sim.press(1, 0x20)


def wait_state(sim, state, timeout=8.0):
    waited = 0.0
    while sim.var("_game_state") != state and waited < timeout:
        sim.run(0.2)
        waited += 0.2
    sim.run(3.5)
    return sim.var("_game_state") == state


def flee_if_combat(sim):
    """Encontro aleatorio no caminho: foge ate voltar ao mapa."""
    for _ in range(12):
        if sim.var("_game_state") != 2:
            return
        key_down(sim)
        key_down(sim)
        key_down(sim)                   # FUGIR
        key_m(sim)
        sim.run(3.0)


def attack_until_done(sim):
    for _ in range(40):
        if sim.var("_game_state") != 2:
            return
        key_m(sim)                      # ATACAR
        sim.run(1.2)


# ---------- titulo
sim = Sim()
sim.run(4.5)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("estado titulo", sim.var("_game_state") == 0,
      str(sim.var("_game_state")))
check("reg7 configurado (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))
check("linhas varridas Y0/Y1/Y4/Y5/Y7",
      {0xFE, 0xFD, 0xEF, 0xDF, 0x7F} <= sim.latches_seen,
      str(sorted(hex(x) for x in sim.latches_seen)))
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9)
cols = sim.colors()
if MONO:
    check("titulo mono com tinta branca", cols[1] > 500, str(cols))
else:
    check("titulo CG6 com as 4 cores",
          all(c > 100 for c in cols), str(cols))
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)

# ---------- inicio teclado, mapa cap.1
key_m(sim)
wait_state(sim, 4)
check("comecou pelo teclado, tela do capitulo 1",
      sim.var("_control_joystick_mode") == 0
      and sim.var("_game_state") == 4)
key_m(sim)
wait_state(sim, 1)
check("mapa do capitulo 1, heroi em (1,1)",
      sim.var("_game_state") == 1 and sim.var("_chapter") == 1
      and sim.var("_player_x") == 1 and sim.var("_player_y") == 1,
      "cap=%d pos=%d,%d" % (sim.var("_chapter"),
                            sim.var("_player_x"),
                            sim.var("_player_y")))
check("atributos iniciais HP30 MP10 ouro20 pocao2 nivel1",
      sim.var("_hp") == 30 and sim.var("_mp") == 10
      and sim.var("_gold") == 20 and sim.var("_potions") == 2
      and sim.var("_level") == 1)
save_images(sim, PPM, PREVIEW)

# ---------- movimento nas 4 direcoes + parede
key_right(sim)
sim.run(1.5)
flee_if_combat(sim)
check("moveu para a direita (P)", sim.var("_player_x") == 2,
      str(sim.var("_player_x")))
key_down(sim)
sim.run(1.5)
flee_if_combat(sim)
check("moveu para baixo (A)", sim.var("_player_y") == 2,
      str(sim.var("_player_y")))
key_left(sim)
sim.run(1.5)
flee_if_combat(sim)
check("moveu para a esquerda (O)", sim.var("_player_x") == 1,
      str(sim.var("_player_x")))
key_up(sim)
sim.run(1.5)
flee_if_combat(sim)
check("moveu para cima (Q)", sim.var("_player_y") == 1,
      str(sim.var("_player_y")))
key_up(sim)                             # parede em (1,0)
sim.run(1.5)
check("parede bloqueia o passo",
      sim.var("_player_x") == 1 and sim.var("_player_y") == 1
      and sim.var("_game_state") == 1)

# ---------- inventario
key_m(sim)
wait_state(sim, 6)
check("inventario abre pelo M no mapa",
      sim.var("_game_state") == 6)
key_m(sim)
wait_state(sim, 1)
check("inventario volta ao mapa", sim.var("_game_state") == 1)

# ---------- tesouro em (10,1)
gold_before = sim.var("_gold")
sim.poke("_player_x", 9)
sim.poke("_player_y", 1)
key_right(sim)
sim.run(1.5)
check("tesouro coletado (ouro sobe)",
      sim.var("_treasures") == 1
      and sim.var("_gold") > gold_before,
      "tes=%d ouro=%d" % (sim.var("_treasures"),
                          sim.var("_gold")))

# ---------- vila em (5,3): comprar pocao e sair
gold_before = sim.var("_gold")
pot_before = sim.var("_potions")
sim.poke("_player_x", 4)
sim.poke("_player_y", 3)
key_right(sim)
wait_state(sim, 3)
check("entrou na vila", sim.var("_game_state") == 3)
key_down(sim)                           # POCAO $8
key_m(sim)
sim.run(2.0)
check("comprou pocao por $8",
      sim.var("_potions") == pot_before + 1
      and sim.var("_gold") == gold_before - 8,
      "poc=%d ouro=%d" % (sim.var("_potions"), sim.var("_gold")))
for _ in range(4):
    key_down(sim)                       # SAIR DA VILA
key_m(sim)
wait_state(sim, 1)
check("saiu da vila para o mapa", sim.var("_game_state") == 1)

# ---------- guardiao da caverna (13,5) e fragmento
sim.poke("_hp", 90)
sim.poke("_level", 5)
sim.poke("_sword", 3)
sim.poke("_player_x", 12)
sim.poke("_player_y", 5)
key_right(sim)
wait_state(sim, 2)
check("combate com o guardiao da caverna",
      sim.var("_game_state") == 2
      and sim.var("_guardian_flag") == 1
      and sim.var("_enemy_hp") > 0,
      "guard=%d ehp=%d" % (sim.var("_guardian_flag"),
                           sim.var("_enemy_hp")))
attack_until_done(sim)
wait_state(sim, 4)
check("guardiao vencido, fragmento obtido",
      sim.var("_shards") == 1 and sim.var("_slain") >= 1
      and sim.var("_game_state") == 4,
      "frag=%d mortos=%d" % (sim.var("_shards"),
                             sim.var("_slain")))
key_m(sim)
wait_state(sim, 1)
check("volta ao mapa apos o fragmento",
      sim.var("_game_state") == 1)

# ---------- portoes ate o capitulo 4
sim.poke("_shards", 3)                  # fragmentos dos caps. 2-3
sim.poke("_player_x", 12)
sim.poke("_player_y", 8)
key_right(sim)                          # portao G (13,8)
wait_state(sim, 4)
check("portao leva ao capitulo 2",
      sim.var("_chapter") == 2 and sim.var("_game_state") == 4,
      str(sim.var("_chapter")))
key_m(sim)
wait_state(sim, 1)
sim.poke("_player_x", 12)
sim.poke("_player_y", 8)
key_right(sim)
wait_state(sim, 4)
check("portao leva ao capitulo 3", sim.var("_chapter") == 3,
      str(sim.var("_chapter")))
key_m(sim)
wait_state(sim, 1)
sim.poke("_player_x", 12)
sim.poke("_player_y", 8)
key_right(sim)
wait_state(sim, 4)
check("portao leva ao capitulo 4", sim.var("_chapter") == 4,
      str(sim.var("_chapter")))
key_m(sim)
wait_state(sim, 1)
check("mapa da Terra do Cristal", sim.var("_game_state") == 1)

# ---------- torre K (13,5): cristal e vitoria
sim.poke("_hp", 90)
sim.poke("_player_x", 12)
sim.poke("_player_y", 5)
key_right(sim)
wait_state(sim, 2)
check("combate final na torre",
      sim.var("_game_state") == 2
      and sim.var("_guardian_flag") == 2,
      str(sim.var("_guardian_flag")))
attack_until_done(sim)
wait_state(sim, 5)
check("cristal negro recuperado (vitoria)",
      sim.var("_game_state") == 5
      and sim.var("_ending_code") == 1
      and sim.var("_has_crystal") == 1,
      "fim=%d cristal=%d" % (sim.var("_ending_code"),
                             sim.var("_has_crystal")))
check("pontuacao com bonus do cristal e recorde",
      sim.var("_score") >= 1000
      and sim.var("_hi_score") == sim.var("_score"),
      str(sim.var("_score")))

# ---------- recomeco e morte para o guardiao
key_m(sim)
wait_state(sim, 0)
check("voltou ao titulo", sim.var("_game_state") == 0)
key_m(sim)
wait_state(sim, 4)
key_m(sim)
wait_state(sim, 1)
check("nova aventura no capitulo 1",
      sim.var("_chapter") == 1 and sim.var("_hp") == 30)
sim.poke("_hp", 1)
sim.poke("_player_x", 12)
sim.poke("_player_y", 5)
key_right(sim)
wait_state(sim, 2)
attack_until_done(sim)
wait_state(sim, 5)
check("heroi caiu para o guardiao (morte)",
      sim.var("_game_state") == 5
      and sim.var("_ending_code") == 2
      and sim.var("_hp") == 0,
      "fim=%d hp=%d" % (sim.var("_ending_code"), sim.var("_hp")))

# ---------- recomeco pelo fogo do joystick
key_m(sim)
wait_state(sim, 0)
key_fire(sim)
wait_state(sim, 4)
check("comecou pelo joystick",
      sim.var("_control_joystick_mode") == 1
      and sim.var("_game_state") == 4)
key_fire(sim)
wait_state(sim, 1)
check("mapa pelo joystick, capitulo 1",
      sim.var("_game_state") == 1 and sim.var("_chapter") == 1)

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "MONO RG6" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
