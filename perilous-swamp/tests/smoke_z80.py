#!/usr/bin/env python3
"""Smoke test do binario do PERILOUS SWAMP (ZX81) num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas versoes: CG6 colorida 128x192
(perilous-swamp-cg6, porta 0x98) e fiel monocromatica RG6/HGR
256x192 (perilous-swamp-rg6, porta 0x9E; detectada pelo nome).
Variaveis lidas pelos enderecos do .map. A simulacao do AY impoe
a direcao do registrador 7 (comeca errado de proposito): sem
reescrever o reg7 a cada varredura, nenhuma tecla aparece.
Matriz completa: linha r pelo latch ~(1<<r), colunas @ABCDEFG /
HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER, \\ = espaco,
] = DEL) / 01234567 / 89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas duas versoes:
titulo; comecar com ENTER (vida 200, tesouro 0, 1 magia, saida
em (0,8), 16 casas de brejo, princesa longe, caminho seco
existindo); bater na beira oeste sem andar; ajuda (H) e mapa
ampliado (M) com volta; depois um heroi automatico le o brejo
da memoria e anda de verdade -- na primeira criatura tenta
fugir (F), na segunda usa magia (M), na terceira luta (L)
gastando exatamente a forca escondida, com DEL corrigindo a
digitacao, na quarta suborna (S) pela cobica exata se tiver
tesouro, e dai em diante escolhe suborno/magia/luta/fuga --
ate resgatar a princesa e voltar a saida: VITORIA, com
recorde. Em seguida, novo jogo e o caminho da morte: lutar
gastando 1 ponto por vez ate a vida acabar: MORTE.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "perilous-swamp-cg6"
MONO = "rg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/perilous-swamp-rg6-screen.ppm" if MONO
    else "/tmp/perilous-swamp-cg6-screen.ppm")
PREVIEW = "preview-rg6.png" if MONO else "preview-cg6.png"
PREVIEW_TITLE = ("preview-title-rg6.png" if MONO
                 else "preview-title-cg6.png")

symbols = {}
try:
    for line in open(BIN + ".map"):
        mm = re.match(r"(_\w+)\s+=\s+\$([0-9A-Fa-f]+)", line)
        if mm:
            symbols[mm.group(1)] = int(mm.group(2), 16)
except OSError:
    pass
for name in ("_game_state", "_life", "_treasure", "_spells",
             "_px", "_py", "_prev_x", "_prev_y", "_prin_x",
             "_prin_y", "_rescued", "_moves", "_marsh",
             "_mon_kind", "_mon_strength", "_mon_treasure",
             "_mon_greed", "_end_kind", "_score", "_hi_score",
             "_ticks"):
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

    def press(self, ch, sec=0.22):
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

    def arr(self, name, idx):
        addr = symbols[name] + idx * 2
        value = self.m.memory[addr] | (self.m.memory[addr + 1] << 8)
        return value - 0x10000 if value & 0x8000 else value

    def colors(self):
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
        if MONO:
            b = self.m.memory[0x8000 + y * 32 + (x >> 3)]
            return (b >> (7 - (x & 7))) & 1
        b = self.m.memory[0x8000 + y * 32 + (x >> 2)]
        return (b >> (6 - (x & 3) * 2)) & 3


def save_images(sim, ppm_path, png):
    if MONO:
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
    img = img.resize((512, 384), Image.NEAREST)
    img.save(png)
    return True


checks = []


def check(name, ok, detail=""):
    checks.append(bool(ok))
    print(("OK  " if ok else "FALHA"), name, detail)


DIR_KEY = {(-1, -1): "Q", (0, -1): "W", (1, -1): "E",
           (-1, 0): "A", (1, 0): "D", (-1, 1): "Z",
           (0, 1): "X", (1, 1): "C"}


def marsh_set(sim):
    return set((i % 9, i // 9) for i in range(81)
               if sim.arr("_marsh", i))


def bfs_next(sim, tx, ty):
    """Proximo passo seco do jogador ate (tx,ty), ou None."""
    start = (sim.var("_px"), sim.var("_py"))
    if start == (tx, ty):
        return None
    marsh = marsh_set(sim)
    seen = {start: None}
    queue = [start]
    while queue:
        x, y = queue.pop(0)
        if (x, y) == (tx, ty):
            break
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                if dx == 0 and dy == 0:
                    continue
                nx, ny = x + dx, y + dy
                if nx < 0 or nx > 8 or ny < 0 or ny > 8:
                    continue
                if (nx, ny) in marsh or (nx, ny) in seen:
                    continue
                seen[(nx, ny)] = (x, y)
                queue.append((nx, ny))
    if (tx, ty) not in seen:
        return None
    node = (tx, ty)
    while seen[node] != start:
        node = seen[node]
    return (node[0] - start[0], node[1] - start[1])


def wait_state(sim, states, sec=2.0):
    steps = int(sec / 0.1)
    for _ in range(steps):
        if sim.var("_game_state") in states:
            sim.run(0.35)
            return True
        sim.run(0.1)
    return sim.var("_game_state") in states


def resolve_encounter(sim, mode, flags):
    """Resolve o encontro atual; devolve True se saiu dele."""
    strength = sim.var("_mon_strength")
    greed = sim.var("_mon_greed")
    if mode == "run":
        flags["run"] = True
        sim.press("F")
        sim.run(0.6)
        return sim.var("_game_state") == 1
    if mode == "spell" and sim.var("_spells") > 0:
        flags["spell"] = True
        before = sim.var("_treasure")
        sim.press("M")
        sim.run(1.2)
        flags["spell_gain"] = sim.var("_treasure") > before
        return sim.var("_game_state") == 1
    if mode == "bribe" and sim.var("_treasure") >= greed \
            and greed >= 1:
        flags["bribe"] = True
        sim.press("S")
        sim.run(0.3)
        sim.type_text(str(greed))
        sim.press("\n")
        sim.run(0.6)
        return sim.var("_game_state") == 1
    if mode == "fight" or sim.var("_life") > strength + 15:
        flags["fight"] = True
        sim.press("L")
        sim.run(0.3)
        if flags.get("fight_del") is None:
            # digita um digito a mais e apaga com DEL
            sim.type_text(str(strength) + "9")
            sim.press("\b")
            flags["fight_del"] = True
        else:
            sim.type_text(str(strength))
        sim.press("\n")
        sim.run(0.6)
        return sim.var("_game_state") == 1
    if sim.var("_spells") > 0:
        return resolve_encounter(sim, "spell", flags)
    if sim.var("_treasure") >= greed and greed >= 1:
        return resolve_encounter(sim, "bribe", flags)
    return resolve_encounter(sim, "run", flags)


def main():
    sim = Sim()
    sim.run(1.0)
    check("video porta 0x80", sim.video_mode ==
          (0x9E if MONO else 0x98), hex(sim.video_mode or 0))
    check("pagina modo de jogo", sim.m.memory[0x0104] == 1
          and sim.m.memory[0x0120] == 0xC9)
    check("titulo desenhado", sim.var("_game_state") == 0
          and sum(1 for c in sim.colors() if c > 200) >= 2,
          str(sim.colors()))
    save_images(sim, PPM, PREVIEW_TITLE)

    sim.press("\n")
    sim.run(0.6)
    marsh = marsh_set(sim)
    dist = abs(sim.var("_prin_x")) + abs(sim.var("_prin_y") - 8)
    check("comeco: vida 200 tesouro 0 magia 1",
          sim.var("_game_state") == 1 and sim.var("_life") == 200
          and sim.var("_treasure") == 0
          and sim.var("_spells") == 1)
    check("saida (0,8), 16 brejos, princesa longe",
          sim.var("_px") == 0 and sim.var("_py") == 8
          and len(marsh) == 16 and dist >= 9,
          "brejos=%d dist=%d" % (len(marsh), dist))
    check("caminho seco ate a princesa",
          bfs_next(sim, sim.var("_prin_x"),
                   sim.var("_prin_y")) is not None)

    # bater na beira oeste: nao anda, sem encontro
    sim.press("A")
    sim.run(0.5)
    check("beira oeste nao anda",
          sim.var("_px") == 0 and sim.var("_py") == 8
          and sim.var("_moves") == 0
          and sim.var("_game_state") == 1)

    # ajuda e mapa ampliado
    sim.press("H")
    sim.run(1.2)
    help_ok = sim.var("_game_state") == 5
    sim.press("\n", sec=0.12)
    sim.run(1.0)
    sim.press("M")
    sim.run(1.2)
    map_ok = sim.var("_game_state") == 4
    sim.press("\n", sec=0.12)
    sim.run(1.0)
    check("ajuda H e mapa M com volta", help_ok and map_ok
          and sim.var("_game_state") == 1)

    # heroi automatico: resgata e volta
    flags = {}
    encounters = 0
    preview_saved = False
    rescued_seen = False
    for _ in range(400):
        state = sim.var("_game_state")
        if state == 6:
            break
        if state == 2:
            encounters += 1
            if not preview_saved:
                save_images(sim, PPM, PREVIEW)
                preview_saved = True
            if encounters == 1:
                mode = "run"
            elif encounters == 2:
                mode = "spell"
            elif encounters == 3:
                mode = "fight"
            elif encounters == 4:
                mode = "bribe"
            else:
                mode = "auto"
            resolve_encounter(sim, mode, flags)
            continue
        if state != 1:
            sim.run(0.3)
            continue
        if sim.var("_rescued"):
            rescued_seen = True
            step = bfs_next(sim, 0, 8)
        else:
            step = bfs_next(sim, sim.var("_prin_x"),
                            sim.var("_prin_y"))
        if step is None:
            break
        sim.press(DIR_KEY[step])
        sim.run(0.95)
    check("fuga tentada (F)", flags.get("run", False))
    check("magia usada e rendeu tesouro (M)",
          flags.get("spell", False)
          and flags.get("spell_gain", False))
    check("luta exata com DEL (L)", flags.get("fight", False)
          and flags.get("fight_del", False))
    check("suborno exato (S) ou estrategia",
          flags.get("bribe", False) or encounters > 4,
          "encontros=%d" % encounters)
    check("princesa resgatada", rescued_seen
          or sim.var("_rescued") == 1)
    check("VITORIA voltando a saida",
          sim.var("_game_state") == 6
          and sim.var("_end_kind") == 1
          and sim.var("_px") == 0 and sim.var("_py") == 8,
          "vida=%d tesouro=%d passos=%d" % (
              sim.var("_life"), sim.var("_treasure"),
              sim.var("_moves")))
    check("pontos e recorde", sim.var("_score") > 0
          and sim.var("_hi_score") == sim.var("_score"),
          "pontos=%d" % sim.var("_score"))
    check("placar espelhado MC_SCOREA/B",
          sim.m.memory[0x0123] == (sim.var("_treasure") & 0xFF))

    # novo jogo: caminho da morte lutando com 1 ponto
    sim.press("\n")
    sim.run(0.5)
    sim.press("\n")
    sim.run(0.6)
    check("novo jogo apos vitoria", sim.var("_game_state") == 1
          and sim.var("_life") == 200)
    for _ in range(200):
        state = sim.var("_game_state")
        if state == 6:
            break
        if state == 2:
            sim.press("L")
            sim.run(0.25)
            sim.press("1")
            sim.press("\n")
            sim.run(0.45)
        elif state == 1:
            step = bfs_next(sim, sim.var("_prin_x"),
                            sim.var("_prin_y"))
            if step is None:
                break
            sim.press(DIR_KEY[step])
            sim.run(0.95)
        else:
            sim.run(0.3)
    check("MORTE sem vida", sim.var("_game_state") == 6
          and sim.var("_end_kind") == 2
          and sim.var("_life") == 0)
    check("matriz completa sem violacao de direcao",
          sim.direction_violations == 0
          and len(sim.latches_seen) >= 8,
          "latches=%d" % len(sim.latches_seen))
    check("cores da versao", sum(
        1 for c in sim.colors() if c > 200) >= 2,
        str(sim.colors()))

    total = len(checks)
    passed = sum(1 for c in checks if c)
    print("SMOKE %s: %d/%d %s" % (
        BIN, passed, total,
        "OK" if passed == total else "FALHOU"))
    return 0 if passed == total else 1


if __name__ == "__main__":
    sys.exit(main())
