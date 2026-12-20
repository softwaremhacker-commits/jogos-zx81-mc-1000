"""Smoke FAMILY QUIZ (troca declarada: Trivial Pursuit sem edicao ZX81; Family Quiz 6, Sinclair Research, ZX81, 1981). Mesmo roteiro nas 3 versoes, sem pokes (so leitura; le a resposta certa das variaveis): opcoes, ajuda, dado/avanço, acerto pontua e joga de novo, medalha na casa de 6 em 6, erro passa a vez, Q inerte, pausa, vitoria com meta 3, CPU joga, joystick escolhe alternativa e fogo confirma."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "family-quiz"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/family-quiz-sg6-screen.ppm" if SG6 else
    "/tmp/family-quiz-mono-screen.ppm" if MONO else
    "/tmp/family-quiz-screen.ppm")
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
             "_round_no", "_games", "_frame_no",
             "_lives", "_level_no", "_skill_mode",
             "_player_x", "_player_y",
             "_deaths", "_hits_no", "_shots_no",
             "_time_left", "_target_x", "_target_y",
             "_end_reason", "_control_joystick_mode",
             "_players_mode", "_cell_x", "_cell_y",
             "_phase_no", "_kills_no", "_quota_no",
             "_trapped_no", "_holes_no", "_digs_no",
             "_bonks_no", "_bottle_no", "_pfloor_no",
             "_exit_x", "_facing_no",
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ball_dx", "_ticks", "_treasure_x", "_guard_x",
             "_treasure_y", "_treasure_state", "_guard_y",
             "_guard_state", "_cell_state", "_grid_cells", "_speed_opt", "_cross_no", "_reveal_no", "_landed_no",
             "_n_players", "_cpu_on", "_meta_no", "_die_no",
             "_cat_no", "_q_no", "_correct_no", "_sel_no",
             "_winner_no", "_turns_no", "_right_no",
             "_wrong_no", "_last_result", "_medal_no",
             "_pos_arr", "_pts_arr", "_medal_arr",
             "_cur_player", "_diff_opt", "_vidas_opt", "_ev_char",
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
    hold(sim, ch, 0.35)
    sim.run(0.6)


def tap_slow(sim, ch):
    hold(sim, ch, 0.9)
    sim.run(0.9)


def arr(sim, name, idx):
    addr = symbols[name] + idx * 2
    v = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return v - 0x10000 if v & 0x8000 else v

def wait_phase(sim, phases, tries=300):
    for _ in range(tries):
        if sim.var("_phase_no") in phases:
            return True
        if sim.var("_game_state") == 5:
            return True
        sim.run(0.1)
    return sim.var("_phase_no") in phases

def roll_to_question(sim, key="M"):
    sim.run(2.0)   # assenta desenho anterior
    tap_slow(sim, key)
    ok = wait_phase(sim, (3,))
    sim.run(2.0)   # assenta desenho da pergunta
    return ok

sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho", sum(counts[1:]) > 200
      if not MONO else counts[0] > 200, str(counts))
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
save_images(sim, "/tmp/family-quiz-title.ppm", PREVIEW_TITLE)

# opcoes: A jogadores 2->3->4->1->2, B CPU sim->nao,
# 2 medalhas 6->3 (meta curta p/ vencer no smoke)
tap_fast(sim, "A"); check("A 3 jogadores", sim.var("_diff_opt") == 2)
tap_fast(sim, "A"); check("A 4 jogadores", sim.var("_diff_opt") == 3)
tap_fast(sim, "A"); check("A 1 jogador", sim.var("_diff_opt") == 0)
tap_fast(sim, "A"); check("A 2 jogadores", sim.var("_diff_opt") == 1)
tap_fast(sim, "B"); check("B CPU nao", sim.var("_vidas_opt") == 0)
tap_fast(sim, "2"); check("2 meta 3", sim.var("_speed_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
check("2 humanos meta 3 fase rolar",
      sim.var("_n_players") == 2
      and sim.var("_cpu_on") == 0
      and sim.var("_meta_no") == 3
      and sim.var("_phase_no") == 0
      and sim.var("_cur_player") == 0)

tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_phase_no") == 0
      and sim.var("_turns_no") == 0)

tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

bad = 0
medals_seen = 0
preview_done = False
# 1a jogada: acerta (pontua, joga de novo)
# 2a jogada: erra (passa a vez)
# depois: sempre acerta ate vencer com 3 medalhas
for turn in range(400):
    if sim.var("_game_state") == 5:
        break
    p = sim.var("_cur_player")
    pos0 = arr(sim, "_pos_arr", p)
    pts0 = arr(sim, "_pts_arr", p)
    med0 = arr(sim, "_medal_arr", p)
    if not roll_to_question(sim):
        bad += 1
        print("  sem pergunta, fase", sim.var("_phase_no"))
        break
    die = sim.var("_die_no")
    pos = arr(sim, "_pos_arr", p)
    cat = sim.var("_cat_no")
    q = sim.var("_q_no")
    if not (1 <= die <= 6):
        bad += 1; print("  dado", die); break
    if pos != (pos0 + die) % 36:
        bad += 1; print("  avanco", pos0, die, pos); break
    exp_cat = pos // 6 if pos % 6 == 0 else pos % 6
    if cat != exp_cat or not (cat * 8 <= q < cat * 8 + 8):
        bad += 1; print("  categoria", pos, cat, q); break
    if not preview_done:
        sim.run(0.5)
        save_images(sim, PPM, PREVIEW)
        preview_done = True
    correct = sim.var("_correct_no")
    if turn == 1:
        choice = (correct + 1) % 4
    else:
        choice = correct
    tap_slow(sim, "ABCD"[choice])
    wait_phase(sim, (0,), tries=300)
    pts = arr(sim, "_pts_arr", p)
    med = arr(sim, "_medal_arr", p)
    if choice == correct:
        gain = 100
        if pos % 6 == 0 and not (med0 & (1 << cat)):
            gain += 200
            medals_seen += 1
            if not (med & (1 << cat)):
                bad += 1; print("  medalha nao gravou"); break
        if pts != pts0 + gain:
            bad += 1; print("  pontos", pts0, pts, gain); break
        if sim.var("_game_state") != 5 and \
                sim.var("_cur_player") != p:
            bad += 1; print("  acerto devia repetir"); break
    else:
        if pts != pts0:
            bad += 1; print("  erro pontuou"); break
        if sim.var("_cur_player") == p:
            bad += 1; print("  erro devia passar"); break
check("jogadas consistentes (dado/avanco/categoria/pontos)",
      bad == 0, "turnos=%d" % sim.var("_turns_no"))
check("medalhas coletadas", medals_seen >= 3,
      "medalhas=%d" % medals_seen)
check("vitoria com meta 3",
      sim.var("_game_state") == 5
      and sim.var("_winner_no") in (0, 1),
      "vencedor=%d" % sim.var("_winner_no"))
check("acertos e erro contados",
      sim.var("_right_no") >= 3
      and sim.var("_wrong_no") == 1,
      "certos=%d errados=%d" % (sim.var("_right_no"),
                                sim.var("_wrong_no")))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# CPU: volta ao titulo, liga CPU, erra de proposito
tap(sim, "M"); sim.run(1.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
tap_fast(sim, "B")
check("B CPU sim", sim.var("_vidas_opt") == 1)
tap(sim, "M"); sim.run(1.0)
check("com CPU comeca", sim.var("_cpu_on") == 1
      and sim.var("_n_players") == 2)
if roll_to_question(sim):
    wrong = (sim.var("_correct_no") + 1) % 4
    tap_slow(sim, "ABCD"[wrong])
    for _ in range(600):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_cur_player") == 0 and \
                sim.var("_phase_no") == 0 and \
                sim.var("_turns_no") >= 2:
            break
        sim.run(0.1)
check("CPU jogou a vez dela",
      sim.var("_turns_no") >= 2
      and (arr(sim, "_pts_arr", 1) > 0
           or sim.var("_wrong_no") >= 2
           or sim.var("_game_state") == 5),
      "turnos=%d pts_cpu=%d" % (sim.var("_turns_no"),
                                arr(sim, "_pts_arr", 1)))

# joystick: fogo rola, direcoes escolhem, fogo confirma
sim2 = Sim()
sim2.run(2.0)
tap_fast(sim2, "2")   # meta 3 (nao importa aqui)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
ok_roll = roll_to_question(sim2, "9")
check("fogo rola ate a pergunta", ok_roll
      and sim2.var("_phase_no") == 3)
sim2.run(2.0)
tap_slow(sim2, "Q")
check("joy baixo (Q) escolhe C", sim2.var("_sel_no") == 2)
correct = sim2.var("_correct_no")
tap_slow(sim2, ["I", "1", "Q", "Y"][correct])
check("joy escolhe a certa", sim2.var("_sel_no") == correct)
tap_slow(sim2, "9")
wait_phase(sim2, (0,), tries=300)
check("fogo confirma e acerta",
      sim2.var("_right_no") == 1
      and arr(sim2, "_pts_arr", 0) >= 100)
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
