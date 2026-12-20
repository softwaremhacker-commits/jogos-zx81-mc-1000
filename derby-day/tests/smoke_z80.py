#!/usr/bin/env python3
"""Smoke test do binario do DERBY DAY num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(derby-day, porta 0x98), fiel monocromatica RG6/HGR 256x192
(derby-day-mono, porta 0x9E) e blocos SG6 64x48 elementos
(derby-day-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado, escolha de cavalo,
aposta O/P e tipo vencedor/colocado, e tres corridas completas
com as posicoes arranjadas pelo harness logo apos a largada
(todo o resto e pela matriz): vencedor pagando a cotacao cheia,
colocado em 2o pagando metade e derrota perdendo a aposta, com
saldo conferido corrida a corrida; fim de sessao com Q, volta
ao titulo e, em maquina fresca, inicio por fogo (joystick) com
campo cavalo/aposta/tipo e corrida completa pelo fogo. Precisa
do pacote Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "derby-day"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/derby-day-sg6-screen.ppm" if SG6 else
    "/tmp/derby-day-mono-screen.ppm" if MONO else
    "/tmp/derby-day-screen.ppm")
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
for name in ("_game_state", "_bankroll", "_bet", "_race_no",
             "_wins", "_losses", "_illegal", "_games",
             "_chosen", "_bet_type", "_field", "_winner",
             "_second", "_last_payout", "_last_credit",
             "_horse_pos", "_horse_odds", "_horse_form",
             "_horse_place", "_finished_count", "_paused",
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


def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def arrange_positions(sim, positions):
    """Arranja as posicoes logo apos a largada; a corrida
    inteira (avanco, chegada e pagamento) e do jogo."""
    for i, p in enumerate(positions):
        poke_idx(sim, "_horse_pos", i, p)


def wait_result(sim):
    for _ in range(80):
        if sim.var("_game_state") == 4:
            return True
        sim.run(0.5)
    return sim.var("_game_state") == 4


# BSS abaixo de $4000 (limite 16 KB)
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
sim.press("M"); sim.run(1.5)
check("inicio por teclado: aposta",
      sim.var("_game_state") == 2 and sim.var("_bankroll") == 100
      and sim.var("_bet") == 10 and sim.var("_race_no") == 1
      and sim.var("_chosen") == 0 and sim.var("_bet_type") == 0
      and sim.var("_control_joystick_mode") == 0)
odds = sorted(sim.var_idx("_horse_odds", i) for i in range(6))
check("cotacoes da corrida sao 2/3/4/6/8/12",
      odds == [2, 3, 4, 6, 8, 12], str(odds))
sim.press("P"); sim.run(0.5)
check("P sobe aposta p/ 25", sim.var("_bet") == 25)
sim.press("O"); sim.run(0.5)
check("O desce aposta p/ 10", sim.var("_bet") == 10)
sim.press("3"); sim.run(0.5)
check("tecla 3 escolhe o cavalo 3", sim.var("_chosen") == 2)
sim.press("1"); sim.run(0.5)
check("tecla 1 volta ao cavalo 1", sim.var("_chosen") == 0)
sim.press("C"); sim.run(0.5)
check("C aposta em colocado", sim.var("_bet_type") == 1)
sim.press("V"); sim.run(0.5)
check("V aposta em vencedor", sim.var("_bet_type") == 0)

# corrida 1: vencedor a 4/1 com aposta 10 paga +40
poke_idx(sim, "_horse_odds", 0, 4)
sim.press("\n"); sim.run(0.8)
check("largada: corrida rodando, aposta debitada",
      sim.var("_game_state") == 3 and sim.var("_bankroll") == 90)
arrange_positions(sim, [116, 108, 60, 50, 40, 30])
sim.run(0.8)
sim.press(" "); sim.run(0.8)
check("espaco pausa a corrida", sim.var("_paused") == 1
      and sim.var("_game_state") == 3)
save_images(sim, PPM, PREVIEW)
sim.press(" "); sim.run(0.8)
check("espaco retoma a corrida", sim.var("_paused") == 0)
check("corrida completa termina no resultado", wait_result(sim))
check("vencedor paga a cotacao cheia",
      sim.var("_winner") == 0 and sim.var("_second") == 1
      and sim.var("_finished_count") == 6
      and sim.var("_last_credit") == 50
      and sim.var("_last_payout") == 40
      and sim.var("_bankroll") == 140 and sim.var("_wins") == 1,
      "saldo=%d payout=%d" % (sim.var("_bankroll"),
                              sim.var("_last_payout")))
check("saldo espelhado no modo de jogo",
      sim.m.memory[0x0123] == 140)
sim.run(2.0)  # espera a fanfarra terminar
sim.press("\n"); sim.run(1.5)
check("proxima corrida: aposta", sim.var("_game_state") == 2
      and sim.var("_race_no") == 2)

# corrida 2: colocado a 6/1 chegando em 2o paga metade (+30)
sim.press("2"); sim.run(0.5)
sim.press("C"); sim.run(0.5)
poke_idx(sim, "_horse_odds", 1, 6)
sim.press("\n"); sim.run(0.8)
check("corrida 2 rodando", sim.var("_game_state") == 3
      and sim.var("_chosen") == 1 and sim.var("_bet_type") == 1
      and sim.var("_bankroll") == 130)
arrange_positions(sim, [116, 110, 60, 50, 40, 30])
check("corrida 2 completa", wait_result(sim))
check("colocado em 2o paga metade da cotacao",
      sim.var("_winner") == 0 and sim.var("_second") == 1
      and sim.var("_last_credit") == 40
      and sim.var("_last_payout") == 30
      and sim.var("_bankroll") == 170 and sim.var("_wins") == 2,
      "saldo=%d payout=%d" % (sim.var("_bankroll"),
                              sim.var("_last_payout")))
sim.run(2.0)
sim.press("\n"); sim.run(1.5)

# corrida 3: vencedor errado com aposta 25 perde tudo
sim.press("3"); sim.run(0.5)
sim.press("V"); sim.run(0.5)
sim.press("P"); sim.run(0.5)
check("corrida 3: cavalo 3, vencedor, aposta 25",
      sim.var("_chosen") == 2 and sim.var("_bet_type") == 0
      and sim.var("_bet") == 25)
sim.press("\n"); sim.run(0.8)
arrange_positions(sim, [116, 108, 30, 60, 50, 40])
check("corrida 3 completa", wait_result(sim))
check("derrota perde a aposta",
      sim.var("_winner") == 0 and sim.var("_last_credit") == 0
      and sim.var("_last_payout") == -25
      and sim.var("_bankroll") == 145 and sim.var("_losses") == 1,
      "saldo=%d payout=%d" % (sim.var("_bankroll"),
                              sim.var("_last_payout")))
sim.run(2.0)
sim.press("\n"); sim.run(1.5)
check("corrida 4: aposta", sim.var("_game_state") == 2
      and sim.var("_race_no") == 4)
sim.press("Q"); sim.run(1.0)
check("Q encerra a sessao", sim.var("_game_state") == 5
      and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca; campo cavalo/aposta/tipo com
# esquerda/direita e cima/baixo; fogo da a largada
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.5)
check("inicio por fogo: aposta",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_bankroll") == 100 and sim.var("_bet") == 10)
sim.press("Q", sec=0.60); sim.run(0.8)          # joystick baixo
check("joystick baixo escolhe cavalo 2", sim.var("_chosen") == 1)
sim.press("1", sec=0.60); sim.run(0.8)          # campo aposta
sim.press("I", sec=0.60); sim.run(0.8)          # joystick cima
check("joystick sobe aposta p/ 25",
      sim.var("_field") == 1 and sim.var("_bet") == 25)
sim.press("1", sec=0.60); sim.run(0.8)          # campo tipo
sim.press("I", sec=0.60); sim.run(0.8)
check("joystick troca p/ colocado",
      sim.var("_field") == 2 and sim.var("_bet_type") == 1)
joy_odds = sim.var_idx("_horse_odds", 1)
sim.press("9", sec=0.60); sim.run(0.8)          # fogo: largada
check("fogo da a largada", sim.var("_game_state") == 3
      and sim.var("_bankroll") == 75)
arrange_positions(sim, [108, 116, 60, 50, 40, 30])
check("corrida do joystick completa", wait_result(sim))
check("colocado vencedor paga metade pelo joystick",
      sim.var("_winner") == 1
      and sim.var("_last_payout") == 25 * joy_odds // 2
      and sim.var("_bankroll") == 100 + 25 * joy_odds // 2,
      "odds=%d saldo=%d" % (joy_odds, sim.var("_bankroll")))
sim.run(2.0)
sim.press("9", sec=0.60); sim.run(1.2)          # fogo: proxima
check("fogo vai p/ proxima aposta",
      sim.var("_game_state") == 2 and sim.var("_race_no") == 2)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
