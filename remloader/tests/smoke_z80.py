#!/usr/bin/env python3
"""Smoke REMloader (ZX81), sem pokes."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "remloader"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/rem581-sg6-screen.ppm" if SG6 else
    "/tmp/rem581-mono-screen.ppm" if MONO else
    "/tmp/rem581-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_opt_lives","_opt_speed","_seconds_no","_total_pts","_cursor_x","_cursor_y","_done_no","_matches_no","_peeks_no","_turns_no","_nsym_no","_lives_no","_time_left","_view_left","_pat","_inv_on","_inv_x","_inv_y","_last_result","_ev_char","_sel_x","_sel_y","_ticks","_move_cool","_grid","_weight_no","_limit_no","_hung_no","_sel_no","_slot_no","_round_timer","_spar_x","_spar_timer","_fire_prev","_hud_dirty","_stun_no","_ore_no","_ore_price","_year_no","_base_no","_faixa_no","_rect_x","_rect_y","_rect_w","_rect_h","_target","_painted","_quest_kind","_quest_arg","_quest_ans","_correct_no","_card_val","_var_a","_var_b","_var_c","_var_k","_var_k2","_card_str","_prog","_correct_str","__BSS_END_head"):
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



KEYS_KB = {"L": "O", "R": "P", "U": "A", "D": "Z", "F": "M"}
KEYS_JOY = {"L": "Y", "R": "1", "U": "I", "D": "Q", "F": "9"}


def card(sim, i):
    addr = symbols["_card_val"] + i * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v


def move_to(sim, idx, joy=False):
    # lista vertical: O/A sobe, P/Z desce;
    # joystick Y/I sobe, 1/Q desce.
    # Toque por vez, com soltura entre
    # toques (um passo por toque).
    for _ in range(30):
        if sim.var("_cursor_x") == idx:
            return True
        cur = sim.var("_cursor_x")
        if idx > cur:
            key = "Q" if joy else "P"
        else:
            key = "I" if joy else "O"
        set_key(sim, key, True)
        for _h in range(40):
            sim.run(0.01)
            if sim.var("_cursor_x") != cur:
                break
        set_key(sim, key, False)
        sim.run(0.5)
    return sim.var("_cursor_x") == idx


def answer_wrong(sim, joy=False):
    # chute errado: marca X, conta
    # tentativa; 3 na rodada custam vida
    if not wait_phase(sim, 1, 60):
        return False
    before = (sim.var("_var_b"), sim.var("_lives_no"))
    idx = None
    for i in range(4):
        if i != sim.var("_correct_no") and card(sim, i) != 9:
            idx = i
            break
    if idx is None:
        return False
    if not move_to(sim, idx, joy):
        return False
    key = "9" if joy else "M"
    set_key(sim, key, True)
    for _h in range(80):
        sim.run(0.01)
        if (sim.var("_var_b"),
                sim.var("_lives_no")) != before:
            break
    set_key(sim, key, False)
    sim.run(0.2)
    for _ in range(40):
        if (sim.var("_var_b"),
                sim.var("_lives_no")) != before:
            return True
        sim.run(0.2)
    return (sim.var("_var_b"),
            sim.var("_lives_no")) != before


def answer(sim, correct=True, joy=False):
    if not wait_phase(sim, 1, 60):
        return False
    before = (sim.var("_matches_no"), sim.var("_lives_no"))
    idx = sim.var("_correct_no")
    if not correct:
        idx = (idx + 1) % 4
    if not move_to(sim, idx, joy):
        return False
    key = "9" if joy else "M"
    set_key(sim, key, True)
    for _h in range(80):
        sim.run(0.01)
        if (sim.var("_matches_no"),
                sim.var("_lives_no")) != before:
            break
    set_key(sim, key, False)
    sim.run(0.2)
    for _ in range(40):
        if (sim.var("_matches_no"), sim.var("_lives_no")) != before:
            return True
        sim.run(0.2)
    return (sim.var("_matches_no"), sim.var("_lives_no")) != before


def answer_to(sim, target, joy=False, save=False):
    saved = False
    for _ in range(30):
        if sim.var("_matches_no") >= target:
            return True
        if save and not saved and sim.var("_matches_no") >= 1:
            wait_phase(sim, 1, 60)
            saved = True
            sim.run(0.5)
            save_images(sim, PPM, PREVIEW)
            print("PREVIEW pat", [pat(sim, j) for j in range(16)],
                  "colors", sim.colors())
        if not answer(sim, True, joy):
            return False
        sim.run(0.4)
    return sim.var("_matches_no") >= target


def cstr(sim, addr, n):
    raw = bytes(sim.m.memory[addr + j] for j in range(n))
    return raw.split(b"\0")[0].decode("ascii", "replace")


def prog_line(sim, i):
    return cstr(sim, symbols["_prog"] + i * 24, 24)


def card_str(sim, i):
    return cstr(sim, symbols["_card_str"] + i * 16, 16)


ANSWERS = ["REM INICIO", "96 BYTES", "96 PONTOS",
           "LIVRE", "LINHA 2", "REM SOLITARIO",
           "APAGAR", "LOOP INFINITO", "LINHA 15",
           "LINHA 1", "SO A RAM", "SAVE",
           "COMPRIMENTO", "BYTE BAIXO"]
QUESTS = [("ONDE VAI CODIGO", "INICIO DO BASIC"),
          ("TAMANHO ROTINA", "EM BYTES"),
          ("LINHA 1 TEM", "REM DE PONTOS"),
          ("LINHA 2 FICA", "PARA O REM NOVO"),
          ("REM NOVO SURGE", "EM QUAL LINHA"),
          ("LINHA 3 E", "SEGURANCA"),
          ("LINHA 3 NUNCA", "FAZER O QUE"),
          ("SEM LINHA 3", "A TELA PODE"),
          ("LOADER VAI EM", "QUAL LINHA"),
          ("POKE NOS 96", "BYTES DA LINHA"),
          ("LIMITE DO REM", "TAMANHO MAXIMO"),
          ("DEPOIS GUARDE", "QUAL COMANDO"),
          ("PERGUNTA N E", "O QUE DO REM"),
          ("POKE 16514 E", "PARTE TAMANHO")]


def expected_str(sim):
    return ANSWERS[sim.var("_quest_kind")]

def ans_ok(sim):
    k = sim.var("_quest_kind")
    if not (0 <= k <= 13):
        return False
    if sim.var("_var_k") != k or sim.var("_var_k2") != 14:
        return False
    strs = [card_str(sim, i) for i in range(4)]
    if len(set(strs)) != 4:
        return False
    exp = expected_str(sim)
    if card_str(sim, sim.var("_correct_no")) != exp:
        return False
    if cstr(sim, symbols["_correct_str"], 16) != exp:
        return False
    if prog_line(sim, 0) != QUESTS[k][0]:
        return False
    if prog_line(sim, 1) != QUESTS[k][1]:
        return False
    if sim.var("_var_c") != k:
        return False
    return strs.count(exp) == 1

sim = Sim()
sim.run(6.0)
check("titulo estado 0", sim.var("_game_state") == 0)
check("porta video", sim.video_mode == EXPECT_PORT, hex(sim.video_mode or 0))
check("sem violacao AY reg7", sim.direction_violations == 0)
check("round 5811", sim.var("_round_no") == 5811)
cols = sim.colors()
check("titulo com desenho", sum(cols[:-1]) > 50 if not MONO else cols[0] > 500, str(cols))
save_images(sim, PPM.replace(".ppm", "-title.ppm"), PREVIEW_TITLE)
check("preview titulo salvo", True)
check("A nivel dificil", press_until(sim, "A", "_opt_speed", 2))
check("A nivel facil", press_until(sim, "A", "_opt_speed", 0))
check("B cota 10", press_until(sim, "B", "_opt_lives", 0))
check("B cota 6", press_until(sim, "B", "_opt_lives", 1))
check("ajuda estado 1", press_until(sim, "H", "_game_state", 1))
check("volta titulo", press_until(sim, "M", "_game_state", 0))
check("jogo estado 2", press_until(sim, "\n", "_game_state", 2))
check("teclado modo", sim.var("_control_joystick_mode") == 0)
check("cota 6 acertos", sim.var("_nsym_no") == 6)
check("3 vidas", sim.var("_lives_no") == 3)
check("rodada 1", sim.var("_year_no") == 1)
_f = sim.m.memory[symbols["_grid"]]
_c = sim.m.memory[symbols["_grid"] + 1]
check("cursor 0 forma valida", _f == 0 and 0 <= _c <= 13
      and sim.var("_cursor_x") == 0, str((_f, _c)))
check("forma confere", sim.var("_quest_kind") == _c
      and sim.var("_base_no") == _c
      and sim.var("_rect_h") == _c)
_tj = sim.m.memory[symbols["_grid"] + 10]
_tk = sim.m.memory[symbols["_grid"] + 11]
check("certo 0 a 3 forma", 0 <= _tj <= 3 and _tk == _c,
      str((_tj, _tk)))
check("certo confere", sim.var("_correct_no") == _tj
      and sim.var("_rect_w") == _tj)
check("4 cartoes 14 perguntas", sim.m.memory[symbols["_grid"] + 20] == 4
      and sim.m.memory[symbols["_grid"] + 21] == 14
      and sim.m.memory[symbols["_grid"] + 22] == 4)
check("4 cartoes rect", sim.var("_rect_y") == 4,
      str(sim.var("_rect_y")))
check("cartao certo vale resposta",
      card_str(sim, sim.var("_correct_no")) == expected_str(sim),
      str([card_str(sim, i) for i in range(4)]))
check("cartoes distintos",
      len(set(card_str(sim, i) for i in range(4))) == 4,
      str([card_str(sim, i) for i in range(4)]))
check("tempo facil 20", pat(sim, 9) >= 19, str(pat(sim, 9)))
check("faltam cota 6", pat(sim, 8) == 6 and pat(sim, 14) == 6)
check("sem erros", sim.var("_ore_price") == 0)
for _ in range(30):
    if pat(sim, 10) == 1:
        break
    sim.run(0.2)
check("cena ativa", pat(sim, 10) == 1)
check("inv acertos/faltam", inv(sim, "_inv_x", 0) == 0
      and inv(sim, "_inv_y", 0) == 6)
check("cota nao cumprida", pat(sim, 5) == 0)
check("inv cursor/certo", inv(sim, "_inv_y", 5) == sim.var("_correct_no"))
check("jogo comeca", wait_phase(sim, 1, 30))
_before = (sim.var("_matches_no"), sim.var("_lives_no"))
hold(sim, "Q", 0.3)
sim.run(0.1)
check("Q inerte no teclado",
      (sim.var("_matches_no"), sim.var("_lives_no")) == _before
      and pat(sim, 4) == 0)
_k0 = sim.var("_quest_kind")
check("resposta coerente", ans_ok(sim), str((sim.var("_quest_kind"), sim.var("_quest_arg"), sim.var("_quest_ans"))))
set_key(sim, "P", True)
for _ in range(100):
    sim.run(0.02)
    if sim.var("_cursor_x") == 1:
        break
set_key(sim, "P", False)
sim.run(0.35)
check("P move cursor 1", sim.var("_cursor_x") == 1
      and sim.m.memory[symbols["_grid"]] == 1)
set_key(sim, "Z", True)
for _ in range(100):
    sim.run(0.02)
    if sim.var("_cursor_x") == 2:
        break
set_key(sim, "Z", False)
sim.run(0.35)
check("Z move cursor 2", sim.var("_cursor_x") == 2
      and sim.var("_cursor_y") == 2)
set_key(sim, "O", True)
for _ in range(100):
    sim.run(0.02)
    if sim.var("_cursor_x") == 1:
        break
set_key(sim, "O", False)
sim.run(0.35)
check("O move cursor 1", sim.var("_cursor_x") == 1)
set_key(sim, "A", True)
for _ in range(100):
    sim.run(0.02)
    if sim.var("_cursor_x") == 0:
        break
set_key(sim, "A", False)
sim.run(0.35)
check("A volta cursor 0", sim.var("_cursor_x") == 0)
check("indice segue cursor",
      sim.var("_sel_no") == sim.var("_cursor_x")
      and pat(sim, 13) == sim.var("_cursor_x"))
check("erro marca X", answer_wrong(sim)
      and sim.var("_var_b") == 1
      and sim.var("_lives_no") == 3
      and any(card(sim, i) == 9 for i in range(4)),
      str([card(sim, i) for i in range(4)]))
check("erro contado", sim.var("_ore_price") == 1)
check("acerto 1", answer(sim, True)
      and sim.var("_matches_no") == 1)
check("acerto vale pontos", sim.var("_total_pts") >= 100,
      str(sim.var("_total_pts")))
check("sequencia 1", sim.var("_weight_no") == 1)
sim.run(2.5)
check("rodada avancou", sim.var("_year_no") >= 2,
      str(sim.var("_year_no")))
check("acerta ate metade", answer_to(sim, 3, save=True)
      and sim.var("_matches_no") == 3)
check("metade vida extra", pat(sim, 2) == 1
      and sim.var("_lives_no") == 4, str(sim.var("_lives_no")))
check("acerta cota 6", answer_to(sim, 6)
      and sim.var("_matches_no") == 6)
check("cota cumprida pat5", pat(sim, 5) == 1)
check("acertos contados", sim.var("_done_no") >= 6,
      str(sim.var("_done_no")))
check("rodadas contadas", sim.var("_hung_no") >= 6,
      str(sim.var("_hung_no")))
check("score espelhado", sim.var("_score") == sim.var("_total_pts"))
cols = sim.colors()
check("tela jogo desenhada", sum(cols[:-1]) > 200 if not MONO else cols[0] > 200, str(cols))
if MONO:
    check("mono preto sobre branco", cols[1] > cols[0])
check("venceu estado 5", press_until(sim, "X", "_game_state", 5, 6) or sim.var("_game_state") == 5)
check("resultado vitoria", sim.var("_last_result") == 1)
check("bonus da cota", sim.var("_total_pts") >= 1100, str(sim.var("_total_pts")))
check("volta titulo fim", press_until(sim, "\n", "_game_state", 0))
check("jogo de novo facil", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("acertos zerados", sim.var("_matches_no") == 0
      and sim.var("_lives_no") == 3)
check("pausa estado 3", press_until(sim, " ", "_game_state", 3))
check("sai da pausa", press_until(sim, "\n", "_game_state", 2))
check("pausa de novo", press_until(sim, " ", "_game_state", 3))
check("R recomeca", press_until(sim, "R", "_game_state", 2))
check("R zera acertos", sim.var("_matches_no") == 0)
check("R vidas cheias", sim.var("_lives_no") == 3)
check("R sem metade", pat(sim, 2) == 0)
check("R jogo de novo", wait_phase(sim, 1, 30))
check("pausa p titulo", press_until(sim, " ", "_game_state", 3))
check("titulo de novo", press_until(sim, "T", "_game_state", 0))
check("B cota 10 de novo", press_until(sim, "B", "_opt_lives", 0))
check("cota 10 jogo", press_until(sim, "\n", "_game_state", 2) and wait_phase(sim, 1, 30))
check("dez de cota", sim.var("_nsym_no") == 10)
check("faltam 10", pat(sim, 8) == 10, str(pat(sim, 8)))
check("pausa cota 10", press_until(sim, " ", "_game_state", 3))
check("titulo cota 10", press_until(sim, "T", "_game_state", 0))
check("B cota 6 joy", press_until(sim, "B", "_opt_lives", 1))
check("A nivel normal", press_until(sim, "A", "_opt_speed", 1))
check("joystick comeca", press_until(sim, "Q", "_game_state", 2))
check("joystick modo", sim.var("_control_joystick_mode") == 1)
check("joy jogo comeca", wait_phase(sim, 1, 30))
check("4 cartoes normal", sim.var("_rect_y") == 4,
      str(sim.var("_rect_y")))
check("certo normal valido",
      0 <= sim.m.memory[symbols["_grid"] + 10] <= 3
      and 0 <= sim.m.memory[symbols["_grid"] + 11] <= 13)
check("cartao certo normal",
      card_str(sim, sim.var("_correct_no")) == expected_str(sim))
check("tempo normal 15", pat(sim, 9) <= 15, str(pat(sim, 9)))
set_key(sim, "Q", True)
for _ in range(60):
    sim.run(0.05)
    if pat(sim, 4) == 1:
        break
check("joy baixo pat4", pat(sim, 4) == 1
      and sim.var("_cursor_y") >= 1)
sim.run(0.25)
set_key(sim, "Q", False)
sim.run(0.1)
check("joy acerto 1", answer(sim, True, joy=True)
      and sim.var("_matches_no") == 1, str(sim.var("_matches_no")))
check("joy sequencia", sim.var("_weight_no") == 1)
_esc = True
while sim.var("_lives_no") > 0 and sim.var("_game_state") == 2:
    if not answer_wrong(sim, joy=True):
        _esc = False
        break
    sim.run(0.5)
check("derrota vidas zeram", _esc and sim.var("_lives_no") <= 0, str(sim.var("_lives_no")))
check("evento erro fim", pat(sim, 15) == 4, str(pat(sim, 15)))
check("erros contados", sim.var("_ore_price") >= 9,
      str(sim.var("_ore_price")))
check("derrota estado 5", press_until(sim, "X", "_game_state", 5, 8) or sim.var("_game_state") == 5)
check("resultado derrota", sim.var("_last_result") == 0)
check("BSS < $4000", symbols["__BSS_END_head"] < 0x4000, hex(symbols["__BSS_END_head"]))
check("sem violacao AY no fim", sim.direction_violations == 0)
print("SMOKE TEST:", "OK" if all(checks) else "FALHOU", f"{sum(checks)}/{len(checks)}")
sys.exit(0 if all(checks) else 1)
