#!/usr/bin/env python3
"""Smoke KLUDO (substituto de Hades, sem edicao ZX81). Mesmo harness do conjunto: matriz simulada, mesmo roteiro nas 3 versoes, jogando de verdade sem pokes: ajuda, pausa, caderno, sugestao com carta mostrada, campanha de deducao pelo caderno ate acusar o trio certo e vencer, titulo e joystick completo (Q = baixo)."""
import os
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "kludo"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
TMP = os.environ.get("SMOKE_TMP", "/tmp")
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    TMP + "/kludo-sg6-screen.ppm" if SG6 else
    TMP + "/kludo-mono-screen.ppm" if MONO else
    TMP + "/kludo-screen.ppm")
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
for name in ("_game_state", "_phase", "_cursor",
             "_sel_s", "_sel_w", "_sel_r",
             "_accuse_mode", "_turns",
             "_suggestions", "_cpu_suggestions",
             "_known_count", "_cpu_known_count",
             "_shown_card", "_cpu_shown_card",
             "_nb_page", "_won", "_score",
             "_end_reason", "_known",
             "_paused", "_frame_no", "_demo_t",
             "_control_joystick_mode",
             "_frame_wait", "_ticks", "__BSS_END_head"):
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


def tap_until(sim, ch, cond, tries=12):
    for _ in range(tries):
        if cond():
            return True
        sim.press(ch, 0.25)
        sim.run(0.25)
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


def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def hold_until(sim, keys, cond, timeout=8.0):
    for ch in keys:
        hold_key(sim, ch)
    ok = wait_until(sim, cond, timeout)
    for ch in keys:
        release(sim, ch)
    sim.run(0.15)
    return ok


def tap(sim, ch):
    # SG6 redesenha mais devagar (blocos): toque mais longo,
    # mesmo roteiro nas tres versoes
    d = 0.6 if SG6 else 0.25
    if SG6:
        sim.run(0.5)   # deixa o redesenho SG6 terminar
    sim.press(ch, d)
    sim.run(d)







def idle_snapshot(sim):
    # avanca em passos finos ate o PC entrar no frame_wait:
    # nesse ponto o desenho do quadro ja terminou (importa
    # no SG6, que desenha devagar elemento a elemento)
    fw = symbols["_frame_wait"]
    for _ in range(40000):
        sim.m.ticks_to_stop = 3000
        sim.m.run()
        if fw <= sim.m.pc < fw + 0x60:
            sim.m.on_handle_active_int()
            return True
        sim.m.on_handle_active_int()
    return False


def go(sim, ch, cond):
    return press_until(sim, ch, cond, tries=14)





def known(i):
    return arr(sim, "_known", i)


def unknowns(cat):
    base = (0, 6, 12)[cat]
    size = 9 if cat == 2 else 6
    return [i for i in range(size) if not known(base + i)]


def move_cursor(target, items, down="6", up="7"):
    for _ in range(24):
        cur = sim.var("_cursor")
        if cur == target:
            return True
        tap(sim, down if (target - cur) % items <= items // 2
            else up)
    return sim.var("_cursor") == target


def confirm(key, cond):
    return tap_until(sim, key, cond, tries=14)


def select_trio(s, w, r, down, up, ok_key):
    """escolhe suspeito/arma/comodo nas tres listas"""
    if not move_cursor(s, 8, down, up):
        return False
    if not confirm(ok_key, lambda: sim.var("_phase") == 1):
        return False
    if not move_cursor(w, 6, down, up):
        return False
    if not confirm(ok_key, lambda: sim.var("_phase") == 2):
        return False
    if not move_cursor(r, 9, down, up):
        return False
    return tap_until(sim, ok_key,
                     lambda: sim.var("_phase") == 3
                     or sim.var("_game_state") == 3,
                     tries=14)


sim = Sim()
sim.run(2.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0)
cols = sim.colors()
check("titulo desenhado", sum(1 for c in cols if c > 50) >= 2,
      str(cols))
sim.run(1.0)
idle_snapshot(sim)
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)

check("ajuda", go(sim, "H",
      lambda: sim.var("_game_state") == 1))
check("volta ao titulo", go(sim, "M",
      lambda: sim.var("_game_state") == 0))

check("inicio teclado",
      go(sim, "M", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 0))
sim.run(0.8)
check("9 cartas na mao", sim.var("_known_count") == 9,
      "conhecidas=%d" % sim.var("_known_count"))
check("turno 1, fase suspeito",
      sim.var("_turns") == 1 and sim.var("_phase") == 0)
check("desconhecidos 12 no total",
      len(unknowns(0)) + len(unknowns(1))
      + len(unknowns(2)) == 12,
      "%d/%d/%d" % (len(unknowns(0)), len(unknowns(1)),
                    len(unknowns(2))))

check("pausa P", pause(sim))
check("retoma P", resume(sim))

check("6 desce o cursor",
      tap_until(sim, "6", lambda: sim.var("_cursor") == 1))
check("7 sobe o cursor",
      tap_until(sim, "7", lambda: sim.var("_cursor") == 0))

# caderno: cursor 7, 8 abre, 8 vira paginas, 5 sai
check("cursor no CADERNO", move_cursor(7, 8))
check("8 abre o caderno",
      confirm("8", lambda: sim.var("_phase") == 5
              and sim.var("_nb_page") == 0))
check("8 pagina armas",
      confirm("8", lambda: sim.var("_nb_page") == 1))
check("8 pagina comodos",
      confirm("8", lambda: sim.var("_nb_page") == 2))
check("5 sai do caderno",
      confirm("5", lambda: sim.var("_phase") == 0))

# alterna acusacao no cursor 6
check("cursor no ACUSAR", move_cursor(6, 8))
check("8 liga ACUSAR:SIM",
      confirm("8", lambda: sim.var("_accuse_mode") == 1))
check("8 volta ACUSAR:NAO",
      confirm("8", lambda: sim.var("_accuse_mode") == 0))

idle_snapshot(sim)
save_images(sim, PPM, PREVIEW)

# campanha de deducao: sugere sempre o primeiro trio
# ainda em aberto do caderno; quando resta 1 de cada,
# acusa esse trio e vence (sem pokes, so o caderno)
won_game = False
saw_shown = False
saw_cpu = False
for _ in range(16):
    if sim.var("_game_state") == 3:
        break
    us, uw, ur = unknowns(0), unknowns(1), unknowns(2)
    print("  turno", sim.var("_turns"),
          "em aberto", len(us), len(uw), len(ur),
          "conhecidas", sim.var("_known_count"))
    if len(us) == 1 and len(uw) == 1 and len(ur) == 1:
        if not move_cursor(6, 8):
            break
        if not confirm("8",
                       lambda: sim.var("_accuse_mode") == 1):
            break
        if not select_trio(us[0], uw[0], ur[0],
                           "6", "7", "8"):
            break
        break
    before = sim.var("_suggestions")
    if not select_trio(us[0], uw[0], ur[0], "6", "7", "8"):
        break
    if sim.var("_suggestions") != before + 1:
        break
    if sim.var("_shown_card") >= 0:
        saw_shown = True
        if not known(sim.var("_shown_card")):
            break
    # M continua: vez da CPU sugerir
    if not confirm("M", lambda: sim.var("_phase") == 4
                   or sim.var("_game_state") == 3):
        break
    if sim.var("_game_state") == 3:
        break
    if sim.var("_cpu_suggestions") >= 1:
        saw_cpu = True
    # 8 continua: proximo turno
    t = sim.var("_turns")
    if not confirm("8", lambda: sim.var("_phase") == 0
                   and sim.var("_turns") == t + 1):
        break
check("CPU mostrou carta em alguma sugestao", saw_shown)
check("CPU sugeriu nos turnos dela", saw_cpu,
      "cpu=%d" % sim.var("_cpu_suggestions"))
check("acusacao certa vence",
      sim.var("_game_state") == 3 and sim.var("_won") == 1
      and sim.var("_end_reason") == 0,
      "estado=%d venceu=%d" % (sim.var("_game_state"),
                               sim.var("_won")))
check("pontos da vitoria", sim.var("_score") >= 100,
      "pontos=%d turnos=%d" % (sim.var("_score"),
                               sim.var("_turns")))
check("caderno fechou em 18 eliminadas",
      sim.var("_known_count") == 18,
      "conhecidas=%d" % sim.var("_known_count"))

check("M volta ao titulo",
      go(sim, "M", lambda: sim.var("_game_state") == 0))

# joystick: fogo comeca, Q desce, I sobe, fogo escolhe,
# Y volta, fogo continua, fogo+baixo pausa
check("inicio joystick",
      go(sim, "9", lambda: sim.var("_game_state") == 2
         and sim.var("_control_joystick_mode") == 1))
sim.run(0.5)
check("9 cartas (joystick)", sim.var("_known_count") == 9)
check("Q desce o cursor (baixo joy1)",
      tap_until(sim, "Q", lambda: sim.var("_cursor") == 1))
check("I sobe o cursor",
      tap_until(sim, "I", lambda: sim.var("_cursor") == 0))
check("cursor no CADERNO (joy)", move_cursor(7, 8, "Q", "I"))
check("fogo abre o caderno",
      confirm("9", lambda: sim.var("_phase") == 5))
check("fogo vira pagina",
      confirm("9", lambda: sim.var("_nb_page") == 1))
check("Y sai do caderno",
      confirm("Y", lambda: sim.var("_phase") == 0))
check("cursor no ACUSAR (joy)", move_cursor(6, 8, "Q", "I"))
check("fogo liga ACUSAR:SIM",
      confirm("9", lambda: sim.var("_accuse_mode") == 1))
check("fogo volta ACUSAR:NAO",
      confirm("9", lambda: sim.var("_accuse_mode") == 0))
us, uw, ur = unknowns(0), unknowns(1), unknowns(2)
check("sugestao completa no joystick",
      select_trio(us[0], uw[0], ur[0], "Q", "I", "1")
      and sim.var("_suggestions") == 1,
      "fase=%d" % sim.var("_phase"))
check("fogo continua p/ vez da CPU",
      confirm("9", lambda: sim.var("_phase") == 4
              or sim.var("_game_state") == 3))
check("fogo continua p/ turno 2",
      confirm("9", lambda: sim.var("_phase") == 0
              and sim.var("_turns") == 2))
check("fogo+baixo pausa", pause(sim))
check("fogo+baixo retoma", resume(sim))

check("sem violacao de direcao AY",
      sim.direction_violations == 0,
      str(sim.direction_violations))

failed = checks.count(False)
print("SMOKE TEST:", "OK" if failed == 0 else
      "FALHOU (%d de %d)" % (failed, len(checks)),
      BIN, "checks=%d" % len(checks))
sys.exit(1 if failed else 0)
