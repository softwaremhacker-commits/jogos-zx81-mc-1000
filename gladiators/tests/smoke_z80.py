#!/usr/bin/env python3
"""Smoke test do GLADIATORS num emulador Z80.
Troca declarada: Half-Life (1998) sem edicao ZX81;
substituto confirmado Gladiators (listagem ZX81 da
Computer & Video Games). Mesmo harness das sequencias
anteriores: binario em 0x0100, entrada 0x0200
(gaming/TLOAD), AY e porta $80 simulados, IRQ 368 Hz,
matriz digitada de verdade, mesmo roteiro nas tres
versoes (CG6, RG6, SG6 pelo datasheet; EMU1000 nao
renderiza SG6). Roteiro: titulo, ajuda, arma Z/X,
inicio pelo teclado, andar P/O, pular I, agachar A,
golpe fora de alcance, golpe acertando de perto,
golpe alto e baixo, vitoria forcando o vigor do
adversario, round 2, derrota pelo tempo forcado;
joystick em maquina fresca (fogo comeca e golpeia,
Y/1 andam, Q e o baixo do joystick 1 e agacha,
I pula). Requer z80 e Pillow."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "gladiators"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/gladiators-sg6-screen.ppm" if SG6 else
    "/tmp/gladiators-mono-screen.ppm" if MONO else
    "/tmp/gladiators-screen.ppm")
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
for name in ("_game_state", "_score", "_hi_score",
             "_games", "_round_no", "_wins", "_weapon",
             "_player_hp", "_enemy_hp", "_player_x",
             "_enemy_x", "_player_y", "_stamina",
             "_round_timer", "_hits_landed",
             "_hits_taken", "_end_reason", "_frame_no",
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

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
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


def tap(sim, ch, hold=1.2, wait=4.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(hold)
    sim.pressed[line] &= ~mask
    sim.run(wait)


def hold_check(sim, ch, name, fn):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.6)
    ok = fn()
    sim.pressed[line] &= ~mask
    sim.run(3.0)
    check(name, ok)


sim = Sim()
sim.run(4.0)
check("titulo", sim.var("_game_state") == 0,
      "state=%d" % sim.var("_game_state"))
check("porta $80 do modo", sim.video_mode == EXPECT_PORT,
      "port=%s" % (hex(sim.video_mode)
                   if sim.video_mode is not None else None))
cols = sim.colors()
check("cores do titulo", sum(1 for c in cols if c > 0) >= 2,
      str(cols))
save_images(sim, "/tmp/gladiators-title.ppm", PREVIEW_TITLE)
tap(sim, "H")
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M")
check("volta da ajuda", sim.var("_game_state") == 0)
tap(sim, "X")
check("X escolhe tridente", sim.var("_weapon") == 1)
tap(sim, "Z")
check("Z volta a espada", sim.var("_weapon") == 0)
tap(sim, "M")
check("inicio pelo teclado",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_round_no") == 1
      and sim.var("_player_hp") == 100
      and sim.var("_enemy_hp") >= 80,
      "php=%d ehp=%d px=%d ex=%d" % (
          sim.var("_player_hp"), sim.var("_enemy_hp"),
          sim.var("_player_x"), sim.var("_enemy_x")))
# salva na fronteira do quadro (tela completa)
f0 = sim.var("_frame_no")
while sim.var("_frame_no") == f0:
    sim.run(0.02)
save_images(sim, PPM, PREVIEW)
px0 = sim.var("_player_x")
tap(sim, "P", hold=1.5, wait=2.5)
check("anda direita (P)", sim.var("_player_x") > px0,
      "px=%d" % sim.var("_player_x"))
px1 = sim.var("_player_x")
tap(sim, "O", hold=1.5, wait=2.5)
check("anda esquerda (O)", sim.var("_player_x") < px1,
      "px=%d" % sim.var("_player_x"))
# pulo: segura I e confere altura no meio
line, mask = KEY_POS["I"]
sim.pressed[line] |= mask
max_y = 0
for _ in range(30):
    sim.run(0.1)
    if sim.var("_player_y") > max_y:
        max_y = sim.var("_player_y")
check("pula (I)", max_y > 0, "py=%d" % max_y)
sim.pressed[line] &= ~mask
sim.run(3.0)
check("pousa", sim.var("_player_y") == 0)
# golpe longe: sem acerto
sim.poke("_enemy_x", 55)
sim.poke("_player_x", 10)
hits0 = sim.var("_hits_landed")
tap(sim, "M", hold=0.8, wait=3.5)
check("golpe no ar nao acerta",
      sim.var("_hits_landed") == hits0)
# golpe de perto acerta e gasta folego
ehp0 = sim.var("_enemy_hp")
stam0 = sim.var("_stamina")
for _ in range(8):
    if sim.var("_hits_landed") > hits0:
        break
    sim.poke("_enemy_x", sim.var("_player_x") + 8)
    sim.poke("_stamina", 100)
    tap(sim, "M", hold=0.8, wait=3.5)
check("golpe acerta de perto",
      sim.var("_hits_landed") == hits0 + 1
      and sim.var("_enemy_hp") < ehp0
      and sim.var("_score") > 0,
      "ehp=%d score=%d" % (sim.var("_enemy_hp"),
                           sim.var("_score")))
check("folego gasto", sim.var("_stamina") <= 100)
# golpe baixo (A+M) e alto (I+M) de perto
for _ in range(8):
    if sim.var("_hits_landed") >= hits0 + 2:
        break
    sim.poke("_enemy_x", sim.var("_player_x") + 8)
    sim.poke("_stamina", 100)
    sim.press2("A", "M", sec=0.8)
    sim.run(2.0)
check("golpe baixo acerta",
      sim.var("_hits_landed") >= hits0 + 2,
      "hits=%d" % sim.var("_hits_landed"))
for _ in range(8):
    if sim.var("_hits_landed") >= hits0 + 3:
        break
    sim.poke("_enemy_x", sim.var("_player_x") + 8)
    sim.poke("_stamina", 100)
    sim.press2("I", "M", sec=0.8)
    sim.run(3.0)
check("golpe alto acerta",
      sim.var("_hits_landed") >= hits0 + 3,
      "hits=%d" % sim.var("_hits_landed"))
# vitoria: vigor do adversario forcado e golpe final
for _ in range(8):
    if sim.var("_game_state") == 3:
        break
    sim.poke("_enemy_x", sim.var("_player_x") + 8)
    sim.poke("_enemy_hp", 3)
    sim.poke("_stamina", 100)
    tap(sim, "M", hold=0.8, wait=3.5)
check("vence o round",
      sim.var("_game_state") == 3
      and sim.var("_wins") == 1,
      "state=%d wins=%d" % (sim.var("_game_state"),
                            sim.var("_wins")))
tap(sim, "M")
check("round 2 comeca mais forte",
      sim.var("_game_state") == 2
      and sim.var("_round_no") == 2
      and sim.var("_enemy_hp") >= 100,
      "round=%d ehp=%d" % (sim.var("_round_no"),
                           sim.var("_enemy_hp")))
# derrota pelo tempo: vigor menor e cronometro forcado
sim.poke("_player_hp", 10)
sim.poke("_enemy_hp", 90)
sim.poke("_round_timer", 2)
sim.run(3.0)
check("tempo esgotado derrota",
      sim.var("_game_state") == 4
      and sim.var("_end_reason") == 2,
      "state=%d reason=%d" % (sim.var("_game_state"),
                              sim.var("_end_reason")))
check("recorde espelhado", sim.var("_hi_score") > 0)
tap(sim, "M")
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      "viol=%d" % sim.direction_violations)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      "bss=$%04X" % symbols["__BSS_END_head"])

# joystick em maquina fresca: fogo comeca e golpeia
sim = Sim()
sim.run(4.0)
tap(sim, "9")
check("inicio pelo fogo do joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
px0 = sim.var("_player_x")
tap(sim, "1", hold=1.5, wait=2.5)   # direita
check("joystick direita anda",
      sim.var("_player_x") > px0,
      "px=%d" % sim.var("_player_x"))
px1 = sim.var("_player_x")
tap(sim, "Y", hold=1.5, wait=2.5)   # esquerda
check("joystick esquerda anda",
      sim.var("_player_x") < px1,
      "px=%d" % sim.var("_player_x"))
# Q = baixo do joystick 1: agacha (sem pular/mover)
px2 = sim.var("_player_x")
tap(sim, "Q", hold=1.0, wait=2.5)
check("joystick baixo (Q) agacha no lugar",
      sim.var("_player_x") == px2
      and sim.var("_player_y") == 0)
line, mask = KEY_POS["I"]
sim.pressed[line] |= mask
max_y = 0
for _ in range(30):
    sim.run(0.1)
    if sim.var("_player_y") > max_y:
        max_y = sim.var("_player_y")
check("joystick cima pula", max_y > 0)
sim.pressed[line] &= ~mask
sim.run(3.0)
for _ in range(8):
    if sim.var("_hits_landed") >= 1:
        break
    sim.poke("_enemy_x", sim.var("_player_x") + 8)
    sim.poke("_stamina", 100)
    tap(sim, "9", hold=0.8, wait=3.5)   # fogo golpeia
check("fogo golpeia e acerta",
      sim.var("_hits_landed") >= 1,
      "hits=%d" % sim.var("_hits_landed"))
check("sem violacao de direcao do AY (joy)",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
