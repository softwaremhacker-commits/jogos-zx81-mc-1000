#!/usr/bin/env python3
"""Smoke test do WUMPUS ADVENTURE num emulador Z80.

Mesmo harness das sequencias anteriores: binario em
0x0100, entrada 0x0200 (gaming/TLOAD), AY simulado com
direcao do reg7 imposta (sem reescrever a cada varredura
nenhuma tecla aparece), porta 0x80, IRQ 368 Hz, VRAM
0x8000. Tres variantes pelo nome: CG6 ($98), mono RG6
($9E), SG6 blocos ($60, renderizado pelo datasheet do
MC6847; EMU1000 nao renderiza SG6).

Roteiro digitado de verdade na matriz, igual nas tres:
titulo, ajuda, opcoes (jogadores/caverna/alvo), comando
invalido, tunel inexistente, OLHAR, correcao com DEL,
IR ate a reserva de flechas, PEGAR +2, volta e flecha
torta ATIRAR 2 3 12 com vitoria; 2 jogadores em turnos,
goblin amarrando, soltar-se gastando o turno e os dois
caindo no poco; morcego carregando, pantano roubando
flecha e serpente matando; flecha torta desviada
acordando o Wumpus e flecha no goblin; sujeira deixando
cheiro; caverna profissional com 4 jogadores e alvo
ate a morte, caverna aleatoria; joystick (fogo comeca,
direcao escolhe tunel, cima arma o tiro, fogo atira e
anda).
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "wumpus-adventure"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/wumpus-adventure-sg6-screen.ppm" if SG6 else
    "/tmp/wumpus-adventure-mono-screen.ppm" if MONO else
    "/tmp/wumpus-adventure-screen.ppm")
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
for name in ("_game_state", "_nplayers", "_cave_type",
             "_target_kills", "_cur_player", "_turns",
             "_wumpus_room", "_msg", "_won", "_winner",
             "_score", "_kills_total", "_cache_room",
             "_n_pits", "_n_bats", "_n_goblins",
             "_n_serpents", "_n_swamps", "_joy_sel",
             "_joy_shoot", "_player_room", "_player_arrows",
             "_player_alive", "_player_kills", "_player_tied",
             "_player_smelly", "_control_joystick_mode",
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

    def press(self, ch, sec=0.65):
        line, mask = KEY_POS[ch]
        self.pressed[line] = mask
        self.run(sec)
        self.pressed[line] = 0
        self.run(sec)

    def type_text(self, text):
        for ch in text:
            self.press(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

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


def cmd(sim, text):
    sim.type_text(text + "\n")
    sim.run(2.5)


check("BSS abaixo de $4000", symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))

# --- partida principal: vitoria por flecha torta ---
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo", sim.var("_game_state") == 0
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("H"); sim.run(2.0)
check("ajuda abre", sim.var("_game_state") == 3)
sim.press("M"); sim.run(2.0)
check("ajuda volta", sim.var("_game_state") == 0)
for _ in range(3):
    sim.press("C"); sim.run(1.0)
check("caverna gira e volta ao novato",
      sim.var("_cave_type") == 0)
for _ in range(4):
    sim.press("A"); sim.run(1.0)
check("alvo gira e volta a 1", sim.var("_target_kills") == 1)
sim.press("M"); sim.run(2.5)
check("comeca na caverna 1 com 5 flechas",
      sim.var("_game_state") == 2
      and sim.var_idx("_player_room", 0) == 1
      and sim.var_idx("_player_arrows", 0) == 5
      and sim.var("_wumpus_room") == 12
      and sim.var("_control_joystick_mode") == 0)
cmd(sim, "XYZ")
check("comando invalido nao gasta turno",
      sim.var("_msg") == 2 and sim.var("_turns") == 0)
cmd(sim, "IR 12")
check("sem tunel para 12", sim.var("_msg") == 1
      and sim.var("_turns") == 0
      and sim.var_idx("_player_room", 0) == 1)
cmd(sim, "OLHAR")
check("olhar nao gasta turno", sim.var("_msg") == 24
      and sim.var("_turns") == 0)
sim.type_text("IRX\b 5\n"); sim.run(2.5)
check("DEL corrige e IR 5 anda",
      sim.var_idx("_player_room", 0) == 5)
save_images(sim, PPM, PREVIEW)
cmd(sim, "IR 4")
check("reserva de flechas na 4", sim.var("_msg") == 13
      and sim.var("_cache_room") == 4)
cmd(sim, "PEGAR")
check("pegou +2 flechas",
      sim.var_idx("_player_arrows", 0) == 7
      and sim.var("_cache_room") == -1)
cmd(sim, "IR 5")
cmd(sim, "IR 1")
check("de volta a caverna 1",
      sim.var_idx("_player_room", 0) == 1)
cmd(sim, "ATIRAR 2 3 12")
check("flecha torta mata o Wumpus: vitoria",
      sim.var("_game_state") == 5 and sim.var("_won") == 1
      and sim.var("_winner") == 1
      and sim.var_idx("_player_kills", 0) == 1
      and sim.var("_score") == 500
      and sim.var_idx("_player_arrows", 0) == 6,
      "pts=%d turnos=%d" % (sim.var("_score"),
                            sim.var("_turns")))
check("placar espelhado", sim.m.memory[0x0123]
      == sim.var("_score") // 10)
sim.press("M"); sim.run(2.0)
check("fim volta ao titulo", sim.var("_game_state") == 0)
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)

# --- 2 jogadores: turnos, goblin, poco ---
sim = Sim()
sim.run(3.0)
sim.press("2"); sim.run(1.0)
sim.press("M"); sim.run(2.5)
check("2 jogadores", sim.var("_nplayers") == 2
      and sim.var("_cur_player") == 0)
cmd(sim, "IR 2")
check("J1 anda, turno do J2",
      sim.var_idx("_player_room", 0) == 2
      and sim.var("_cur_player") == 1)
cmd(sim, "ESPERAR")
check("J2 espera, turno do J1", sim.var("_cur_player") == 0)
cmd(sim, "IR 10")
check("goblin amarra o J1",
      sim.var_idx("_player_tied", 0) == 1
      and sim.var("_msg") == 4
      and sim.var("_cur_player") == 1)
cmd(sim, "ESPERAR")
cmd(sim, "IR 2")
check("soltar-se gasta o turno",
      sim.var_idx("_player_tied", 0) == 0
      and sim.var_idx("_player_room", 0) == 10
      and sim.var("_msg") == 5
      and sim.var("_cur_player") == 1)
cmd(sim, "IR 8")
check("J2 vai a caverna 8",
      sim.var_idx("_player_room", 1) == 8
      and sim.var("_cur_player") == 0)
cmd(sim, "IR 9")
check("J1 cai no poco e morre",
      sim.var_idx("_player_alive", 0) == 0
      and sim.var("_msg") == 7
      and sim.var("_cur_player") == 1)
cmd(sim, "IR 9")
check("J2 tambem cai: fim sem vencedor",
      sim.var_idx("_player_alive", 1) == 0
      and sim.var("_game_state") == 5
      and sim.var("_won") == 0)

# --- morcego, pantano, serpente ---
sim = Sim()
sim.run(3.0)
sim.press("M"); sim.run(2.5)
cmd(sim, "IR 5")
cmd(sim, "IR 6")
check("morcego carrega para outra caverna",
      sim.var("_msg") == 6
      and sim.var_idx("_player_room", 0) != 6
      and sim.var_idx("_player_alive", 0) == 1,
      "caverna=%d" % sim.var_idx("_player_room", 0))
cmd(sim, "IR 3")
cmd(sim, "IR 4")
cmd(sim, "IR 14")
cmd(sim, "IR 15")
check("pantano rouba 1 flecha e suja",
      sim.var("_msg") == 11
      and sim.var_idx("_player_arrows", 0) == 4
      and sim.var_idx("_player_smelly", 0) > 0)
cmd(sim, "IR 16")
cmd(sim, "IR 17")
check("serpente gigante mata",
      sim.var_idx("_player_alive", 0) == 0
      and sim.var("_game_state") == 5
      and sim.var("_won") == 0)

# --- flecha desviada acorda; flecha no goblin ---
sim = Sim()
sim.run(3.0)
sim.press("M"); sim.run(2.5)
cmd(sim, "ATIRAR 20")
check("flecha sem tunel desvia e acorda o Wumpus",
      sim.var_idx("_player_arrows", 0) == 4
      and sim.var_idx("_player_alive", 0) == 1
      and sim.var("_wumpus_room") != 12,
      "wumpus=%d" % sim.var("_wumpus_room"))
cmd(sim, "ATIRAR 2 10")
check("flecha acerta o goblin (+50)",
      sim.var("_msg") == 21 and sim.var("_score") == 50
      and sim.var_idx("_player_arrows", 0) == 3)
cmd(sim, "PEGAR")
check("pegar sem reserva avisa", sim.var("_msg") == 15)

# --- sujeira do Wumpus ---
sim = Sim()
sim.run(3.0)
sim.press("M"); sim.run(2.5)
cmd(sim, "IR 2")
cmd(sim, "IR 10")
cmd(sim, "ESPERAR")
cmd(sim, "IR 11")
check("pisar na sujeira deixa cheiro de Wumpus",
      sim.var("_msg") == 12
      and sim.var_idx("_player_smelly", 0) > 0)

# --- profissional, 4 jogadores, ate a morte ---
sim = Sim()
sim.run(3.0)
sim.press("C"); sim.run(1.0)
sim.press("C"); sim.run(1.0)
for _ in range(3):
    sim.press("A"); sim.run(1.0)
sim.press("4"); sim.run(1.0)
sim.press("M"); sim.run(2.5)
check("profissional: mais perigos, alvo morte",
      sim.var("_cave_type") == 2
      and sim.var("_target_kills") == 0
      and sim.var("_nplayers") == 4
      and sim.var("_n_pits") == 3
      and sim.var("_n_bats") == 3
      and sim.var("_n_goblins") == 2
      and sim.var("_n_serpents") == 2
      and sim.var("_n_swamps") == 2
      and sim.var_idx("_player_room", 0) == 1
      and sim.var("_wumpus_room") != 1)
for _ in range(4):
    cmd(sim, "ESPERAR")
check("4 turnos giram de volta ao J1",
      sim.var("_cur_player") == 0 and sim.var("_turns") == 4)

# --- caverna aleatoria ---
sim = Sim()
sim.run(3.0)
sim.press("C"); sim.run(1.0)
sim.press("M"); sim.run(2.5)
check("aleatoria: perigos padrao, mapa sorteado",
      sim.var("_cave_type") == 1
      and sim.var("_n_pits") == 2
      and sim.var("_n_goblins") == 1
      and sim.var_idx("_player_room", 0) == 1
      and sim.var("_wumpus_room") != 1)

# --- joystick: fogo comeca, tunel, tiro, anda ---
sim = Sim()
sim.run(3.0)
sim.press("9", sec=0.3); sim.run(2.5)
check("fogo comeca pelo joystick",
      sim.var("_game_state") == 2
      and sim.var("_control_joystick_mode") == 1)
sim.press("1", sec=0.3); sim.run(1.5)    # direita: tunel 2
check("direcao escolhe o tunel", sim.var("_joy_sel") == 1)
sim.press("9", sec=0.3); sim.run(2.5)    # fogo anda p/ 5
check("fogo anda para a caverna 5",
      sim.var_idx("_player_room", 0) == 5)
sim.press("I", sec=0.3); sim.run(1.5)    # cima: atirar
check("cima arma o tiro", sim.var("_joy_shoot") == 1)
sim.press("1", sec=0.3); sim.run(1.5)    # tunel 4
sim.press("9", sec=0.3); sim.run(2.5)    # fogo atira
check("fogo atira (gasta flecha, segue vivo)",
      sim.var_idx("_player_arrows", 0) == 4
      and sim.var_idx("_player_alive", 0) == 1)
sim.press("Q", sec=0.3); sim.run(1.5)    # baixo: andar
check("baixo volta a andar", sim.var("_joy_shoot") == 0)
sim.press("9", sec=0.3); sim.run(2.5)    # fogo anda p/ 1
check("fogo volta a caverna 1",
      sim.var_idx("_player_room", 0) == 1)
check("joystick sem violacao do AY",
      sim.direction_violations == 0)

print("SMOKE %s: %d/%d verificacoes" % (BIN, sum(checks),
                                        len(checks)))
sys.exit(0 if all(checks) else 1)
