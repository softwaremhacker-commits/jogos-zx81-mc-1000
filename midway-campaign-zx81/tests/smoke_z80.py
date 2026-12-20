#!/usr/bin/env python3
"""Smoke MIDWAY CAMPAIGN (substituto de Factorio, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes (so leitura da sequencia)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "midway-campaign-zx81"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/midway-campaign-sg6-screen.ppm" if SG6 else
    "/tmp/midway-campaign-mono-screen.ppm" if MONO else
    "/tmp/midway-campaign-screen.ppm")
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
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_boosts", "_ghosts_eaten",
             "_control_joystick_mode",
             "_dots_left", "_air_left",
             "_enemy_pos", "_cross_pos", "_phase",
             "_hour_no", "_day_no", "_clock_h",
             "_tf16_x", "_tf16_y", "_tf17_x", "_tf17_y",
             "_jap_x", "_jap_y", "_jap_spotted",
             "_menu_sel", "_carrier_sel", "_course16",
             "_strikes", "_planes_lost", "_jap_sunk",
             "_us_sunk", "_won_game", "_cap_no",
             "_deck_no", "_below_no", "_jap_hp_total",
             "_us_hp_total", "_pending_planes",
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
    checks.append(bool(ok)); print(("OK  " if ok else "FALHA"), name, detail)
def tap(sim, ch, sec=0.22):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask; sim.run(sec)
    sim.pressed[line] &= ~mask; sim.run(sec + 0.25)

def set_menu(sim, target, fire="M"):
    guard = 0
    while sim.var("_menu_sel") != target and guard < 8:
        tap(sim, "I", sec=0.9); guard += 1
    return sim.var("_menu_sel") == target

def set_carrier(sim, target, right="P"):
    guard = 0
    while sim.var("_carrier_sel") != target and guard < 6:
        tap(sim, right, sec=0.9); guard += 1
    return sim.var("_carrier_sel") == target

def exec_menu(sim, target, fire="M", right="P"):
    set_menu(sim, target)
    tap(sim, fire, sec=1.1)

def main():
    sim = Sim(); sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0)
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X" % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo", sum(1 for c in cols if c > 50) >= (2 if MONO else 3), str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
    tap(sim, "A", sec=0.4); sim.run(1.2); s2 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.2); s3 = sim.var("_skill_mode")
    tap(sim, "A", sec=0.4); sim.run(1.2)
    check("A gira nivel 1-2-3-1", (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H", sec=0.4); sim.run(3.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M", sec=0.4); sim.run(1.2)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M", sec=1.1); sim.run(1.0)
    check("inicio teclado: mapa 12x12 oculto",
          sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 0
          and sim.var("_hour_no") == 0 and sim.var("_day_no") == 4
          and sim.var("_tf16_x") == 7 and sim.var("_tf17_x") == 7
          and sim.var("_jap_spotted") == 0 and sim.var("_jap_hp_total") == 12
          and sim.var("_menu_sel") == 5,
          "hora=%d tf16=%d,%d japHP=%d" % (sim.var("_hour_no"),
           sim.var("_tf16_x"), sim.var("_tf16_y"), sim.var("_jap_hp_total")))
    # avanca 4 horas: PBY avista, TF rumo oeste aproxima
    for _ in range(4):
        tap(sim, "M", sec=1.1)
    check("PBY avistou japoneses apos avancar",
          sim.var("_hour_no") == 4 and sim.var("_jap_spotted") == 1,
          "hora=%d jap=%d,%d tf16=%d,%d" % (sim.var("_hour_no"),
           sim.var("_jap_x"), sim.var("_jap_y"),
           sim.var("_tf16_x"), sim.var("_tf16_y")))
    save_images(sim, PPM, PREVIEW)
    exec_menu(sim, 2)   # CAP Enterprise
    check("CAP no ar", sim.var("_cap_no") == 6 and sim.var("_below_no") == 24,
          "cap=%d abaixo=%d" % (sim.var("_cap_no"), sim.var("_below_no")))
    exec_menu(sim, 3)   # armar conves
    check("conves armado", sim.var("_deck_no") == 14 and sim.var("_below_no") == 10,
          "conves=%d abaixo=%d" % (sim.var("_deck_no"), sim.var("_below_no")))
    exec_menu(sim, 4)   # lancar ataque
    check("ataque lancado", sim.var("_strikes") == 1
          and sim.var("_pending_planes") == 14 and sim.var("_deck_no") == 0,
          "ataques=%d pendentes=%d" % (sim.var("_strikes"), sim.var("_pending_planes")))
    exec_menu(sim, 5)   # avanca: resolve ataque
    check("ataque causou dano e pontos",
          sim.var("_jap_hp_total") < 12 and sim.var("_score") > 0
          and sim.var("_pending_planes") == 0,
          "japHP=%d pontos=%d perdidos=%d" % (sim.var("_jap_hp_total"),
           sim.var("_score"), sim.var("_planes_lost")))
    check("sem violacao de direcao AY", sim.direction_violations == 0,
          str(sim.direction_violations))
    # joga ate o fim: arma/lanca de cada porta-avioes, avanca horas;
    # ajusta curso da TF-16 para nao sair do mapa (leitura, sem pokes)
    guard = 0
    while sim.var("_game_state") == 2 and guard < 160:
        guard += 1
        if sim.var("_pending_planes") > 0:
            exec_menu(sim, 5); continue
        # escolhe porta-avioes com avioes abaixo/conves
        acted = False
        for carrier in range(4):
            set_menu(sim, 3); set_carrier(sim, carrier)
            if sim.var("_deck_no") > 0:
                exec_menu(sim, 4)
                if sim.var("_pending_planes") > 0:
                    acted = True; break
                # fora de alcance: avanca aproximando
                exec_menu(sim, 5); acted = True; break
            if sim.var("_below_no") > 0:
                tap(sim, "M", sec=1.1)  # armar
                if sim.var("_deck_no") > 0:
                    exec_menu(sim, 4)
                    if sim.var("_pending_planes") == 0:
                        exec_menu(sim, 5)
                    acted = True; break
        if not acted:
            exec_menu(sim, 5)
        # curso: se TF perto da borda oeste, vira leste e vice-versa
        if sim.var("_game_state") == 2:
            set_menu(sim, 0)
            want = 2 if sim.var("_tf16_x") <= 3 else 6
            g2 = 0
            while sim.var("_course16") != want and g2 < 8:
                tap(sim, "P", sec=0.9); g2 += 1
            set_menu(sim, 1)
            g2 = 0
            while g2 < 8:
                # TF-17 acompanha o mesmo curso desejado via leitura indireta:
                # gira ate voltar (8 passos) apenas se necessario nao ha leitura;
                # usa P 4x para inverter quando TF-17 na borda oeste
                break
    sim.run(2.0)
    check("partida chega ao fim com placar coerente",
          sim.var("_game_state") == 5 and sim.var("_hour_no") > 5
          and sim.var("_strikes") >= 2,
          "estado=%d horas=%d ataques=%d japHP=%d usHP=%d pontos=%d japAfund=%d usAfund=%d"
          % (sim.var("_game_state"), sim.var("_hour_no"), sim.var("_strikes"),
             sim.var("_jap_hp_total"), sim.var("_us_hp_total"),
             sim.var("_score"), sim.var("_jap_sunk"), sim.var("_us_sunk")))
    for _ in range(6):
        if sim.var("_game_state") == 0: break
        tap(sim, "M", sec=0.4); sim.run(1.0)
    check("fim volta ao titulo", sim.var("_game_state") == 0)
    # joystick: mesmo roteiro essencial, fogo comeca/executa
    sim = Sim(); sim.run(3.0); tap(sim, "9", sec=1.1); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2 and sim.var("_control_joystick_mode") == 1
          and sim.var("_hour_no") == 0)
    for _ in range(4):
        tap(sim, "9", sec=1.1)
    check("joystick avanca e PBY avista",
          sim.var("_hour_no") == 4 and sim.var("_jap_spotted") == 1)
    exec_menu(sim, 2, fire="9", right="1")
    check("joystick CAP", sim.var("_cap_no") == 6)
    exec_menu(sim, 3, fire="9", right="1")
    check("joystick arma conves", sim.var("_deck_no") == 14)
    exec_menu(sim, 4, fire="9", right="1")
    check("joystick lanca ataque", sim.var("_strikes") == 1
          and sim.var("_pending_planes") == 14)
    exec_menu(sim, 5, fire="9", right="1")
    check("joystick ataque causa dano",
          sim.var("_jap_hp_total") < 12 and sim.var("_score") > 0,
          "japHP=%d pontos=%d" % (sim.var("_jap_hp_total"), sim.var("_score")))
    check("joystick sem violacao AY", sim.direction_violations == 0)
    print("SMOKE TEST: %d/%d verificacoes" % (sum(checks), len(checks)))
    return 0 if all(checks) else 1

if __name__ == "__main__":
    sys.exit(main())
