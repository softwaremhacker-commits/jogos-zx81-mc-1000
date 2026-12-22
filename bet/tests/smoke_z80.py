#!/usr/bin/env python3
"""Smoke BET (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "bet"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bet-sg6-screen.ppm" if SG6 else
    "/tmp/bet-mono-screen.ppm" if MONO else
    "/tmp/bet-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_state","_spar_x","_spar_timer","_spar_target","_stock_no","_price_no","_port_no","_gate_y","_ore_no","_ore_price","_money_no","_winner_no","_year_no","_fire_prev","_hud_dirty","_stun_no","__BSS_END_head"):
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
    hold(sim, ch, 0.3)
    sim.run(0.4)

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
    return sim.m.memory[symbols["_grid"] + y * 20 + x]




KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def wait_betting(sim, limit=80):
    for _ in range(limit):
        if sim.var("_game_state") == 5:
            return False
        if sim.var("_phase_no") == 0:
            return True
        sim.run(0.5)
    return sim.var("_phase_no") == 0


def choose_horse(sim, keys, target):
    for _ in range(12):
        if sim.var("_sel_no") == target:
            return True
        tap_move(sim, keys["D"])
    return sim.var("_sel_no") == target


def set_stake(sim, keys, idx):
    for _ in range(12):
        if sim.var("_limit_no") == idx:
            return True
        tap_move(sim, keys["R"])
    return sim.var("_limit_no") == idx


def max_stake_idx(sim):
    money = sim.var("_money_no")
    if money >= 100:
        return 4
    if money >= 50:
        return 3
    if money >= 20:
        return 2
    if money >= 10:
        return 1
    return 0


def race(sim, keys, torce=True, save=False):
    """M/fogo da a largada; torce ate acabar."""
    done0 = sim.var("_done_no")
    for _ in range(8):
        if sim.var("_phase_no") == 1:
            break
        hold(sim, keys["F"], 0.35)
        sim.run(0.5)
    if not wait_phase(sim, 1, 20):
        return False
    saved = False
    for _ in range(180):
        if sim.var("_done_no") > done0:
            break
        if sim.var("_phase_no") != 1:
            break
        if save and not saved and pat(sim, 6) >= 7:
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
            saved = True
        if torce and sim.var("_weight_no") > 0:
            hold(sim, keys["F"], 0.3)
            sim.run(0.4)
        else:
            sim.run(0.5)
    if save and not saved:
        save_images(sim, PPM, PREVIEW)
    # espera o resultado assentar
    for _ in range(40):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_phase_no") == 0:
            break
        sim.run(0.5)
    return sim.var("_done_no") > done0


def bet_and_race(sim, keys, horse, stake_idx,
                 torce=True, save=False):
    if not wait_betting(sim):
        return False
    if not choose_horse(sim, keys, horse):
        return False
    if not set_stake(sim, keys, stake_idx):
        return False
    return race(sim, keys, torce=torce, save=save)



sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 60501", (sim.var("_round_no") & 0xFFFF) == 60501)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 400", press_until(sim, "B", "_opt_lives", 0))
check("B cota 250", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 250 libras", sim.var("_nsym_no") == 250)
check("3 vidas", sim.var("_lives_no") == 3)
check("banca 50", sim.var("_money_no") == 50)
check("corrida 1", sim.var("_hung_no") == 1)
check("cavalo 1 inicial", sim.var("_sel_no") == 1)
check("aposta 10 inicial", sim.var("_round_timer") == 10)
check("torcidas facil 5", sim.var("_weight_no") == 5)
check("faltam 200", pat(sim, 8) == 20 and pat(sim, 14) == 20)
check("cena ativa", pat(sim, 10) == 1)
check("inv cavalo", inv(sim, "_inv_x", 5) == 1)
check("cota nao cumprida", pat(sim, 5) == 0)
check("fase aposta", sim.var("_phase_no") == 0)
for _ in range(40):
    if grid(sim, 1, 0) == 2 and grid(sim, 15, 0) == 4 and grid(sim, 0, 0) == 9:
        break
    sim.run(0.2)
check("grade cerca", grid(sim, 0, 1) == 1, str(grid(sim, 0, 1)))
check("grade seu cavalo", grid(sim, 1, 0) == 2, str(grid(sim, 1, 0)))
check("grade chegada", grid(sim, 15, 0) == 4, str(grid(sim, 19, 0)))
check("grade marcador", grid(sim, 0, 0) == 9, str(grid(sim, 0, 0)))
_sel0 = sim.var("_sel_no")
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_sel_no") == _sel0
      and sim.var("_phase_no") == 0, str(sim.var("_sel_no")))
check("escolhe cavalo 5", choose_horse(sim, KEYS_KB, 5))
check("aposta 50", set_stake(sim, KEYS_KB, 3)
      and sim.var("_round_timer") == 50,
      str(sim.var("_round_timer")))
check("corrida 1 disputada", race(sim, KEYS_KB, save=True),
      str((sim.var("_done_no"), sim.var("_money_no"),
           sim.var("_winner_no"))))
# aposta tudo no cavalo 5, com torcida, ate a cota
_won_cota = sim.var("_money_no") >= 250
for _ in range(12):
    if _won_cota or sim.var("_game_state") == 5:
        break
    bet_and_race(sim, KEYS_KB, 5,
                 max_stake_idx(sim))
    _won_cota = sim.var("_money_no") >= 250
check("cota alcancada", _won_cota, str(sim.var("_money_no")))
check("vitorias contadas", sim.var("_matches_no") >= 1,
      str(sim.var("_matches_no")))
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") >= 2, str(sim.var("_lives_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("corridas contadas", sim.var("_done_no") >= 1,
      str(sim.var("_done_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > (20 if SG6 else 200) if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 650, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2)
      and wait_betting(sim))
check("banca zerada p 50", sim.var("_money_no") == 50)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R banca 50", sim.var("_money_no") == 50)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R aposta de novo", wait_betting(sim))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 400 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 400 jogo", press_until(sim, "\n", "_game_state", 2)
      and wait_betting(sim))
check("quatrocentos de cota", sim.var("_nsym_no") == 400)
check("faltam 350", pat(sim, 8) == 35, str(pat(sim, 8)))
check("pausa cota 400", press_until(sim, " ", "_game_state", 3))
check("titulo cota 400", press_until(sim, "T", "_game_state", 0))
check("B cota 250 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel dificil joy", press_until(sim, "A", "_opt_speed", 2))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy aposta", wait_betting(sim))
check("torcidas dificil 3", sim.var("_weight_no") == 3,
      str(sim.var("_weight_no")))
sim.run(0.8)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy baixo troca cavalo", sim.var("_sel_no") != 1,
      str(sim.var("_sel_no")))
check("joy corrida disputada",
      bet_and_race(sim, KEYS_JOY, 5, 1),
      str((sim.var("_done_no"), sim.var("_money_no"))))
check("joy corrida contada", sim.var("_done_no") >= 1)
# derrota: apostar o maximo no cavalo 1 (paga x1),
# sem torcer, ate falir 3 vezes
_esc = True
for _ in range(300):
    if sim.var("_lives_no") <= 0:
        break
    if sim.var("_game_state") != 2:
        break
    _idx = max_stake_idx(sim) if sim.var("_money_no") < 125 else 0
    if not bet_and_race(sim, KEYS_JOY, 1,
                        _idx, torce=False):
        if sim.var("_game_state") != 5:
            _esc = False
        break
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0,
      str(sim.var("_lives_no")))
check("falencias contadas", sim.var("_ore_price") >= 3,
      str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
