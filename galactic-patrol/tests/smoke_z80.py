#!/usr/bin/env python3
"""Smoke test do GALACTIC PATROL num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY e porta $80
simulados, IRQ 368 Hz, matriz digitada de verdade,
mesmo roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro: titulo,
nivel 1-3, ajuda, voo pelo teclado nos 4 sentidos,
pausa, phaser, torpedo, escudo absorvendo, casco e
sistema danificados, reparo automatico, atracagem na
base, limpeza do setor com subida de nivel, fim de
jogo, nova partida e joystick (Q = baixo, fogo =
phaser, baixo+fogo = torpedo). Alienigenas sao
forcados por poke apenas para encurtar a aproximacao;
o combate e jogado de verdade na matriz.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "galactic-patrol"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/galactic-patrol-sg6-screen.ppm" if SG6 else
    "/tmp/galactic-patrol-mono-screen.ppm" if MONO else
    "/tmp/galactic-patrol-screen.ppm")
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
             "_lives", "_level", "_skill", "_kills",
             "_player_x", "_player_y", "_facing",
             "_energy", "_torpedoes", "_shield_on",
             "_shield_hp", "_hull", "_aliens_left",
             "_paused", "_frame_no", "_last_input",
             "_deaths", "_docks", "_repairs",
             "_phas_fired", "_torp_fired", "_games",
             "_msg_id", "_base_x", "_base_y",
             "_torp_alive", "_torp_x", "_torp_y",
             "_alien_alive", "_alien_type", "_alien_x",
             "_alien_y", "_alien_hp", "_meteor_x",
             "_meteor_y", "_damage_sys", "_alien_timer",
             "_repair_timer", "_freeze_timer",
             "_dock_cooldown", "_control_joystick_mode",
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


def clear_aliens(sim):
    for i in range(8):
        sim.poke_idx("_alien_alive", i, 0)
    sim.poke("_alien_timer", 0)
    sim.poke("_freeze_timer", 0)


def hold_until(sim, ch, cond, limit=160):
    line, mask = KEY_POS[ch]
    for _ in range(limit):
        if cond():
            break
        clear_aliens(sim)
        sim.pressed[line] |= mask
        sim.run(0.15)
        sim.pressed[line] = 0
    sim.run(0.2)
    return cond()


def force_alien(sim, typ, x, y, hp, left=2):
    clear_aliens(sim)
    sim.poke_idx("_alien_alive", 0, 1)
    sim.poke_idx("_alien_type", 0, typ)
    sim.poke_idx("_alien_x", 0, x)
    sim.poke_idx("_alien_y", 0, y)
    sim.poke_idx("_alien_hp", 0, hp)
    sim.poke("_aliens_left", left)
    sim.poke("_freeze_timer", 0)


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
sim.press("1", 0.6); sim.run(0.6)
d1 = sim.var("_skill")
sim.press("3", 0.6); sim.run(0.6)
d3 = sim.var("_skill")
sim.press("1", 0.6); sim.run(0.6)
check("nivel selecionavel 1 a 3",
      d1 == 1 and d3 == 3 and sim.var("_skill") == 1,
      "%d/%d/%d" % (d1, d3, sim.var("_skill")))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("inicio teclado: setor, casco/energia cheios",
      sim.var("_game_state") == 2 and sim.var("_hull") == 100
      and sim.var("_energy") == 100
      and sim.var("_torpedoes") == 6
      and sim.var("_aliens_left") == 5
      and sim.var("_player_x") == 2
      and sim.var("_player_y") == 11
      and sim.var("_control_joystick_mode") == 0,
      "estado=%d casco=%d alien=%d x=%d y=%d" % (
          sim.var("_game_state"), sim.var("_hull"),
          sim.var("_aliens_left"), sim.var("_player_x"),
          sim.var("_player_y")))
check("P voa para a direita",
      hold_until(sim, "P", lambda: sim.var("_player_x") >= 6),
      "x=%d" % sim.var("_player_x"))
check("O voa para a esquerda",
      hold_until(sim, "O", lambda: sim.var("_player_x") <= 4),
      "x=%d" % sim.var("_player_x"))
check("I voa para cima",
      hold_until(sim, "I", lambda: sim.var("_player_y") <= 8),
      "y=%d" % sim.var("_player_y"))
check("A voa para baixo",
      hold_until(sim, "A", lambda: sim.var("_player_y") >= 10),
      "y=%d" % sim.var("_player_y"))
sim.press("\n", 0.7); sim.run(0.6)
x0 = sim.var("_player_x")
sim.run(0.8)
check("ENTER pausa e congela", sim.var("_paused") == 1
      and sim.var("_player_x") == x0)
sim.press("\n", 0.7); sim.run(0.6)
check("ENTER retoma", sim.var("_paused") == 0)
# foto de jogo: os 4 tipos forcados na tela
px, py = sim.var("_player_x"), sim.var("_player_y")
for i, (typ, ax, ay) in enumerate(
        [(0, 9, 2), (1, 12, 5), (2, 10, 8), (3, 14, 3)]):
    sim.poke_idx("_alien_alive", i, 1)
    sim.poke_idx("_alien_type", i, typ)
    sim.poke_idx("_alien_x", i, ax)
    sim.poke_idx("_alien_y", i, ay)
    sim.poke_idx("_alien_hp", i, 3)
sim.poke("_aliens_left", 4)
sim.poke("_alien_timer", 1000)
sim.run(1.2)
save_images(sim, PPM, PREVIEW)
check("tela de jogo com cores",
      sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
# phaser abate batedor proximo (forcado)
px, py = sim.var("_player_x"), sim.var("_player_y")
force_alien(sim, 0, px + 2, py, 1)
en0, k0 = sim.var("_energy"), sim.var("_kills")
sim.press("M", 0.6); sim.run(0.6)
check("phaser abate e gasta energia",
      sim.var("_kills") == k0 + 1
      and sim.var("_phas_fired") >= 1
      and sim.var("_energy") < en0
      and sim.var("_score") >= 50,
      "abates=%d en %d->%d sc=%d" % (sim.var("_kills"), en0,
                                     sim.var("_energy"),
                                     sim.var("_score")))
# torpedo reto no rumo (direita) abate cruzador
sim.poke("_facing", 0)
px, py = sim.var("_player_x"), sim.var("_player_y")
for i in range(10):
    sim.poke_idx("_meteor_x", i, 255)
    sim.poke_idx("_meteor_y", i, 255)
force_alien(sim, 1, px + 4, py, 2)
tp0, k0 = sim.var("_torpedoes"), sim.var("_kills")
sim.press(" ", 0.6); sim.run(3.5)
check("torpedo abate e consome o tubo",
      sim.var("_kills") == k0 + 1
      and sim.var("_torp_fired") >= 1
      and sim.var("_torpedoes") == tp0 - 1,
      "abates=%d torp %d->%d" % (sim.var("_kills"), tp0,
                                 sim.var("_torpedoes")))
# escudo ligado absorve o tiro
sim.press("B", 0.6); sim.run(0.6)
check("B liga o escudo", sim.var("_shield_on") == 1)
px, py = sim.var("_player_x"), sim.var("_player_y")
force_alien(sim, 0, px + 1, py, 1)
sh0, hu0 = sim.var("_shield_hp"), sim.var("_hull")
sim.poke("_alien_timer", 1000)
sim.run(0.8)
check("escudo absorve sem dano ao casco",
      sim.var("_shield_hp") < sh0
      and sim.var("_hull") == hu0,
      "escudo %d->%d casco=%d" % (sh0, sim.var("_shield_hp"),
                                  sim.var("_hull")))
# sem escudo: casco e sistema danificados, depois reparo
clear_aliens(sim)
sim.run(1.5)
sim.press("B", 0.6); sim.run(0.6)
px, py = sim.var("_player_x"), sim.var("_player_y")
force_alien(sim, 1, px + 1, py, 2)
hu0 = sim.var("_hull")
sim.poke("_alien_timer", 1000)
sim.run(0.8)
dmg = sum(sim.var_idx("_damage_sys", i) for i in range(4))
check("sem escudo o casco e um sistema sofrem dano",
      sim.var("_hull") < hu0 and dmg >= 1,
      "casco %d->%d dano=%d esc=%d/%d msg=%d" % (hu0, sim.var("_hull"), dmg, sim.var("_shield_on"), sim.var("_shield_hp"), sim.var("_msg_id")))
clear_aliens(sim)
sim.poke("_repair_timer", 1000)
sim.run(0.8)
check("controle de danos repara sozinho",
      sim.var("_repairs") >= 1
      and sum(sim.var_idx("_damage_sys", i)
              for i in range(4)) == dmg - 1,
      "reparos=%d" % sim.var("_repairs"))
# atracagem na base: encostar voando para a esquerda
sim.poke("_hull", 40)
sim.poke("_energy", 30)
sim.poke("_torpedoes", 1)
sim.poke("_dock_cooldown", 0)
for i in range(4):
    sim.poke_idx("_damage_sys", i, 2)
sim.poke("_player_x", 1)
sim.poke("_player_y", 11)
hold_until(sim, "O", lambda: sim.var("_docks") >= 1)
check("base repara, recarrega e rearma",
      sim.var("_docks") >= 1 and sim.var("_energy") == 100
      and sim.var("_torpedoes") >= 4
      and sim.var("_hull") >= 65
      and sum(sim.var_idx("_damage_sys", i)
              for i in range(4)) == 0,
      "en=%d torp=%d casco=%d" % (sim.var("_energy"),
                                  sim.var("_torpedoes"),
                                  sim.var("_hull")))
# limpar o setor sobe o nivel
sim.run(2.0)
px, py = sim.var("_player_x"), sim.var("_player_y")
force_alien(sim, 0, px + 2, py, 1, left=1)
lv0 = sim.var("_level")
sim.press("M", 0.6); sim.run(1.0)
check("setor limpo sobe de nivel com nova onda",
      sim.var("_level") == lv0 + 1
      and sim.var("_aliens_left") > 0,
      "nivel %d->%d alien=%d phas=%d msg=%d x=%d y=%d" % (lv0, sim.var("_level"), sim.var("_aliens_left"), sim.var("_phas_fired"), sim.var("_msg_id"), sim.var("_player_x"), sim.var("_player_y")))
# casco zerado e fim de jogo
sim.poke("_hull", 5)
sim.poke("_shield_on", 0)
sim.poke("_shield_hp", 0)
px, py = sim.var("_player_x"), sim.var("_player_y")
force_alien(sim, 3, px + 1, py, 5)
sim.poke("_alien_timer", 1000)
sim.run(3.5)
check("casco zerado e fim de jogo com patente",
      sim.var("_game_state") == 4 and sim.var("_hull") == 0
      and sim.var("_hi_score") >= sim.var("_score"),
      "estado=%d casco=%d sc=%d recorde=%d abates=%d" % (sim.var("_game_state"), sim.var("_hull"), sim.var("_score"),
                                      sim.var("_hi_score"),
                                      sim.var("_kills")))
for _ in range(6):
    sim.press("M", 0.5); sim.run(0.5)
    if sim.var("_game_state") == 0:
        break
check("fim volta ao titulo", sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(1.2)
check("nova partida", sim.var("_game_state") == 2
      and sim.var("_hull") == 100
      and sim.var("_level") == 1
      and sim.var("_kills") == 0)
sim.press("T", 0.7); sim.run(0.8)
check("T abandona para o titulo", sim.var("_game_state") == 0)

# joystick em maquina fresca (Q e o baixo do joystick 1)
joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(1.2)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_hull") == 100)
check("joystick direita",
      hold_until(joy, "1", lambda: joy.var("_player_x") >= 5),
      "x=%d" % joy.var("_player_x"))
check("joystick esquerda",
      hold_until(joy, "Y", lambda: joy.var("_player_x") <= 3),
      "x=%d" % joy.var("_player_x"))
check("joystick sobe",
      hold_until(joy, "I", lambda: joy.var("_player_y") <= 9),
      "y=%d" % joy.var("_player_y"))
check("joystick desce (Q)",
      hold_until(joy, "Q", lambda: joy.var("_player_y") >= 11),
      "y=%d" % joy.var("_player_y"))
joy.press("9", 0.6); joy.run(0.6)
check("fogo do joystick e phaser",
      joy.var("_phas_fired") >= 1)
joy.press2("Q", "9", 0.6); joy.run(0.8)
check("baixo+fogo do joystick e torpedo",
      joy.var("_torp_fired") >= 1,
      "torp=%d" % joy.var("_torpedoes"))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
