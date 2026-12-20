"""Smoke BAR-DICE (dados de bar) (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "bar-dice"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/bar-dice-sg6-screen.ppm" if SG6 else
    "/tmp/bar-dice-mono-screen.ppm" if MONO else
    "/tmp/bar-dice-screen.ppm")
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
             "_games", "_frame_no", "_diff_opt",
             "_mode_opt", "_first_opt", "_dice_p",
             "_dice_c", "_hold_p", "_hold_c",
             "_cursor_no", "_rolls_left",
             "_cpu_rolls_left", "_turn_no",
             "_opener_no", "_target_no", "_wins_no",
             "_losses_no", "_draws_no", "_rounds_no",
             "_hand_p_rank", "_hand_c_rank",
             "_hand_p_pts", "_hand_c_pts",
             "_last_winner", "_last_pts", "_bonus_no",
             "_rolls_no", "_holds_no", "_illegal_no",
             "_end_reason", "_control_joystick_mode",
             "_ev_char", "__BSS_END_head"):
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
    hold(sim, ch, 0.45); sim.run(1.7)


def tap_fast(sim, ch):
    hold(sim, ch, 0.35); sim.run(0.6)


def arr(sim, name, n=5):
    base = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[base + i * 2] | \
            (sim.m.memory[base + i * 2 + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


def eval_hand(dice):
    from collections import Counter
    cnt = Counter(dice)
    groups = sorted(cnt.items(),
                    key=lambda kv: (kv[1], kv[0]),
                    reverse=True)
    tie = []
    for v, c in groups:
        tie += [v] * c
    maxc = max(cnt.values())
    pairs = sum(1 for c in cnt.values() if c == 2)
    if maxc == 5:
        rank = 7
    elif maxc == 4:
        rank = 6
    elif maxc == 3 and pairs == 1:
        rank = 5
    elif len(cnt) == 5 and max(dice) - min(dice) == 4:
        rank = 4
    elif maxc == 3:
        rank = 3
    elif pairs == 2:
        rank = 2
    elif pairs == 1:
        rank = 1
    else:
        rank = 0
    return rank, tie, rank * 10 + sum(dice)


def round_consistent(sim):
    dp = arr(sim, "_dice_p")
    dc = arr(sim, "_dice_c")
    if not all(1 <= v <= 6 for v in dp + dc):
        return False, "dados %s %s" % (dp, dc)
    rp, tp, pp = eval_hand(dp)
    rc, tc, pc = eval_hand(dc)
    winner = 0
    if rp > rc or (rp == rc and tp > tc):
        winner = 1
    elif rc > rp or (rp == rc and tc > tp):
        winner = 2
    ok = (rp == sim.var("_hand_p_rank")
          and rc == sim.var("_hand_c_rank")
          and pp == sim.var("_hand_p_pts")
          and pc == sim.var("_hand_c_pts")
          and winner == sim.var("_last_winner"))
    # pontos da rodada e bonus de cinco iguais
    if winner == 1:
        expect = 10 + rp * 10 + (50 if rp == 7 else 0)
    else:
        expect = 0
    ok = ok and sim.var("_last_pts") == expect
    ok = ok and (sim.var("_wins_no")
                 + sim.var("_losses_no")
                 + sim.var("_draws_no")
                 == sim.var("_rounds_no"))
    return ok, "p=%s r%d c=%s r%d venc=%d pts=%d" % (
        dp, rp, dc, rc, winner, sim.var("_last_pts"))


def wait_state(sim, states, tries=25):
    for _ in range(tries):
        if sim.var("_game_state") in states:
            return True
        sim.run(1.0)
    return sim.var("_game_state") in states


sim = Sim(); sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/bar-dice-title.ppm", PREVIEW_TITLE)

# opcoes: A nivel CPU (default 1 normal)
tap_fast(sim, "A"); check("A forte", sim.var("_diff_opt") == 2)
tap_fast(sim, "A"); tap_fast(sim, "A")
check("A facil", sim.var("_diff_opt") == 0)
# Z meta (default 1=3 rodadas)
tap_fast(sim, "Z"); check("Z meta 5", sim.var("_mode_opt") == 2)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
check("Z meta 2", sim.var("_mode_opt") == 0)
# 2 quem abre (default 0 voce)
tap_fast(sim, "2"); check("2 cpu abre", sim.var("_first_opt") == 1)
tap_fast(sim, "2"); tap_fast(sim, "2"); tap_fast(sim, "2")
check("2 voce abre", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(1.5)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("meta 2 aplicada", sim.var("_target_no") == 2)
dp = arr(sim, "_dice_p")
check("dados do jogador 1-6 e 2 rolagens",
      all(1 <= v <= 6 for v in dp)
      and sim.var("_rolls_left") == 2, str(dp))
rp, tp, pp = eval_hand(dp)
check("mao recalculada confere",
      rp == sim.var("_hand_p_rank")
      and pp == sim.var("_hand_p_pts"),
      "rank=%d pts=%d" % (rp, pp))

cur0 = sim.var("_cursor_no")
hold(sim, "Q", 0.4); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_cursor_no") == cur0
      and sim.var("_game_state") == 2)
tap_fast(sim, "P")
check("P move cursor", sim.var("_cursor_no") == cur0 + 1)
tap_fast(sim, "O")
check("O volta cursor", sim.var("_cursor_no") == cur0)
# guarda dado 0, rola: valor guardado nao muda
held_val = arr(sim, "_dice_p")[0]
tap_fast(sim, "M")
check("M guarda dado", arr(sim, "_hold_p")[0] == 1)
tap_fast(sim, "A")
check("A rola e dado guardado fica",
      sim.var("_rolls_left") == 1
      and arr(sim, "_dice_p")[0] == held_val,
      str(arr(sim, "_dice_p")))
tap_fast(sim, "M")
check("M solta dado", arr(sim, "_hold_p")[0] == 0)
tap_fast(sim, "A"); sim.run(0.5)
check("ultima rolagem passa p/ CPU",
      sim.var("_game_state") == 4,
      "estado=%d" % sim.var("_game_state"))
check("CPU termina a rodada",
      wait_state(sim, (6, 5)))
ok, det = round_consistent(sim)
check("rodada consistente (dados/maos/pontos)", ok, det)
sim.run(1.0); save_images(sim, PPM, PREVIEW)

# joga ate o fim da partida (meta 2), parando de imediato
expected = sim.var("_score")
for _ in range(14):
    if sim.var("_game_state") == 5:
        break
    tap(sim, "M"); sim.run(1.0)
    if sim.var("_game_state") != 2:
        tap(sim, "M"); sim.run(1.0)
    if sim.var("_game_state") != 2:
        break
    tap(sim, "Z")
    if not wait_state(sim, (6, 5)):
        break
    ok, det = round_consistent(sim)
    if not ok:
        break
    expected += sim.var("_last_pts")
    if sim.var("_game_state") == 5 \
            and sim.var("_end_reason") == 1:
        expected += 100
check("partida termina na meta",
      sim.var("_game_state") == 5
      and (sim.var("_wins_no") >= 2
           or sim.var("_losses_no") >= 2),
      "v=%d d=%d e=%d rod=%d" % (
          sim.var("_wins_no"), sim.var("_losses_no"),
          sim.var("_draws_no"), sim.var("_rounds_no")))
ok, det = round_consistent(sim)
check("rodada final consistente", ok, det)
check("pontos somam rodadas e bonus",
      sim.var("_score") == expected
      and sim.var("_hi_score") == sim.var("_score"),
      "pontos=%d esperado=%d bonus=%d" % (
          sim.var("_score"), expected,
          sim.var("_bonus_no")))
check("end_reason confere",
      (sim.var("_end_reason") == 1)
      == (sim.var("_wins_no") >= 2))

sim.run(2.0)
tap_fast(sim, "M"); sim.run(2.0)
check("M volta ao titulo apos fim",
      sim.var("_game_state") == 0)
tap_fast(sim, "M"); sim.run(2.0)
check("nova partida jogando",
      sim.var("_game_state") == 2
      and sim.var("_rounds_no") == 0)
hold(sim, "T", 2.0); sim.run(1.0)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 2.0); sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# CPU abre a rodada
sim3 = Sim(); sim3.run(2.0)
tap_fast(sim3, "2")                    # CPU abre
tap_fast(sim3, "M"); sim3.run(1.0)
check("CPU abre: estado 4",
      sim3.var("_game_state") == 4
      and sim3.var("_opener_no") == 1)
check("CPU abre e passa p/ jogador",
      wait_state(sim3, (2,)))
dc = arr(sim3, "_dice_c")
rc, tc, pc = eval_hand(dc)
check("dados da CPU 1-6 e mao confere",
      all(1 <= v <= 6 for v in dc)
      and rc == sim3.var("_hand_c_rank")
      and pc == sim3.var("_hand_c_pts"), str(dc))
sim3.run(2.0); tap(sim3, "Z")
check("para e fecha a rodada",
      wait_state(sim3, (6, 5), tries=5))
ok, det = round_consistent(sim3)
check("rodada CPU-abre consistente", ok, det)

# joystick: comeca, cursor, guarda, rola, para
sim2 = Sim(); sim2.run(2.0)
tap_fast(sim2, "9"); sim2.run(1.5)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_fast(sim2, "1")
check("joy 1 move cursor", sim2.var("_cursor_no") == 1)
tap_fast(sim2, "O")
check("O inerte no joystick", sim2.var("_cursor_no") == 1)
tap_fast(sim2, "9")
check("joy fogo guarda dado",
      arr(sim2, "_hold_p")[1] == 1)
held_val = arr(sim2, "_dice_p")[1]
tap_fast(sim2, "I")
check("joy cima rola, guardado fica",
      sim2.var("_rolls_left") == 1
      and arr(sim2, "_dice_p")[1] == held_val,
      str(arr(sim2, "_dice_p")))
tap_fast(sim2, "Q"); sim2.run(0.5)
check("joy Q para e passa p/ CPU",
      sim2.var("_game_state") == 4)
check("rodada joystick termina",
      wait_state(sim2, (6, 5)))
ok, det = round_consistent(sim2)
check("rodada joystick consistente", ok, det)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
