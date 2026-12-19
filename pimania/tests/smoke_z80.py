#!/usr/bin/env python3
"""Smoke test do binario do PIMANIA num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: CG6 colorida 128x192
(pimania, porta 0x98), fiel monocromatica RG6/HGR
256x192 (pimania-mono, porta 0x9E) e blocos SG6 64x48
elementos (pimania-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto), pois o
EMU1000 nao renderiza SG6. Variaveis lidas pelos enderecos do
.map. A simulacao do AY impoe a direcao do registrador 7
(comeca errado de proposito): sem reescrever o reg7 a cada
varredura, nenhuma tecla aparece. Matriz completa: linha r pelo
latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO / PQRSTUVW /
XYZ[\\]^_ ([ = ENTER, \\ = espaco, ] = DEL) / 01234567 /
89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas tres versoes:
titulo, ajuda, portao de Pi (tecla errada reinicia, P-I-M
abre), pegar pao, saida inexistente, isca no rio, PiMan com
fome na ponte recusando a pedra, soltar a isca, presente
aceito, lanterna no lago, PiMan com medo no mercadinho,
ioio na torre, PiMan entediado no observatorio, Porta Verde
aberta apos 3 presentes, codigo errado e 314 com vitoria;
em maquina fresca, mochila cheia com 5 objetos recusando o
sexto; e joystick (fogo comeca e abre o portao, direcao pelo
relogio, fogo anda, T/G pelo teclado).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "pimania"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/pimania-sg6-screen.ppm" if SG6 else
    "/tmp/pimania-mono-screen.ppm" if MONO else
    "/tmp/pimania-screen.ppm")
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
for name in ("_game_state", "_room", "_moves", "_score",
             "_hi_score", "_wins", "_carried", "_gifts",
             "_mood", "_door_open", "_won", "_pending_hour",
             "_sel_idx", "_gate_step", "_code_val", "_msg",
             "_visited_count", "_wrong_gifts", "_item_loc",
             "_inv", "_control_joystick_mode", "_ticks",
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

    def press(self, ch, sec=0.65):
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0
    sim.run(0.15)


def hold_until(sim, ch, cond, timeout=6.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    t = 0.0
    while t < timeout and not cond(sim):
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] = 0
    sim.run(0.15)
    return cond(sim)


def wait_until(sim, cond, timeout=8.0):
    t = 0.0
    while t < timeout and not cond(sim):
        sim.run(3.0)
        t += 0.1
    return cond(sim)


def poke_idx(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF




# BSS abaixo de $4000 (limite 16 KB)
check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

def go(sim, hour):
    for ch in str(hour):
        sim.press(ch, sec=0.65)
        sim.run(3.0)
    sim.press("M", sec=0.65)
    sim.run(3.0)

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(3.0)
check("ajuda abre", sim.var("_game_state") == 3)
sim.press("M"); sim.run(3.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(3.0)
check("portao de Pi", sim.var("_game_state") == 1)
sim.press("X", sec=0.65); sim.run(3.0)
check("tecla errada nao abre", sim.var("_game_state") == 1
      and sim.var("_gate_step") == 0)
sim.press("P", sec=0.65); sim.press("I", sec=0.65); sim.run(3.0)
check("P-I digitado", sim.var("_gate_step") == 2)
sim.press("M"); sim.run(3.0)
check("arena inicial", sim.var("_game_state") == 2
      and sim.var("_room") == 0 and sim.var("_carried") == 0
      and sim.var("_control_joystick_mode") == 0)
sim.press("T", sec=0.65); sim.run(3.0)
check("pega pao de queijo", sim.var("_carried") == 1
      and sim.var_idx("_inv", 0) == 0 and sim.var("_score") == 5)
go(sim, 9)
check("sem saida a oeste", sim.var("_room") == 0
      and sim.var("_msg") == 1)
go(sim, 12)
check("campo ao norte (12)", sim.var("_room") == 1
      and sim.var("_visited_count") == 2)
go(sim, 3)
check("rio a leste (3)", sim.var("_room") == 3)
sim.press("T", sec=0.65); sim.run(3.0)
check("pega pedra isca", sim.var("_carried") == 2
      and sim.var_idx("_inv", 1) == 10)
go(sim, 3)
check("ponte com PiMan faminto", sim.var("_room") == 4
      and sim.var("_mood") == 0 and sim.var("_gifts") == 0)
save_images(sim, PPM, PREVIEW)
sim.press("G", sec=0.65); sim.run(3.0)
check("pedra recusada", sim.var("_wrong_gifts") == 1
      and sim.var("_gifts") == 0 and sim.var("_carried") == 2)
sim.press("D", sec=0.65); sim.run(3.0)
check("solta a isca", sim.var("_carried") == 1
      and sim.var_idx("_item_loc", 10) == 4)
sim.press("G", sec=0.65); sim.run(3.0)
check("pao aceito, dom 1", sim.var("_gifts") == 1
      and sim.var("_mood") == 1 and sim.var("_carried") == 0)
check("placar espelhado", sim.m.memory[0x0123]
      == sim.var("_score") // 10)
# lanterna no lago: 9 rio, 9 campo, 9 bosque, 9 clareira, 6 lago
for h in (9, 9, 9, 9):
    go(sim, h)
check("clareira", sim.var("_room") == 6)
sim.press("T", sec=0.65); sim.run(3.0)
check("pega sopa", sim.var("_carried") == 1)
go(sim, 6)
check("lago", sim.var("_room") == 7)
sim.press("T", sec=0.65); sim.run(3.0)
check("pega lanterna", sim.var("_carried") == 2
      and sim.var_idx("_inv", 1) == 3)
go(sim, 5)
check("mercadinho, PiMan com medo", sim.var("_room") == 9
      and sim.var("_mood") == 1)
sim.press("G", sec=0.65); sim.run(3.0)
check("lanterna aceita, dom 2", sim.var("_gifts") == 2
      and sim.var("_mood") == 2 and sim.var("_carried") == 1)
go(sim, 3)
check("praca", sim.var("_room") == 10)
go(sim, 3)
check("torre", sim.var("_room") == 11)
sim.press("T", sec=0.65); sim.run(3.0)
check("pega ioio", sim.var_idx("_inv", 1) == 6)
go(sim, 12)
check("observatorio, PiMan entediado", sim.var("_room") == 14
      and sim.var("_mood") == 2)
sim.press("G", sec=0.65); sim.run(3.0)
check("ioio aceito, dom 3", sim.var("_gifts") == 3
      and sim.var("_mood") == 3)
go(sim, 3)
check("moinho", sim.var("_room") == 13)
go(sim, 2)
check("porta verde", sim.var("_room") == 17)
go(sim, 3)
check("porta aberta apos 3 dons", sim.var("_room") == 18
      and sim.var("_door_open") == 1)
go(sim, 12)
check("camara do sol", sim.var("_room") == 19)
go(sim, 3)
check("portao final", sim.var("_room") == 20)
sim.press("C", sec=0.65); sim.run(3.0)
check("modo codigo", sim.var("_game_state") == 4)
for ch in "111":
    sim.press(ch, sec=0.65)
sim.press("M", sec=0.65); sim.run(3.0)
check("codigo errado volta ao jogo", sim.var("_game_state") == 2
      and sim.var("_msg") == 10 and sim.var("_won") == 0)
sim.press("C", sec=0.65); sim.run(3.0)
for ch in "314":
    sim.press(ch, sec=0.65)
check("codigo 314 digitado", sim.var("_code_val") == 314)
sim.press("M", sec=0.65); sim.run(3.0)
check("vitoria relogio de sol", sim.var("_game_state") == 5
      and sim.var("_won") == 1 and sim.var("_wins") == 1
      and sim.var("_score") > 800,
      "pts=%d mov=%d" % (sim.var("_score"), sim.var("_moves")))
sim.press("M"); sim.run(3.0)
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# mochila cheia: 5 objetos, sexto recusado
sim = Sim()
sim.run(3.0)
sim.press("M"); sim.run(3.0)
for ch in "PIM":
    sim.press(ch, sec=0.65)
sim.run(3.0)
sim.press("T", sec=0.65); sim.run(3.0)  # pao
go(sim, 12); go(sim, 3)
sim.press("T", sec=0.65); sim.run(3.0)  # pedra
go(sim, 9); go(sim, 9); go(sim, 9)
sim.press("T", sec=0.65); sim.run(3.0)  # sopa
go(sim, 6)
sim.press("T", sec=0.65); sim.run(3.0)  # lanterna
go(sim, 6)
check("gruta", sim.var("_room") == 8)
sim.press("T", sec=0.65); sim.run(3.0)  # cobertor = 5
check("mochila com 5", sim.var("_carried") == 5)
go(sim, 3)                            # mercadinho
go(sim, 3)                            # praca, chave falsa
sim.press("T", sec=0.65); sim.run(3.0)
check("sexto objeto recusado", sim.var("_carried") == 5
      and sim.var("_msg") == 3)
# porta verde trancada sem os 3 dons (teleporte de teste nao:
# anda ate la) praca 3 torre 12 observatorio 3 moinho 2 porta
go(sim, 3); go(sim, 12); go(sim, 3); go(sim, 2)
check("chega a porta verde sem dons", sim.var("_room") == 17
      and sim.var("_gifts") == 0)
go(sim, 3)
check("porta trancada sem dons", sim.var("_room") == 17
      and sim.var("_msg") == 7 and sim.var("_door_open") == 0)

# joystick: fogo comeca, abre portao, direcao e fogo anda
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.5); sim.run(3.0)
check("joystick no portao", sim.var("_game_state") == 1
      and sim.var("_control_joystick_mode") == 1)
sim.press("9", sec=0.5); sim.run(3.0)
check("fogo abre o portao", sim.var("_game_state") == 2
      and sim.var("_room") == 0)
sim.press("1", sec=0.5); sim.run(3.0)   # joystick direita
check("direcao 3 pelo joystick", sim.var("_pending_hour") == 3)
sim.press("9", sec=0.5); sim.run(3.0)   # fogo anda
check("fogo anda a leste", sim.var("_room") == 14)
sim.press("Y", sec=0.5); sim.run(3.0)   # joystick esquerda
check("direcao 9 pelo joystick", sim.var("_pending_hour") == 9)
sim.press("9", sec=0.5); sim.run(3.0)
check("fogo volta a arena", sim.var("_room") == 0)
sim.press("T", sec=0.65); sim.run(3.0)
check("T pega no modo joystick", sim.var("_carried") == 1)
sim.press("G", sec=0.65); sim.run(3.0)
check("G sem PiMan avisa", sim.var("_msg") == 9
      and sim.var("_gifts") == 0)
sim.press("H", sec=0.65); sim.run(3.0)
check("ajuda no jogo", sim.var("_game_state") == 3)
sim.press("M", sec=0.65); sim.run(3.0)
check("ajuda volta ao jogo", sim.var("_game_state") == 2
      and sim.var("_room") == 0)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
