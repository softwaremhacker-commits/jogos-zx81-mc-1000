#!/usr/bin/env python3
"""Smoke test do MARINE RESCUE (ZX81, 1982; troca declarada do Sabre Wulf, sem edicao ZX81 confirmada): mesmo harness do conjunto, roteiro na matriz nas tres versoes: titulo, ajuda, D nivel 1-5, inicio teclado com oxigenio 60, movimento nas quatro direcoes, arpao abatendo tubarao, tubarao cruzando e renascendo, oxigenio drenando e recarregando no tanque, pegar marinheiro no submarino, entregar no tanque de seguranca, completar nivel subindo, vencer no nivel 5, pausa, X, A, fim por tubarao e por oxigenio, e joystick (fogo comeca, I/Q/Y/1, fogo arpao, fogo+baixo pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "marine-rescue"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/marine-rescue-sg6-screen.ppm" if SG6 else
    "/tmp/marine-rescue-mono-screen.ppm" if MONO else
    "/tmp/marine-rescue-screen.ppm")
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
for name in ("_game_state", "_score", "_level",
             "_start_level", "_diver_x", "_diver_y",
             "_facing", "_oxygen", "_carrying",
             "_rescued", "_sailors_total",
             "_rescued_total", "_pickups",
             "_sharks_shot", "_shots", "_freeze_t",
             "_spawn_t", "_shark_x", "_shark_y",
             "_shark_dir", "_shark_alive",
             "_harp_alive", "_won", "_paused",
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


def wait_until(sim, cond, timeout=12.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def hold_key(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask


def release(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] &= ~mask


def press_until(sim, ch, cond, tries=10):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.5)
        sim.run(0.4)
    return cond()


def combo_pause(sim, want):
    for _ in range(10):
        if sim.var("_paused") == want:
            return True
        hold_key(sim, "9")
        hold_key(sim, "Q")
        sim.run(0.6)
        release(sim, "9")
        release(sim, "Q")
        sim.run(0.6)
    return sim.var("_paused") == want


def pause(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 1)
    return press_until(sim, "P", lambda: sim.var("_paused") == 1)


def resume(sim):
    if sim.var("_control_joystick_mode"):
        return combo_pause(sim, 0)
    return press_until(sim, "P", lambda: sim.var("_paused") == 0)


def poke_arr(sim, name, idx, value):
    addr = symbols[name] + idx * 2
    sim.m.memory[addr] = value & 0xFF
    sim.m.memory[addr + 1] = (value >> 8) & 0xFF


def hold_until(sim, keys, cond, timeout=8.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok



def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def clear_sea(sim):
    for idx in range(6):
        poke_arr(sim, "_shark_alive", idx, 0)
    for idx in range(4):
        poke_arr(sim, "_harp_alive", idx, 0)
    sim.poke("_spawn_t", 9999)
    sim.poke("_freeze_t", 0)
    sim.poke("_oxygen", 60)


def place_diver(sim, x, y):
    sim.poke("_diver_x", x)
    sim.poke("_diver_y", y)


def place_shark(sim, idx, x, y, direction):
    poke_arr(sim, "_shark_x", idx, x)
    poke_arr(sim, "_shark_y", idx, y)
    poke_arr(sim, "_shark_dir", idx, direction)
    poke_arr(sim, "_shark_alive", idx, 1)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo com mar, submarino e nivel 1",
      sim.var("_game_state") == 0
      and sim.var("_start_level") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      "cores=%s" % (sim.colors(),))
save_images(sim, PPM, PREVIEW_TITLE)
press_until(sim, "H", lambda: sim.var("_game_state") == 1)
check("ajuda abre", sim.var("_game_state") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 0)
check("ajuda volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "D", lambda: sim.var("_start_level") == 2)
check("D muda o nivel", sim.var("_start_level") == 2)
press_until(sim, "D", lambda: sim.var("_start_level") == 1,
            tries=30)
check("D gira 1-5 e volta ao nivel 1",
      sim.var("_start_level") == 1)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("teclado comeca: oxigenio 60, 4 marinheiros",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_oxygen") >= 58
      and sim.var("_sailors_total") == 4
      and sim.var("_rescued") == 0
      and sim.var("_score") == 0,
      "o2=%d" % sim.var("_oxygen"))
hold_key(sim, "6")
sim.run(0.5)
release(sim, "6")
hold_key(sim, "M")
sim.run(0.4)
release(sim, "M")
sim.run(0.3)
# congela para o preview sair com o quadro completo
sim.poke("_freeze_t", 9999)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
sim.poke("_freeze_t", 0)
clear_sea(sim)
place_diver(sim, 56, 80)
check("cima (7) sobe",
      hold_until(sim, ["7"],
                 lambda: sim.var("_diver_y") < 72),
      "y=%d" % sim.var("_diver_y"))
place_diver(sim, 56, 80)
check("baixo (6) desce",
      hold_until(sim, ["6"],
                 lambda: sim.var("_diver_y") > 88),
      "y=%d" % sim.var("_diver_y"))
place_diver(sim, 56, 80)
check("esquerda (5) desloca",
      hold_until(sim, ["5"],
                 lambda: sim.var("_diver_x") < 48),
      "x=%d" % sim.var("_diver_x"))
place_diver(sim, 56, 80)
check("direita (8) desloca",
      hold_until(sim, ["8"],
                 lambda: sim.var("_diver_x") > 64),
      "x=%d" % sim.var("_diver_x"))
clear_sea(sim)
place_diver(sim, 20, 80)
sim.poke("_facing", 1)
place_shark(sim, 0, 60, 80, 1)
check("arpao abate tubarao e pontua",
      hold_until(sim, ["M"],
                 lambda: sim.var("_sharks_shot") == 1),
      "shots=%d score=%d" % (sim.var("_shots"),
                             sim.var("_score")))
clear_sea(sim)
place_diver(sim, 20, 42)
place_shark(sim, 0, 60, 80, 1)
sx = arr(sim, "_shark_x", 0)
check("tubarao cruza a agua",
      wait_until(sim,
                 lambda: arr(sim, "_shark_x", 0) > sx + 6,
                 8.0),
      "x=%d" % arr(sim, "_shark_x", 0))
clear_sea(sim)
sim.poke("_spawn_t", 2)
check("tubarao abatido renasce",
      wait_until(sim,
                 lambda: any(arr(sim, "_shark_alive", i)
                             for i in range(6)), 8.0))
clear_sea(sim)
place_diver(sim, 20, 42)
sim.poke("_oxygen", 30)
check("oxigenio diminui",
      wait_until(sim, lambda: sim.var("_oxygen") < 30, 8.0),
      "o2=%d" % sim.var("_oxygen"))
clear_sea(sim)
sim.poke("_oxygen", 10)
place_diver(sim, 106, 92)
check("tanque de oxigenio recarrega a 60",
      wait_until(sim, lambda: sim.var("_oxygen") == 60, 8.0),
      "o2=%d" % sim.var("_oxygen"))
clear_sea(sim)
sim.poke("_carrying", 0)
sim.poke("_rescued", 0)
place_diver(sim, 62, 124)
check("entrar no submarino pega marinheiro",
      wait_until(sim, lambda: sim.var("_carrying") == 1, 8.0),
      "pickups=%d" % sim.var("_pickups"))
clear_sea(sim)
place_diver(sim, 10, 42)
check("tanque de seguranca recebe o marinheiro",
      wait_until(sim, lambda: sim.var("_rescued") == 1
                 and sim.var("_carrying") == 0, 8.0),
      "score=%d" % sim.var("_score"))
clear_sea(sim)
sim.poke("_level", 1)
sim.poke("_sailors_total", 4)
sim.poke("_rescued", 3)
sim.poke("_carrying", 1)
place_diver(sim, 10, 42)
check("resgatar todos completa o nivel e sobe",
      wait_until(sim, lambda: sim.var("_level") == 2
                 and sim.var("_rescued") == 0
                 and sim.var("_sailors_total") == 5, 8.0),
      "level=%d score=%d" % (sim.var("_level"),
                             sim.var("_score")))
sim.run(2.5)
clear_sea(sim)
sim.poke("_level", 5)
sim.poke("_sailors_total", 8)
sim.poke("_rescued", 7)
sim.poke("_carrying", 1)
place_diver(sim, 10, 42)
check("completar o nivel 5 vence o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3
                 and sim.var("_won") == 1, 8.0),
      "state=%d won=%d" % (sim.var("_game_state"),
                           sim.var("_won")))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M joga de novo",
      sim.var("_game_state") == 2
      and sim.var("_level") == 1
      and sim.var("_score") == 0
      and sim.var("_oxygen") >= 58)
pause(sim)
fr = sim.var("_frame_no")
sim.run(1.2)
check("P pausa e congela",
      sim.var("_paused") == 1 and sim.var("_frame_no") == fr)
resume(sim)
check("P retoma", sim.var("_paused") == 0)
press_until(sim, "X", lambda: sim.var("_game_state") == 0)
check("X volta ao titulo", sim.var("_game_state") == 0)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
press_until(sim, "A", lambda: sim.var("_game_state") == 3)
check("A encerra", sim.var("_game_state") == 3)
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
clear_sea(sim)
place_diver(sim, 40, 80)
place_shark(sim, 0, 42, 80, 1)
check("tocar num tubarao encerra o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3
                 and sim.var("_won") == 0, 8.0),
      "state=%d" % sim.var("_game_state"))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
clear_sea(sim)
place_diver(sim, 40, 42)
sim.poke("_oxygen", 1)
check("ficar sem oxigenio encerra o jogo",
      wait_until(sim, lambda: sim.var("_game_state") == 3
                 and sim.var("_won") == 0, 8.0),
      "state=%d o2=%d" % (sim.var("_game_state"),
                          sim.var("_oxygen")))
press_until(sim, "M", lambda: sim.var("_game_state") == 2)
check("M recomeca apos o fim",
      sim.var("_game_state") == 2
      and sim.var("_oxygen") >= 58)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(3.0)
press_until(sim2, "9", lambda: sim2.var("_game_state") == 2)
check("fogo comeca no modo joystick",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_oxygen") >= 58)
clear_sea(sim2)
place_diver(sim2, 56, 80)
check("joystick cima (I) sobe",
      hold_until(sim2, ["I"],
                 lambda: sim2.var("_diver_y") < 72),
      "y=%d" % sim2.var("_diver_y"))
place_diver(sim2, 56, 80)
check("joystick baixo (Q) desce",
      hold_until(sim2, ["Q"],
                 lambda: sim2.var("_diver_y") > 88),
      "y=%d" % sim2.var("_diver_y"))
place_diver(sim2, 56, 80)
check("joystick esquerda (Y) desloca",
      hold_until(sim2, ["Y"],
                 lambda: sim2.var("_diver_x") < 48),
      "x=%d" % sim2.var("_diver_x"))
place_diver(sim2, 56, 80)
check("joystick direita (1) desloca",
      hold_until(sim2, ["1"],
                 lambda: sim2.var("_diver_x") > 64),
      "x=%d" % sim2.var("_diver_x"))
clear_sea(sim2)
place_diver(sim2, 20, 80)
sim2.poke("_facing", 1)
place_shark(sim2, 0, 60, 80, 1)
check("joystick fogo dispara o arpao",
      hold_until(sim2, ["9"],
                 lambda: sim2.var("_sharks_shot") >= 1),
      "shots=%d" % sim2.var("_shots"))
pause(sim2)
check("fogo+baixo pausa", sim2.var("_paused") == 1)
resume(sim2)
check("fogo+baixo retoma", sim2.var("_paused") == 0)
check("joystick sem violacao de direcao do AY",
      sim2.direction_violations == 0,
      str(sim2.direction_violations))

print("SMOKE TEST:", "OK" if all(checks) else "FALHOU",
      "(%d/%d verificacoes)" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
