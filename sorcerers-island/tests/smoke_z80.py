#!/usr/bin/env python3
"""Smoke test do SORCERER'S ISLAND (ZX81) num emulador Z80.

Sem BIOS: binario em 0x0100, entrada 0x0200 (gaming/TLOAD),
AY-3-8910 simulado com direcao do reg7 imposta (comeca errada
de proposito), porta 0x80 e IRQ de 368 Hz. CG6 (0x98) e RG6
fiel (0x9E, pelo nome). Variaveis pelo .map (byte ou int
conforme o fonte).

Roteiro digitado na matriz: titulo; comecar (vida 260,
tesouro 0, 1 magia, praia (0,10), 16 aguas, 12 florestas,
3 mares, itens em terra, caminho por terra ate rei/
feiticeiro/Galrog/porta/itens); beira oeste recusada;
H/I/M sem sair do andar; heroi automatico le o terreno e
anda de verdade: pega o AMULETO, leva ao GRANDE
FEITICEIRO (F falar: vento + magias), junta tesouro
(fuga F, magia M, luta L exata com DEL, suborno S exato
nas primeiras criaturas; depois estrategia), compra a
CHAVE do REI DOS ANOES (F + oferta de 60), passa o
GALROG, abre a PORTA DOURADA e escapa pelo BARCO:
VITORIA com recorde. Depois novo jogo e MORTE lutando
com 1 ponto por vez.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "sorcerers-island-cg6"
MONO = "rg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/sorcerers-island-rg6-screen.ppm" if MONO
    else "/tmp/sorcerers-island-cg6-screen.ppm")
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
BYTE_VARS = ("_game_state", "_spells", "_px", "_py", "_prev_x",
             "_prev_y", "_has_raft", "_has_sword", "_has_amulet",
             "_has_key", "_has_potion", "_vento", "_king_x",
             "_king_y", "_sorc_x", "_sorc_y", "_galrog_x",
             "_galrog_y", "_galrog_done", "_sorcerer_done",
             "_door_x", "_door_y", "_door_open", "_exit_x",
             "_exit_y", "_npc_kind", "_mon_kind",
             "_mon_strength", "_mon_treasure", "_mon_greed",
             "_end_kind")
INT_VARS = ("_life", "_treasure", "_moves", "_score",
            "_hi_score", "_ticks")
for name in BYTE_VARS + INT_VARS + ("_terrain", "_item_x",
                                    "_item_y", "_item_taken"):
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

    def var8(self, name):
        return self.m.memory[symbols[name]]

    def arr8(self, name, idx):
        return self.m.memory[symbols[name] + idx]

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


def terrain(sim, x, y):
    return sim.arr8("_terrain", y * 11 + x)


def passable(sim, x, y):
    if x < 0 or x > 10 or y < 0 or y > 10:
        return False
    if terrain(sim, x, y) in (1, 3):
        return False
    if (x, y) == (sim.var8("_door_x"), sim.var8("_door_y")) \
            and not sim.var8("_has_key"):
        return False
    if (x, y) == (sim.var8("_exit_x"), sim.var8("_exit_y")) \
            and not sim.var8("_door_open"):
        return False
    return True


def bfs_next(sim, tx, ty):
    start = (sim.var8("_px"), sim.var8("_py"))
    if start == (tx, ty):
        return None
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
                if (nx, ny) in seen or not passable(sim, nx, ny):
                    continue
                # nao atravessa rei/feiticeiro salvo se for o alvo
                if (nx, ny) != (tx, ty) and (
                        (nx, ny) == (sim.var8("_king_x"),
                                     sim.var8("_king_y"))
                        or (nx, ny) == (sim.var8("_sorc_x"),
                                        sim.var8("_sorc_y"))):
                    continue
                seen[(nx, ny)] = (x, y)
                queue.append((nx, ny))
    if (tx, ty) not in seen:
        return None
    node = (tx, ty)
    while seen[node] != start:
        node = seen[node]
    return (node[0] - start[0], node[1] - start[1])


def land_path(sim, tx, ty):
    """Caminho 4-direcoes por terra da praia ate (tx,ty)."""
    seen = {(0, 10)}
    queue = [(0, 10)]
    while queue:
        x, y = queue.pop(0)
        if (x, y) == (tx, ty):
            return True
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if (nx, ny) in seen:
                continue
            if nx < 0 or nx > 10 or ny < 0 or ny > 10:
                continue
            if terrain(sim, nx, ny) in (1, 3):
                continue
            seen.add((nx, ny))
            queue.append((nx, ny))
    return False


def fight_needed(sim):
    strength = sim.var8("_mon_strength")
    need = strength
    if sim.var8("_has_sword"):
        need = 1
        while need + need // 2 < strength:
            need += 1
    return need


def resolve_encounter(sim, mode, flags):
    strength = sim.var8("_mon_strength")
    greed = sim.var8("_mon_greed")
    if mode == "run":
        flags["run"] = True
        sim.press("F")
        sim.run(0.7)
        return sim.var8("_game_state") == 1
    if mode == "spell" and sim.var8("_spells") > 0:
        flags["spell"] = True
        before = sim.var("_treasure")
        sim.press("M")
        sim.run(1.4)
        flags["spell_gain"] = sim.var("_treasure") > before
        return sim.var8("_game_state") == 1
    if mode == "bribe" and sim.var("_treasure") >= greed \
            and greed >= 1:
        flags["bribe"] = True
        sim.press("S")
        sim.run(0.3)
        sim.type_text(str(greed))
        sim.press("\n")
        sim.run(0.7)
        return sim.var8("_game_state") == 1
    if mode == "fight":
        need = fight_needed(sim)
        if sim.var("_life") > need:
            flags["fight"] = True
            sim.press("L")
            sim.run(0.3)
            if not flags.get("fight_del"):
                sim.type_text(str(need) + "9")
                sim.press("\b")
                flags["fight_del"] = True
            else:
                sim.type_text(str(need))
            sim.press("\n")
            sim.run(0.7)
            return sim.var8("_game_state") == 1
    # estrategia automatica
    if sim.var8("_mon_kind") == 8:
        if sim.var8("_spells") > 0:
            return resolve_encounter(sim, "spell", flags)
        if sim.var("_treasure") >= greed:
            return resolve_encounter(sim, "bribe", flags)
        return resolve_encounter(sim, "fight", flags)
    if sim.var("_treasure") >= greed + 75:
        return resolve_encounter(sim, "bribe", flags)
    if sim.var("_life") > fight_needed(sim) + 25:
        return resolve_encounter(sim, "fight", flags)
    if sim.var8("_spells") > 0:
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
    check("titulo desenhado", sim.var8("_game_state") == 0
          and sum(1 for c in sim.colors() if c > 200) >= 2,
          str(sim.colors()))
    save_images(sim, PPM, PREVIEW_TITLE)

    sim.press("\n")
    sim.run(2.5)
    counts = [0, 0, 0, 0]
    for i in range(121):
        counts[sim.arr8("_terrain", i)] += 1
    items = [(sim.arr8("_item_x", i), sim.arr8("_item_y", i))
             for i in range(4)]
    check("comeco: vida 260 tesouro 0 magia 1",
          sim.var8("_game_state") == 1
          and sim.var("_life") == 260
          and sim.var("_treasure") == 0
          and sim.var8("_spells") == 1)
    check("praia (0,10), 16 aguas 12 florestas 3 mares",
          sim.var8("_px") == 0 and sim.var8("_py") == 10
          and counts[1] == 16 and counts[2] == 12
          and counts[3] == 3, str(counts))
    check("itens em terra, distintos",
          len(set(items)) == 4
          and all(terrain(sim, x, y) == 0 for x, y in items),
          str(items))
    targets = [(sim.var8("_king_x"), sim.var8("_king_y")),
               (sim.var8("_sorc_x"), sim.var8("_sorc_y")),
               (sim.var8("_galrog_x"), sim.var8("_galrog_y")),
               (sim.var8("_door_x"), sim.var8("_door_y"))] + items
    check("caminho por terra ate todos os objetivos",
          all(land_path(sim, x, y) for x, y in targets))

    sim.press("A")
    sim.run(0.6)
    check("beira oeste nao anda",
          sim.var8("_px") == 0 and sim.var8("_py") == 10
          and sim.var("_moves") == 0
          and sim.var8("_game_state") == 1)
    for key in "HIM":
        sim.press(key)
        sim.run(0.6)
    check("H/I/M sem sair do andar",
          sim.var8("_game_state") == 1)

    # heroi automatico por fases
    flags = {}
    encounters = 0
    preview_saved = False
    phase = 0          # 0 amuleto 1 feiticeiro 2 rei
                       # 3 galrog 4 porta 5 barco
    talked_king = False
    grind = False
    for _iter in range(900):
        state = sim.var8("_game_state")
        if state == 6:
            break
        if phase == 0 and sim.var8("_has_amulet"):
            phase = 1
        elif phase == 1 and sim.var8("_sorcerer_done"):
            phase = 2
        elif phase == 2 and sim.var8("_has_key"):
            phase = 3
        elif phase == 3 and sim.var8("_galrog_done"):
            phase = 4
        elif phase == 4 and sim.var8("_door_open"):
            phase = 5
        if state == 2:
            encounters += 1
            if not preview_saved:
                save_images(sim, PPM, PREVIEW)
                preview_saved = True
            mode = {1: "run", 2: "spell", 3: "fight",
                    4: "bribe"}.get(encounters, "auto")
            resolve_encounter(sim, mode, flags)
            continue
        if state == 7:
            if sim.var8("_npc_kind") == 2:
                sim.press("F")          # falar: vento+magias
                sim.run(1.6)
                sim.press("V")
                sim.run(0.7)
            elif sim.var("_treasure") >= 60 \
                    and not sim.var8("_has_key"):
                if not talked_king:
                    sim.press("F")
                    sim.run(0.8)
                    talked_king = True
                sim.press("S")
                sim.run(0.3)
                sim.type_text("60")
                sim.press("\n")
                sim.run(1.6)
                sim.press("V")
                sim.run(0.7)
            else:
                grind = True
                sim.press("V")
                sim.run(0.7)
            continue
        if state != 1:
            sim.run(0.3)
            continue
        if sim.var8("_has_potion") and sim.var("_life") < 90:
            sim.press("U")
            sim.run(0.7)
            continue
        if phase == 0:
            tx, ty = items[2]
        elif phase == 1:
            tx, ty = sim.var8("_sorc_x"), sim.var8("_sorc_y")
        elif phase == 2:
            if grind and sim.var("_treasure") < 65:
                # vagueia p/ longe do rei juntando tesouro
                tx, ty = 5, 5
                if (sim.var8("_px"), sim.var8("_py")) == (5, 5):
                    tx, ty = 0, 10
            else:
                grind = False
                tx, ty = sim.var8("_king_x"), sim.var8("_king_y")
        elif phase == 3:
            tx, ty = sim.var8("_galrog_x"), sim.var8("_galrog_y")
        elif phase == 4:
            tx, ty = sim.var8("_door_x"), sim.var8("_door_y")
        else:
            tx, ty = sim.var8("_exit_x"), sim.var8("_exit_y")
        step = bfs_next(sim, tx, ty)
        if step is None:
            # ja no alvo ou sem passo: empurra p/ leste
            sim.press("D")
            sim.run(0.8)
            continue
        sim.press(DIR_KEY[step], sec=0.45)
        sim.run(0.85)
    check("fuga tentada (F)", flags.get("run", False))
    check("magia usada e rendeu tesouro (M)",
          flags.get("spell", False)
          and flags.get("spell_gain", False))
    check("luta exata com DEL (L)", flags.get("fight", False)
          and flags.get("fight_del", False))
    check("suborno exato (S) ou estrategia",
          flags.get("bribe", False) or encounters > 4,
          "encontros=%d" % encounters)
    check("amuleto pego e feiticeiro ajudou (vento)",
          sim.var8("_has_amulet") == 1
          and sim.var8("_sorcerer_done") == 1
          and sim.var8("_vento") == 1)
    check("chave comprada do rei dos anoes",
          talked_king and sim.var8("_has_key") == 1)
    check("galrog passado e porta aberta",
          sim.var8("_galrog_done") == 1
          and sim.var8("_door_open") == 1)
    check("VITORIA escapando pelo barco",
          sim.var8("_game_state") == 6
          and sim.var8("_end_kind") == 1
          and sim.var8("_px") == sim.var8("_exit_x")
          and sim.var8("_py") == sim.var8("_exit_y"),
          "vida=%d tesouro=%d passos=%d" % (
              sim.var("_life"), sim.var("_treasure"),
              sim.var("_moves")))
    check("pontos e recorde", sim.var("_score") > 0
          and sim.var("_hi_score") == sim.var("_score"),
          "pontos=%d" % sim.var("_score"))
    check("placar espelhado MC_SCOREA/B",
          sim.m.memory[0x0123] == (sim.var("_treasure") & 0xFF))

    # novo jogo: morte lutando com 1 ponto
    sim.press("\n")
    sim.run(1.0)
    sim.press("\n")
    sim.run(3.0)
    check("novo jogo apos vitoria",
          sim.var8("_game_state") == 1
          and sim.var("_life") == 260)
    for _ in range(700):
        state = sim.var8("_game_state")
        if state == 6:
            break
        if state == 2:
            sim.press("L")
            sim.run(0.25)
            sim.press("1")
            sim.press("\n")
            sim.run(0.5)
        elif state == 7:
            sim.press("V")
            sim.run(0.6)
        elif state == 1:
            tx, ty = sim.var8("_king_x"), sim.var8("_king_y")
            if (sim.var8("_px"), sim.var8("_py")) == (tx, ty):
                tx, ty = 0, 10
            step = bfs_next(sim, tx, ty)
            if step is None:
                sim.press("D")
            else:
                sim.press(DIR_KEY[step])
            sim.run(0.85)
        else:
            sim.run(0.3)
    check("MORTE sem vida", sim.var8("_game_state") == 6
          and sim.var8("_end_kind") == 2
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
