#!/usr/bin/env python3
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "ludo"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/ludo-sg6-screen.ppm" if SG6 else
    "/tmp/ludo-mono-screen.ppm" if MONO else
    "/tmp/ludo-screen.ppm")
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
for name in ("_game_state", "_player_pos", "_cpu_pos",
             "_dice", "_cursor", "_turn_no", "_rolls",
             "_cpu_rolls", "_captures", "_cpu_captures",
             "_illegal", "_passes", "_cpu_passes",
             "_player_home", "_cpu_home", "_wins", "_losses",
             "_games", "_dice_script", "_dice_spos",
             "_dice_slen", "_control_joystick_mode",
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

    def press(self, ch, sec=0.60):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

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


SAFE = {0, 8, 13, 21, 26, 34, 39, 47}

# Roteiro de dados da partida completa (busca com a IA da CPU
# e a escolha do jogador abaixo): jogador traz os 4 peoes,
# capturas 2 x 2, CPU termina com peoes em 0/34/0/base.
DICE_SCRIPT = [3, 6, 1, 6, 6, 5, 2, 6, 5, 1, 6, 4, 1, 6, 5, 2,
               6, 2, 1, 6, 6, 5, 3, 6, 6, 5, 1, 6, 4, 6, 6, 1,
               6, 5, 6, 2, 6, 6, 6, 5, 1, 6, 5, 1, 6, 4, 2, 6,
               5, 1, 6, 6, 6, 5, 3, 6, 5, 1, 6, 4, 2, 6, 1, 6,
               1, 5, 2, 6, 6, 6, 5, 1, 6, 5, 1, 6, 4, 2, 6, 1,
               1, 5, 3, 6, 6, 6, 5, 1, 6, 5, 2, 6, 4, 6, 1, 6,
               1]


def set_script(sim, script):
    for i, d in enumerate(script):
        addr = symbols["_dice_script"] + i * 2
        sim.m.memory[addr] = d & 0xFF
        sim.m.memory[addr + 1] = 0
    sim.poke("_dice_spos", 0)
    sim.poke("_dice_slen", len(script))


def positions(sim, name):
    return [sim.var_idx(name, i) for i in range(4)]


def legal_dest(pos, d):
    if pos == -1:
        return 0 if d == 6 else -2
    return pos + d if pos + d <= 56 else -2


def capture_count(ppos, cpos, idx, d):
    dest = legal_dest(ppos[idx], d)
    if dest < 0 or dest > 50 or dest in SAFE:
        return 0
    return sum(1 for p in cpos
               if 0 <= p <= 50 and (p + 26) % 52 == dest)


def choose_player(sim):
    ppos = positions(sim, "_player_pos")
    cpos = positions(sim, "_cpu_pos")
    d = sim.var("_dice")
    best, best_score = -1, -1
    for i in range(4):
        dest = legal_dest(ppos[i], d)
        if dest == -2:
            continue
        s = dest
        if dest == 56:
            s = 100
        elif capture_count(ppos, cpos, i, d):
            s = 80
        elif ppos[i] == -1:
            s = 70
        elif dest >= 51:
            s = 60 + dest
        if s > best_score:
            best, best_score = i, s
    return best


def tap(sim, ch):
    sim.press(ch, sec=0.60)
    sim.run(1.60)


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
tap(sim, "H"); sim.run(0.7)
check("ajuda abre", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(0.7)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M"); sim.run(0.7)
check("inicio por teclado: todos na base",
      sim.var("_game_state") == 2
      and positions(sim, "_player_pos") == [-1] * 4
      and positions(sim, "_cpu_pos") == [-1] * 4
      and sim.var("_control_joystick_mode") == 0)
set_script(sim, DICE_SCRIPT)
tap(sim, "\n")
check("dado 3 sem 6: sem jogada",
      sim.var("_game_state") == 3 and sim.var("_dice") == 3)
tap(sim, "1")
check("sair da base sem 6 recusado",
      sim.var("_illegal") == 1
      and positions(sim, "_player_pos") == [-1] * 4)
tap(sim, "\n")
check("passagem e CPU sai da base com 6 e anda 1",
      sim.var("_passes") == 1
      and positions(sim, "_cpu_pos") == [1, -1, -1, -1]
      and sim.var("_game_state") == 2)

saved = False
for _ in range(90):
    if sim.var("_game_state") == 4:
        break
    if not saved and sim.var("_rolls") >= 24:
        sim.run(3.0)
        save_images(sim, PPM, PREVIEW)
        saved = True
    tap(sim, "\n")                    # rola
    if sim.var("_game_state") != 3:
        break
    idx = choose_player(sim)
    if idx < 0:
        tap(sim, "\n")                # passa
    else:
        tap(sim, str(idx + 1))        # move o peao
check("preview de jogo gerado", saved)
check("partida completa: 4 peoes em casa",
      sim.var("_game_state") == 4
      and sim.var("_player_home") == 4
      and positions(sim, "_player_pos") == [56] * 4
      and sim.var("_wins") == 1 and sim.var("_losses") == 0,
      "casa=%d cpu=%s" % (sim.var("_player_home"),
                          positions(sim, "_cpu_pos")))
check("capturas dos dois lados e CPU avancou",
      sim.var("_captures") == 2
      and sim.var("_cpu_captures") == 2
      and positions(sim, "_cpu_pos") == [0, 34, 0, -1]
      and sim.var("_cpu_home") == 0,
      "cap=%d x %d" % (sim.var("_captures"),
                       sim.var("_cpu_captures")))
check("roteiro de dados consumido inteiro",
      sim.var("_rolls") == 64 and sim.var("_cpu_rolls") == 33
      and sim.var("_dice_spos") == len(DICE_SCRIPT),
      "rolagens=%d+%d" % (sim.var("_rolls"),
                          sim.var("_cpu_rolls")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == 4 and sim.m.memory[0x0124] == 0)
tap(sim, "M"); sim.run(0.7)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# segunda partida encerrada com Q
tap(sim, "M"); sim.run(0.7)
check("segunda partida comeca",
      sim.var("_game_state") == 2 and sim.var("_games") == 1)
tap(sim, "Q"); sim.run(0.7)
check("Q encerra a partida", sim.var("_game_state") == 4)
tap(sim, "M"); sim.run(0.7)
check("volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca, rola, passa, cursor e move
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.60)
check("inicio por fogo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
set_script(sim, [3, 6, 1, 6, 2, 4])
sim.press("9", sec=0.60); sim.run(1.60)
check("fogo rola dado 3 sem jogada",
      sim.var("_game_state") == 3 and sim.var("_dice") == 3)
sim.press("9", sec=0.60); sim.run(1.60)
check("fogo passa e CPU sai da base com 6 e anda 1",
      sim.var("_passes") == 1
      and positions(sim, "_cpu_pos") == [1, -1, -1, -1]
      and sim.var("_game_state") == 2)
sim.press("9", sec=0.60); sim.run(1.60)
check("fogo rola 6", sim.var("_dice") == 6
      and sim.var("_game_state") == 3)
sim.press("1", sec=0.60); sim.run(1.60)     # cursor direita
check("cursor vai p/ segundo peao", sim.var("_cursor") == 1)
sim.press("9", sec=0.60); sim.run(1.60)
check("fogo tira o peao 2 e 6 joga de novo",
      positions(sim, "_player_pos") == [-1, 0, -1, -1]
      and sim.var("_game_state") == 2)
sim.press("9", sec=0.60); sim.run(1.60)
check("fogo rola 2", sim.var("_dice") == 2
      and sim.var("_game_state") == 3)
sim.press("Y", sec=0.60); sim.run(1.60)     # cursor esquerda
sim.press("9", sec=0.60); sim.run(1.60)
check("peao na base sem 6 recusado no joystick",
      sim.var("_illegal") == 1 and sim.var("_cursor") == 0)
sim.press("1", sec=0.60); sim.run(1.60)
sim.press("9", sec=0.60); sim.run(1.60)
check("fogo anda o peao 2 e CPU responde",
      positions(sim, "_player_pos") == [-1, 2, -1, -1]
      and positions(sim, "_cpu_pos") == [5, -1, -1, -1]
      and sim.var("_game_state") == 2)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
