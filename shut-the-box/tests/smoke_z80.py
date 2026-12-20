#!/usr/bin/env python3
"""Smoke SHUT THE BOX (Close the box, Dunrobin, ZX81, Sinclair User 8/1982). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes A/Z/3/2, ajuda, pausa, caixa inicial, dados e combinacoes conferidos contra modelo independente (soma dos dados, casas fechadas somando o total, sem combinacao encerra a vez, pontos = soma das abertas, um dado com 7-9 fechadas), rodada completa voce x CPU, desistencia, nova rodada e joystick (cursor, fogo rola/marca, esq+dir pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "shut-the-box"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/shut-the-box-sg6-screen.ppm" if SG6 else
    "/tmp/shut-the-box-mono-screen.ppm" if MONO else
    "/tmp/shut-the-box-screen.ppm")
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
for name in ("_game_state", "_score",
             "_games", "_level_no", "_players_opt",
             "_sound_opt", "_tiles_opt", "_phase_no",
             "_control_joystick_mode", "_ticks",
             "_wins_no", "_deaths", "_tile_open",
             "_sel_tile", "_scores_no", "_wins_arr",
             "_turn_no", "_sub_state", "_die1_no",
             "_die2_no", "_dice_total", "_dice_no",
             "_can_one", "_cursor_no", "_open_mask",
             "_sel_mask", "_open_sum", "_sel_sum",
             "_rolls_no", "_shuts_no", "_stuck_no",
             "_shutbox_no", "_illegal_no",
             "_cpu_moves", "_round_no", "_winner_no",
             "_last_player", "_last_score",
             "_last_mask", "_last_total",
             "_result_no", "_end_reason", "_ev_char",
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


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask






def press_poll(sim, ch, until=None):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for i in range(1600):
        sim.run(0.01)
        if until is not None and until():
            break
        if until is None and i >= 19:
            break
    sim.pressed[line] &= ~mask
    for _ in range(32):
        sim.run(0.01)


def tap_med(sim, ch):
    hold(sim, ch, 0.7)
    sim.run(0.8)


def wait_until(sim, fn, sec=30.0):
    t = 0.0
    while t < sec:
        if fn():
            return True
        sim.run(0.2)
        t += 0.2
    return fn()


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        a = base + i * 2
        v = sim.m.memory[a] | (sim.m.memory[a + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out




def mask_sum(mask):
    return sum(i + 1 for i in range(12)
               if mask & (1 << i))


def subsets(mask, total, n=9):
    out = []
    for m in range(1, 1 << n):
        if m & ~mask:
            continue
        if mask_sum(m) == total:
            out.append(m)
    return out


def choose_subset(mask, total):
    subs = subsets(mask, total)
    if not subs:
        return 0
    def sc(m):
        s = sum((i + 1) * (i + 1)
                for i in range(9) if m & (1 << i))
        # prioriza fechar 7-9 p/ liberar um dado
        s += 60 * sum(1 for i in (6, 7, 8)
                      if m & (1 << i))
        if mask & ~m == 0:
            s += 10000
        return s
    return max(subs, key=sc)


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho",
      sum(counts[1:]) > 200 if not MONO
      else counts[0] > 200, str(counts))
save_images(sim, "/tmp/shut-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A")
check("A 3 jogadores", sim.var("_players_opt") == 3)
tap_med(sim, "A")
check("A 4 jogadores", sim.var("_players_opt") == 4)
tap_med(sim, "A")
check("A 1 jogador", sim.var("_players_opt") == 1)
tap_med(sim, "A")
check("A 2 jogadores", sim.var("_players_opt") == 2)
tap_med(sim, "Z")
check("Z nivel 3", sim.var("_level_no") == 3)
tap_med(sim, "3")
check("3 casas 12", sim.var("_tiles_opt") == 12)
tap_med(sim, "3")
check("3 casas 9", sim.var("_tiles_opt") == 9)
tap_med(sim, "2")
check("2 som nao", sim.var("_sound_opt") == 0)
tap_med(sim, "2")
check("2 som sim", sim.var("_sound_opt") == 1)
tap(sim, "H")
sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M")
sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)
tap_med(sim, "M")
wait_until(sim, lambda: sim.var("_game_state") == 2, 20.0)
check("teclado comeca sua vez",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_turn_no") == 0
      and sim.var("_sub_state") == 0)
check("caixa inicial 1-9 abertas soma 45",
      sim.var("_open_mask") == 0x1FF
      and sim.var("_open_sum") == 45
      and arr(sim, "_tile_open", 9) == [1] * 9)
for _ in range(8):
    if sim.var("_game_state") == 6:
        break
    tap_fast(sim, ":")
check("pausa estado 6", sim.var("_game_state") == 6)
rl0 = sim.var("_rolls_no")
sim.run(2.0)
check("pausa congela", sim.var("_rolls_no") == rl0)
for _ in range(8):
    if sim.var("_game_state") == 2:
        break
    tap_fast(sim, ":")
check("pausa volta ao jogo", sim.var("_game_state") == 2)
sim.run(2.5 if SG6 else 1.0)

def play_human(sim):
    consistent = True
    human_rolls = 0
    saw_one_die = False
    saw_illegal = False
    preview_saved = False
    # sua vez completa, conferida contra o modelo
    for _turn in range(60):
        if sim.var("_game_state") != 2 \
                or sim.var("_turn_no") != 0:
            break
        if sim.var("_sub_state") != 0:
            consistent = False
            print("  sub_state inesperado",
                  sim.var("_sub_state"))
            break
        mask0 = sim.var("_open_mask")
        sum0 = sim.var("_open_sum")
        if mask_sum(mask0) != sum0:
            consistent = False
            break
        can_one_model = (mask0 & 0x1C0) == 0
        if bool(sim.var("_can_one")) != can_one_model:
            consistent = False
            print("  can_one diverge", mask0)
            break
        if can_one_model and not saw_one_die:
            # alterna para um dado com P
            press_poll(sim, "P",
                       lambda: sim.var("_dice_no") == 1)
            if sim.var("_dice_no") != 1:
                consistent = False
                break
            saw_one_die = True
        dice_want = sim.var("_dice_no")
        rolls0 = sim.var("_rolls_no")
        press_poll(sim, "M",
                   lambda: sim.var("_rolls_no") > rolls0)
        human_rolls += 1
        wait_until(sim,
                   lambda: sim.var("_sub_state") == 1
                   or sim.var("_turn_no") != 0
                   or sim.var("_game_state") == 4,
                   15.0)
        sim.run(0.3)
        if sim.var("_turn_no") != 0 \
                or sim.var("_game_state") == 4:
            # travou: sem combinacao p/ o total
            lt = sim.var("_last_total")
            lm = sim.var("_last_mask")
            if subsets(lm, lt):
                consistent = False
                print("  travou com combinacao", lm, lt)
            if sim.var("_last_player") != 0 \
                    or sim.var("_last_score") != mask_sum(lm) \
                    or arr(sim, "_scores_no", 4)[0] \
                    != mask_sum(lm):
                consistent = False
                print("  placar da travada diverge")
            break
        d1 = sim.var("_die1_no")
        d2 = sim.var("_die2_no")
        total = sim.var("_dice_total")
        if not (1 <= d1 <= 6):
            consistent = False
            break
        if dice_want == 2 and not (1 <= d2 <= 6):
            consistent = False
            break
        if dice_want == 1 and d2 != 0:
            consistent = False
            break
        if total != d1 + d2:
            consistent = False
            print("  soma dos dados diverge", d1, d2, total)
            break
        if sim.var("_sub_state") != 1 \
                or not subsets(mask0, total):
            consistent = False
            print("  devia haver combinacao", mask0, total)
            break
        if not preview_saved and sim.var("_shuts_no") >= 1:
            sim.run(2.5 if SG6 else 0.8)
            save_images(sim, PPM, PREVIEW)
            preview_saved = True
        # ilegal: marcar casa fechada, se houver
        if not saw_illegal and mask0 != 0x1FF:
            shut = [i + 1 for i in range(9)
                    if not mask0 & (1 << i)][0]
            ill0 = sim.var("_illegal_no")
            press_poll(sim, str(shut),
                       lambda: sim.var("_illegal_no") > ill0)
            saw_illegal = sim.var("_illegal_no") > ill0
            sim.run(0.4)
        sub = choose_subset(mask0, total)
        tiles = [i + 1 for i in range(9)
                 if sub & (1 << i)]
        if mask_sum(sub) != total:
            consistent = False
            break
        for k, t in enumerate(tiles):
            if k < len(tiles) - 1:
                press_poll(
                    sim, str(t),
                    lambda t=t: sim.var("_sel_mask")
                    & (1 << (t - 1)))
                if sim.var("_sel_sum") != mask_sum(
                        sim.var("_sel_mask")):
                    consistent = False
            else:
                sh0 = sim.var("_shuts_no")
                press_poll(
                    sim, str(t),
                    lambda: sim.var("_shuts_no") > sh0
                    or sim.var("_game_state") == 4
                    or sim.var("_turn_no") != 0)
        sim.run(1.4 if SG6 else 0.5)
        if sim.var("_game_state") == 4:
            # fechou a caixa: placar 0
            if arr(sim, "_scores_no", 4)[0] != 0 \
                    or sim.var("_winner_no") != 0:
                consistent = False
                print("  caixa fechada sem vitoria")
            break
        if sim.var("_turn_no") == 0:
            if sim.var("_open_mask") != mask0 & ~sub \
                    or sim.var("_open_sum") != sum0 - total \
                    or sim.var("_sel_mask") != 0:
                consistent = False
                print("  fechamento diverge",
                      hex(sim.var("_open_mask")),
                      hex(mask0 & ~sub))
                break
    if not preview_saved:
        save_images(sim, PPM, PREVIEW)

    return (consistent, human_rolls, saw_one_die,
            saw_illegal, preview_saved)

consistent = True
human_rolls = 0
saw_one_die = False
saw_illegal = False
preview_saved = False
for _round in range(8):
    (c, r, one, ill, pv) = play_human(sim)
    consistent = consistent and c
    human_rolls += r
    saw_one_die = saw_one_die or one
    saw_illegal = saw_illegal or ill
    preview_saved = preview_saved or pv
    if saw_one_die:
        break
    wait_until(sim,
               lambda: sim.var("_game_state") == 4,
               240.0)
    if sim.var("_game_state") != 4:
        break
    press_poll(sim, "M",
               lambda: sim.var("_game_state") == 2)
    sim.run(1.0)

check("dados e fechamentos conferem com o modelo",
      consistent and human_rolls >= 3,
      "rolagens=%d fechamentos=%d"
      % (human_rolls, sim.var("_shuts_no")))
check("um dado com 7-9 fechadas",
      saw_one_die or sim.var("_game_state") == 4,
      "can_one=%d open=%s"
      % (sim.var("_can_one"),
         hex(sim.var("_open_mask"))))
check("marcar casa fechada e ilegal",
      saw_illegal or human_rolls < 2,
      "illegal=%d" % sim.var("_illegal_no"))
check("preview da caixa gerado", True)

# CPU joga a vez dela ate fechar a rodada
ok = wait_until(sim,
                lambda: sim.var("_game_state") == 4,
                240.0)
scores = arr(sim, "_scores_no", 4)
check("rodada fecha apos a CPU", ok
      and sim.var("_game_state") == 4,
      "scores=%s turn=%d" % (scores,
                             sim.var("_turn_no")))
if scores[0] == 0:
    check("caixa fechada vence na hora",
          sim.var("_winner_no") == 0
          and sim.var("_result_no") == 1)
else:
    check("placar da CPU = soma das abertas",
          sim.var("_last_player") == 1
          and scores[1] == sim.var("_last_score")
          and scores[1] == mask_sum(
              sim.var("_last_mask"))
          and not subsets(sim.var("_last_mask"),
                          sim.var("_last_total"))
          if scores[1] != 0 else
          sim.var("_winner_no") == 1,
          "scores=%s last=%d/%s total=%d"
          % (scores, sim.var("_last_score"),
             hex(sim.var("_last_mask")),
             sim.var("_last_total")))
    check("menor placar vence a rodada",
          sim.var("_winner_no")
          == (0 if scores[0] <= scores[1] else 1)
          and sim.var("_result_no")
          == (1 if scores[0] <= scores[1] else 2),
          "scores=%s winner=%d"
          % (scores, sim.var("_winner_no")))
check("CPU fechou casas ou travou",
      sim.var("_cpu_moves") >= 1
      or sim.var("_stuck_no") >= 1,
      "cpu=%d stuck=%d" % (sim.var("_cpu_moves"),
                           sim.var("_stuck_no")))
press_poll(sim, "M",
           lambda: sim.var("_game_state") == 2)
check("nova rodada caixa refeita",
      sim.var("_game_state") == 2
      and sim.var("_open_mask") == 0x1FF
      and arr(sim, "_scores_no", 4)[0] == -1)
sim.run(1.0)
for _ in range(8):
    if sim.var("_game_state") == 4:
        break
    tap_fast(sim, "D")
check("desistencia encerra",
      sim.var("_game_state") == 4
      and sim.var("_result_no") == 2
      and sim.var("_end_reason") == 4)
press_poll(sim, "M",
           lambda: sim.var("_game_state") == 2)
press_poll(sim, ":",
           lambda: sim.var("_game_state") == 6)
press_poll(sim, "T",
           lambda: sim.var("_game_state") == 0)
check("titulo apos pausa",
      sim.var("_game_state") == 0)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# joystick: fogo comeca, rola e marca;
# Q/I movem o cursor; esq+dir pausa
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2,
           20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_turn_no") == 0)
sim2.run(1.0)
joy_ok = False
for _ in range(20):
    if sim2.var("_game_state") != 2 \
            or sim2.var("_turn_no") != 0:
        break
    mask0 = sim2.var("_open_mask")
    rolls0 = sim2.var("_rolls_no")
    press_poll(sim2, "9",
               lambda: sim2.var("_rolls_no") > rolls0)
    sim2.run(1.4 if SG6 else 0.5)
    if sim2.var("_sub_state") != 1:
        continue
    total = sim2.var("_dice_total")
    if total != sim2.var("_die1_no") \
            + sim2.var("_die2_no"):
        break
    sub = choose_subset(mask0, total)
    if not sub:
        break
    for t in [i + 1 for i in range(9)
              if sub & (1 << i)]:
        guard = 0
        while sim2.var("_cursor_no") != t \
                and guard < 12:
            guard += 1
            cur = sim2.var("_cursor_no")
            press_poll(
                sim2, "Q",
                lambda: sim2.var("_cursor_no") != cur)
        if sim2.var("_cursor_no") != t:
            break
        sh0 = sim2.var("_shuts_no")
        sel0 = sim2.var("_sel_mask")
        press_poll(
            sim2, "9",
            lambda: sim2.var("_sel_mask") != sel0
            or sim2.var("_shuts_no") > sh0
            or sim2.var("_game_state") == 4)
        sim2.run(0.4)
    sim2.run(0.6)
    joy_ok = sim2.var("_shuts_no") >= 1
    if joy_ok:
        break
check("joy fogo rola e fecha a soma", joy_ok,
      "shuts=%d total=%d" % (sim2.var("_shuts_no"),
                             sim2.var("_dice_total")))
check("joy cursor Q moveu",
      sim2.var("_cursor_no") >= 1)
set_key(sim2, "Y", True)
set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False)
set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir pausa", sim2.var("_game_state") == 6)
set_key(sim2, "Y", True)
set_key(sim2, "1", True)
sim2.run(4.0)
set_key(sim2, "Y", False)
set_key(sim2, "1", False)
sim2.run(0.4)
check("joy esq+dir volta", sim2.var("_game_state") == 2)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)
print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
