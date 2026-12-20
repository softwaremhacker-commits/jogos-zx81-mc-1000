#!/usr/bin/env python3
"""Smoke test do HOPPER (PSS, ZX81 16K confirmado em
descricoes publicas: rodovia de 4 faixas, troncos,
crocodilos, vitorias-regias, bonus decrescente) num
emulador Z80. Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD), AY e
porta 0x80 simulados, interrupt de 368 Hz, VRAM
conferida. Tres variantes: CG6 (0x98), RG6/HGR mono
(0x9E) e SG6 (0x60, renderizado aqui pois o EMU1000 nao
renderiza SG6). Roteiro digitado de verdade na matriz,
mesmo nas tres versoes: titulo, ajuda, partida, pulos
5/8/7/6, ser levado pelo tronco/vitoria-regia, mortes
por carro, agua, cabeca do crocodilo, casa ocupada,
bonus zerado e correnteza, casa com bonus, 5 casas
avancando de nivel, pausa ENTER, abandono T, fim por
ultima vida e, em maquina fresca, joystick (fogo
comeca, I/Q/Y/1 pulam, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "hopper"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/hopper-sg6-screen.ppm" if SG6 else
    "/tmp/hopper-mono-screen.ppm" if MONO else
    "/tmp/hopper-screen.ppm")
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
for name in ("_game_state", "_level", "_score", "_hi_score",
             "_lives", "_fx", "_frow", "_bonus", "_best_row",
             "_homes_mask", "_homes_count", "_homes_total",
             "_deaths", "_hops", "_last_death", "_paused",
             "_frame_no", "_lane_off",
             "_control_joystick_mode",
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


def hold(sim, ch, sec):
    line, mask = KEY_POS[ch]
    sim.pressed[line] = mask
    sim.run(sec)
    sim.pressed[line] = 0



def hold2(sim, ch1, ch2, sec):
    l1, m1 = KEY_POS[ch1]
    l2, m2 = KEY_POS[ch2]
    sim.pressed[l1] |= m1
    sim.pressed[l2] |= m2
    sim.run(sec)
    sim.pressed[l1] = 0
    sim.pressed[l2] = 0


def wait_game(sim):
    for _ in range(80):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def place(sim, x, row):
    sim.poke("_fx", x)
    sim.poke("_frow", row)
    sim.poke("_best_row", 10)
    sim.poke("_bonus", 300)


def poke_lane(sim, lane, value):
    addr = symbols["_lane_off"] + lane * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def hop_key(sim, ch):
    hold(sim, ch, 0.6)
    sim.run(0.8)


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
sim.press("M"); sim.run(1.0); wait_game(sim)
check("teclado comeca: nivel 1, 5 vidas, margem de baixo",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_level") == 1
      and sim.var("_lives") == 5
      and sim.var("_frow") == 10
      and sim.var("_fx") == 60
      and sim.var("_score") == 0
      and sim.var("_bonus") <= 300)
# previa: sapo na margem do meio, rodovia e rio a vista
place(sim, 60, 5)
sim.press("\n"); sim.run(0.5)   # pausa
sim.press("\n"); sim.run(0.8)   # retoma redesenhando a cena
save_images(sim, PPM, PREVIEW)
# pulos laterais na margem segura
place(sim, 60, 10)
hop_key(sim, "5")
check("5 pula para a esquerda", sim.var("_fx") == 52
      and sim.var("_frow") == 10, "fx=%d" % sim.var("_fx"))
hop_key(sim, "8")
check("8 pula para a direita", sim.var("_fx") == 60,
      "fx=%d" % sim.var("_fx"))
# 7 sobe para a vitoria-regia do rio (+10 de fileira nova),
# a correnteza leva o sapo; 6 volta para a margem
place(sim, 60, 5)
poke_lane(sim, 3, 28)          # vitoria-regia sob o sapo
score0 = sim.var("_score"); hops0 = sim.var("_hops")
hop_key(sim, "7")
check("7 pula para o rio e pontua fileira nova",
      sim.var("_frow") == 4 and sim.var("_hops") == hops0 + 1
      and sim.var("_score") == score0 + 10
      and sim.var("_lives") == 5,
      "row=%d score=%d" % (sim.var("_frow"), sim.var("_score")))
fx0 = sim.var("_fx")
sim.run(1.5)
check("correnteza leva o sapo sobre a vitoria-regia",
      sim.var("_fx") < fx0 and sim.var("_frow") == 4
      and sim.var("_lives") == 5,
      "fx=%d->%d" % (fx0, sim.var("_fx")))
hop_key(sim, "6")
check("6 pula de volta para a margem",
      sim.var("_frow") == 5 and sim.var("_lives") == 5)
# bonus decrescente
place(sim, 60, 10)
b0 = sim.var("_bonus")
sim.run(2.0)
check("bonus cai com o tempo", sim.var("_bonus") < b0,
      "bonus=%d->%d" % (b0, sim.var("_bonus")))
# carro atropela
place(sim, 60, 6)
poke_lane(sim, 4, 60)          # carro sobre o sapo
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(2.5)
check("carro atropela e renasce na margem",
      sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_last_death") == 1
      and sim.var("_frow") == 10,
      "lives=%d cause=%d" % (sim.var("_lives"),
                             sim.var("_last_death")))
# agua mata
place(sim, 60, 4)
poke_lane(sim, 3, 8)           # vao de agua sob o sapo
lives0 = sim.var("_lives")
sim.run(2.5)
check("agua mata", sim.var("_lives") == lives0 - 1
      and sim.var("_last_death") == 2
      and sim.var("_frow") == 10)
# cabeca do crocodilo mata (o corpo e plataforma)
place(sim, 60, 2)
poke_lane(sim, 1, 60)          # centro do sapo na cabeca
lives0 = sim.var("_lives")
sim.run(2.5)
check("cabeca do crocodilo mata",
      sim.var("_lives") == lives0 - 1
      and sim.var("_last_death") == 3)
place(sim, 60, 2)
poke_lane(sim, 1, 40)          # centro no corpo do crocodilo
lives0 = sim.var("_lives")
sim.run(1.0)
check("corpo do crocodilo e plataforma segura",
      sim.var("_lives") == lives0 and sim.var("_frow") == 2)
# casa: pousa na vitoria-regia do topo, +100 e bonus
sim.poke("_lives", 5)
place(sim, 56, 1)
poke_lane(sim, 0, 56)          # tronco sob o sapo
sim.poke("_bonus", 200)
score0 = sim.var("_score")
hop_key(sim, "7")
check("casa cheia: +100 e bonus, sapo novo na margem",
      sim.var("_homes_count") == 1
      and sim.var("_homes_total") >= 1
      and sim.var("_score") >= score0 + 100 + 190
      and sim.var("_frow") == 10,
      "casas=%d score=%d/%d" % (sim.var("_homes_count"),
                                sim.var("_score"), score0))
# casa ocupada mata
sim.run(1.0)
place(sim, 56, 1)
poke_lane(sim, 0, 56)
lives0 = sim.var("_lives")
hop_key(sim, "7")
sim.run(0.5)
check("casa ocupada mata", sim.var("_lives") == lives0 - 1
      and sim.var("_last_death") == 6
      and sim.var("_homes_count") == 1,
      "lives=%d/%d cause=%d row=%d fx=%d mask=%d hops=%d frame=%d" % (
          sim.var("_lives"), lives0, sim.var("_last_death"),
          sim.var("_frow"), sim.var("_fx"),
          sim.var("_homes_mask"), sim.var("_hops"), sim.var("_frame_no")))
# bonus zerado mata
place(sim, 60, 10)
sim.poke("_bonus", 1)
lives0 = sim.var("_lives")
sim.run(4.0)
check("bonus zerado custa um sapo",
      sim.var("_lives") == lives0 - 1
      and sim.var("_last_death") == 4)
# correnteza leva para fora da tela
place(sim, 120, 1)
poke_lane(sim, 0, 56)          # tronco sob o sapo, rumo a borda
lives0 = sim.var("_lives")
sim.run(6.0)
check("levado para fora da tela mata",
      sim.var("_lives") == lives0 - 1
      and sim.var("_last_death") == 5
      and sim.var("_frow") == 10,
      "lives=%d cause=%d" % (sim.var("_lives"),
                             sim.var("_last_death")))
# quinta casa avanca o nivel
sim.poke("_lives", 5)
sim.poke("_homes_mask", 0x0F)
sim.poke("_homes_count", 4)
place(sim, 104, 1)
poke_lane(sim, 0, 40)          # tronco sob o sapo
score0 = sim.var("_score")
hop_key(sim, "7")
sim.run(3.0); wait_game(sim)
check("5 casas: nivel 2, casas zeradas, bonus de nivel",
      sim.var("_level") == 2
      and sim.var("_game_state") == 2
      and sim.var("_homes_count") == 0
      and sim.var("_score") > score0 + 500,
      "level=%d score=%d/%d" % (sim.var("_level"),
                                sim.var("_score"), score0))
# pausa, retomada e abandono
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
# fim de jogo: ultima vida no carro
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.poke("_lives", 1)
place(sim, 60, 6)
poke_lane(sim, 4, 60)
sim.run(2.0)
check("ultima vida perdida encerra o jogo",
      sim.var("_game_state") == 3
      and sim.var("_lives") <= 0,
      "state=%d lives=%d" % (sim.var("_game_state"),
                             sim.var("_lives")))
sim.run(1.0)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: joystick comeca e pula nas 4 direcoes
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_lives") == 5)
place(sim2, 60, 5)
poke_lane(sim2, 3, 28)
hop_key(sim2, "I")
check("joystick cima pula para o rio",
      sim2.var("_frow") == 4 and sim2.var("_lives") == 5)
hop_key(sim2, "Q")
check("joystick baixo (Q) volta para a margem",
      sim2.var("_frow") == 5 and sim2.var("_lives") == 5)
place(sim2, 60, 10)
hop_key(sim2, "Y")
check("joystick esquerda pula", sim2.var("_fx") == 52,
      "fx=%d" % sim2.var("_fx"))
hop_key(sim2, "1")
check("joystick direita pula", sim2.var("_fx") == 60,
      "fx=%d" % sim2.var("_fx"))
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick",
      sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
