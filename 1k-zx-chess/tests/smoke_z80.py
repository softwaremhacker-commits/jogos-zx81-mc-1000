#!/usr/bin/env python3
"""Smoke test do binario do 1K ZX CHESS num emulador Z80 generico.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas tres variantes: colorida CG6 128x192
(binario 1k-zx-chess, porta 0x98), fiel monocromatica RG6/HGR
256x192 (1k-zx-chess-mono, porta 0x9E) e fiel-colorida SG6
64x48 elementos (1k-zx-chess-sg6, porta 0x60; detectadas pelo
nome). O SG6 e renderizado aqui pelo datasheet do MC6847
(D7:D6 cor, pares de elementos, apagado = preto): e o harness
proprio da variante, ja que o EMU1000 so renderiza SG4.
Variaveis do jogo sao lidas da memoria pelos enderecos do .map;
posicoes de teste sao montadas escrevendo em _board e ligando
_setup_dirty (o jogo ressincroniza avaliacao/reis/resultado).

A simulacao do AY impoe a direcao do registrador 7, comecando de
proposito com reg7=0xFF: o latch de linha (reg 14) so e aceito
com IOA saida e a leitura da matriz (reg 15) so devolve dados
com IOB entrada. Matriz (coluna x linha):
  col0 @ABCDEFG col1 HIJKLMNO col2 PQRSTUVW col3 XYZ[\\]^_
  col4 01234567 col5 89:;,-./   ([ = ENTER, \\ = espaco)
Joystick 1 na linha 1: I/Q/Y/1/9 = sobe/desce/esq/dir/fogo.

Cenarios (maquina fresca nos principais, mesmo roteiro nas tres
variantes): titulo; comecar no nivel 2 com 20 lances legais;
lance ilegal recusado; E2E4 pelo cursor e resposta do PC;
digitacao G1F3; captura; roque; en passant; promocao com
escolha de cavalo; xeque detectado; mate em 1 conhecido achado
pelo PC (D1D8#); afogamento; desfazer; dica; nivel 3 responde;
fogo comeca em modo joystick; previews do titulo e do tabuleiro.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "1k-zx-chess"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/1k-zx-chess-sg6-screen.ppm" if SG6 else
    "/tmp/1k-zx-chess-mono-screen.ppm" if MONO
    else "/tmp/1k-zx-chess-screen.ppm")
PREVIEW = ("preview-sg6.png" if SG6 else
           "preview-mono.png" if MONO else "preview.png")
PREVIEW_TITLE = ("preview-title-sg6.png" if SG6 else
                 "preview-title-mono.png" if MONO
                 else "preview-title.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_board", "_side_to_move", "_player_side", "_level_no",
             "_castling", "_ep_sq", "_halfmove_clock",
             "_moves_played", "_game_state", "_result_code",
             "_cursor_sq", "_selected_sq", "_entry_mode",
             "_last_from", "_last_to", "_in_check_flag",
             "_legal_count", "_eval_score", "_material_score",
             "_hint_from", "_hint_to", "_setup_dirty",
             "_illegal_count", "_undo_count", "_computer_moves",
             "_player_moves", "_control_joystick_mode", "_ticks"):
    if name not in symbols:
        print("SMOKE TEST: FALHOU (sem simbolo", name,
              "no .map; rode ./build.sh)")
        sys.exit(1)

COL_CHARS = ["@ABCDEFG", "HIJKLMNO", "PQRSTUVW", "XYZ[\\]^_",
             "01234567", "89:;,-./"]
KEY_POS = {}
for col, chars in enumerate(COL_CHARS):
    for row, ch in enumerate(chars):
        KEY_POS[ch] = (row, 1 << col)


class Sim:
    def __init__(self):
        self.m = z80.Z80Machine()
        self.m.set_memory_block(0x0100, open(BIN, "rb").read())
        self.m.set_memory_block(0x0038,
                                bytes([0xC3, 0x3B, 0x00, 0xED, 0x4D]))
        self.m.pc = 0x0200
        self.m.sp = 0x7FF0
        self.ay_reg = 0
        self.ay_regs = [0] * 16
        self.ay_regs[7] = 0xFF      # direcao errada de proposito
        self.keylatch = 0xFF
        self.video_mode = None
        self.pressed = {line: 0 for line in range(8)}
        self.reg7_writes = 0
        self.latches_seen = set()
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
            if reg == 7:
                self.reg7_writes += 1
            if reg == 14:
                if self.ay_regs[7] & 0x40:
                    self.keylatch = value
                    self.latches_seen.add(value)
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

    def wait_poll(self, max_sec=15):
        """Espera o jogo voltar a varrer o teclado (fim de
        redesenho/busca), para a tecla nao se perder."""
        w = self.reg7_writes
        waited = 0.0
        while self.reg7_writes < w + 16 and waited < max_sec:
            self.run(0.1)
            waited += 0.1
        return waited

    def press_key(self, ch, sec=0.45):
        self.wait_poll()
        row, mask = KEY_POS[ch]
        self.pressed[row] |= mask
        self.run(sec)
        self.pressed[row] &= ~mask
        self.run(0.3)

    def type_text(self, text):
        for ch in text:
            self.press_key(ch)

    def var(self, name):
        addr = symbols[name]
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke(self, name, value):
        addr = symbols[name]
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def board_at(self, sq):
        v = self.m.memory[symbols["_board"] + sq]
        return v - 256 if v & 0x80 else v

    def var_idx(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def poke_idx(self, name, idx, value):
        addr = symbols[name] + idx * 2
        self.m.memory[addr] = value & 0xFF
        self.m.memory[addr + 1] = (value >> 8) & 0xFF

    def setup_position(self, pieces, side=1, player=1, castling=0,
                       ep=-1, level=2):
        """pieces: dict casa->peca com sinal. Ressincroniza."""
        for sq in range(64):
            self.m.memory[symbols["_board"] + sq] = \
                pieces.get(sq, 0) & 0xFF
        self.poke("_side_to_move", side)
        self.poke("_player_side", player)
        self.poke("_castling", castling)
        self.poke("_ep_sq", ep)
        self.poke("_halfmove_clock", 0)
        self.poke("_moves_played", 0)
        self.poke("_level_no", level)
        self.poke("_result_code", 0)
        self.poke("_entry_mode", 0)
        self.poke("_setup_dirty", 1)
        self.run(0.6)
        self.wait_poll()

    def wait_turn(self, max_sec=90):
        """Espera voltar a vez do jogador ou acabar; devolve seg.
        Exige a varredura do teclado retomada (reg7 crescendo),
        para nao retornar na janela de redesenho/busca em que
        side_to_move oscila com make/unmake da busca."""
        waited = 0.0
        last_writes = self.reg7_writes
        while waited < max_sec:
            self.run(0.5)
            waited += 0.5
            polling = self.reg7_writes > last_writes
            last_writes = self.reg7_writes
            if not polling:
                continue
            if self.var("_result_code") != 0:
                return waited
            if self.var("_side_to_move") == self.var("_player_side") \
                    and self.var("_game_state") != 2:
                return waited
        return waited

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


def save_images(sim, ppm_path, png=None):
    if png is None:
        png = PREVIEW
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
    # aspecto 4:3 da tela (pixel logico de largura dupla)
    img = img.resize((512, 384), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(ok)
    print(("OK  " if ok else "FALHA"), name, detail)


def sq(name):
    return (int(name[1]) - 1) * 8 + (ord(name[0]) - ord('A'))


# ---------- titulo e inicio ----------
sim = Sim()
sim.run(3.0)
expected_port = 0x60 if SG6 else 0x9E if MONO else 0x98
check("porta de video da variante", sim.video_mode == expected_port,
      hex(sim.video_mode or 0))
check("reg7 reescrito nas varreduras", sim.reg7_writes > 10,
      str(sim.reg7_writes))
check("8 linhas da matriz varridas",
      len(sim.latches_seen) >= 8, str(sorted(sim.latches_seen)))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
cols = sim.colors()
check("titulo desenhado", sum(cols) > 0 and max(cols) < sum(cols),
      str(cols))
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)

sim.press_key('2')                  # nivel 2, teclado, brancas
sim.run(0.5)
check("partida comeca: brancas, 20 lances legais",
      sim.var("_side_to_move") == 1 and sim.var("_legal_count") == 20
      and sim.var("_moves_played") == 0,
      "legais=%d" % sim.var("_legal_count"))
check("posicao inicial montada",
      sim.board_at(sq("E1")) == 6 and sim.board_at(sq("E8")) == -6
      and sim.board_at(sq("D1")) == 5 and sim.board_at(sq("A2")) == 1)
check("cursor inicial em E2", sim.var("_cursor_sq") == sq("E2"))

# ---------- lance ilegal pelo cursor ----------
sim.press_key('M')                  # seleciona peao de E2
check("selecao do peao", sim.var("_selected_sq") == sq("E2"))
sim.press_key('Q'); sim.press_key('Q'); sim.press_key('Q')
check("cursor subiu ate E5", sim.var("_cursor_sq") == sq("E5"))
sim.press_key('M')                  # E2E5: ilegal
check("lance ilegal recusado",
      sim.var("_illegal_count") == 1 and sim.var("_moves_played") == 0
      and sim.var("_side_to_move") == 1)

# ---------- E2E4 pelo cursor + resposta do PC ----------
sim.press_key('A'); sim.press_key('A'); sim.press_key('A')
sim.press_key('M')                  # seleciona E2 de novo
sim.press_key('Q'); sim.press_key('Q')
sim.press_key('M')                  # E2E4
t = sim.wait_turn(60)
check("E2E4 aplicado e PC respondeu",
      sim.board_at(sq("E4")) == 1 and sim.var("_moves_played") == 2
      and sim.var("_side_to_move") == 1
      and sim.var("_computer_moves") == 1,
      "espera PC=%.1fs simulados" % t)
save_images(sim, PPM, PREVIEW)

# ---------- digitacao de coordenadas ----------
sim.press_key('T')
check("modo digitacao ligado", sim.var("_entry_mode") == 1)
sim.type_text("G1F3")
t = sim.wait_turn(60)
check("G1F3 digitado e PC respondeu",
      sim.board_at(sq("F3")) == 2 and sim.var("_moves_played") == 4
      and sim.var("_side_to_move") == 1,
      "espera PC=%.1fs" % t)
sim.press_key('T')
check("volta ao cursor", sim.var("_entry_mode") == 0)

# ---------- dica e desfazer ----------
sim.press_key('H')
t = sim.wait_turn(60)
check("dica aponta lance do jogador",
      sim.var("_hint_from") >= 0 and sim.var("_hint_to") >= 0
      and sim.var("_moves_played") == 4,
      "dica %d->%d" % (sim.var("_hint_from"), sim.var("_hint_to")))
sim.press_key('U')
check("desfazer volta o par de lances",
      sim.var("_moves_played") == 2 and sim.var("_undo_count") == 1
      and sim.board_at(sq("G1")) == 2
      and sim.var("_side_to_move") == 1)

# ---------- captura ----------
sim.setup_position({sq("E1"): 6, sq("E8"): -6, sq("E4"): 1,
                    sq("D5"): -1, sq("A7"): -4})
sim.press_key('T')
sim.type_text("E4D5")
t = sim.wait_turn(60)
check("captura EXD5 aplicada",
      sim.board_at(sq("D5")) == 1 and sim.var("_moves_played") == 2
      and sim.var("_material_score") >= -400,
      "material=%d" % sim.var("_material_score"))

# ---------- roque ----------
sim.setup_position({sq("E1"): 6, sq("H1"): 4, sq("A1"): 4,
                    sq("E8"): -6, sq("A7"): -1}, castling=3)
sim.press_key('T')
sim.type_text("E1G1")
t = sim.wait_turn(60)
check("roque pequeno: rei G1, torre F1",
      sim.board_at(sq("G1")) == 6 and sim.board_at(sq("F1")) == 4
      and sim.board_at(sq("E1")) == 0)

# ---------- en passant ----------
sim.setup_position({sq("E1"): 6, sq("E8"): -6, sq("E5"): 1,
                    sq("D5"): -1, sq("A7"): -4}, ep=sq("D6"))
sim.press_key('T')
sim.type_text("E5D6")
t = sim.wait_turn(60)
check("en passant captura o peao de D5",
      sim.board_at(sq("D6")) == 1 and sim.board_at(sq("D5")) == 0)

# ---------- promocao com escolha ----------
sim.setup_position({sq("E1"): 6, sq("H8"): -6, sq("A7"): 1,
                    sq("H7"): -1})
sim.press_key('T')
sim.type_text("A7A8")
sim.run(0.5)
check("promocao pede a peca", sim.var("_game_state") == 4)
sim.press_key('C')                  # cavalo
t = sim.wait_turn(60)
check("promocao a cavalo aplicada",
      sim.board_at(sq("A8")) == 2 and sim.var("_moves_played") == 2)

# ---------- xeque detectado ----------
sim.setup_position({sq("E1"): 6, sq("E8"): -6, sq("E7"): -5,
                    sq("A2"): 4})
check("xeque ao rei do jogador detectado",
      sim.var("_in_check_flag") == 1 and sim.var("_legal_count") > 0,
      "legais=%d" % sim.var("_legal_count"))

# ---------- mate em 1 conhecido, achado pelo PC ----------
# Brancas (PC): rei E1, dama D1. Pretas (jogador): rei G8,
# peoes F7 G7 H7. D1D8 e mate (dama cobre a 8a fileira).
sim.setup_position({sq("E1"): 6, sq("D1"): 5, sq("G8"): -6,
                    sq("F7"): -1, sq("G7"): -1, sq("H7"): -1},
                   side=1, player=-1, level=2)
t = sim.wait_turn(60)
check("PC acha o mate em 1 (D1D8#)",
      sim.var("_last_from") == sq("D1")
      and sim.var("_last_to") == sq("D8")
      and sim.var("_result_code") == 1,
      "ultimo %d->%d resultado=%d espera=%.1fs" %
      (sim.var("_last_from"), sim.var("_last_to"),
       sim.var("_result_code"), t))

# ---------- afogamento ----------
sim.setup_position({sq("A8"): -6, sq("B6"): 5, sq("C7"): 6},
                   side=-1, player=-1)
check("afogamento e empate",
      sim.var("_result_code") == 4 and sim.var("_legal_count") == 0)

# ---------- nivel 3 responde da posicao inicial ----------
sim2 = Sim()
sim2.run(3.0)
sim2.press_key('3')
sim2.run(0.5)
sim2.press_key('T')
sim2.type_text("E2E4")
t = sim2.wait_turn(180)
check("nivel 3 responde E2E4",
      sim2.var("_moves_played") == 2 and sim2.var("_side_to_move") == 1,
      "espera PC=%.1fs simulados" % t)

# ---------- fogo comeca em modo joystick ----------
sim3 = Sim()
sim3.run(3.0)
sim3.press_key('9')                 # fogo do joystick 1
sim3.run(0.5)
check("fogo comeca nivel 2 em modo joystick",
      sim3.var("_control_joystick_mode") == 1
      and sim3.var("_level_no") == 2
      and sim3.var("_legal_count") == 20)
sim3.press_key('9')                 # seleciona E2
check("fogo seleciona a peca", sim3.var("_selected_sq") == sq("E2"))
sim3.press_key('I'); sim3.press_key('I')   # joystick sobe x2
sim3.press_key('9')                 # E2E4
t = sim3.wait_turn(60)
check("joystick joga E2E4 e PC responde",
      sim3.board_at(sq("E4")) == 1 and sim3.var("_moves_played") == 2,
      "espera PC=%.1fs" % t)

# ---------- jogador de pretas: PC abre ----------
sim4 = Sim()
sim4.run(3.0)
sim4.press_key('B')
sim4.press_key('1')                 # nivel 1, de pretas
t = sim4.wait_turn(60)
check("de pretas, PC abre a partida",
      sim4.var("_player_side") == -1 and sim4.var("_moves_played") == 1
      and sim4.var("_side_to_move") == -1,
      "espera PC=%.1fs" % t)

print("SMOKE TEST: %d/%d verificacoes" %
      (sum(1 for c in checks if c), len(checks)))
sys.exit(0 if all(checks) else 1)
