"""Smoke CHECKERS (ZX81/TS1000, Biocal Software). Mesmo roteiro nas 3 versoes, sem pokes."""
import re
import sys
import z80
from collections import deque

BIN = sys.argv[1] if len(sys.argv) > 1 else "checkers"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/checkers-sg6-screen.ppm" if SG6 else
    "/tmp/checkers-mono-screen.ppm" if MONO else
    "/tmp/checkers-screen.ppm")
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
             "_enemy_no", "_bullet_no", "_lamp_left",
             "_ticks", "_board_cells", "_diff_opt",
             "_mode_opt", "_first_opt", "_human_pieces",
             "_cpu_pieces", "_move_count", "_sel_x",
             "_sel_y", "_must_cap", "_winner_no",
             "_cur_player", "_chain_no",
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


def board(sim):
    base = symbols["_board_cells"]
    return [sim.m.memory[base + i] for i in range(64)]


def side_of(p):
    return 0 if p in (1, 2) else 1 if p in (3, 4) else -1


def gen_moves(b, side):
    caps, simples = [], []
    for y in range(8):
        for x in range(8):
            p = b[y * 8 + x]
            if side_of(p) != side:
                continue
            for dy in (-1, 1):
                if p not in (2, 4) and dy != (-1 if side == 0 else 1):
                    continue
                for dx in (-1, 1):
                    nx, ny = x + dx, y + dy
                    if not (0 <= nx < 8 and 0 <= ny < 8):
                        continue
                    if b[ny * 8 + nx] == 0:
                        simples.append((y * 8 + x, ny * 8 + nx, -1))
                    elif side_of(b[ny * 8 + nx]) != side:
                        jx, jy = x + 2 * dx, y + 2 * dy
                        if 0 <= jx < 8 and 0 <= jy < 8 \
                                and b[jy * 8 + jx] == 0:
                            caps.append((y * 8 + x, jy * 8 + jx,
                                         ny * 8 + nx))
    return caps if caps else simples


def goto(sim, tx, ty, joy=False):
    for _ in range(24):
        x, y = sim.var("_player_x"), sim.var("_player_y")
        if (x, y) == (tx, ty):
            return True
        if tx > x:
            tap_fast(sim, "1" if joy else "P")
        elif tx < x:
            tap_fast(sim, "Y" if joy else "O")
        elif ty > y:
            tap_fast(sim, "Q" if joy else "Z")
        else:
            tap_fast(sim, "I" if joy else "A")
    return (sim.var("_player_x"), sim.var("_player_y")) == (tx, ty)


def confirm(sim, joy=False):
    tap_fast(sim, "9" if joy else "M")


def play_move(sim, mv, joy=False):
    frm, to, cap = mv
    goto(sim, frm % 8, frm // 8, joy)
    confirm(sim, joy)
    goto(sim, to % 8, to // 8, joy)
    confirm(sim, joy)


def wait_turn(sim, side, maxsec=30, min_moves=0):
    for _ in range(maxsec * 2):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_cur_player") == side \
                and sim.var("_chain_no") == 0 \
                and sim.var("_move_count") >= min_moves:
            # deixa o redesenho/contagem terminar
            sim.run(0.5)
            return True
        sim.run(0.5)
    return False


def wait_state(sim, st, maxsec=20):
    for _ in range(maxsec * 2):
        if sim.var("_game_state") == st:
            return True
        sim.run(0.5)
    return sim.var("_game_state") == st


def exit_to_title(sim):
    # T pausa, T de novo sai; repete se uma
    # tecla se perder no redesenho das linhas
    for _ in range(5):
        if sim.var("_game_state") == 0:
            return True
        tap(sim, "T")
        wait_state(sim, 0, 3)
    return sim.var("_game_state") == 0


def counts_ok(sim):
    b = board(sim)
    h = sum(1 for p in b if side_of(p) == 0)
    c = sum(1 for p in b if side_of(p) == 1)
    return h == sim.var("_human_pieces") \
        and c == sim.var("_cpu_pieces") \
        and h == sim.var("_lives") \
        and c == sim.var("_enemy_no")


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
save_images(sim, "/tmp/checkers-title.ppm", PREVIEW_TITLE)

tap_fast(sim, "A")
check("A nivel 2", sim.var("_skill_mode") == 1)
tap_fast(sim, "A")
check("A nivel 3", sim.var("_skill_mode") == 2)
tap_fast(sim, "A")
check("A nivel 1", sim.var("_skill_mode") == 0)
tap_fast(sim, "Z")
check("Z modo 2 jog", sim.var("_players_mode") == 1)
tap_fast(sim, "Z")
check("Z modo demo", sim.var("_players_mode") == 2)
tap_fast(sim, "Z")
check("Z modo cpu", sim.var("_players_mode") == 0)
tap_fast(sim, "2")
check("2 cpu comeca", sim.var("_first_opt") == 1)
tap_fast(sim, "2")
check("2 voce comeca", sim.var("_first_opt") == 0)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(0.5)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0)
b = board(sim)
init_ok = True
for y in range(8):
    for x in range(8):
        want = 0
        if (x + y) & 1:
            if y < 3:
                want = 3
            if y > 4:
                want = 1
        if b[y * 8 + x] != want:
            init_ok = False
check("posicao inicial 12x12", init_ok
      and sim.var("_human_pieces") == 12
      and sim.var("_cpu_pieces") == 12
      and sim.var("_must_cap") == 0
      and sim.var("_cur_player") == 0)
check("cursor na peca inicial",
      (sim.var("_player_x"), sim.var("_player_y")) == (0, 5))
sim.run(0.37)
save_images(sim, PPM, PREVIEW)

# selecao ilegal: casa vazia
goto(sim, 1, 4)
confirm(sim)
check("selecionar vazio recusado", sim.var("_sel_x") == -1)
# jogada ilegal: peca (0,5) para (0,3)
goto(sim, 0, 5)
confirm(sim)
check("peca selecionada", sim.var("_sel_x") == 0
      and sim.var("_sel_y") == 5)
b0 = board(sim)
goto(sim, 0, 3)
confirm(sim)
check("jogada ilegal recusada", board(sim) == b0
      and sim.var("_move_count") == 0)
goto(sim, 0, 5)
confirm(sim)
check("desseleciona na propria casa", sim.var("_sel_x") == -1)

# Q inerte no teclado
pos0 = (sim.var("_player_x"), sim.var("_player_y"))
tap_fast(sim, "Q"); sim.run(0.3)
check("Q inerte no teclado",
      (sim.var("_player_x"), sim.var("_player_y")) == pos0)

# pausa
tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.3)
check("pausa volta", sim.var("_game_state") == 2)

# jogada legal + resposta da CPU
play_move(sim, (5 * 8 + 0, 4 * 8 + 1, -1))
check("jogada legal aplicada",
      board(sim)[4 * 8 + 1] in (1, 2)
      or sim.var("_move_count") >= 1,
      "lances=%d" % sim.var("_move_count"))
ok = wait_turn(sim, 0)
check("CPU respondeu", ok and sim.var("_move_count") >= 2,
      "lances=%d vez=%d" % (sim.var("_move_count"),
                            sim.var("_cur_player")))
check("contagem consistente apos CPU", counts_ok(sim),
      "voce=%d cpu=%d" % (sim.var("_human_pieces"),
                          sim.var("_cpu_pieces")))

# partida guiada ate captura obrigatoria executada
cap_done = sim.var("_hits_no") > 0
mandatory_tested = False
for _ in range(40):
    if cap_done and mandatory_tested:
        break
    if sim.var("_game_state") != 2:
        break
    if not wait_turn(sim, 0):
        break
    b = board(sim)
    moves = gen_moves(b, 0)
    if not moves:
        break
    caps = [m for m in moves if m[2] >= 0]
    if caps and not mandatory_tested:
        check("captura obrigatoria sinalizada",
              sim.var("_must_cap") == 1)
        # tentar selecionar peca que nao captura
        cap_froms = set(m[0] for m in caps)
        others = [i for i, p in enumerate(b)
                  if side_of(p) == 0 and i not in cap_froms]
        if others:
            goto(sim, others[0] % 8, others[0] // 8)
            confirm(sim)
            check("peca sem captura recusada",
                  sim.var("_sel_x") == -1)
        else:
            # tentar destino simples da peca que captura
            frm = caps[0][0]
            goto(sim, frm % 8, frm // 8)
            confirm(sim)
            b1 = board(sim)
            goto(sim, frm % 8, max(0, frm // 8 - 1))
            confirm(sim)
            check("lance simples recusado", board(sim) == b1)
            goto(sim, frm % 8, frm // 8)
            confirm(sim)  # desseleciona
        mandatory_tested = True
    cpu_before = sim.var("_cpu_pieces")
    moves_before = sim.var("_move_count")
    mv = caps[0] if caps else moves[len(moves) // 2]
    play_move(sim, mv)
    # captura multipla encadeada, se houver
    for _ in range(6):
        if sim.var("_chain_no") == 0:
            break
        b = board(sim)
        cont = [m for m in gen_moves(b, 0)
                if m[2] >= 0
                and m[0] == sim.var("_sel_y") * 8
                + sim.var("_sel_x")]
        if not cont:
            break
        goto(sim, cont[0][1] % 8, cont[0][1] // 8)
        confirm(sim)
    if caps:
        check("captura executada",
              sim.var("_cpu_pieces") < cpu_before,
              "cpu %d->%d" % (cpu_before,
                              sim.var("_cpu_pieces")))
        cap_done = True
    wait_turn(sim, 0, min_moves=moves_before + 2)
    if not counts_ok(sim):
        b = board(sim)
        check("contagem consistente na partida", False,
              "tab h=%d c=%d vars hp=%d cpu=%d lives=%d enemy=%d lances=%d vez=%d chain=%d estado=%d" % (
                  sum(1 for q in b if side_of(q) == 0),
                  sum(1 for q in b if side_of(q) == 1),
                  sim.var("_human_pieces"), sim.var("_cpu_pieces"),
                  sim.var("_lives"), sim.var("_enemy_no"),
                  sim.var("_move_count"), sim.var("_cur_player"),
                  sim.var("_chain_no"), sim.var("_game_state")))
        break
check("captura alcancada na partida guiada", cap_done,
      "capturas=%d pts=%d" % (sim.var("_hits_no"),
                              sim.var("_score")))
check("obrigatoriedade testada", mandatory_tested)
check("pontos por captura", sim.var("_score") >= 10,
      str(sim.var("_score")))
check("contagem final consistente", counts_ok(sim))
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# volta ao titulo pela pausa e testa 2 jogadores
if sim.var("_game_state") == 2:
    wait_turn(sim, 0)
    exit_to_title(sim)
check("titulo apos pausa", sim.var("_game_state") == 0)
tap_fast(sim, "Z")  # 2 jogadores
tap(sim, "M"); sim.run(0.5)
check("2 jogadores comeca", sim.var("_game_state") == 2
      and sim.var("_mode_opt") == 1)
play_move(sim, (5 * 8 + 2, 4 * 8 + 3, -1))
check("jog2 assume a vez", sim.var("_cur_player") == 1
      and sim.var("_move_count") == 1)
b = board(sim)
mv = gen_moves(b, 1)[0]
play_move(sim, mv)
check("jog2 jogou e devolveu", sim.var("_cur_player") == 0
      and sim.var("_move_count") == 2)
exit_to_title(sim)
check("titulo apos 2 jog", sim.var("_game_state") == 0)

# demonstracao automatica
tap_fast(sim, "Z")  # demo
tap(sim, "M"); sim.run(0.5)
check("demo comeca", sim.var("_game_state") == 2
      and sim.var("_mode_opt") == 2)
for _ in range(40):
    if sim.var("_move_count") >= 2:
        break
    sim.run(0.5)
check("demo joga sozinha", sim.var("_move_count") >= 2,
      "lances=%d" % sim.var("_move_count"))
check("demo contagem consistente", counts_ok(sim))
tap(sim, "M"); wait_state(sim, 0)
check("demo sai p/ titulo", sim.var("_game_state") == 0)

# joystick 1
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(0.5)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
goto(sim2, 2, 5, joy=True)
check("joy cursor move",
      (sim2.var("_player_x"), sim2.var("_player_y")) == (2, 5))
goto(sim2, 2, 6, joy=True)
check("joy baixo (Q) move", sim2.var("_player_y") == 6)
goto(sim2, 0, 5, joy=True)
play_move(sim2, (5 * 8 + 0, 4 * 8 + 1, -1), joy=True)
ok = wait_turn(sim2, 0)
check("joy jogada + CPU responde", ok
      and sim2.var("_move_count") >= 2,
      "lances=%d" % sim2.var("_move_count"))
check("joy contagem consistente", counts_ok(sim2))
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
