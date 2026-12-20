#!/usr/bin/env python3
"""Smoke test do binario do SNAKES AND LADDERS num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(snakes-and-ladders, porta 0x98), fiel monocromatica RG6/HGR
256x192 (snakes-and-ladders-mono, porta 0x9E) e blocos SG6
64x48 elementos (snakes-and-ladders-sg6, porta 0x60; detectadas
pelo nome). O SG6 e renderizado aqui pelo datasheet do MC6847,
pois o EMU1000 nao renderiza SG6. Variaveis lidas pelos
enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito): sem reescrever o
reg7 a cada varredura, nenhuma tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado e partida completa
ate alguem pousar no 100 (so ENTER na matriz, CPU automatica);
depois cenarios arranjados pelo harness (posicoes e semente do
dado escritas na memoria, jogadas pela matriz): escada 4->14,
cobra 16->6, 6 joga de novo sem a CPU rolar, passar de 100 fica
onde esta, 100 exato vence; Q encerra; volta ao titulo e, em
maquina fresca, inicio e rolagem pelo fogo (joystick). Precisa
do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "snakes-and-ladders"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/snakes-and-ladders-sg6-screen.ppm" if SG6 else
    "/tmp/snakes-and-ladders-mono-screen.ppm" if MONO else
    "/tmp/snakes-and-ladders-screen.ppm")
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
for name in ("_game_state", "_player_pos", "_cpu_pos", "_turn",
             "_winner", "_illegal", "_last_roll", "_last_jump",
             "_last_player_roll", "_last_player_to",
             "_last_player_jump", "_last_cpu_roll",
             "_rolls", "_player_rolls", "_cpu_rolls", "_sixes",
             "_ladders_p", "_ladders_c", "_snakes_p",
             "_snakes_c", "_wins", "_losses", "_games",
             "_rng_state", "_control_joystick_mode",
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



LADDERS = {1: 38, 4: 14, 9: 31, 21: 42, 28: 84, 36: 44,
           51: 67, 71: 91, 80: 100}
SNAKES = {16: 6, 47: 26, 49: 11, 56: 53, 62: 19, 64: 60,
          87: 24, 93: 73, 95: 75, 98: 78}


def next_roll(state):
    state = (state * 25173 + 13849) & 0xFFFF
    return state, ((state >> 9) % 6) + 1


def apply(pos, roll):
    if pos + roll > 100:
        return pos
    landed = pos + roll
    return LADDERS.get(landed, SNAKES.get(landed, landed))


def seed_for(desired, cpu_pos=50):
    """Semente cujo 1o dado e `desired` e a CPU (de cpu_pos,
    repetindo nos 6) nao vence nem passa da casa 90."""
    for seed in range(1, 65536):
        state, roll = next_roll(seed)
        if roll != desired:
            continue
        if desired == 6:
            return seed
        pos, ok = cpu_pos, True
        for _ in range(25):
            state, roll = next_roll(state)
            pos = apply(pos, roll)
            if pos >= 90:
                ok = False
                break
            if roll != 6:
                break
        if ok:
            return seed
    raise AssertionError("sem semente para %d" % desired)


def press_roll(sim):
    """ENTER na matriz ate o contador de dados andar."""
    before = sim.var("_rolls")
    for _ in range(8):
        if sim.var("_game_state") != 3:
            break
        sim.press("\n", sec=0.25)
        sim.run(0.45)
        if sim.var("_rolls") > before:
            sim.run(1.5)   # desenho, som e vez da CPU
            return True
    return sim.var("_rolls") > before


def arrange(sim, player_pos, desired, cpu_pos=50):
    sim.poke("_player_pos", player_pos)
    sim.poke("_cpu_pos", cpu_pos)
    sim.poke("_rng_state", seed_for(desired, cpu_pos))


def press_until(sim, ch, state):
    for _ in range(12):
        if sim.var("_game_state") == state:
            return True
        sim.press(ch, sec=0.40)
        sim.run(0.60)
    return sim.var("_game_state") == state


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
sim.press("M"); sim.run(1.0)
check("inicio por teclado: posicoes zeradas",
      sim.var("_game_state") == 3
      and sim.var("_player_pos") == 0
      and sim.var("_cpu_pos") == 0
      and sim.var("_control_joystick_mode") == 0)
sim.press("D"); sim.run(0.6)
check("tecla sem uso recusada", sim.var("_illegal") == 1
      and sim.var("_rolls") == 0)

# partida completa: so ENTER, ate alguem pousar no 100
saved = False
for _ in range(400):
    if sim.var("_game_state") != 3:
        break
    if not saved and sim.var("_player_rolls") >= 10:
        sim.run(1.0)
        save_images(sim, PPM, PREVIEW)
        saved = True
    if not press_roll(sim):
        break
winner = sim.var("_winner")
check("preview de jogo gerado", saved)
check("partida completa ate o 100",
      sim.var("_game_state") == 4 and winner in (1, 2)
      and (sim.var("_player_pos") == 100) == (winner == 1)
      and (sim.var("_cpu_pos") == 100) == (winner == 2)
      and sim.var("_games") == 1
      and sim.var("_rolls") == sim.var("_player_rolls")
      + sim.var("_cpu_rolls"),
      "vencedor=%d dados=%d voce=%d cpu=%d esc=%d/%d cob=%d/%d"
      % (winner, sim.var("_rolls"), sim.var("_player_pos"),
         sim.var("_cpu_pos"), sim.var("_ladders_p"),
         sim.var("_ladders_c"), sim.var("_snakes_p"),
         sim.var("_snakes_c")))
check("placar espelhado no modo de jogo",
      sim.m.memory[0x0123] == sim.var("_player_pos")
      and sim.m.memory[0x0124] == sim.var("_cpu_pos"))
press_until(sim, "M", 0)
check("fim volta ao titulo", sim.var("_game_state") == 0)

# cenarios arranjados, jogados pela matriz
press_until(sim, "M", 3)
check("nova partida", sim.var("_game_state") == 3
      and sim.var("_player_pos") == 0)

arrange(sim, 3, 1)                      # 3+1=4, escada p/ 14
press_roll(sim)
check("escada 4->14",
      sim.var("_last_player_roll") == 1
      and sim.var("_last_player_jump") == 1
      and sim.var("_player_pos") == 14
      and sim.var("_ladders_p") == 1,
      "casa=%d" % sim.var("_player_pos"))

arrange(sim, 15, 1)                     # 15+1=16, cobra p/ 6
press_roll(sim)
check("cobra 16->6",
      sim.var("_last_player_roll") == 1
      and sim.var("_last_player_jump") == -1
      and sim.var("_player_pos") == 6
      and sim.var("_snakes_p") == 1,
      "casa=%d" % sim.var("_player_pos"))

cpu_rolls_before = sim.var("_cpu_rolls")
arrange(sim, 20, 6)                     # 20+6=26, joga de novo
press_roll(sim)
check("6 joga de novo, CPU nao rolou",
      sim.var("_last_player_roll") == 6
      and sim.var("_player_pos") == 26
      and sim.var("_cpu_rolls") == cpu_rolls_before
      and sim.var("_turn") == 0
      and sim.var("_game_state") == 3)

arrange(sim, 98, 3)                     # 98+3 passa: fica
press_roll(sim)
check("passar de 100 fica onde esta",
      sim.var("_last_player_roll") == 3
      and sim.var("_last_player_jump") == 2
      and sim.var("_player_pos") == 98
      and sim.var("_winner") == 0)

arrange(sim, 97, 3)                     # 97+3=100 exato
press_roll(sim)
check("100 exato vence",
      sim.var("_player_pos") == 100
      and sim.var("_winner") == 1
      and sim.var("_game_state") == 4
      and sim.var("_wins") >= 1)
check("espelho da vitoria", sim.m.memory[0x0123] == 100)
press_until(sim, "M", 0)
check("volta ao titulo apos vencer",
      sim.var("_game_state") == 0)

# Q encerra no meio
press_until(sim, "M", 3)
press_roll(sim)
sim.press("Q"); sim.run(1.0)
check("Q encerra a partida", sim.var("_game_state") == 4
      and sim.var("_winner") == 0)
press_until(sim, "M", 0)
check("volta ao titulo apos Q", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca e rola o dado
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.0)
check("inicio por fogo",
      sim.var("_game_state") == 3
      and sim.var("_control_joystick_mode") == 1)
for _ in range(8):
    if sim.var("_rolls") > 0:
        break
    sim.press("9", sec=0.60); sim.run(1.8)
check("fogo rola o dado e a CPU responde",
      sim.var("_player_rolls") >= 1
      and sim.var("_last_player_roll") >= 1
      and sim.var("_last_player_roll") <= 6
      and (sim.var("_cpu_rolls") >= 1
           or sim.var("_last_player_roll") == 6
           or sim.var("_winner") == 1),
      "voce=%d cpu=%d" % (sim.var("_player_rolls"),
                          sim.var("_cpu_rolls")))
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
