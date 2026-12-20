"""Smoke DO NOT PASS GO (tabuleiro) (ZX81). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "do-not-pass-go"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/do-not-pass-go-sg6-screen.ppm" if SG6 else
    "/tmp/do-not-pass-go-mono-screen.ppm" if MONO else
    "/tmp/do-not-pass-go-screen.ppm")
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
             "_mode_opt", "_first_opt",
             "_n_players", "_turn_no",
             "_target_no", "_money_no",
             "_pos_no", "_alive_no",
             "_owner_no", "_dice1_no",
             "_dice2_no", "_rolls_no",
             "_buys_no", "_rents_no",
             "_chance_no", "_jail_no",
             "_bankrupt_no", "_go_no",
             "_turns_no", "_rounds_no",
             "_winner_no", "_end_reason",
             "_last_square", "_last_amount",
             "_illegal_no", "_cpu_steps",
             "_control_joystick_mode",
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


def arr(sim, name, n):
    base = symbols[name]
    out = []
    for i in range(n):
        v = sim.m.memory[base + i * 2] | \
            (sim.m.memory[base + i * 2 + 1] << 8)
        out.append(v - 0x10000 if v & 0x8000 else v)
    return out


PRICE = [0,60,0,60,0,200,100,0,100,0,120,150,
         140,0,160,200,180,0,180,0,220,0,240,0]


def consistent(sim):
    n = sim.var("_n_players")
    money = arr(sim, "_money_no", 4)
    pos = arr(sim, "_pos_no", 4)
    alive = arr(sim, "_alive_no", 4)
    owner = arr(sim, "_owner_no", 24)
    ok = 2 <= n <= 4
    ok = ok and all(0 <= pos[p] < 24 for p in range(n))
    ok = ok and all(o == -1 or 0 <= o < n for o in owner)
    for p in range(n):
        if alive[p]:
            ok = ok and money[p] >= 0
        else:
            ok = ok and all(o != p for o in owner)
    nw0 = money[0] + sum(PRICE[i] for i in range(24)
                         if owner[i] == 0)
    ok = ok and sim.var("_score") == max(0, nw0)
    return ok, "n=%d dinheiro=%s pos=%s donos=%d" % (
        n, money[:n], pos[:n],
        sum(1 for o in owner if o >= 0))


def wait_state(sim, states, tries=30):
    for _ in range(tries):
        if sim.var("_game_state") in states:
            return True
        sim.run(1.0)
    return sim.var("_game_state") in states


def play_until_over(sim, buy_key, refuse_key,
                    max_steps=300):
    """Joga sem pokes: rola, compra/recusa,
    espera CPUs, ate o fim ou o limite."""
    for _ in range(max_steps):
        st = sim.var("_game_state")
        if st == 5:
            return True
        if st == 2:
            tap_fast(sim, buy_key)
        elif st == 6:
            # compra se barato, senao recusa
            sq = arr(sim, "_pos_no", 4)[0]
            if PRICE[sq] <= 120:
                tap_fast(sim, buy_key)
            else:
                tap_fast(sim, refuse_key)
        else:
            sim.run(1.0)
    return sim.var("_game_state") == 5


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
save_images(sim, "/tmp/do-not-pass-go-title.ppm",
            PREVIEW_TITLE)

# opcoes: A jogadores 2->3->4->2
tap_fast(sim, "A"); check("A 3 jogadores",
                          sim.var("_first_opt") == 1)
tap_fast(sim, "A"); tap_fast(sim, "A")
check("A volta a 2", sim.var("_first_opt") == 0)
# Z rodadas 10->20->30->50->10
tap_fast(sim, "Z"); check("Z 20 rodadas",
                          sim.var("_mode_opt") == 1)
tap_fast(sim, "Z"); tap_fast(sim, "Z")
tap_fast(sim, "Z")
check("Z volta a 10", sim.var("_mode_opt") == 0)
# 2 nivel CPU normal->forte->mestre->facil->normal
tap_fast(sim, "2"); check("2 forte",
                          sim.var("_diff_opt") == 2)
tap_fast(sim, "2"); tap_fast(sim, "2")
tap_fast(sim, "2")
check("2 normal", sim.var("_diff_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap_fast(sim, "M"); sim.run(1.5)
check("teclado comeca, sua vez",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_turn_no") == 0)
check("2 jogadores, meta 10, 1500 cada",
      sim.var("_n_players") == 2
      and sim.var("_target_no") == 10
      and arr(sim, "_money_no", 4)[:2] == [1500, 1500])
ok, det = consistent(sim)
check("estado inicial consistente", ok, det)
hold(sim, "Q", 0.4); sim.run(0.3)
check("Q inerte no teclado",
      sim.var("_game_state") == 2
      and sim.var("_rolls_no") == 0)
tap_fast(sim, "M"); sim.run(0.5)
check("M rola 2 dados 1-6",
      sim.var("_rolls_no") >= 1
      and 1 <= sim.var("_dice1_no") <= 6
      and 1 <= sim.var("_dice2_no") <= 6,
      "%d+%d" % (sim.var("_dice1_no"),
                 sim.var("_dice2_no")))
ok, det = consistent(sim)
check("apos rolagem consistente", ok, det)
wait_state(sim, (2, 6, 5))
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
counts = sim.colors()
check("tabuleiro desenhado",
      sum(counts[1:]) > 500 if not MONO
      else counts[0] > 500, str(counts))

check("partida termina sem pokes",
      play_until_over(sim, "M", "Z"))
ok, det = consistent(sim)
check("fim consistente", ok, det)
check("vencedor e end_reason conferem",
      0 <= sim.var("_winner_no") < 2
      and (sim.var("_end_reason") == 1)
      == (sim.var("_winner_no") == 0),
      "venc=%d turnos=%d rolagens=%d compras=%d "
      "alugueis=%d sorte=%d prisao=%d falencias=%d"
      % (sim.var("_winner_no"), sim.var("_turns_no"),
         sim.var("_rolls_no"), sim.var("_buys_no"),
         sim.var("_rents_no"), sim.var("_chance_no"),
         sim.var("_jail_no"),
         sim.var("_bankrupt_no")))
check("houve compras na partida",
      sim.var("_buys_no") > 0)
check("recorde acompanha pontos",
      sim.var("_hi_score") >= sim.var("_score"))

sim.run(2.0)
tap_fast(sim, "M"); sim.run(2.0)
check("M volta ao titulo apos fim",
      sim.var("_game_state") == 0)
tap_fast(sim, "M"); sim.run(2.0)
check("nova partida jogando",
      sim.var("_game_state") == 2
      and sim.var("_turns_no") == 0)
hold(sim, "T", 2.0); sim.run(1.0)
check("pausa estado 3", sim.var("_game_state") == 3)
hold(sim, "\n", 2.0); sim.run(1.0)
check("pausa volta", sim.var("_game_state") == 2)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# 4 jogadores: CPUs jogam sozinhas
sim3 = Sim(); sim3.run(2.0)
tap_fast(sim3, "A"); tap_fast(sim3, "A")
tap_fast(sim3, "M"); sim3.run(1.5)
check("4 jogadores comeca",
      sim3.var("_n_players") == 4
      and sim3.var("_game_state") == 2)
check("partida 4P termina",
      play_until_over(sim3, "M", "Z", max_steps=400))
ok, det = consistent(sim3)
check("4P fim consistente", ok, det)
check("4P vencedor valido",
      0 <= sim3.var("_winner_no") < 4)

# joystick: fogo rola/compra, Q recusa
sim2 = Sim(); sim2.run(2.0)
tap_fast(sim2, "9"); sim2.run(1.5)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_fast(sim2, "O")
check("O inerte no joystick",
      sim2.var("_rolls_no") == 0
      and sim2.var("_game_state") == 2)
tap_fast(sim2, "9"); sim2.run(0.5)
check("joy fogo rola", sim2.var("_rolls_no") >= 1)
check("partida joystick termina",
      play_until_over(sim2, "9", "Q"))
ok, det = consistent(sim2)
check("joystick fim consistente", ok, det)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
