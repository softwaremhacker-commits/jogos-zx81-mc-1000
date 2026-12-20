#!/usr/bin/env python3
"""Smoke test do binario do FRUIT MACHINE num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(fruit-machine, porta 0x98), fiel monocromatica RG6/HGR 256x192
(fruit-machine-mono, porta 0x9E) e blocos SG6 64x48 elementos
(fruit-machine-sg6, porta 0x60; detectadas pelo nome). O SG6 e
renderizado aqui pelo datasheet do MC6847, pois o EMU1000 nao
renderiza SG6. Variaveis lidas pelos enderecos do .map. A
simulacao do AY impoe a direcao do registrador 7 (comeca errado
de proposito): sem reescrever o reg7 a cada varredura, nenhuma
tecla aparece.

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda e volta, inicio por teclado, aposta O/P, e sessao
completa com as posicoes-alvo dos rolos e o recurso (hold/nudge)
arranjados pelo harness logo apos o inicio do giro (todo o resto
e pela matriz): trinca de cerejas pagando 8x com oferta de HOLD,
hold segurado no giro seguinte, NUDGE empurrando o rolo do meio
p/ fechar a trinca e coleta antecipada, par devolvendo a aposta,
derrota perdendo a aposta, fim de sessao com Q, volta ao titulo
e, em maquina fresca, inicio por fogo (joystick) com aposta,
selecao de rolo, trinca de sinos, hold pelo joystick, segundo
giro segurado batendo a meta e fim de jogo. Precisa do pacote
Python z80 no PYTHONPATH (venv em
~/workspace/projects/mc1000-rom-analise/.venv).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "fruit-machine"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/fruit-machine-sg6-screen.ppm" if SG6 else
    "/tmp/fruit-machine-mono-screen.ppm" if MONO else
    "/tmp/fruit-machine-screen.ppm")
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
for name in ("_game_state", "_bankroll", "_bet", "_spin_no",
             "_wins", "_losses", "_pushes", "_illegal",
             "_games", "_sel_reel", "_reel_pos",
             "_reel_target", "_holds", "_hold_offered",
             "_pending_feature", "_pending_nudges",
             "_nudges_left", "_last_mult", "_last_credit",
             "_last_payout", "_control_joystick_mode",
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


def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def arrange_spin(sim, targets, feature, nudges=0):
    """Arranja alvos dos rolos e recurso logo apos o inicio
    do giro; giro, parada, hold/nudge e pagamento sao do
    jogo, digitados na matriz."""
    for i, p in enumerate(targets):
        poke_idx(sim, "_reel_target", i, p)
    sim.poke("_pending_feature", feature)
    sim.poke("_pending_nudges", nudges)


def wait_state(sim, state):
    for _ in range(60):
        if sim.var("_game_state") == state:
            return True
        sim.run(0.5)
    return sim.var("_game_state") == state


# posicoes nas tiras: cereja (0,1,2), sino (5,10,5),
# limao no rolo 3 = 3, laranja no rolo 3 = 0, limao no
# rolo 2 = 0 (um nudge leva a cereja em 1)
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
check("inicio por teclado: pronto",
      sim.var("_game_state") == 2 and sim.var("_bankroll") == 100
      and sim.var("_bet") == 10 and sim.var("_spin_no") == 0
      and sim.var("_control_joystick_mode") == 0)
sim.press("P"); sim.run(0.5)
check("P sobe aposta p/ 25", sim.var("_bet") == 25)
sim.press("O"); sim.run(0.5)
check("O desce aposta p/ 10", sim.var("_bet") == 10)

# giro 1: trinca de cerejas paga 8x, sai oferta de HOLD
sim.press("\n", sec=0.30)
check("giro rodando, aposta debitada",
      sim.var("_game_state") == 3 and sim.var("_bankroll") == 90
      and sim.var("_spin_no") == 1)
arrange_spin(sim, [0, 1, 2], feature=1)
check("giro 1 termina no resultado", wait_state(sim, 5))
check("trinca de cerejas paga 8x e oferece hold",
      sim.var("_last_mult") == 8 and sim.var("_last_credit") == 80
      and sim.var("_last_payout") == 70
      and sim.var("_bankroll") == 170 and sim.var("_wins") == 1
      and sim.var("_hold_offered") == 1,
      "saldo=%d payout=%d" % (sim.var("_bankroll"),
                              sim.var("_last_payout")))
check("saldo espelhado no modo de jogo",
      sim.m.memory[0x0123] == 170)
sim.run(2.0)  # espera o som terminar
sim.press("1"); sim.run(0.5)
check("tecla 1 segura o rolo 1 (hold)",
      sim.var_idx("_holds", 0) == 1)
sim.press("2"); sim.run(0.5)
sim.press("2"); sim.run(0.5)
check("tecla 2 liga e desliga o hold do rolo 2",
      sim.var_idx("_holds", 1) == 0
      and sim.var_idx("_holds", 0) == 1)
sim.press("\n"); sim.run(1.0)
check("proximo: pronto com hold ativo",
      sim.var("_game_state") == 2
      and sim.var_idx("_holds", 0) == 1)

# giro 2: rolo 1 segurado (cereja), rolo 2 para um passo
# antes da cereja, rolo 3 cereja; sai NUDGE x2
sim.press("\n", sec=0.30)
check("giro 2 rodando", sim.var("_game_state") == 3
      and sim.var("_bankroll") == 160)
arrange_spin(sim, [0, 0, 2], feature=2, nudges=2)
check("giro 2 para no nudge", wait_state(sim, 4))
check("nudge oferecido com 2 empurroes, rolo segurado intacto",
      sim.var("_nudges_left") == 2
      and sim.var_idx("_reel_pos", 0) == 0
      and sim.var_idx("_reel_pos", 1) == 0
      and sim.var_idx("_reel_pos", 2) == 2)
sim.run(2.5)
save_images(sim, PPM, PREVIEW)
sim.press("2"); sim.run(0.8)
check("nudge empurra o rolo 2 p/ a cereja",
      sim.var("_game_state") == 4
      and sim.var_idx("_reel_pos", 1) == 1
      and sim.var("_nudges_left") == 1)
sim.press("\n"); sim.run(1.0)   # coleta antecipada
check("coleta fecha a trinca e paga 8x",
      sim.var("_game_state") == 5 and sim.var("_last_mult") == 8
      and sim.var("_last_payout") == 70
      and sim.var("_bankroll") == 240 and sim.var("_wins") == 2
      and sim.var("_hold_offered") == 0,
      "saldo=%d" % sim.var("_bankroll"))
sim.run(2.0)
sim.press("\n"); sim.run(1.0)

# giro 3: par de cerejas devolve a aposta
sim.press("\n", sec=0.30)
arrange_spin(sim, [0, 1, 3], feature=0)
check("giro 3 termina no resultado", wait_state(sim, 5))
check("par devolve a aposta",
      sim.var("_last_mult") == 1 and sim.var("_last_credit") == 10
      and sim.var("_last_payout") == 0
      and sim.var("_bankroll") == 240 and sim.var("_pushes") == 1)
sim.run(2.0)
sim.press("\n"); sim.run(1.0)

# giro 4: aposta 25, tres diferentes perde tudo
sim.press("P"); sim.run(0.5)
check("aposta sobe p/ 25", sim.var("_bet") == 25)
sim.press("\n", sec=0.30)
arrange_spin(sim, [0, 0, 0], feature=0)
check("giro 4 termina no resultado", wait_state(sim, 5))
check("derrota perde a aposta",
      sim.var("_last_mult") == 0 and sim.var("_last_credit") == 0
      and sim.var("_last_payout") == -25
      and sim.var("_bankroll") == 215 and sim.var("_losses") == 1,
      "saldo=%d" % sim.var("_bankroll"))
sim.run(2.0)
sim.press("\n"); sim.run(1.0)
check("pronto p/ o giro 5", sim.var("_game_state") == 2
      and sim.var("_spin_no") == 4)
sim.press("Q"); sim.run(1.0)
check("Q encerra a sessao", sim.var("_game_state") == 6
      and sim.var("_games") == 1)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# joystick: fogo comeca; cima/baixo aposta; esquerda/
# direita seleciona o rolo; fogo gira; no resultado
# cima segura o rolo selecionado (hold); fogo avanca
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.60); sim.run(1.5)
check("inicio por fogo: pronto",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1
      and sim.var("_bankroll") == 100 and sim.var("_bet") == 10)
sim.press("I", sec=0.60); sim.run(0.8)          # joystick cima
check("joystick sobe aposta p/ 25", sim.var("_bet") == 25)
sim.press("Q", sec=0.60); sim.run(0.8)          # joystick baixo
check("joystick desce aposta p/ 10", sim.var("_bet") == 10)
sim.press("1", sec=0.60); sim.run(0.8)          # direita
check("joystick seleciona o rolo 2", sim.var("_sel_reel") == 1)
sim.press("9", sec=0.30)                        # fogo: gira
check("fogo gira", sim.var("_game_state") == 3
      and sim.var("_bankroll") == 90)
arrange_spin(sim, [5, 10, 5], feature=1)        # sinos + hold
check("giro do joystick termina", wait_state(sim, 5))
check("trinca de sinos paga 40x pelo joystick",
      sim.var("_last_mult") == 40
      and sim.var("_last_credit") == 400
      and sim.var("_bankroll") == 490
      and sim.var("_hold_offered") == 1,
      "saldo=%d" % sim.var("_bankroll"))
sim.run(2.5)
sim.press("I", sec=0.60); sim.run(0.8)          # cima: hold
check("joystick segura o rolo 2 (hold)",
      sim.var_idx("_holds", 1) == 1)
sim.press("9", sec=0.60); sim.run(1.0)          # fogo: proximo
check("fogo vai p/ pronto com hold",
      sim.var("_game_state") == 2
      and sim.var_idx("_holds", 1) == 1)
sim.press("9", sec=0.30)                        # fogo: gira
arrange_spin(sim, [5, 10, 5], feature=0)
check("giro segurado termina", wait_state(sim, 5))
check("rolo segurado repete o sino e bate a meta",
      sim.var_idx("_reel_pos", 1) == 10
      and sim.var("_last_mult") == 40
      and sim.var("_bankroll") == 880,
      "saldo=%d" % sim.var("_bankroll"))
sim.run(2.5)
sim.press("9", sec=0.60); sim.run(1.2)          # fogo: fim
check("meta batida encerra a sessao",
      sim.var("_game_state") == 6 and sim.var("_games") == 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
