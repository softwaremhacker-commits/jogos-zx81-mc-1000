#!/usr/bin/env python3
"""Smoke test do ALIEN (PSS, ZX81 16K, 1982; substituto
declarado de The Alien, sem edicao ZX81 confirmada) num
emulador Z80. Mesmo harness das sequencias anteriores:
binario em 0x0100, entrada 0x0200 (gaming/TLOAD), AY e
porta 0x80 simulados, interrupt de 368 Hz, VRAM
conferida. Tres variantes: CG6 (0x98), RG6/HGR mono
(0x9E) e SG6 (0x60, renderizado aqui pois o EMU1000 nao
renderiza SG6). Roteiro digitado de verdade na matriz,
mesmo nas tres versoes: titulo, ajuda, partida, cruzar
o campo de forca, movimentos 5/6/7/8, parede, pegar e
trocar arma de letra, laser a 2 casas com a arma caindo
entre os dois, sem arma nao atira, explosivo com F
atordoando e caindo atras do alien, gerador ineficaz,
sem espaco p/ cair nao atira, tiro alem do alcance,
alien cacando e contornando arma no chao, morte com
armas de volta e dano/identidade mantidos, pausa,
abandono T, vitoria, fim por ultimo tripulante e, em
maquina fresca, joystick (fogo comeca, I/Q/Y/1 movem,
fogo+direcao atira, ENTER pausa).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "alien"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/alien-sg6-screen.ppm" if SG6 else
    "/tmp/alien-mono-screen.ppm" if MONO else
    "/tmp/alien-screen.ppm")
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
             "_crew", "_alien_hp", "_won", "_px", "_py",
             "_alien_x", "_alien_y", "_alien_wait",
             "_alien_stun", "_carried",
             "_weapon_x", "_weapon_y", "_weapon_type",
             "_weapon_known", "_shots", "_hits",
             "_deaths", "_pickups", "_paused",
             "_frame_no", "_control_joystick_mode",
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


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def var_arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def place(sim, cx, cy):
    sim.poke("_px", cx)
    sim.poke("_py", cy)
    sim.poke("_alien_wait", 10000)
    sim.poke("_alien_stun", 0)


def set_alien(sim, cx, cy):
    sim.poke("_alien_x", cx)
    sim.poke("_alien_y", cy)
    sim.poke("_alien_wait", 10000)
    sim.poke("_alien_stun", 0)


def give(sim, wi, wtype):
    for i in range(8):
        poke_arr(sim, "_weapon_x", i, -1)
        poke_arr(sim, "_weapon_y", i, -1)
    sim.poke("_carried", wi)
    poke_arr(sim, "_weapon_type", wi, wtype)
    poke_arr(sim, "_weapon_x", wi, -1)
    poke_arr(sim, "_weapon_y", wi, -1)
    poke_arr(sim, "_weapon_known", wi, 1)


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
check("teclado comeca: 4 tripulantes, alien 200, sem arma, na ponte",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_crew") == 4
      and sim.var("_alien_hp") == 200
      and sim.var("_carried") == -1
      and sim.var("_px") == 1 and sim.var("_py") == 9,
      "crew=%d hp=%d" % (sim.var("_crew"), sim.var("_alien_hp")))
place(sim, 5, 9)
set_alien(sim, 10, 9)
sim.press("\n"); sim.run(0.5)
sim.press("\n"); sim.run(0.5)
place(sim, 5, 9)
set_alien(sim, 10, 9)
for _ in range(60):
    sim.run(0.07)
    if SG6:
        _vis = sim.pixel(22, 22) == 1 and sim.pixel(6, 22) == 4
    elif MONO:
        _vis = sim.pixel(90, 93) == 0 and sim.pixel(28, 90) == 1
    else:
        _vis = sim.pixel(45, 93) == 1 and sim.pixel(14, 90) == 2
    if _vis:
        break
save_images(sim, PPM, PREVIEW)
_ghost = sim.pixel(6, 22) if SG6 else sim.pixel(28, 90) if MONO else sim.pixel(14, 90)
check("sem fantasma do tripulante na ponte",
      _ghost == (4 if SG6 else 1 if MONO else 2), str(_ghost))
place(sim, 1, 9)
set_alien(sim, 12, 9)
hold(sim, "8", 0.9)
check("8 cruza a porta do campo de forca p/ o porao",
      sim.var("_px") >= 5, "px=%d" % sim.var("_px"))
px0 = sim.var("_px")
hold(sim, "5", 0.7)
check("5 anda para a esquerda", sim.var("_px") < px0,
      "px=%d/%d" % (sim.var("_px"), px0))
place(sim, 5, 9)
hold(sim, "7", 0.9)
check("7 sobe pelo corredor", sim.var("_py") < 9,
      "py=%d" % sim.var("_py"))
place(sim, 5, 5)
hold(sim, "6", 0.9)
check("6 desce pelo corredor", sim.var("_py") > 5,
      "py=%d" % sim.var("_py"))
place(sim, 1, 9)
hold(sim, "5", 0.7)
check("parede bloqueia o tripulante", sim.var("_px") == 1,
      "px=%d" % sim.var("_px"))
place(sim, 4, 1)
set_alien(sim, 12, 9)
hold(sim, "8", 0.35)
check("pega a arma A e revela a identidade",
      sim.var("_carried") == 0
      and var_arr(sim, "_weapon_known", 0) == 1
      and sim.var("_pickups") >= 1,
      "carried=%d" % sim.var("_carried"))
place(sim, 12, 1)
hold(sim, "8", 0.35)
check("troca de arma: pega B e larga A na casa",
      sim.var("_carried") == 1
      and var_arr(sim, "_weapon_x", 0) == 13
      and var_arr(sim, "_weapon_y", 0) == 1,
      "carried=%d ax=%d" % (sim.var("_carried"),
                            var_arr(sim, "_weapon_x", 0)))
give(sim, 2, 0)                     # laser, 60 de dano
place(sim, 5, 17)
set_alien(sim, 7, 17)
sim.run(0.5)
place(sim, 5, 17)
set_alien(sim, 7, 17)
hold2(sim, "M", "8", 0.35)
check("laser acerta a 2 casas: 200-60, arma cai entre os dois",
      sim.var("_alien_hp") == 140
      and sim.var("_carried") == -1
      and var_arr(sim, "_weapon_x", 2) == 6
      and var_arr(sim, "_weapon_y", 2) == 17
      and sim.var("_hits") >= 1,
      "hp=%d px=%d shots=%d drop=%d,%d" % (sim.var("_alien_hp"),
                            sim.var("_px"), sim.var("_shots"),
                            var_arr(sim, "_weapon_x", 2),
                            var_arr(sim, "_weapon_y", 2)))
shots0 = sim.var("_shots")
hold2(sim, "M", "8", 0.5)
check("sem arma nao atira", sim.var("_shots") == shots0)
give(sim, 3, 2)                     # explosivo, 18 + atordoa
place(sim, 5, 17)
set_alien(sim, 6, 17)
hold2(sim, "F", "8", 0.5)
check("F atira: explosivo colado da 18, atordoa e cai atras",
      sim.var("_alien_hp") == 122
      and sim.var("_alien_stun") > 0
      and var_arr(sim, "_weapon_x", 3) == 7,
      "hp=%d stun=%d drop=%d" % (sim.var("_alien_hp"),
                                 sim.var("_alien_stun"),
                                 var_arr(sim, "_weapon_x", 3)))
give(sim, 4, 6)                     # gerador de forca, ineficaz
place(sim, 5, 17)
set_alien(sim, 7, 17)
sim.run(1.5)
hold2(sim, "M", "8", 0.5)
check("gerador de forca acerta mas nao fere",
      sim.var("_alien_hp") == 122 and sim.var("_carried") == -1,
      "hp=%d carried=%d shots=%d px=%d" % (sim.var("_alien_hp"),
          sim.var("_carried"), sim.var("_shots"), sim.var("_px")))
give(sim, 5, 0)
place(sim, 1, 1)
shots0 = sim.var("_shots")
hold2(sim, "M", "5", 0.5)
check("sem espaco p/ a arma cair, nao atira",
      sim.var("_carried") == 5 and sim.var("_shots") == shots0,
      "carried=%d" % sim.var("_carried"))
give(sim, 6, 0)
place(sim, 5, 17)
set_alien(sim, 12, 17)
shots0 = sim.var("_shots")
hold2(sim, "M", "8", 0.5)
check("tiro alem do alcance erra e larga a arma",
      sim.var("_shots") == shots0 + 1
      and sim.var("_alien_hp") == 122
      and var_arr(sim, "_weapon_x", 6) == 6)
place(sim, 5, 17)
set_alien(sim, 10, 17)
sim.poke("_alien_wait", 0)
sim.run(2.0)
check("alien caca o tripulante pelo porao",
      sim.var("_alien_x") < 10 or sim.var("_alien_y") != 17,
      "alien=%d,%d" % (sim.var("_alien_x"), sim.var("_alien_y")))
for i in range(8):
    poke_arr(sim, "_weapon_x", i, -1)
    poke_arr(sim, "_weapon_y", i, -1)
poke_arr(sim, "_weapon_x", 0, 7)
poke_arr(sim, "_weapon_y", 0, 17)
place(sim, 5, 17)
set_alien(sim, 8, 17)
sim.poke("_alien_wait", 0)
sim.run(1.2)
check("arma no chao bloqueia a casa: alien contorna",
      not (sim.var("_alien_x") == 7 and sim.var("_alien_y") == 17)
      and (sim.var("_alien_x") != 8 or sim.var("_alien_y") != 17),
      "alien=%d,%d" % (sim.var("_alien_x"), sim.var("_alien_y")))
type0 = var_arr(sim, "_weapon_type", 0)
crew0 = sim.var("_crew")
place(sim, 5, 17)
set_alien(sim, 6, 17)
sim.poke("_alien_wait", 0)
sim.run(2.0)
check("alien pega: morre um, armas voltam, dano e identidade ficam",
      sim.var("_crew") == crew0 - 1
      and sim.var("_px") == 1 and sim.var("_py") == 9
      and sim.var("_alien_hp") == 122
      and var_arr(sim, "_weapon_x", 0) == 5
      and var_arr(sim, "_weapon_y", 0) == 1
      and var_arr(sim, "_weapon_type", 0) == type0
      and sim.var("_carried") == -1,
      "crew=%d hp=%d" % (sim.var("_crew"), sim.var("_alien_hp")))
sim.press("\n"); sim.run(0.5)
frame0 = sim.var("_frame_no")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_frame_no") == frame0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
check("nova partida restaura tripulacao e alien",
      sim.var("_crew") == 4 and sim.var("_alien_hp") == 200)
give(sim, 0, 0)
sim.poke("_alien_hp", 50)
place(sim, 5, 17)
set_alien(sim, 7, 17)
hold2(sim, "M", "8", 0.8)
check("laser final mata o alien e vence",
      sim.var("_won") == 1 and sim.var("_game_state") == 3
      and sim.var("_score") > 0,
      "state=%d score=%d" % (sim.var("_game_state"),
                             sim.var("_score")))
sim.run(2.5)
sim.press("M"); sim.run(1.0)
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(1.0); wait_game(sim)
sim.poke("_crew", 1)
place(sim, 5, 17)
set_alien(sim, 6, 17)
sim.poke("_alien_wait", 0)
sim.run(2.5)
check("ultimo tripulante morto encerra o jogo",
      sim.var("_game_state") == 3 and sim.var("_won") == 0
      and sim.var("_crew") <= 0,
      "state=%d crew=%d" % (sim.var("_game_state"),
                            sim.var("_crew")))
sim.run(2.5)
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0, str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(1.0); wait_game(sim2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_crew") == 4)
place(sim2, 5, 9)
set_alien(sim2, 12, 9)
hold(sim2, "1", 0.7)
check("joystick direita anda", sim2.var("_px") > 5,
      "px=%d" % sim2.var("_px"))
place(sim2, 5, 9)
hold(sim2, "Y", 0.7)
check("joystick esquerda anda", sim2.var("_px") < 5,
      "px=%d" % sim2.var("_px"))
place(sim2, 5, 9)
hold(sim2, "I", 0.9)
check("joystick cima sobe", sim2.var("_py") < 9,
      "py=%d" % sim2.var("_py"))
place(sim2, 5, 5)
hold(sim2, "Q", 0.9)
check("joystick baixo (Q) desce", sim2.var("_py") > 5,
      "py=%d" % sim2.var("_py"))
give(sim2, 0, 0)
place(sim2, 5, 17)
set_alien(sim2, 7, 17)
hold2(sim2, "9", "1", 0.5)
check("joystick fogo+direcao atira e fere",
      sim2.var("_alien_hp") == 140 and sim2.var("_carried") == -1,
      "hp=%d" % sim2.var("_alien_hp"))
sim2.press("\n"); sim2.run(0.5)
check("ENTER pausa tambem no joystick", sim2.var("_paused") == 1)
sim2.press("\n"); sim2.run(0.5)
check("ENTER retoma no joystick", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0, str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
