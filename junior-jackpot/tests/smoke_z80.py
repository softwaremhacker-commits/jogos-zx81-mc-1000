#!/usr/bin/env python3
"""Smoke JUNIOR JACKPOT (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "junior-jackpot"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/junior-jackpot-sg6-screen.ppm" if SG6 else
    "/tmp/junior-jackpot-mono-screen.ppm" if MONO else
    "/tmp/junior-jackpot-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_level_no","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_view_left","_cursor_x","_cursor_y","_last_result","_ev_char","_sel_on","_sel_x","_sel_y","_ticks","_move_cool","_grid","_fire_prev","_hud_dirty","__BSS_END_head"):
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def until(sim, var, target, key, limit=30):
    for _ in range(limit):
        if sim.var(var) == target:
            return True
        tap_fast(sim, key)
    return sim.var(var) == target



def tap_move(sim, ch):
    hold(sim, ch, 0.12)
    sim.run(0.3)

def press_until(sim, key, var, target, n=12):
    for _ in range(n):
        if sim.var(var) == target:
            return True
        tap(sim, key)
    return sim.var(var) == target

def wait_phase(sim, t, limit=60):
    for _ in range(limit):
        if sim.var("_phase_no") == t:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == t


def pat(sim, i):
    return sim.m.memory[symbols["_pat"] + i]
def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def inv(sim, name, i):
    return sim.m.memory[symbols[name] + i]


def grid(sim, x, y):
    return sim.m.memory[symbols["_grid"] + y * 16 + x]



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def set_dir(sim, want, joy=False):
    keys = KEYS_JOY if joy else KEYS_KB
    for d, k in keys.items():
        set_key(sim, k, d == want)


def reels(sim):
    return (pat(sim, 0), pat(sim, 1), pat(sim, 2))


def stop_at(sim, want, joy=False):
    """Para o rolo atual quando ele mostra
    o valor pedido. Sem pokes: le pat e
    aperta fogo no numero visto."""
    keys = KEYS_JOY if joy else KEYS_KB
    idx = pat(sim, 3)
    if idx > 2:
        return False
    for _ in range(900):
        if sim.var("_phase_no") != 1:
            return False
        if pat(sim, 3) != idx:
            return True
        if sim.var("_fire_prev") != 0:
            # espera o jogo registrar a
            # soltura do fogo anterior
            sim.run(0.02)
            continue
        if pat(sim, idx) == want:
            set_key(sim, keys["F"], True)
            for _ in range(20):
                sim.run(0.02)
                if pat(sim, 3) != idx:
                    break
            set_key(sim, keys["F"], False)
            sim.run(0.15)
            if pat(sim, 3) != idx:
                return True
            # aperto perdido: espera o
            # valor voltar e tenta de novo
            sim.run(0.2)
            continue
        sim.run(0.02)
    return False


def play_round(sim, kind, joy=False):
    """kind: trio, par, sequencia, nada.
    Espera a fase de giro e para os tres
    rolos nos valores escolhidos."""
    if not wait_phase(sim, 1, 40):
        return False
    maxv = pat(sim, 7)
    if kind == "trio":
        vals = (2, 2, 2)
    elif kind == "par":
        vals = (3, 3, 5 if maxv >= 5 else 1)
    elif kind == "sequencia":
        vals = (2, 3, 4)
    else:
        # sem par e sem sequencia
        vals = (1, 3, 5 if maxv >= 5 else 4)
    ok = True
    for v in vals:
        if not stop_at(sim, v, joy):
            ok = False
            break
    if not (ok and reels(sim) == vals):
        print("PLAY_ROUND FALHA", kind, "rolos", reels(sim), "pat", [pat(sim,j) for j in range(16)], "fase", sim.var("_phase_no"), "tempo", sim.var("_time_left"), "fichas", sim.var("_lives_no"))
    return ok and reels(sim) == vals


def pilot(sim, joy=False, target=None, save_at=None):
    """Ganha premios (trio/par alternados)
    ate a cota."""
    if target is None:
        target = sim.var("_nsym_no")
    saved = False
    sim.reel_seen = False
    for _ in range(40):
        if pat(sim, 10):
            sim.reel_seen = True
        if sim.var("_matches_no") >= target:
            sim.run(0.6)
            return True
        if sim.var("_lives_no") <= 0 \
                and sim.var("_phase_no") == 2:
            return False
        if save_at is not None and not saved \
                and sim.var("_matches_no") >= 2:
            # preview no resultado, com os
            # rolos parados e desenho pronto
            if sim.var("_phase_no") == 2:
                sim.run(0.5)
                for _ in range(40):
                    if sim.var("_hud_dirty") == 0:
                        break
                    sim.run(0.02)
                save_images(sim, PPM, PREVIEW)
                print("PREVIEW pat",
                      [pat(sim, j) for j in range(16)],
                      "rolos", reels(sim),
                      "colors", sim.colors())
                saved = True
            continue
        kind = "trio" if sim.var("_matches_no") % 2 == 0 \
            else "par"
        if not play_round(sim, kind, joy):
            sim.run(0.3)
    return sim.var("_matches_no") >= target


def set_aposta(sim, want, joy=False):
    """Ajusta a aposta com direita/esquerda
    na fase de preparo ou de resultado."""
    keys = KEYS_JOY if joy else KEYS_KB
    for _ in range(12):
        if pat(sim, 5) == want:
            return True
        key = keys["R"] if pat(sim, 5) < want \
            else keys["L"]
        hold(sim, key, 0.12)
        sim.run(0.35)
    return pat(sim, 5) == want


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 23001", sim.var("_round_no") == 23001)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, "/tmp/junior-jackpot-title.ppm", PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 premios", sim.var("_nsym_no") == 6)
check("8 fichas normal", sim.var("_lives_no") == 8)
check("rolos visiveis", pat(sim, 10) == 1
      and inv(sim, "_inv_on", 0) == 1
      and inv(sim, "_inv_on", 3) == 1)
check("numeros 1 a 6 normal", pat(sim, 7) == 6
      and all(1 <= v <= 6 for v in reels(sim)),
      str(reels(sim)))
check("aposta inicial 1", pat(sim, 5) == 1)
check("aposta sobe com P", set_aposta(sim, 2))
check("aposta desce com O", set_aposta(sim, 1))
check("giro comeca", wait_phase(sim, 1, 40))
check("ficha cobrada", sim.var("_lives_no") == 7)
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado", pat(sim, 4) == 0
      and pat(sim, 3) == 0 and pat(sim, 14) == 0)
set_key(sim, "A", True); sim.run(0.5)
check("A freia o giro", pat(sim, 14) == 1)
set_key(sim, "A", False); sim.run(0.3)
set_key(sim, "Z", True); sim.run(0.5)
check("Z acelera o giro", pat(sim, 14) == 2)
set_key(sim, "Z", False); sim.run(0.3)
check("ritmo normal de novo", pat(sim, 14) == 0)
# jackpot: trio vale 100 e devolve fichas
p0 = sim.var("_total_pts")
check("para trio 2-2-2", play_round(sim, "trio"))
check("jackpot registrado", pat(sim, 6) == 2
      and pat(sim, 15) == 2
      and sim.var("_done_no") == 1
      and sim.var("_matches_no") == 1)
check("jackpot vale 100", sim.var("_total_pts") == p0 + 100,
      str(sim.var("_total_pts")))
check("jackpot devolve fichas", sim.var("_lives_no") == 10,
      str(sim.var("_lives_no")))
# par vale 50
p0 = sim.var("_total_pts")
check("para par 3-3-5", play_round(sim, "par"))
check("par registrado", pat(sim, 6) == 1
      and sim.var("_peeks_no") == 1
      and sim.var("_matches_no") == 2)
check("par vale 50", sim.var("_total_pts") == p0 + 50,
      str(sim.var("_total_pts")))
# sequencia vale 25, devolve aposta, nao conta premio
p0 = sim.var("_total_pts")
f0 = sim.var("_lives_no")
check("para sequencia 2-3-4", play_round(sim, "sequencia"))
check("sequencia registrada", pat(sim, 6) == 5
      and sim.var("_matches_no") == 2)
check("sequencia vale 25", sim.var("_total_pts") == p0 + 25,
      str(sim.var("_total_pts")))
check("sequencia devolve aposta",
      sim.var("_lives_no") == f0, str(sim.var("_lives_no")))
check("piloto cumpre a cota", pilot(sim, save_at=True),
      "premios=%d fichas=%d tempo=%d rodadas=%d" % (
          sim.var("_matches_no"), sim.var("_lives_no"),
          sim.var("_seconds_no"), sim.var("_turns_no")))
check("metade da cota", pat(sim, 11) == 1)
check("rolos surgiram", sim.reel_seen)
check("premios valem pontos", sim.var("_total_pts") >= 400,
      str(sim.var("_total_pts")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 1000, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 700, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
# derrota: dificil, aposta 3, duas rodadas sem premio
tap(sim, "A")
check("A dificil derrota", sim.var("_opt_speed") == 2)
tap(sim, "\n"); sim.run(0.5)
check("novo jogo comeca", sim.var("_game_state") == 2)
check("6 fichas dificil", sim.var("_lives_no") == 6)
check("aposta 3 dificil", set_aposta(sim, 3))
check("rodada sem premio 1", play_round(sim, "nada"))
check("sem premio registrado", pat(sim, 6) == 0
      and pat(sim, 12) == 1
      and sim.var("_matches_no") == 0)
check("fichas apos aposta 3", sim.var("_lives_no") == 3,
      str(sim.var("_lives_no")))
check("rodada sem premio 2", play_round(sim, "nada"))
check("fichas zeradas", sim.var("_lives_no") == 0,
      str(sim.var("_lives_no")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
sim.run(1.0)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, "\n", "_game_state", 0))
# tempo esgotado nao paga
tap(sim, "A"); tap(sim, "A")
check("A normal de novo", sim.var("_opt_speed") == 1)
tap(sim, "\n"); sim.run(0.5)
check("jogo recomeca", wait_phase(sim, 1, 40))
m0 = sim.var("_matches_no")
ok = False
for _ in range(60):
    if sim.var("_phase_no") == 2:
        ok = True
        break
    sim.run(0.5)
check("tempo esgota a rodada", ok
      and pat(sim, 6) == 3 and pat(sim, 15) == 4,
      "premio=%d evento=%d" % (pat(sim, 6), pat(sim, 15)))
check("tempo nao conta premio", sim.var("_matches_no") == m0)
# pausa / recomecar / titulo
wait_phase(sim, 1, 40)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
press_until(sim, " ", "_game_state", 3)
tap(sim, "R"); sim.run(0.3)
check("R zera premios", sim.var("_matches_no") == 0)
check("R fichas cheias", sim.var("_lives_no") == 8)
check("R sem metade", pat(sim, 11) == 0)
check("R aposta 1", pat(sim, 5) == 1)
check("R giro de novo", wait_phase(sim, 1, 40))
press_until(sim, " ", "_game_state", 3)
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
tap(sim, "B")
check("B cota 10 de novo", sim.var("_opt_lives") == 0)
tap(sim, "\n"); sim.run(0.5)
check("cota 10 jogo", sim.var("_nsym_no") == 10)
press_until(sim, " ", "_game_state", 3)
press_until(sim, "T", "_game_state", 0)
tap(sim, "B")
check("B cota 6 joy", sim.var("_opt_lives") == 1)
tap(sim, "9"); sim.run(0.5)
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo", sim.var("_game_state") == 2)
check("joy giro comeca", wait_phase(sim, 1, 40))
line, mask = KEY_POS["Q"]
sim.pressed[line] |= mask
sim.run(0.8)
check("joy baixo pat4", pat(sim, 4) == 1
      and pat(sim, 14) == 2)
sim.pressed[line] &= ~mask
sim.run(0.4)
check("joy piloto cumpre a cota", pilot(sim, joy=True),
      "premios=%d fichas=%d" % (sim.var("_matches_no"),
                                 sim.var("_lives_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE %s: %d/%d" % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
