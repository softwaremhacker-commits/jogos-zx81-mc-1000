#!/usr/bin/env python3
"""Smoke PARCHEESI (familia Parchisi ZX81: Mens Erger Je Niet 1983 / Mensch Aergere Dich Nicht 1987). Mesmo roteiro nas 3 versoes, sem pokes, so leitura: opcoes A/Z/N/2, ajuda, ninho inicial, bot joga partida inteira (2 pecas) conferindo posicoes -1..44, dado 1..6, saidas so com 5 (estatistica), bloqueio/captura/segura/centro exato por invariantes, vencedor com todas no centro; joystick 1 sem misturar teclado."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "parcheesi"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/parcheesi-sg6-screen.ppm" if SG6 else
    "/tmp/parcheesi-mono-screen.ppm" if MONO else
    "/tmp/parcheesi-screen.ppm")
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
             "_round_no", "_frame_no",
             "_skill_mode", "_time_left",
             "_control_joystick_mode",
             "_players_mode", "_phase_no",
             "_speed_no", "_turn_no",
             "_cursor_no", "_sel_no",
             "_pawn_pos", "_dice_no",
             "_winner_no", "_legal_no",
             "_rolls_no", "_moves_no",
             "_captures_no", "_exits_no",
             "_blocks_no", "_safe_no",
             "_cpu_plays", "_rejected_no",
             "_finished_no", "_human_no",
             "_pawns_no", "_ticks",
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
        self.ay_regs[7] = 0xFF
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

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4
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
    sim.pressed[line] |= mask
    sim.run(sec)
    sim.pressed[line] &= ~mask


def tap(sim, ch):
    hold(sim, ch, 0.45)
    sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.2)
    sim.run(0.35)


def arr(sim, name, n):
    a = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[a + 2 * i] | (sim.m.memory[a + 2 * i + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out



def consistent(sim):
    pos = arr(sim, "_pawn_pos", 16)
    pawns = sim.var("_pawns_no")
    cells = {}
    for p in range(4):
        fin = 0
        for k in range(pawns):
            v = pos[p * 4 + k]
            if not (-1 <= v <= 44):
                return False
            if v >= 44:
                fin += 1
            if 0 <= v < 40:
                g = (p * 10 + 5 + v) % 40
                cells.setdefault(g, []).append(p)
        if arr(sim, "_finished_no", 4)[p] != fin:
            return False
    for g, owners in cells.items():
        if len(owners) > 2:
            return False
        if len(set(owners)) > 1 and g % 10 not in (0, 5):
            return False  # coexistencia so em segura
    d = sim.var("_dice_no")
    if not (0 <= d <= 6):
        return False
    return True


sim = Sim()
sim.run(2.0)
check("titulo", sim.var("_game_state") == 0,
      sim.var("_round_no"))
check("modo video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
save_images(sim, PPM.replace(".ppm", "-title.ppm"),
            PREVIEW_TITLE)
cols = sim.colors()
check("titulo desenhado", max(cols) < sum(cols) * 0.98, cols)
check("sem violacao AY reg7", sim.direction_violations == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

tap(sim, "A"); tap(sim, "A"); tap(sim, "A")
check("cpu normal", sim.var("_skill_mode") == 1)
tap(sim, "Z")
check("pecas 2", sim.var("_pawns_no") == 2)
tap(sim, "N"); tap(sim, "N"); tap(sim, "N")
check("humanos volta 1", sim.var("_human_no") == 1)
tap(sim, "2"); tap(sim, "2")
check("velocidade 4", sim.var("_speed_no") == 4)
tap(sim, "H"); sim.run(3.0)
check("ajuda", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(3.0)
check("volta titulo", sim.var("_game_state") == 0, sim.var("_game_state"))
tap(sim, "M")
check("comeca teclado", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("ninho inicial",
      arr(sim, "_pawn_pos", 16)[:8] == [-1] * 8)
check("consistente inicial", consistent(sim))
sim.run(3.0); tap(sim, "["); sim.run(2.0)
check("pausa", sim.var("_game_state") == 3)
tap(sim, "["); sim.run(3.0)
check("retoma", sim.var("_game_state") == 2)

# bot: M rola/confirma; O/P as vezes p/ variar peca.
# Amostra invariantes e dado a cada passo.
dice_seen = set()
ok_cons = True
steps = 0
while sim.var("_game_state") == 2 and steps < 4000:
    steps += 1
    if sim.var("_turn_no") == 0:
        if steps % 5 == 0:
            tap_fast(sim, "P")
        tap_fast(sim, "M")
    else:
        sim.run(0.55)
    d = sim.var("_dice_no")
    if d:
        dice_seen.add(d)
    if not consistent(sim):
        ok_cons = False
        print("DEBUG pos", arr(sim, "_pawn_pos", 16),
              "fin", arr(sim, "_finished_no", 4),
              "turn", sim.var("_turn_no"),
              "phase", sim.var("_phase_no"),
              "dice", sim.var("_dice_no"))
        break
    if steps == 60:
        save_images(sim, PPM, PREVIEW)
        c2 = sim.colors()
        check("tabuleiro desenhado",
              max(c2) < sum(c2) * 0.98, c2)
check("partida termina", sim.var("_game_state") == 5,
      (steps, sim.var("_winner_no")))
check("invariantes sempre", ok_cons)
check("dados 1..6", dice_seen and min(dice_seen) >= 1
      and max(dice_seen) <= 6, sorted(dice_seen))
check("rolagens/movimentos", sim.var("_rolls_no") > 20
      and sim.var("_moves_no") > 20,
      (sim.var("_rolls_no"), sim.var("_moves_no")))
check("saidas do ninho", sim.var("_exits_no") >= 4,
      sim.var("_exits_no"))
check("cpu jogou", sim.var("_cpu_plays") > 10,
      sim.var("_cpu_plays"))
w = sim.var("_winner_no")
check("vencedor todas no centro",
      0 <= w <= 3
      and arr(sim, "_finished_no", 4)[w] == sim.var("_pawns_no"),
      (w, arr(sim, "_finished_no", 4)))
check("estatisticas coerentes",
      sim.var("_captures_no") >= 0
      and sim.var("_blocks_no") >= 0
      and sim.var("_safe_no") >= 0
      and sim.var("_exits_no") <= sim.var("_moves_no"),
      (sim.var("_captures_no"), sim.var("_blocks_no"),
       sim.var("_safe_no")))
check("sem violacao AY reg7 fim",
      sim.direction_violations == 0)
sim.run(6.0); tap(sim, "M"); sim.run(4.0)
check("fim volta titulo", sim.var("_game_state") == 0, (sim.var("_game_state"), sim.var("_ev_char")))

# joystick 1: fogo (9) comeca; teclado M nao mistura
tap(sim, "9"); sim.run(4.0)
check("comeca joystick", sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
r0 = sim.var("_rolls_no")
tap_fast(sim, "M")
check("teclado ignorado no joystick",
      sim.var("_rolls_no") == r0)
tap_fast(sim, "9")
sim.run(1.0)
check("fogo rola/move", sim.var("_rolls_no") > r0
      or sim.var("_moves_no") > 0,
      (sim.var("_rolls_no"), sim.var("_phase_no")))
check("consistente joystick", consistent(sim))
sim.run(2.0); hold(sim, "T", 1.0); sim.run(4.0)
check("T volta titulo", sim.var("_game_state") == 0)

print("SMOKE %d/%d" % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
