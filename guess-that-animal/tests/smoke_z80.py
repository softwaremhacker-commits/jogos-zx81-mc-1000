#!/usr/bin/env python3
"""Smoke GUESS THAT ANIMAL (ZX81/TS1000, COMPUTE! maio/1983; troca de Guess Who sem edicao ZX81). Mesmo roteiro nas 3 versoes, sem pokes (so leitura): opcoes, ajuda, Q inerte, pausa, arvore de 2 bichos, acerto, ensino digitado (nome+pergunta+resposta) conferido nos nos, arvore aprendida reutilizada, arvore de 11, aprender nao, zerar e joystick com seletor de letras."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "guess-that-animal"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/guess-that-animal-sg6-screen.ppm" if SG6 else
    "/tmp/guess-that-animal-mono-screen.ppm" if MONO else
    "/tmp/guess-that-animal-screen.ppm")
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
for name in ("_game_state","_score","_hi_score","_round_no","_games","_frame_no","_phase_no","_control_joystick_mode","_node_text","_node_yes","_node_no","_node_isq","_node_count","_animal_count","_cur_node","_questions_no","_learned_no","_seed_opt","_learn_opt","_wins_no","_losses_no","_streak_no","_best_streak","_last_result","_points_no","_total_pts","_entry_len","_picker_no","_teach_leaf","_entry_buf","_cur_word","_old_animal","_ev_char","_ticks","__BSS_END_head"):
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


def node_text(sim, i):
    base = symbols["_node_text"] + i * 32
    out = b""
    for k in range(32):
        b = sim.m.memory[base + k]
        if b == 0:
            break
        out += bytes([b])
    return out.decode("ascii", "replace")


def mem_str(sim, name, n=32):
    base = symbols[name]
    out = b""
    for k in range(n):
        b = sim.m.memory[base + k]
        if b == 0:
            break
        out += bytes([b])
    return out.decode("ascii", "replace")


def type_text(sim, txt):
    for ch in txt:
        tap_fast(sim, ch)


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
save_images(sim, "/tmp/guess-title.ppm", PREVIEW_TITLE)
check("arvore padrao 2 bichos",
      sim.var("_animal_count") == 2
      and sim.var("_node_count") == 3
      and node_text(sim, 0) == "ELE NADA?"
      and node_text(sim, 1) == "PEIXE"
      and node_text(sim, 2) == "PASSARO")

tap_slow(sim, "A")
check("A arvore 11 bichos",
      sim.var("_seed_opt") == 1
      and sim.var("_animal_count") == 11
      and sim.var("_node_count") == 21
      and node_text(sim, 0) == "VIVE NA AGUA?")
tap_slow(sim, "A")
check("A volta p/ 2 bichos",
      sim.var("_seed_opt") == 0
      and sim.var("_animal_count") == 2)
tap_fast(sim, "B")
check("B aprender nao", sim.var("_learn_opt") == 0)
tap_fast(sim, "B")
check("B aprender sim", sim.var("_learn_opt") == 1)

tap(sim, "H"); sim.run(1.0)
check("ajuda estado 1", sim.var("_game_state") == 1)
tap(sim, "M"); sim.run(1.0)
check("volta ao titulo", sim.var("_game_state") == 0)

tap(sim, "M"); sim.run(1.0)
check("teclado comeca jogando",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 0
      and sim.var("_cur_node") == 0
      and sim.var("_questions_no") == 0)
tap_slow(sim, "Q")
check("Q inerte no teclado",
      sim.var("_cur_node") == 0
      and sim.var("_questions_no") == 0)
tap_fast(sim, "T")
check("pausa estado 3", sim.var("_game_state") == 3)
tap_fast(sim, "\n"); sim.run(0.5)
check("pausa volta", sim.var("_game_state") == 2)

# nada? sim -> palpite PEIXE; sim -> CPU acerta
tap_slow(sim, "S")
check("sim desce p/ PEIXE",
      sim.var("_cur_node") == 1
      and sim.var("_questions_no") == 1)
sim.run(0.5)
save_images(sim, PPM, PREVIEW)
tap_slow(sim, "S")
check("palpite certo CPU vence",
      sim.var("_game_state") == 5
      and sim.var("_last_result") == 2
      and sim.var("_losses_no") == 1
      and sim.var("_points_no") == 0)

# nada? nao -> PASSARO; nao -> ensina GATO / ELE MIA / sim
tap(sim, "M"); sim.run(0.5)
tap(sim, "M"); sim.run(1.0)
tap_slow(sim, "N")
check("nao desce p/ PASSARO", sim.var("_cur_node") == 2)
tap_slow(sim, "N")
check("erro abre ensino nome",
      sim.var("_game_state") == 6
      and sim.var("_teach_leaf") == 2
      and mem_str(sim, "_old_animal", 20) == "PASSARO")
type_text(sim, "GATOX")
tap_fast(sim, "\b")
check("apagar corrige nome",
      mem_str(sim, "_entry_buf") == "GATO"
      and sim.var("_entry_len") == 4)
tap_fast(sim, "\n"); sim.run(0.5)
check("nome aceito pede pergunta",
      sim.var("_game_state") == 7
      and mem_str(sim, "_cur_word", 16) == "GATO")
type_text(sim, "ELE MIA")
tap_fast(sim, "\n"); sim.run(0.5)
check("pergunta aceita pede resposta",
      sim.var("_game_state") == 8
      and mem_str(sim, "_entry_buf") == "ELE MIA")
tap_slow(sim, "S")
check("aprendeu GATO",
      sim.var("_game_state") == 5
      and sim.var("_last_result") == 1
      and sim.var("_wins_no") == 1
      and sim.var("_points_no") == 10
      and sim.var("_total_pts") == 10
      and sim.var("_learned_no") == 1
      and sim.var("_animal_count") == 3
      and sim.var("_node_count") == 5)
check("nos da arvore aprendida",
      node_text(sim, 2) == "ELE MIA"
      and sim.m.memory[symbols["_node_isq"] + 2] == 1
      and node_text(sim, sim.m.memory[symbols["_node_yes"] + 2]) == "GATO"
      and node_text(sim, sim.m.memory[symbols["_node_no"] + 2]) == "PASSARO")

# reutiliza: nada nao, mia sim -> GATO sim
tap(sim, "M"); sim.run(0.5)
check("fim volta ao titulo", sim.var("_game_state") == 0)
tap(sim, "M"); sim.run(1.0)
tap_slow(sim, "N"); tap_slow(sim, "S")
check("arvore aprendida acha GATO",
      node_text(sim, sim.var("_cur_node")) == "GATO")
tap_slow(sim, "S")
check("CPU acerta o aprendido",
      sim.var("_game_state") == 5
      and sim.var("_losses_no") == 2)

# zerar apaga o aprendido
tap(sim, "M"); sim.run(0.5)
tap_fast(sim, "2"); sim.run(0.5)
check("2 zera arvore",
      sim.var("_animal_count") == 2
      and sim.var("_learned_no") == 0
      and node_text(sim, 2) == "PASSARO")

# arvore de 11: agua sim, mamifero sim -> BALEIA
tap_fast(sim, "A"); sim.run(0.5)
tap(sim, "M"); sim.run(1.0)
tap_slow(sim, "S"); tap_slow(sim, "S")
check("arvore 11 acha BALEIA",
      node_text(sim, sim.var("_cur_node")) == "BALEIA"
      and sim.var("_questions_no") == 2)
tap_slow(sim, "S")
check("BALEIA confirmada",
      sim.var("_game_state") == 5
      and sim.var("_losses_no") == 3)
check("AY reg7 sem violacao",
      sim.direction_violations == 0,
      str(sim.direction_violations))

# aprender nao: erro termina sem ensino
tap(sim, "M"); sim.run(0.5)
tap_fast(sim, "A"); sim.run(0.3)
tap_fast(sim, "B"); sim.run(0.3)
tap(sim, "M"); sim.run(1.0)
tap_slow(sim, "N"); tap_slow(sim, "N")
check("aprender nao encerra no erro",
      sim.var("_game_state") == 5
      and sim.var("_last_result") == 1
      and sim.var("_animal_count") == 2)

# joystick: dir sim, fogo confirma; ensino por seletor
sim2 = Sim()
sim2.run(2.0)
tap(sim2, "9"); sim2.run(1.0)
check("joystick comeca jogando",
      sim2.var("_game_state") == 2
      and sim2.var("_control_joystick_mode") == 1)
tap_slow(sim2, "Y")
check("joy esq nao p/ PASSARO",
      sim2.var("_cur_node") == 2)
tap_slow(sim2, "Q")
check("joy baixo (Q) nao abre ensino",
      sim2.var("_game_state") == 6)
# seletor: A->G (6 dir), fogo, volta A (6 esq), fogo = GA
for _ in range(6):
    tap_fast(sim2, "1")
check("seletor na letra G", sim2.var("_picker_no") == 6)
tap_fast(sim2, "9")
for _ in range(6):
    tap_fast(sim2, "Y")
tap_fast(sim2, "9")
check("seletor digitou GA",
      mem_str(sim2, "_entry_buf") == "GA")
tap_fast(sim2, "I"); sim2.run(0.5)
check("joy cima confirma nome",
      sim2.var("_game_state") == 7
      and mem_str(sim2, "_cur_word", 16) == "GA")
# pergunta MIA: M=12 dir, I=4 esq, A=8 esq
for _ in range(12):
    tap_fast(sim2, "1")
tap_fast(sim2, "9")
for _ in range(4):
    tap_fast(sim2, "Y")
tap_fast(sim2, "9")
for _ in range(8):
    tap_fast(sim2, "Y")
tap_fast(sim2, "9")
check("seletor digitou MIA",
      mem_str(sim2, "_entry_buf") == "MIA")
tap_fast(sim2, "I"); sim2.run(0.5)
check("joy cima confirma pergunta",
      sim2.var("_game_state") == 8)
tap_slow(sim2, "1")
check("joy dir sim aprende GA",
      sim2.var("_game_state") == 5
      and sim2.var("_learned_no") == 1
      and sim2.var("_animal_count") == 3
      and node_text(sim2, 2) == "MIA")
check("AY reg7 joystick sem violacao",
      sim2.direction_violations == 0)

print("SMOKE TEST: %d/%d verificacoes"
      % (sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
