#!/usr/bin/env python3
"""Smoke test do MANIC MINER num emulador Z80.

Troca declarada da sequencia 45: Asteroids Deluxe nao
tem edicao ZX81 confirmada; entra Manic Miner (edicao
ZX81 16K de Ales Martinik, 11 cavernas). Mesmo harness
das sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta $80 simulados, IRQ
368 Hz, matriz digitada de verdade, mesmo roteiro nas
tres versoes (CG6, RG6, SG6 pelo datasheet; EMU1000
nao renderiza SG6). Roteiro: titulo, ajuda, inicio
pelo teclado (3 vidas, caverna 1, 5 itens, portal
fechado), guardiao patrulhando, ar diminuindo, andar
O/P, pular com M e pousar, piloto (so observa
variaveis e aperta teclas, sem pokes) andando ate
pegar os 5 itens da caverna 1, abrir o portal e sair
para a caverna 2 (5 itens, 2 guardioes), em maquina
fresca piloto suicida perseguindo o guardiao do chao
da caverna 2 ate acabarem as 3 vidas (fim de jogo),
volta ao titulo e joystick em maquina fresca (Q = o
baixo do joystick 1, sem uso)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "manic-miner"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/manic-miner-sg6-screen.ppm" if SG6 else
    "/tmp/manic-miner-mono-screen.ppm" if MONO else
    "/tmp/manic-miner-screen.ppm")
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
             "_cavern", "_games", "_player_x", "_player_y",
             "_player_px", "_player_py", "_player_grounded",
             "_lives", "_deaths", "_jumps", "_items_left",
             "_items_got", "_portal_open", "_caverns_done",
             "_air", "_end_reason", "_freeze_timer",
             "_freeze_kind", "_frame_no", "_guard_x",
             "_guard_y", "_guard_active",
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



def player(sim):
    return (sim.var("_player_x"), sim.var("_player_y"))


def wait_until(sim, cond, timeout=10.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def tap(sim, ch, sec=0.18):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask
    sim.run(sec)


def tap_until(sim, ch, cond, timeout=3.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while t < timeout and not cond():
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] &= ~mask
    sim.run(0.2)
    return cond()




def var_at(sim, name, idx):
    addr = symbols[name] + 2 * idx
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def hold_until(sim, ch, cond, timeout=30.0):
    set_key(sim, ch, True)
    t = 0.0
    while t < timeout and not cond():
        sim.run(0.1)
        t += 0.1
    set_key(sim, ch, False)
    sim.run(0.2)
    return cond()


def pilot_suicide(sim, steps=600):
    """na caverna 2, persegue o guardiao do chao ate
    acabarem as 3 vidas (so observa e aperta teclas)"""
    for _ in range(steps):
        if sim.var("_game_state") == 5:
            return True
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        gx = var_at(sim, "_guard_x", 0)
        px = sim.var("_player_px")
        if px < gx - 2:
            set_key(sim, "P", True)
            sim.run(0.15)
            set_key(sim, "P", False)
        elif px > gx + 8:
            set_key(sim, "O", True)
            sim.run(0.15)
            set_key(sim, "O", False)
        else:
            sim.run(0.2)
    return sim.var("_game_state") == 5


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 vidas, caverna 1, 5 itens",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_cavern") == 1
      and sim.var("_items_left") == 5
      and sim.var("_portal_open") == 0
      and player(sim) == (1, 14)
      and sim.var("_control_joystick_mode") == 0,
      "itens=%d jogador=%s ar=%d"
      % (sim.var("_items_left"), player(sim),
         sim.var("_air")))
wait_until(sim, lambda: sim.var("_freeze_timer") <= 35, 10.0)
save_images(sim, PPM, PREVIEW)
wait_until(sim, lambda: sim.var("_freeze_timer") == 0, 6.0)
sim.run(0.5)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
gx0 = var_at(sim, "_guard_x", 0)
ok = wait_until(sim,
                lambda: var_at(sim, "_guard_x", 0) != gx0,
                10.0)
check("guardiao patrulha", ok,
      "gx %d->%d" % (gx0, var_at(sim, "_guard_x", 0)))
air0 = sim.var("_air")
sim.run(1.0)
check("ar diminui", sim.var("_air") < air0,
      "ar %d->%d" % (air0, sim.var("_air")))
tap_until(sim, "P", lambda: sim.var("_player_px") > 10)
check("P anda para a direita", sim.var("_player_px") > 10,
      "px=%d" % sim.var("_player_px"))
tap_until(sim, "O", lambda: sim.var("_player_px") <= 7)
check("O anda para a esquerda", sim.var("_player_px") <= 7,
      "px=%d" % sim.var("_player_px"))
tap(sim, "M", 0.3)
ok = wait_until(sim, lambda: sim.var("_jumps") >= 1, 3.0)
check("M pula", ok and sim.var("_jumps") >= 1,
      "pulos=%d py=%d" % (sim.var("_jumps"),
                          sim.var("_player_py")))
ok = wait_until(sim,
                lambda: sim.var("_player_grounded") == 1
                and sim.var("_player_py") == 84, 5.0)
check("pousa de volta no chao", ok,
      "py=%d chao=%d" % (sim.var("_player_py"),
                         sim.var("_player_grounded")))
ok = hold_until(sim, "P",
                lambda: sim.var("_cavern") == 2, 40.0)
check("piloto pega 5 itens, portal abre e sai",
      ok and sim.var("_items_got") >= 5
      and sim.var("_caverns_done") == 1
      and sim.var("_score") >= 500,
      "cav=%d itens=%d pts=%d vidas=%d"
      % (sim.var("_cavern"), sim.var("_items_got"),
         sim.var("_score"), sim.var("_lives")))
wait_until(sim, lambda: sim.var("_freeze_timer") == 0, 6.0)
check("caverna 2: 5 itens, 2 guardioes, portal fechado",
      sim.var("_items_left") == 5
      and var_at(sim, "_guard_active", 0) == 1
      and var_at(sim, "_guard_active", 1) == 1
      and sim.var("_portal_open") == 0
      and player(sim) == (1, 14),
      "itens=%d jogador=%s" % (sim.var("_items_left"),
                               player(sim)))
tap_until(sim, "P", lambda: sim.var("_player_px") > 10)
check("anda na caverna 2", sim.var("_player_px") > 10)
check("sobreviveu ao roteiro", sim.var("_lives") >= 1
      and sim.var("_game_state") == 2,
      "vidas=%d pts=%d" % (sim.var("_lives"),
                           sim.var("_score")))

hard = Sim()
hard.run(3.0)
hard.press("M", 0.7); hard.run(0.5)
check("maquina fresca comeca com 3 vidas",
      hard.var("_game_state") == 2
      and hard.var("_lives") == 3)
ok = hold_until(hard, "P",
                lambda: hard.var("_cavern") == 2, 40.0)
check("maquina fresca chega a caverna 2", ok,
      "cav=%d vidas=%d" % (hard.var("_cavern"),
                           hard.var("_lives")))
ok = pilot_suicide(hard)
check("guardiao mata: fim de jogo sem vidas",
      ok and hard.var("_lives") <= 0
      and hard.var("_deaths") >= 3
      and hard.var("_end_reason") == 1,
      "estado=%d vidas=%d mortes=%d cav=%d"
      % (hard.var("_game_state"), hard.var("_lives"),
         hard.var("_deaths"), hard.var("_cavern")))
hard.run(2.0)
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and joy.var("_items_left") == 5
      and player(joy) == (1, 14))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0, 6.0)
tap_until(joy, "1", lambda: joy.var("_player_px") > 10)
check("joystick 1 anda para a direita",
      joy.var("_player_px") > 10,
      "px=%d" % joy.var("_player_px"))
tap_until(joy, "Y", lambda: joy.var("_player_px") <= 7)
check("joystick Y anda para a esquerda",
      joy.var("_player_px") <= 7,
      "px=%d" % joy.var("_player_px"))
tap(joy, "9", 0.3)
ok = wait_until(joy, lambda: joy.var("_jumps") >= 1, 3.0)
check("fogo do joystick pula", ok,
      "pulos=%d" % joy.var("_jumps"))
wait_until(joy,
           lambda: joy.var("_player_grounded") == 1
           and joy.var("_player_py") == 84, 5.0)
set_key(joy, "Q", True)
joy.run(0.6)
set_key(joy, "Q", False)
joy.run(0.3)
check("Q e o baixo do joystick 1 (sem uso, nao desce)",
      joy.var("_player_py") == 84
      and joy.var("_player_grounded") == 1,
      "py=%d" % joy.var("_player_py"))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
