#!/usr/bin/env python3
"""Smoke test do binario do THE VALLEY num emulador Z80.

Mesmo harness das sequencias anteriores: carrega o binario em
0x0100, entra em 0x0200 (modo gaming/TLOAD do z88dk), simula
as portas do AY-3-8910 e a porta 0x80, dispara o interrupt de
368 Hz e confere a VRAM (0x8000). Tres variantes: CG6 colorida
128x192 (the-valley, porta 0x98), fiel monocromatica RG6/HGR
256x192 (the-valley-mono, porta 0x9E) e blocos SG6 64x48
(the-valley-sg6, porta 0x60; renderizado aqui pelo datasheet do
MC6847, pois o EMU1000 nao renderiza SG6). Variaveis lidas
pelos enderecos do .map. A simulacao do AY impoe a direcao do
registrador 7 (comeca errado de proposito).

Roteiro digitado de verdade na matriz, mesmo nas tres
versoes: titulo, escolha da classe, ajuda, inicio pelo
teclado, movimentos e parede, tesouro, lugar de poder,
encontro e golpe, recuo/magia Sleepit, espectro so com
Psi-Lance, Crispit sem requisito, floresta com saida
bloqueada e liberada, pantano, templo e amuleto, Torre
Negra com escadas e pedra, castelo que restaura, rating,
elmo e vitoria, reencarnacao, morte, pausa, abandono e,
em maquina fresca, inicio e combate pelo joystick.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "the-valley"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/the-valley-sg6-screen.ppm" if SG6 else
    "/tmp/the-valley-mono-screen.ppm" if MONO else
    "/tmp/the-valley-screen.ppm")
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
for name in ("_game_state", "_scenario", "_floor_no",
             "_score", "_hi_score", "_px", "_py", "_facing",
             "_cls", "_combat", "_psi", "_stamina",
             "_treasure", "_experience", "_turns",
             "_amulet", "_stones", "_helm", "_rating",
             "_kills", "_deaths", "_completed", "_paused",
             "_encounters", "_spells_cast", "_retreats",
             "_in_combat", "_mon_kind", "_mon_str",
             "_mon_psi", "_combat_phase", "_castle_prompt",
             "_rating_show", "_reincarnated", "_won",
             "_frame_no", "_cave",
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


def place(sim, cx, cy, facing=0):
    sim.poke("_px", cx * 8 + 4)
    sim.poke("_py", 16 + cy * 8 + 4)
    sim.poke("_facing", facing)


def set_cell(sim, cx, cy, v):
    sim.poke_idx("_cave", cy * 16 + cx, v)


def wait_game(sim):
    for _ in range(60):
        if sim.var("_game_state") == 2 and sim.var("_frame_no") > 3:
            return
        sim.run(0.5)


def trigger_combat(sim):
    for cx in range(3, 13):
        set_cell(sim, cx, 8, 0)
    for cx in range(3, 13):
        if sim.var("_in_combat"):
            break
        place(sim, cx, 8)
        sim.run(0.4)
    return sim.var("_in_combat") == 1


def end_combat_sleep(sim):
    for _ in range(6):
        if not sim.var("_in_combat"):
            return True
        if sim.var("_combat_phase") == 0:
            sim.press("A", 0.3)
        sim.press("S", 0.5); sim.run(0.5)
        sim.press("1", 0.3)
        sim.run(0.5)
    return sim.var("_in_combat") == 0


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
sim.press("1"); sim.run(1.0)
check("tecla 1 escolhe o mago", sim.var("_cls") == 0)
sim.press("P"); sim.run(1.0)
check("P gira a classe", sim.var("_cls") == 1)
sim.press("O"); sim.run(1.0)
check("O volta a classe", sim.var("_cls") == 0)
sim.press("H"); sim.run(1.0)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M"); sim.run(1.0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M"); sim.run(2.0); wait_game(sim)
check("inicio teclado no vale, mago",
      sim.var("_game_state") == 2 and sim.var("_scenario") == 0
      and sim.var("_combat") == 30 and sim.var("_psi") == 90
      and sim.var("_stamina") == 60
      and sim.var("_control_joystick_mode") == 0)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
place(sim, 5, 10)
px0 = sim.var("_px")
sim.run(0.5); sim.press("O", 0.5)
check("O esquerda", sim.var("_px") < px0
      and sim.var("_facing") == 1, "px=%d" % sim.var("_px"))
place(sim, 5, 10)
sim.run(0.5); sim.press("P", 0.5)
check("P direita", sim.var("_px") > px0
      and sim.var("_facing") == 0, "px=%d" % sim.var("_px"))
place(sim, 5, 10)
py0 = sim.var("_py")
sim.press("I", 0.3)
check("I sobe", sim.var("_py") < py0
      and sim.var("_facing") == 2, "py=%d" % sim.var("_py"))
place(sim, 5, 10)
sim.press("Q", 0.3)
check("Q desce", sim.var("_py") > py0
      and sim.var("_facing") == 3, "py=%d" % sim.var("_py"))
place(sim, 1, 1)
sim.press("O", 0.8)
check("parede bloqueia", sim.var("_px") // 8 == 1,
      "px=%d" % sim.var("_px"))
check("caminho seguro sem encontro",
      sim.var("_encounters") == 0)
# tesouro e lugar de poder
set_cell(sim, 5, 9, 2)
place(sim, 5, 9); sim.run(0.6)
check("tesouro coletado", sim.var("_treasure") >= 20,
      "tes=%d" % sim.var("_treasure"))
sim.poke("_stamina", 40)
set_cell(sim, 6, 9, 3)
place(sim, 6, 9); sim.run(0.6)
check("lugar de poder restaura", sim.var("_stamina") == 50
      and sim.var("_combat") == 35,
      "sta=%d com=%d" % (sim.var("_stamina"), sim.var("_combat")))
# encontro fora do caminho e golpe no corpo
check("encontro fora do caminho", trigger_combat(sim),
      "enc=%d" % sim.var("_encounters"))
sim.poke("_combat", 80)
sim.poke("_mon_kind", 0)
sim.poke("_mon_str", 5)
sim.poke("_mon_psi", 0)
sim.poke("_combat_phase", 1)
kills0 = sim.var("_kills")
for _ in range(5):
    if not sim.var("_in_combat"):
        break
    sim.press("B", 0.3); sim.run(0.5)
check("golpe mata e da experiencia",
      sim.var("_in_combat") == 0 and sim.var("_kills") > kills0
      and sim.var("_experience") > 0,
      "exp=%d" % sim.var("_experience"))
# Sleepit encerra o combate
check("segundo encontro", trigger_combat(sim))
sim.poke("_stamina", 60)
spells0 = sim.var("_spells_cast")
check("Sleepit encerra", end_combat_sleep(sim)
      and sim.var("_spells_cast") > spells0
      and sim.var("_stamina") <= 55)
# espectro: golpe fisico sem efeito, Psi-Lance mata
check("terceiro encontro", trigger_combat(sim))
sim.poke("_mon_kind", 10)
sim.poke("_mon_str", 0)
sim.poke("_mon_psi", 30)
sim.poke("_combat_phase", 1)
sim.poke("_psi", 90)
sim.poke("_experience", 2000)
sim.poke("_stamina", 60)
sim.run(1.0)
sim.press("B", 0.5); sim.run(0.5)
check("espectro imune ao golpe",
      sim.var("_in_combat") == 1 and sim.var("_mon_str") == 0)
for _ in range(5):
    if not sim.var("_in_combat"):
        break
    sim.run(0.6)
    sim.press("S", 0.5); sim.run(0.5)
    sim.press("2", 0.5); sim.run(0.5)
check("Psi-Lance mata o espectro",
      sim.var("_in_combat") == 0 and sim.var("_psi") == 70,
      "psi=%d" % sim.var("_psi"))
# Crispit sem experiencia falha
check("quarto encontro", trigger_combat(sim))
sim.poke("_combat_phase", 1)
sim.poke("_psi", 90)
sim.poke("_experience", 0)
sim.poke("_stamina", 60)
sim.press("S", 0.5); sim.run(0.5)
sim.press("3", 0.5); sim.run(0.5)
check("Crispit sem requisito falha",
      sim.var("_in_combat") == 1 and sim.var("_psi") == 90)
check("sai do combate", end_combat_sleep(sim))
# floresta: saida bloqueada antes de 5 turnos, depois livre
place(sim, 4, 4); sim.run(2.0)
check("entra na floresta", sim.var("_scenario") == 1)
place(sim, 8, 0); sim.run(2.0)
check("borda bloqueada cedo", sim.var("_scenario") == 1)
sim.poke("_turns", sim.var("_turns") + 10)
place(sim, 8, 0); sim.run(2.0)
check("borda sai para o vale", sim.var("_scenario") == 0)
# pantano -> templo -> amuleto
place(sim, 11, 4); sim.run(2.0)
check("entra no pantano", sim.var("_scenario") == 2)
place(sim, 7, 9); sim.run(0.6)
place(sim, 8, 9); sim.run(2.0)
check("ilha leva ao templo", sim.var("_scenario") == 4)
place(sim, 8, 3); sim.run(2.0)
check("amuleto de Alarian", sim.var("_amulet") == 1)
sim.poke("_turns", sim.var("_turns") + 10)
place(sim, 1, 18); sim.run(2.0)
check("portal volta ao pantano", sim.var("_scenario") == 2)
sim.poke("_turns", sim.var("_turns") + 10)
place(sim, 8, 0); sim.run(2.0)
check("volta ao vale", sim.var("_scenario") == 0)
# Torre Negra: escadas e primeira pedra no 3o andar
place(sim, 8, 15); sim.run(2.0)
check("entra na Torre Negra", sim.var("_scenario") == 3
      and sim.var("_floor_no") == 1)
place(sim, 14, 1); sim.run(2.0)
check("escada sobe ao 2o andar", sim.var("_floor_no") == 2)
place(sim, 1, 1); sim.run(2.0)
check("escada sobe ao 3o andar", sim.var("_floor_no") == 3)
place(sim, 8, 9); sim.run(2.0)
check("pedra do amuleto", sim.var("_stones") == 1)
place(sim, 1, 18); sim.run(2.0)
place(sim, 14, 18); sim.run(2.0)
check("escadas descem ao terreo", sim.var("_floor_no") == 1)
sim.poke("_turns", sim.var("_turns") + 10)
place(sim, 2, 18); sim.run(2.0)
check("portal da torre sai", sim.var("_scenario") == 0)
# castelo restaura combate/psi
place(sim, 1, 10); sim.run(2.0)
check("castelo oferece opcoes", sim.var("_castle_prompt") == 1)
sim.poke("_combat", 5)
sim.poke("_psi", 5)
sim.press("E", 0.3); sim.run(1.0)
check("reentra restaurado", sim.var("_castle_prompt") == 0
      and sim.var("_combat") == 30 and sim.var("_psi") == 90
      and sim.var("_px") // 8 == 2)
# rating
sim.run(2.0)
sim.press("E", 0.5); sim.run(1.5)
check("E mostra rating", sim.var("_rating_show") == 1)
sim.press("M", 0.3); sim.run(0.8)
check("rating volta ao jogo", sim.var("_rating_show") == 0)
# pausa
sim.press("\n"); sim.run(0.5)
check("ENTER pausa", sim.var("_paused") == 1)
sim.press("\n"); sim.run(0.5)
check("ENTER retoma", sim.var("_paused") == 0)
# elmo + castelo = vitoria
comp0 = sim.var("_completed")
sim.poke("_helm", 1)
place(sim, 14, 10); sim.run(2.5)
check("elmo no castelo vence", sim.var("_game_state") == 3
      and sim.var("_won") == 1
      and sim.var("_completed") == comp0 + 1)
sim.press("M"); sim.run(1.0)
check("vitoria volta ao titulo", sim.var("_game_state") == 0)
# reencarnacao com amuleto cheio, depois morte
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.poke("_amulet", 1)
sim.poke("_stones", 6)
place(sim, 11, 4); sim.run(2.0)
sim.poke("_stamina", 2)
place(sim, 5, 7); sim.run(0.6)
place(sim, 6, 7); sim.run(1.0)
check("amuleto cheio reencarna",
      sim.var("_reincarnated") == 1
      and sim.var("_scenario") == 0
      and sim.var("_game_state") == 2,
      "sta=%d" % sim.var("_stamina"))
place(sim, 11, 4); sim.run(2.0)
deaths0 = sim.var("_deaths")
sim.poke("_stamina", 1)
sim.run(1.0)
place(sim, 5, 7); sim.run(3.0)
check("sem reencarnacao morre", sim.var("_game_state") == 3
      and sim.var("_won") == 0
      and sim.var("_deaths") == deaths0 + 1)
sim.press("M"); sim.run(1.0)
sim.press("M"); sim.run(2.0); wait_game(sim)
sim.press("T"); sim.run(1.0)
check("T abandona para o titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# maquina fresca: fogo do joystick comeca, move e luta
sim2 = Sim()
sim2.run(3.0)
sim2.press("9"); sim2.run(2.0)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_scenario") == 0)
place(sim2, 5, 10)
px0 = sim2.var("_px")
sim2.run(0.5); sim2.press("Y", 0.5)
check("joystick esquerda", sim2.var("_px") < px0)
place(sim2, 5, 10)
sim2.run(0.5); sim2.press("1", 0.5)
check("joystick direita", sim2.var("_px") > px0)
place(sim2, 5, 10)
py0 = sim2.var("_py")
sim2.press("I", 0.3)
check("joystick cima", sim2.var("_py") < py0)
place(sim2, 5, 10)
sim2.press("Q", 0.3)
check("joystick baixo", sim2.var("_py") > py0)
check("encontro no joystick", trigger_combat(sim2))
sim2.poke("_combat", 80)
sim2.poke("_mon_kind", 0)
sim2.poke("_mon_str", 5)
sim2.poke("_mon_psi", 0)
sim2.poke("_combat_phase", 1)
for _ in range(5):
    if not sim2.var("_in_combat"):
        break
    sim2.press("9", 0.3); sim2.run(0.5)
check("fogo golpeia o corpo", sim2.var("_in_combat") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
