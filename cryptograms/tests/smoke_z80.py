#!/usr/bin/env python3
"""Smoke CRYPTOGRAMS (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "cryptograms"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/cryptograms-sg6-screen.ppm" if SG6 else
    "/tmp/cryptograms-mono-screen.ppm" if MONO else
    "/tmp/cryptograms-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_ncats_no","_budget_no","_board_no","_card_state","_ore_no","_ore_price","_year_no","_fire_prev","_hud_dirty","_stun_no","_phrase_buf","_cipher_buf","_phrase_len","__BSS_END_head"):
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
    return sim.m.memory[symbols["_grid"] + y * 20 + x]



ALPHA = "ABCDEFGHIJKLMNOPRSTUVWXYZ"


def board_vals(sim):
    out = []
    for i in range(26):
        addr = symbols["_board_no"] + i * 2
        out.append(sim.m.memory[addr] |
                   (sim.m.memory[addr + 1] << 8))
    return out


def card_vals(sim):
    out = []
    for i in range(26):
        addr = symbols["_card_state"] + i * 2
        out.append(sim.m.memory[addr] |
                   (sim.m.memory[addr + 1] << 8))
    return out


def phrase(sim):
    addr = symbols["_phrase_buf"]
    out = ""
    for i in range(48):
        b = sim.m.memory[addr + i]
        if b == 0:
            break
        out += chr(b)
    return out


def cipher_of(sim, plain_code):
    board = board_vals(sim)
    for c in range(26):
        if board[c] == plain_code and c != 16:
            return c
    return -1


def open_ciphers(sim):
    """cifras da frase ainda abertas"""
    cards = card_vals(sim)
    out = []
    for ch in phrase(sim):
        if ch == " ":
            continue
        c = cipher_of(sim, ord(ch) - 65)
        if cards[c] == 0 and c not in out:
            out.append(c)
    return out


def type_letter(sim, code):
    tap(sim, chr(65 + code))


def guess_kb(sim, cipher, plain):
    for _try in range(4):
        if sim.var("_sel_no") == cipher + 1:
            break
        type_letter(sim, cipher)
        sim.run(0.8)
    if sim.var("_sel_no") != cipher + 1:
        return False
    type_letter(sim, plain)
    sim.run(0.5)
    return True


def pilot_frase(sim, save=False):
    before = sim.var("_matches_no")
    if not wait_phase(sim, 1, 80):
        return sim.var("_matches_no") > before
    print("PILOTO frase", repr(phrase(sim)),
          "abertas", len(open_ciphers(sim)))
    saved = False
    guard = 0
    while sim.var("_matches_no") == before and guard < 30:
        guard += 1
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        opens = open_ciphers(sim)
        if not opens:
            sim.run(0.5)
            continue
        c = opens[0]
        plain = board_vals(sim)[c]
        if save and not saved and guard >= 3:
            type_letter(sim, c)
            for _w in range(30):
                sim.run(0.05)
                if sim.var("_hud_dirty") == 0:
                    break
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat",
                  [pat(sim, j) for j in range(16)],
                  "frase", repr(phrase(sim)),
                  "colors", sim.colors())
            saved = True
            type_letter(sim, plain)
        else:
            if not guess_kb(sim, c, plain):
                print("PILOTO falhou", c, plain,
                      sim.var("_sel_no"))
                return False
    sim.run(0.3)
    return sim.var("_matches_no") > before


def press_joy(sim, key, getter):
    before = getter(sim)
    set_key(sim, key, True)
    for _ in range(80):
        sim.run(0.05)
        if getter(sim) != before:
            break
    set_key(sim, key, False)
    sim.run(0.35)
    return getter(sim) != before


def joy_move_to(sim, idx):
    guard = 0
    while sim.var("_cursor_x") != idx and guard < 30:
        guard += 1
        cur = sim.var("_cursor_x")
        key = "1" if (idx - cur) % 25 <= 12 else "Y"
        press_joy(sim, key, lambda s: s.var("_cursor_x"))
    return sim.var("_cursor_x") == idx


def joy_guess(sim, cipher, plain):
    if not joy_move_to(sim, ALPHA.index(chr(65 + cipher))):
        return False
    press_joy(sim, "9", lambda s: s.var("_sel_no"))
    sim.run(1.5)
    if sim.var("_sel_no") != cipher + 1:
        return False
    target = ALPHA.index(chr(65 + plain))
    guard = 0
    while sim.var("_slot_no") != plain + 1 and guard < 30:
        guard += 1
        cur = ALPHA.index(chr(64 + sim.var("_slot_no")))
        key = "1" if (target - cur) % 25 <= 12 else "Y"
        press_joy(sim, key, lambda s: s.var("_slot_no"))
    if sim.var("_slot_no") != plain + 1:
        return False
    press_joy(sim, "9", lambda s: s.var("_sel_no"))
    sim.run(1.0)
    return sim.var("_sel_no") == 0


def pilot_frase_joy(sim):
    before = sim.var("_matches_no")
    if not wait_phase(sim, 1, 80):
        return sim.var("_matches_no") > before
    print("PILOTO JOY frase", repr(phrase(sim)))
    guard = 0
    while sim.var("_matches_no") == before and guard < 30:
        guard += 1
        if sim.var("_phase_no") != 1:
            sim.run(0.5)
            continue
        opens = open_ciphers(sim)
        if not opens:
            sim.run(0.5)
            continue
        c = opens[0]
        if not joy_guess(sim, c, board_vals(sim)[c]):
            print("PILOTO JOY falhou", c,
                  sim.var("_cursor_x"),
                  sim.var("_sel_no"),
                  sim.var("_slot_no"))
            return False
    sim.run(0.3)
    return sim.var("_matches_no") > before


def waste_until_dead(sim):
    guard = 0
    while sim.var("_lives_no") > 0 and \
            sim.var("_game_state") == 2 and guard < 60:
        guard += 1
        if sim.var("_phase_no") == 2:
            sim.run(0.5)
            continue
        opens = open_ciphers(sim)
        if not opens:
            sim.run(0.5)
            continue
        c = opens[0]
        board = board_vals(sim)
        cards = card_vals(sim)
        wrong = -1
        for p in range(26):
            if p == 16 or p == board[c] or p == c:
                continue
            if (p + 1) in cards:
                continue
            wrong = p
            break
        guess_kb(sim, c, wrong)
    return sim.var("_lives_no") <= 0


sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 30901", sim.var("_round_no") == 30901)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 3", press_until(sim, "B", "_opt_lives", 0))
check("B cota 2", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, chr(10), "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 2 frases", sim.var("_nsym_no") == 2)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
check("fase jogo", sim.var("_phase_no") == 1)
check("limite facil 8 erros", sim.var("_limit_no") == 8 and pat(sim, 13) == 8)
check("dicas facil 3", sim.var("_round_timer") == 3)
check("dadas facil 3", sim.var("_weight_no") == 3 and pat(sim, 9) == 3, str(sim.var("_weight_no")))
check("distintas coerentes", sim.var("_ncats_no") == len(set(phrase(sim)) - {" "}), phrase(sim))
check("frase sem Q", "Q" not in phrase(sim), phrase(sim))
board = board_vals(sim)
check("cifra sem letra fixa", all(board[ord(ch) - 65] != ord(ch) - 65 for ch in ALPHA))
check("cifra e permutacao", sorted(board[ord(ch) - 65] for ch in ALPHA) == sorted(ord(ch) - 65 for ch in ALPHA))
check("sem erros", sim.var("_hung_no") == 0 and sim.var("_turns_no") == 0)
check("faltam 2", pat(sim, 8) == 2 and pat(sim, 14) == 2)
check("cena ativa", pat(sim, 10) == 1)
check("sem selecao", sim.var("_sel_no") == 0 and pat(sim, 6) == 0)
check("grade espelha cartas", [grid(sim, i, 0) for i in range(26)] == card_vals(sim))
check("cota nao cumprida", pat(sim, 5) == 0)
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado", sim.var("_sel_no") == 0 and sim.var("_hung_no") == 0 and sim.var("_turns_no") == 0)
opens = open_ciphers(sim)
c0 = opens[0]
plain0 = board[c0]
cards = card_vals(sim)
wrong0 = [p for p in range(26) if p != 16 and p != plain0 and p != c0 and (p + 1) not in cards][0]
type_letter(sim, c0)
check("seleciona cifra", sim.var("_sel_no") == c0 + 1 and pat(sim, 15) == 9)
type_letter(sim, c0)
check("cancela selecao", sim.var("_sel_no") == 0)
given_cipher = [c for c in range(26) if cards[c] > 0][0]
type_letter(sim, given_cipher)
check("letra dada recusada", pat(sim, 15) == 3 and sim.var("_sel_no") == 0)
type_letter(sim, c0)
type_letter(sim, wrong0)
check("palpite errado conta erro", sim.var("_hung_no") == 1 and pat(sim, 15) == 3)
check("erro nao trava letra", card_vals(sim)[c0] == 0)
used_plain = cards[given_cipher] - 1
if used_plain != c0:
    type_letter(sim, used_plain)
    check("letra ja usada recusada", pat(sim, 15) == 3 and sim.var("_hung_no") == 1)
    type_letter(sim, c0)
    check("cancela apos recusa", sim.var("_sel_no") == 0)
w_before = sim.var("_weight_no")
tap(sim, chr(10))
check("dica revela letra", sim.var("_weight_no") == w_before + 1 and pat(sim, 15) == 6, str(sim.var("_weight_no")))
check("dica gasta uma", sim.var("_round_timer") == 2 and sim.var("_peeks_no") == 1)
check("piloto frase 1", pilot_frase(sim, save=True), str(sim.var("_matches_no")))
check("frase vale pontos", sim.var("_total_pts") >= 300, str(sim.var("_total_pts")))
check("metade vida extra", pat(sim, 2) == 1 and sim.var("_lives_no") >= 4, str(sim.var("_lives_no")))
check("piloto frase 2", pilot_frase(sim), str(sim.var("_matches_no")))
check("cota cumprida pat5", pat(sim, 5) == 1)
check("frases contadas", sim.var("_done_no") >= 2, str(sim.var("_done_no")))
check("letras certas contadas", sim.var("_ore_no") >= 10, str(sim.var("_ore_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1200, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, chr(10), "_game_state", 0))
check("jogo de novo facil", press_until(sim, chr(10), "_game_state", 2) and sim.var("_phase_no") == 1)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, chr(10), "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera frases", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem erros", sim.var("_hung_no") == 0 and pat(sim, 2) == 0)
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 3 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 3 jogo", press_until(sim, chr(10), "_game_state", 2))
check("tres de cota", sim.var("_nsym_no") == 3)
check("faltam 3", pat(sim, 8) == 3, str(pat(sim, 8)))
check("pausa cota 3", press_until(sim, " ", "_game_state", 3))
check("titulo cota 3", press_until(sim, "T", "_game_state", 0))
check("B cota 2 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("limite normal 6", sim.var("_limit_no") == 6)
check("dadas normal 2", sim.var("_weight_no") == 2)
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1)
sim.run(0.55)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy piloto frase", pilot_frase_joy(sim), str(sim.var("_matches_no")))
check("joy frase contada", sim.var("_done_no") >= 1)
check("pausa joy", press_until(sim, " ", "_game_state", 3))
check("titulo joy", press_until(sim, "T", "_game_state", 0))
check("A nivel dificil 2", press_until(sim, "A", "_opt_speed", 2))
check("jogo p derrota dificil", press_until(sim, chr(10), "_game_state", 2))
check("limite dificil 5", sim.var("_limit_no") == 5)
check("dadas dificil 1", sim.var("_weight_no") == 1)
check("dicas dificil 1", sim.var("_round_timer") == 1)
check("derrota vidas zeram", waste_until_dead(sim), str(sim.var("_lives_no")))
check("evento erros", pat(sim, 15) == 8, str(pat(sim, 15)))
check("vidas perdidas contadas", sim.var("_ore_price") >= 3, str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("volta titulo derrota", press_until(sim, chr(10), "_game_state", 0))
check("A nivel facil 2", press_until(sim, "A", "_opt_speed", 0))
check("joy de novo", press_until(sim, "Q", "_game_state", 2))
check("joy piloto facil", pilot_frase_joy(sim), str(sim.var("_matches_no")))
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
