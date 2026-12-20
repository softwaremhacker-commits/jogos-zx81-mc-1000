#!/usr/bin/env python3
"""Smoke test do binario do BERZERK num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (berzerk, porta 0x98), fiel monocromatica RG6/HGR
256x192 (berzerk-mono, porta 0x9E) e blocos SG6 64x48
(berzerk-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, ajuda e volta, inicio pelo teclado com
4 robos, movimentos Q A O P e diagonal, tiro que abate
robo por 50 parado ao atirar, robo que morre na parede
eletrificada, colisao robo x robo, bonus de limpar o
labirinto, parede que mata o jogador, tiro de robo no
nivel 2, Otto que entra pela porta, mata robo, resiste
ao tiro e mata no contato, saida para o nivel seguinte,
pausa, fim de jogo, abandono com T e, em maquina fresca,
inicio pelo fogo com rumos, diagonal e tiro do joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "berzerk"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/berzerk-sg6-screen.ppm" if SG6 else
    "/tmp/berzerk-mono-screen.ppm" if MONO else
    "/tmp/berzerk-screen.ppm")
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
for name in ("_game_state", "_level", "_lives", "_score",
             "_hi_score", "_px", "_py", "_fdx", "_fdy",
             "_kills", "_deaths", "_completed", "_paused",
             "_shots_fired", "_bonus_awarded",
             "_robots_initial", "_robots_alive",
             "_otto_active", "_otto_x", "_otto_y",
             "_otto_timer", "_grace_timer",
             "_rx", "_ry", "_ralive", "_rcool",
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


def calm(sim):
    for i in range(8):
        sim.poke_idx("_ralive", i, 0)
        sim.poke_idx("_rcool", i, 250)
    sim.poke("_otto_timer", 9999)
    sim.poke("_otto_active", 0)
    sim.poke("_grace_timer", 999)
    sim.poke("_bonus_awarded", 1)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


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
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado 4 robos na porta esquerda",
      sim.var("_game_state") == 2 and sim.var("_level") == 1
      and sim.var("_lives") == 3 and sim.var("_score") == 0
      and sim.var("_px") == 12 and sim.var("_py") == 102
      and sim.var("_robots_initial") == 4
      and sim.var("_robots_alive") == 4
      and sim.var("_otto_active") == 0
      and sim.var("_control_joystick_mode") == 0,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
save_images(sim, PPM, PREVIEW)
calm(sim)
sim.poke("_px", 64); sim.poke("_py", 102)
sim.press("O", 0.3)
check("O esquerda", sim.var("_fdx") == -1
      and sim.var("_px") < 64, "px=%d" % sim.var("_px"))
sim.poke("_px", 64); sim.poke("_py", 102)
sim.press("P", 0.3)
check("P direita", sim.var("_fdx") == 1
      and sim.var("_px") > 64, "px=%d" % sim.var("_px"))
sim.poke("_px", 20); sim.poke("_py", 102)
sim.press("Q", 0.3)
check("Q cima", sim.var("_fdy") == -1
      and sim.var("_py") < 102, "py=%d" % sim.var("_py"))
sim.poke("_px", 20); sim.poke("_py", 102)
sim.press("A", 0.3)
check("A baixo", sim.var("_fdy") == 1
      and sim.var("_py") > 102, "py=%d" % sim.var("_py"))
sim.poke("_px", 20); sim.poke("_py", 102)
sim.press2("Q", "P", 0.3)
check("diagonal Q+P", sim.var("_fdx") == 1
      and sim.var("_fdy") == -1
      and sim.var("_px") > 20 and sim.var("_py") < 102,
      "px=%d py=%d" % (sim.var("_px"), sim.var("_py")))
# tiro abate robo: 50 pontos, parado ao atirar
calm(sim)
sim.poke("_px", 36); sim.poke("_py", 102)
sim.poke("_fdx", 1); sim.poke("_fdy", 0)
sim.poke_idx("_rx", 0, 60); sim.poke_idx("_ry", 0, 102)
sim.poke_idx("_ralive", 0, 1)
score0 = sim.var("_score"); kills0 = sim.var("_kills")
sim.press("M", 0.4); sim.run(1.0)
check("tiro abate robo por 50", sim.var("_kills") == kills0 + 1
      and sim.var("_score") == score0 + 50
      and sim.var_idx("_ralive", 0) == 0
      and sim.var("_shots_fired") >= 1
      and sim.var("_px") == 36,
      "score=%d" % sim.var("_score"))
# robo encurralado na parede eletrificada morre e paga 50
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_px", 64); sim.poke("_py", 60)
sim.poke_idx("_rx", 0, 64); sim.poke_idx("_ry", 0, 102)
sim.poke_idx("_ralive", 0, 1)
score0 = sim.var("_score")
sim.run(2.0)
check("robo morre na parede", sim.var_idx("_ralive", 0) == 0
      and sim.var("_score") == score0 + 50,
      "score=%d ry=%d" % (sim.var("_score"),
                          sim.var_idx("_ry", 0)))
# colisao robo x robo: os dois explodem
calm(sim)
sim.poke("_grace_timer", 0)
sim.poke("_px", 12); sim.poke("_py", 30)
sim.poke_idx("_rx", 0, 60); sim.poke_idx("_ry", 0, 102)
sim.poke_idx("_ralive", 0, 1)
sim.poke_idx("_rx", 1, 63); sim.poke_idx("_ry", 1, 102)
sim.poke_idx("_ralive", 1, 1)
score0 = sim.var("_score")
sim.run(1.5)
check("robos colidem e explodem",
      sim.var_idx("_ralive", 0) == 0
      and sim.var_idx("_ralive", 1) == 0
      and sim.var("_score") == score0 + 100,
      "score=%d" % sim.var("_score"))
# bonus ao limpar o labirinto: 50 + 10 por robo
calm(sim)
sim.poke("_score", 0); sim.poke("_kills", 0)
sim.poke("_bonus_awarded", 0); sim.poke("_robots_initial", 4)
sim.poke("_px", 36); sim.poke("_py", 102)
sim.poke("_fdx", 1); sim.poke("_fdy", 0)
sim.poke_idx("_rx", 0, 60); sim.poke_idx("_ry", 0, 102)
sim.poke_idx("_ralive", 0, 1)
sim.press("M", 0.4); sim.run(1.0)
check("bonus de limpar o labirinto",
      sim.var("_score") == 90
      and sim.var("_bonus_awarded") == 1,
      "score=%d" % sim.var("_score"))
# parede eletrificada mata o jogador e relanca na porta
calm(sim)
lives0 = sim.var("_lives")
sim.poke("_px", 64); sim.poke("_py", 100)
sim.press("Q", 0.6); sim.run(2.0); wait_game(sim)
check("parede mata e relanca", sim.var("_lives") == lives0 - 1
      and sim.var("_px") == 12 and sim.var("_py") == 102
      and sim.var("_game_state") == 2,
      "lives=%d" % sim.var("_lives"))
# robo atira a partir do nivel 2 e mata o jogador
calm(sim)
sim.poke("_level", 2); sim.poke("_grace_timer", 0)
sim.poke("_px", 84); sim.poke("_py", 102)
sim.poke_idx("_rx", 0, 36); sim.poke_idx("_ry", 0, 102)
sim.poke_idx("_ralive", 0, 1); sim.poke_idx("_rcool", 0, 0)
lives0 = sim.var("_lives"); deaths0 = sim.var("_deaths")
sim.run(6.0); wait_game(sim)
check("tiro de robo mata", sim.var("_lives") == lives0 - 1
      and sim.var("_deaths") == deaths0 + 1
      and sim.var("_level") == 2
      and sim.var("_px") == 12,
      "lives=%d" % sim.var("_lives"))
# Otto entra pela porta, persegue e mata robo no caminho
calm(sim)
sim.poke("_lives", 3); sim.poke("_grace_timer", 0)
sim.poke("_px", 108); sim.poke("_py", 102)
sim.poke("_otto_timer", 1)
sim.poke_idx("_rx", 0, 20); sim.poke_idx("_ry", 0, 102)
sim.poke_idx("_ralive", 0, 1)
score0 = sim.var("_score")
sim.run(9.0)
check("Otto entra e mata robo", sim.var("_otto_active") == 1
      and sim.var_idx("_ralive", 0) == 0
      and sim.var("_score") >= score0 + 50,
      "otto=%d,%d score=%d" % (sim.var("_otto_x"),
                               sim.var("_otto_y"),
                               sim.var("_score")))
# Otto e invencivel ao tiro
sim.poke("_px", min(sim.var("_otto_x") + 24, 116))
sim.poke("_py", 102); sim.poke("_fdx", -1); sim.poke("_fdy", 0)
sim.press("M", 0.3); sim.run(0.2)
check("Otto invencivel", sim.var("_otto_active") == 1
      and sim.var("_game_state") == 2,
      "otto=%d,%d px=%d lives=%d state=%d" % (
          sim.var("_otto_x"), sim.var("_otto_y"),
          sim.var("_px"), sim.var("_lives"),
          sim.var("_game_state")))
# Otto alcanca o jogador: morte e relancamento sem Otto
sim.poke("_px", sim.var("_otto_x"))
sim.poke("_py", sim.var("_otto_y"))
for _ in range(60):
    sim.run(0.5)
    if (sim.var("_otto_active") == 0 and sim.var("_px") == 12
            and sim.var("_frame_no") > 3):
        break
check("Otto mata no contato", sim.var("_lives") == 2
      and sim.var("_otto_active") == 0
      and sim.var("_px") == 12,
      "lives=%d otto=%d px=%d frame=%d" % (
          sim.var("_lives"), sim.var("_otto_active"),
          sim.var("_px"), sim.var("_frame_no")))
# sair pela direita avanca de nivel e entra pela esquerda
calm(sim)
level0 = sim.var("_level"); comp0 = sim.var("_completed")
sim.poke("_px", 121); sim.poke("_py", 102)
sim.press("P", 1.0); sim.run(4.0); wait_game(sim)
check("saida avanca de nivel", sim.var("_level") == level0 + 1
      and sim.var("_completed") == comp0 + 1
      and sim.var("_game_state") == 2
      and sim.var("_px") == 12 and sim.var("_py") == 102,
      "level=%d px=%d py=%d lives=%d state=%d" % (sim.var("_level"), sim.var("_px"), sim.var("_py"), sim.var("_lives"), sim.var("_game_state")))
# pausa e retomada
sim.press("\n"); sim.run(0.5)
px0, py0 = sim.var("_px"), sim.var("_py")
sim.run(1.0)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_px") == px0 and sim.var("_py") == py0)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# fim de jogo
calm(sim)
sim.poke("_lives", 1)
sim.poke("_px", 20); sim.poke("_py", 30)
sim.press("Q", 2.0); sim.run(4.0)
check("fim de jogo sem vidas", sim.var("_game_state") == 3
      and sim.var("_lives") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "state=%d lives=%d px=%d py=%d paused=%d" % (
          sim.var("_game_state"), sim.var("_lives"),
          sim.var("_px"), sim.var("_py"), sim.var("_paused")))
sim.press("M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e atira
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_robots_alive") == 4)
calm(sim2)
sim2.poke("_px", 64); sim2.poke("_py", 102)
sim2.press("Y", 0.3)
check("joystick esquerda", sim2.var("_fdx") == -1
      and sim2.var("_px") < 64, "px=%d" % sim2.var("_px"))
sim2.poke("_px", 64); sim2.poke("_py", 102)
sim2.press("1", 0.3)
check("joystick direita", sim2.var("_fdx") == 1
      and sim2.var("_px") > 64, "px=%d" % sim2.var("_px"))
sim2.poke("_px", 20); sim2.poke("_py", 102)
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_fdy") == -1
      and sim2.var("_py") < 102, "py=%d" % sim2.var("_py"))
sim2.poke("_px", 20); sim2.poke("_py", 102)
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_fdy") == 1
      and sim2.var("_py") > 102, "py=%d" % sim2.var("_py"))
sim2.poke("_px", 20); sim2.poke("_py", 102)
sim2.press2("I", "1", 0.3)
check("joystick diagonal", sim2.var("_fdx") == 1
      and sim2.var("_fdy") == -1
      and sim2.var("_px") > 20 and sim2.var("_py") < 102)
sim2.press("9", 0.3); sim2.run(0.5)
check("fogo do joystick atira", sim2.var("_shots_fired") >= 1)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
