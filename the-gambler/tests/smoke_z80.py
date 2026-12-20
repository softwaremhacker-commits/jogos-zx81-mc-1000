#!/usr/bin/env python3
"""Smoke THE GAMBLER (substituto de Slay the Spire 2, sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes: nivel/jogadores, ajuda, menu/aposta, blackjack (pedir/parar/dobrar quando couber) e caca-niquel pelo teclado ate o fim das 24 rodadas/meta/quebra; o mesmo pelo joystick (Q=desce o cursor, fogo confirma)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "the-gambler"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/the-gambler-sg6-screen.ppm" if SG6 else
    "/tmp/the-gambler-mono-screen.ppm" if MONO else
    "/tmp/the-gambler-screen.ppm")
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
             "_time_left", "_target_x", "_end_reason",
             "_control_joystick_mode", "_players_mode",
             "_timer_no", "_cross_no", "_exit_open",
             "_phase_no", "_kills_no", "_quota_no",
             "_cell_x", "_cell_y", "_treasure_got",
             "_enemy_no", "_cur_player", "_exit_x", "_exit_y",
             "_treasure_left", "_facing_no", "_guard_no",
             "_reveal_no", "_lamp_left",
             "_target_y", "_guard_x", "_guard_y",
             "_guard_state", "_treasure_x", "_treasure_y",
             "_treasure_state", "_clues_no", "_speed_no", "_dist_no", "_scroll_no",
             "_guard_speed", "_maze_cells", "_curve_no",
             "_curve_target", "_seg_no", "_spawn_no",
             "_invuln_no", "_boost_no", "_ball_vx", "_ball_vy",
             "_swing_no", "_pause_no", "_runs_last",
             "_stance_no", "_advance_no", "_bet_no", "_bet_idx", "_bank_no", "_meta_no", "_p_cards", "_d_cards", "_p_total", "_d_total", "_reels", "_spin_no", "_doubled_no", "_last_pay", "_p_rank", "_d_rank",
             "_ticks", "__BSS_END_head"):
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
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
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

    def press(self, ch, sec=0.8):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def press2(self, ch1, ch2, sec=0.8):
        l1, m1 = KEY_POS[ch1]
        l2, m2 = KEY_POS[ch2]
        self.pressed[l1] |= m1
        self.pressed[l2] |= m2
        self.run(sec)
        self.pressed[l1] = 0
        self.pressed[l2] = 0
        self.run(sec)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def byte(self, name, idx):
        return self.m.memory[symbols[name] + idx]

    def poke_byte(self, name, idx, value):
        self.m.memory[symbols[name] + idx] = value & 0xFF

    def pixel(self, x, y):
        if SG6:
            b = self.m.memory[0x8000 + (y // 3) * 32 + (x // 2)]
            bit = 5 - 2 * (y % 3) - (x & 1)
            if not (b >> bit) & 1:
                return 4                    # preto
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
    sim.run(0.85)


def tap_until(sim, ch, want, attempts=6):
    for _ in range(attempts):
        if sim.var("_game_state") == want:
            return True
        tap(sim, ch)
        sim.run(0.8)
    return sim.var("_game_state") == want


def act(sim, ch, fn=None):
    """Uma acao (virar/andar): segura ate o efeito
    aparecer (o desenho 3D alonga o quadro) e
    solta antes do proximo cooldown."""
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    for _ in range(40):
        sim.run(0.05)
        if fn is not None and fn(sim):
            break
        if fn is None:
            break
    sim.pressed[line] &= ~mask
    sim.run(0.30)


KB = {"left": "O", "right": "P", "up": "A", "down": "Z",
      "fire": "M"}
JOY = {"left": "Y", "right": "1", "up": "I", "down": "Q",
       "fire": "9"}


def set_keys(sim, chars):
    for line in sim.pressed:
        sim.pressed[line] = 0
    for ch in chars:
        line, mask = KEY_POS[ch]
        sim.pressed[line] |= mask


def release(sim):
    set_keys(sim, "")


def press_until(sim, ch, fn, timeout=2.0):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    t = 0.0
    while t < timeout and not fn(sim):
        sim.run(0.05)
        t += 0.05
    sim.pressed[line] &= ~mask
    sim.run(0.30)
    return fn(sim)


def quick_tap(sim, ch):
    line, mask = KEY_POS[ch]
    sim.pressed[line] |= mask
    sim.run(0.20)
    sim.pressed[line] &= ~mask
    sim.run(0.35)


def move_cursor(sim, keys, var, want):
    for _ in range(6):
        if sim.var(var) == want:
            return True
        before = sim.var(var)
        press_until(sim, keys["down"],
                    lambda s: s.var(var) != before)
    return sim.var(var) == want


def bot(sim, keys):
    """Joga a partida inteira sem pokes: alterna
    blackjack (dobra com 11 ou menos, pede ate 17)
    e caca-niquel a cada terceira rodada."""
    stats = {"phases": set(), "msgs": set(),
             "doubled": 0, "max_p_cards": 0}
    for _ in range(400):
        if sim.var("_game_state") == 5:
            break
        if sim.var("_game_state") != 2:
            sim.run(0.5)
            continue
        phase = sim.var("_phase_no")
        stats["phases"].add(phase)
        stats["msgs"].add(sim.var("_msg_id"))
        stats["max_p_cards"] = max(stats["max_p_cards"],
                                   sim.var("_p_cards"))
        if sim.var("_doubled_no"):
            stats["doubled"] = 1
        if phase == 0:
            want = 1 if sim.var("_dist_no") % 3 == 2 else 0
            move_cursor(sim, keys, "_player_x", want)
            before = sim.var("_phase_no")
            press_until(sim, keys["fire"],
                        lambda s: s.var("_phase_no") != before)
        elif phase == 1:
            total = sim.var("_p_total")
            if (total <= 11 and sim.var("_p_cards") == 2
                    and sim.var("_bank_no") >= sim.var("_bet_no")):
                want = 2
            elif total < 17:
                want = 0
            else:
                want = 1
            move_cursor(sim, keys, "_player_y", want)
            before = (sim.var("_p_cards"), sim.var("_phase_no"),
                      sim.var("_dist_no"))
            press_until(
                sim, keys["fire"],
                lambda s: (s.var("_p_cards"), s.var("_phase_no"),
                           s.var("_dist_no")) != before)
        elif phase == 3:
            sim.run(1.0)
        elif phase in (2, 4):
            before = (sim.var("_phase_no"), sim.var("_game_state"))
            press_until(
                sim, keys["fire"],
                lambda s: (s.var("_phase_no"),
                           s.var("_game_state")) != before)
        else:
            sim.run(0.5)
    stats["phases"].add(sim.var("_phase_no"))
    stats["msgs"].add(sim.var("_msg_id"))
    return stats


def main():
    # preview do jogo numa instancia separada
    psim = Sim(); psim.run(3.0)
    tap(psim, "M"); psim.run(1.0)
    quick_tap(psim, "M"); psim.run(1.0)
    save_images(psim, PPM, PREVIEW)
    sim = Sim()
    sim.run(3.0)
    check("titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    check("porta de video", sim.video_mode == EXPECT_PORT,
          "porta=$%02X esperado=$%02X"
          % (sim.video_mode or 0, EXPECT_PORT))
    cols = sim.colors()
    check("cores do titulo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    save_images(sim, PPM.replace(".ppm", "-title.ppm"),
                PREVIEW_TITLE)
    tap(sim, "A"); sim.run(0.6); s3 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6); s1 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(0.6)
    check("A gira nivel 2-3-1-2",
          s3 == 3 and s1 == 1 and sim.var("_skill_mode") == 2,
          "%d %d %d" % (s3, s1, sim.var("_skill_mode")))
    tap(sim, "2"); sim.run(0.6); p2 = sim.var("_players_mode")
    tap(sim, "2"); sim.run(0.6)
    check("2 alterna jogadores 1-2-1",
          p2 == 2 and sim.var("_players_mode") == 1,
          "%d %d" % (p2, sim.var("_players_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.0)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_bank_no") == 500
          and sim.var("_meta_no") == 2000
          and sim.var("_bet_no") == 25
          and sim.var("_lives") == 24
          and sim.var("_phase_no") == 0,
          "banca=%d meta=%d aposta=%d rodadas=%d"
          % (sim.var("_bank_no"), sim.var("_meta_no"),
             sim.var("_bet_no"), sim.var("_lives")))
    press_until(sim, "P", lambda s: s.var("_bet_no") == 50)
    bet_up = sim.var("_bet_no")
    press_until(sim, "O", lambda s: s.var("_bet_no") == 25)
    check("aposta O/P 25-50-25",
          bet_up == 50 and sim.var("_bet_no") == 25,
          "%d %d" % (bet_up, sim.var("_bet_no")))
    press_until(sim, "Z", lambda s: s.var("_player_x") == 1)
    cur_down = sim.var("_player_x")
    press_until(sim, "A", lambda s: s.var("_player_x") == 0)
    check("cursor A/Z no menu",
          cur_down == 1 and sim.var("_player_x") == 0)
    press_until(sim, "M", lambda s: s.var("_phase_no") != 0)
    check("blackjack distribuido",
          sim.var("_phase_no") in (1, 2)
          and sim.var("_p_cards") == 2
          and sim.var("_d_cards") == 2
          and sim.var("_p_total") >= 4,
          "fase=%d total=%d banca=%d"
          % (sim.var("_phase_no"), sim.var("_p_total"),
             sim.var("_bank_no")))
    sim.run(2.0)
    cols = sim.colors()
    check("cores do jogo",
          sum(1 for c in cols if c > 50) >= (2 if MONO else 3),
          str(cols))
    if MONO:
        check("RG6 preto sobre branco",
              cols[1] > cols[0] and cols[0] > 500, str(cols))
    stats = bot(sim, KB)
    sim.run(1.5)
    check("partida completa (teclado)",
          sim.var("_game_state") == 5
          and sim.var("_dist_no") <= 24
          and (sim.var("_bank_no") >= sim.var("_meta_no")
               or sim.var("_bank_no") <= 0
               or sim.var("_dist_no") == 24),
          "rodadas=%d banca=%d meta=%d vitorias=%d derrotas=%d"
          % (sim.var("_dist_no"), sim.var("_bank_no"),
             sim.var("_meta_no"), sim.var("_hits_no"),
             sim.var("_deaths")))
    check("blackjack e caca-niquel jogados",
          1 in stats["phases"] and 3 in stats["phases"]
          and 4 in stats["phases"],
          "fases=%s msgs=%s dobrou=%d cartas=%d"
          % (sorted(stats["phases"]), sorted(stats["msgs"]),
             stats["doubled"], stats["max_p_cards"]))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    tap_until(sim, "M", 0)
    check("volta ao titulo", sim.var("_game_state") == 0)

    # joystick: fogo comeca, Q desce, I sobe, Y/1 aposta
    sim = Sim(); sim.run(3.0)
    tap(sim, "9"); sim.run(1.0)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_bank_no") == 500
          and sim.var("_phase_no") == 0)
    press_until(sim, "Q", lambda s: s.var("_player_x") == 1)
    cur_down = sim.var("_player_x")
    press_until(sim, "I", lambda s: s.var("_player_x") == 0)
    check("joystick Q=desce/I=sobe cursor",
          cur_down == 1 and sim.var("_player_x") == 0)
    press_until(sim, "1", lambda s: s.var("_bet_no") == 50)
    bet_up = sim.var("_bet_no")
    press_until(sim, "Y", lambda s: s.var("_bet_no") == 25)
    check("joystick aposta Y/1",
          bet_up == 50 and sim.var("_bet_no") == 25)
    tap_until(sim, "T", 0)
    check("T volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d" % sim.var("_game_state"))
    tap(sim, "9"); sim.run(1.0)
    stats = bot(sim, JOY)
    sim.run(1.5)
    check("partida completa (joystick)",
          sim.var("_game_state") == 5
          and sim.var("_dist_no") <= 24
          and (sim.var("_bank_no") >= sim.var("_meta_no")
               or sim.var("_bank_no") <= 0
               or sim.var("_dist_no") == 24),
          "rodadas=%d banca=%d fases=%s msgs=%s"
          % (sim.var("_dist_no"), sim.var("_bank_no"),
             sorted(stats["phases"]), sorted(stats["msgs"])))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    tap_until(sim, "9", 0)
    check("volta ao titulo (joystick)",
          sim.var("_game_state") == 0)
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
