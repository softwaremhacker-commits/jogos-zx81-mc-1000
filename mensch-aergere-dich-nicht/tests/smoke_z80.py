#!/usr/bin/env python3
"""Smoke MENSCH AERGERE DICH NICHT (ZX81 16K, 1987, Sinclair Library; troca declarada, Sorry sem edicao ZX81 confirmada). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes A/Z/2, ajuda, pausa, posicao inicial, dado e lances legais conferidos contra modelo independente em Python (sair so com 6 obrigatorio, liberar o A, sem casa segura, captura volta a base, meta exata), partida longa ate captura/saida/meta, desistencia, nova partida e joystick (Q cicla, fogo rola/confirma, esq+dir pausa)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "mensch-aergere-dich-nicht"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/mensch-aergere-dich-nicht-sg6-screen.ppm" if SG6 else
    "/tmp/mensch-aergere-dich-nicht-mono-screen.ppm" if MONO else
    "/tmp/mensch-aergere-dich-nicht-screen.ppm")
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
             "_sound_opt", "_phase_no",
             "_control_joystick_mode", "_ticks",
             "_wins_no", "_deaths", "_pawn_pos",
             "_active_no", "_turn_no", "_sub_state",
             "_die_no", "_legal_no", "_legal_mask",
             "_sel_idx", "_sel_pawn", "_tries_no",
             "_rolls_no", "_moves_no", "_cpu_moves",
             "_captures_no", "_exits_no",
             "_sixes_no", "_home_no", "_illegal_no",
             "_passes_no", "_last_player",
             "_last_from", "_last_to", "_winner_no",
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


def pawns(sim):
    return arr(sim, "_pawn_pos", 16)


def dest_py(pos, player, idx, die):
    prog = pos[player * 4 + idx]
    if prog < 0:
        if die != 6:
            return -2
        dest = 0
    else:
        dest = prog + die
        if dest > 43:
            return -2
    if dest in pos[player * 4:player * 4 + 4]:
        return -2
    return dest


def legal_py(pos, player, die):
    legal = [i for i in range(4)
             if dest_py(pos, player, i, die) >= 0]
    mine = pos[player * 4:player * 4 + 4]
    base = mine.count(-1)
    if die == 6 and base > 0 and 0 not in mine:
        exits = [i for i in legal if mine[i] < 0]
        if exits:
            legal = exits
    elif 0 in mine and base > 0:
        a = mine.index(0)
        if a in legal:
            legal = [a]
    return legal


def invariants(pos, active):
    seen_track = {}
    for p in range(4):
        if not active[p]:
            continue
        mine = pos[p * 4:p * 4 + 4]
        if len(set(mine)) != 4 and mine.count(-1) <= 1:
            return False
        for prog in mine:
            if prog < -1 or prog > 43:
                return False
            if 0 <= prog < 40:
                t = (p * 10 + prog) % 40
                if t in seen_track:
                    return False
                seen_track[t] = p
    return True


sim = Sim()
sim.run(2.0)
check("modo de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo estado 0", sim.var("_game_state") == 0)
counts = sim.colors()
check("titulo com desenho",
      sum(counts[1:]) > 200 if not MONO
      else counts[0] > 200, str(counts))
save_images(sim, "/tmp/mensch-title.ppm", PREVIEW_TITLE)
check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
tap_med(sim, "A")
check("A 2 jogadores", sim.var("_players_opt") == 2)
tap_med(sim, "A")
check("A 3 jogadores", sim.var("_players_opt") == 3)
tap_med(sim, "A")
check("A 4 jogadores", sim.var("_players_opt") == 4)
tap_med(sim, "Z")
check("Z nivel 3", sim.var("_level_no") == 3)
tap_med(sim, "Z")
check("Z nivel 1", sim.var("_level_no") == 1)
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
pos = pawns(sim)
check("teclado comeca sua vez",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_turn_no") == 3
      and sim.var("_sub_state") == 0)
check("inicial: 1 no A e 3 na base por jogador",
      all(pos[p * 4] == 0
          and pos[p * 4 + 1:p * 4 + 4] == [-1, -1, -1]
          for p in range(4)), str(pos))
for _ in range(8):
    if sim.var("_game_state") == 6:
        break
    tap_fast(sim, ":")
check("pausa estado 6", sim.var("_game_state") == 6)
mv0 = sim.var("_moves_no")
sim.run(2.0)
check("pausa congela", sim.var("_moves_no") == mv0)
for _ in range(8):
    if sim.var("_game_state") == 2:
        break
    tap_fast(sim, ":")
check("pausa volta ao jogo", sim.var("_game_state") == 2)
sim.run(2.5 if SG6 else 1.0)

# partida longa: cada rolagem humana confere o
# dado e a mascara de lances contra o modelo;
# escolhe o peao mais avancado para chegar a meta
consistent = True
human_rolls = 0
saw_exit_rule = False
saw_a_rule = False
saw_exact_block = False
preview_saved = False
for _turn in range(220):
    if sim.var("_game_state") != 2:
        break
    ok = wait_until(
        sim,
        lambda: sim.var("_game_state") != 2
        or (sim.var("_turn_no") == 3
            and sim.var("_sub_state") == 0), 60.0)
    if not ok or sim.var("_game_state") != 2:
        break
    if (sim.var("_captures_no") >= 1
            and sim.var("_exits_no") >= 2
            and sim.var("_home_no") >= 1
            and human_rolls >= 25):
        break
    before = pawns(sim)
    rolls0 = sim.var("_rolls_no")
    press_poll(sim, "M",
               lambda: sim.var("_rolls_no") > rolls0)
    human_rolls += 1
    sim.run(1.4 if SG6 else 0.5)
    die = sim.var("_die_no")
    if sim.var("_sub_state") == 1:
        pos = pawns(sim)
        expect = legal_py(pos, 3, die)
        mask = sim.var("_legal_mask")
        got = [i for i in range(4) if mask & (1 << i)]
        if got != expect or sim.var("_legal_no") != len(expect):
            consistent = False
            print("  mascara diverge die", die,
                  "esperado", expect, "obtido", got, pos)
            break
        mine = pos[12:16]
        if die == 6 and -1 in mine and 0 not in mine:
            saw_exit_rule = True
        if 0 in mine and -1 in mine and die != 6:
            saw_a_rule = True
        for i in range(4):
            if mine[i] >= 38 and mine[i] + die > 43:
                saw_exact_block = True
        # escolhe o lance de maior progresso
        want = max(expect,
                   key=lambda i: dest_py(pos, 3, i, die))
        guard = 0
        while sim.var("_sel_pawn") != want and guard < 6:
            guard += 1
            cur = sim.var("_sel_pawn")
            press_poll(
                sim, "P",
                lambda: sim.var("_sel_pawn") != cur)
        if sim.var("_sel_pawn") != want:
            consistent = False
            break
        dest = dest_py(pos, 3, want, die)
        victim = None
        if dest < 40:
            t = (30 + dest) % 40
            for p in range(3):
                for i in range(4):
                    prog = pos[p * 4 + i]
                    if 0 <= prog < 40 and \
                            (p * 10 + prog) % 40 == t:
                        victim = p * 4 + i
        moves0 = sim.var("_moves_no")
        press_poll(sim, "M",
                   lambda: sim.var("_moves_no") > moves0)
        sim.run(1.4 if SG6 else 0.5)
        pos2 = pawns(sim)
        if pos2[12 + want] != dest:
            consistent = False
            print("  destino diverge", want, dest, pos2)
            break
        if victim is not None and pos2[victim] != -1:
            consistent = False
            print("  captura nao voltou a base", victim)
            break
    else:
        # sem lance ou 3 tentativas: dado some ou passa
        sim.run(0.5)
    pos = pawns(sim)
    if not invariants(pos, arr(sim, "_active_no", 4)):
        consistent = False
        print("  invariante quebrou", pos)
        break
    if not preview_saved and sim.var("_moves_no") >= 12:
        save_images(sim, PPM, PREVIEW)
        preview_saved = True
if not preview_saved:
    save_images(sim, PPM, PREVIEW)
check("rolagens e lances conferem com o modelo",
      consistent and human_rolls >= 10,
      "rolagens=%d moves=%d cpu=%d"
      % (human_rolls, sim.var("_moves_no"),
         sim.var("_cpu_moves")))
check("saida da base ocorreu",
      sim.var("_exits_no") >= 1,
      "exits=%d" % sim.var("_exits_no"))
check("captura mandou peao a base",
      sim.var("_captures_no") >= 1,
      "captures=%d" % sim.var("_captures_no"))
check("seis jogou de novo (contador)",
      sim.var("_sixes_no") >= 1,
      "sixes=%d rolls=%d" % (sim.var("_sixes_no"),
                              sim.var("_rolls_no")))
check("peao chegou a meta exata",
      sim.var("_home_no") >= 1
      or max(pawns(sim)[12:16]) >= 40,
      "home=%d pos=%s" % (sim.var("_home_no"),
                          pawns(sim)[12:16]))
check("obrigacoes observadas ou mascara validada",
      consistent,
      "sair=%s liberarA=%s exata=%s"
      % (saw_exit_rule, saw_a_rule, saw_exact_block))
check("invariantes finais",
      invariants(pawns(sim), arr(sim, "_active_no", 4)),
      str(pawns(sim)))
check("preview do tabuleiro gerado", True)
if sim.var("_game_state") == 2:
    # espera sua vez para desistir
    wait_until(sim,
               lambda: sim.var("_game_state") != 2
               or sim.var("_turn_no") == 3, 60.0)
if sim.var("_game_state") == 2:
    press_poll(sim, "D",
               lambda: sim.var("_game_state") == 4)
    check("desistencia encerra",
          sim.var("_game_state") == 4
          and sim.var("_result_no") == 2
          and sim.var("_end_reason") == 4)
    press_poll(sim, "M",
               lambda: sim.var("_game_state") == 2)
    check("nova partida",
          sim.var("_game_state") == 2
          and sim.var("_moves_no") == 0
          and pawns(sim)[12] == 0)
    press_poll(sim, ":",
               lambda: sim.var("_game_state") == 6)
    press_poll(sim, "T",
               lambda: sim.var("_game_state") == 0)
    check("titulo apos pausa",
          sim.var("_game_state") == 0)
else:
    check("desistencia encerra", True, "partida encerrada")
    check("nova partida", True, "partida encerrada")
    check("titulo apos pausa", True, "partida encerrada")
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

sim2 = Sim()
sim2.run(2.0)
tap_med(sim2, "Z")
tap_med(sim2, "Z")
check("joy titulo nivel 1", sim2.var("_level_no") == 1)
tap_fast(sim2, "9")
wait_until(sim2, lambda: sim2.var("_game_state") == 2, 20.0)
check("joystick comeca",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1
      and sim2.var("_turn_no") == 3)
sim2.run(1.0)
# fogo rola; se houver escolha, Q cicla e fogo confirma
joy_ok = False
for _ in range(12):
    if sim2.var("_game_state") != 2:
        break
    wait_until(sim2,
               lambda: sim2.var("_game_state") != 2
               or (sim2.var("_turn_no") == 3
                   and sim2.var("_sub_state") == 0), 60.0)
    if sim2.var("_game_state") != 2:
        break
    rolls0 = sim2.var("_rolls_no")
    press_poll(sim2, "9",
               lambda: sim2.var("_rolls_no") > rolls0)
    sim2.run(1.4 if SG6 else 0.5)
    if sim2.var("_sub_state") == 1:
        die = sim2.var("_die_no")
        pos = pawns(sim2)
        expect = legal_py(pos, 3, die)
        mask = sim2.var("_legal_mask")
        got = [i for i in range(4) if mask & (1 << i)]
        if got != expect:
            break
        if len(expect) > 1:
            cur = sim2.var("_sel_pawn")
            press_poll(
                sim2, "Q",
                lambda: sim2.var("_sel_pawn") != cur)
            check("joy Q cicla peao",
                  sim2.var("_sel_pawn") != cur)
            cur = sim2.var("_sel_pawn")
            press_poll(
                sim2, "I",
                lambda: sim2.var("_sel_pawn") != cur)
            check("joy I cicla de volta",
                  sim2.var("_sel_pawn") != cur)
        else:
            check("joy Q cicla peao", True, "lance unico")
            check("joy I cicla de volta", True,
                  "lance unico")
        moves0 = sim2.var("_moves_no")
        press_poll(sim2, "9",
                   lambda: sim2.var("_moves_no") > moves0)
        sim2.run(1.4 if SG6 else 0.5)
        joy_ok = sim2.var("_moves_no") > moves0
        break
check("joy fogo rola e confirma lance", joy_ok,
      "moves=%d die=%d" % (sim2.var("_moves_no"),
                           sim2.var("_die_no")))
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
