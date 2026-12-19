#!/usr/bin/env python3
"""Smoke test do binario do STAR TREK (ZX81) num emulador Z80.

Nao usa a BIOS do MC-1000: carrega o binario em 0x0100, entra em
0x0200 (modo gaming/TLOAD do z88dk), simula as portas do
AY-3-8910 e a porta 0x80, dispara o interrupt de 368 Hz e confere
a VRAM (0x8000). Roda nas duas versoes: CG6 colorida 128x192
(star-trek-zx81-cg6, porta 0x98) e fiel monocromatica RG6/HGR
256x192 (star-trek-zx81-rg6, porta 0x9E; detectada pelo nome).
Variaveis lidas pelos enderecos do .map. A simulacao do AY impoe
a direcao do registrador 7 (comeca errado de proposito): sem
reescrever o reg7 a cada varredura, nenhuma tecla aparece.
Matriz completa: linha r pelo latch ~(1<<r), colunas @ABCDEFG /
HIJKLMNO / PQRSTUVW / XYZ[\\]^_ ([ = ENTER, \\ = espaco,
] = DEL) / 01234567 / 89:;,-./

Roteiro digitado de verdade na matriz, mesmo nas duas versoes:
titulo; comecar com ENTER (3000 de energia, 10 torpedos, 15
klingons, 2 bases na galaxia 5x5); comando 6 (ajuda) e volta;
comando 2 (varredura de longo alcance) e volta; comando 5
escudos 500 com DEL corrigindo; warp cancelado com 0; impulso
para casa livre; depois um capitao automatico le a galaxia e o
quadrante da memoria e joga de verdade -- warp rumo aos
klingons, torpedo quando alinhado (alinhando com impulso),
phaser digitado, atracacao em base para reabastecer e escudos
reforcados atracado -- ate destruir os 15 antes da data 3290:
VITORIA. Em seguida, novo jogo e o caminho da derrota: warp de
borda a borda gastando a energia ate a nave se perder: DERROTA.
"""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "star-trek-zx81-cg6"
MONO = "rg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/star-trek-zx81-rg6-screen.ppm" if MONO
    else "/tmp/star-trek-zx81-cg6-screen.ppm")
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
for name in ("_game_state", "_energy", "_shields", "_torps",
             "_klingons_left", "_kills", "_qx", "_qy", "_sx",
             "_sy", "_kcount", "_kx", "_ky", "_base_x",
             "_base_y", "_star_count", "_star_x", "_star_y",
             "_gk", "_gb", "_gs", "_date_tenths", "_condition",
             "_docked", "_end_kind", "_hi_kills", "_ticks"):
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

    def press(self, ch, sec=0.08):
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


DIR_DIGIT = {(1, 0): "1", (1, -1): "2", (0, -1): "3",
             (-1, -1): "4", (-1, 0): "5", (-1, 1): "6",
             (0, 1): "7", (1, 1): "8"}


def sign(v):
    return (v > 0) - (v < 0)


def wait_ponte(sim):
    for _ in range(40):
        if sim.var("_game_state") in (1, 5):
            return
        sim.run(0.2)


def warp_step(sim, tx, ty):
    dx = sign(tx - sim.var("_qx"))
    dy = sign(ty - sim.var("_qy"))
    if dx == 0 and dy == 0:
        return False
    sim.press("1")
    sim.press(DIR_DIGIT[(dx, dy)])
    sim.press("1")
    sim.run(1.1)
    wait_ponte(sim)
    return True


def nearest_quad(sim, arr_name):
    qx, qy = sim.var("_qx"), sim.var("_qy")
    best = None
    for gy in range(5):
        for gx in range(5):
            if sim.arr(arr_name, gy * 5 + gx) > 0:
                d = abs(gx - qx) + abs(gy - qy)
                if best is None or d < best[0]:
                    best = (d, gx, gy)
    return best


def objects(sim):
    ks = [(sim.arr("_kx", i), sim.arr("_ky", i))
          for i in range(sim.var("_kcount"))]
    stars = [(sim.arr("_star_x", i), sim.arr("_star_y", i))
             for i in range(sim.var("_star_count"))]
    base = (sim.var("_base_x"), sim.var("_base_y"))
    return ks, stars, base


def torpedo_course(sim):
    sx, sy = sim.var("_sx"), sim.var("_sy")
    ks, stars, base = objects(sim)
    for kx_, ky_ in ks:
        dx, dy = kx_ - sx, ky_ - sy
        if dx == 0 or dy == 0 or abs(dx) == abs(dy):
            step = (sign(dx), sign(dy))
            x, y = sx, sy
            clear = True
            while (x, y) != (kx_, ky_):
                x += step[0]
                y += step[1]
                if (x, y) in stars or (x, y) == base:
                    clear = False
                    break
            if clear:
                return DIR_DIGIT[step]
    return None


def impulse(sim, dx, dy):
    key = {(1, 0): "D", (-1, 0): "A", (0, -1): "W",
           (0, 1): "X"}[(dx, dy)]
    sim.press(key)
    sim.run(0.8)
    wait_ponte(sim)


def dock_step(sim):
    """Um passo de impulso rumo a base do quadrante."""
    sx, sy = sim.var("_sx"), sim.var("_sy")
    ks, stars, base = objects(sim)
    if base[0] < 0:
        return False
    dx, dy = sign(base[0] - sx), sign(base[1] - sy)
    moves = []
    if abs(base[0] - sx) >= abs(base[1] - sy):
        moves = [(dx, 0), (0, dy)]
    else:
        moves = [(0, dy), (dx, 0)]
    for mx, my in moves:
        if mx == 0 and my == 0:
            continue
        t = (sx + mx, sy + my)
        if t in ks or t in stars:
            continue
        if not (0 <= t[0] <= 7 and 0 <= t[1] <= 7):
            continue
        impulse(sim, mx, my)
        return True
    return False


def go_base(sim, stats):
    qx, qy = sim.var("_qx"), sim.var("_qy")
    if sim.arr("_gb", qy * 5 + qx) > 0:
        if dock_step(sim):
            if sim.var("_docked"):
                stats["dock"] = True
            return True
        return False
    best = nearest_quad(sim, "_gb")
    if best is None:
        return False
    stats["warp"] = True
    return warp_step(sim, best[1], best[2])


def set_shields(sim, level):
    sim.press("5")
    sim.type_text(str(level))
    sim.press("\n")
    sim.run(1.0)
    wait_ponte(sim)


# ---------- cenario 1: titulo
sim = Sim()
sim.run(2.0)
check("video %s (porta 0x80=0x%02X)" % (
      "RG6/HGR mono" if MONO else "CG6", 0x9E if MONO else 0x98),
      sim.video_mode == (0x9E if MONO else 0x98),
      hex(sim.video_mode or 0))
check("estado titulo", sim.var("_game_state") == 0)
check("reg7 configurado (IOA saida, IOB entrada)",
      (sim.ay_regs[7] & 0xC0) == 0x40, hex(sim.ay_regs[7]))
check("sem violacao de direcao do AY",
      sim.direction_violations == 0)
check("matriz completa varrida (8 linhas)",
      len(sim.latches_seen) == 8)
mem = sim.m.memory
check("modo de jogo: variaveis 0x0100 inicializadas",
      mem[0x104] == 0x01 and mem[0x106] == 0x00
      and mem[0x11B] == 0xFF and mem[0x120] == 0xC9
      and mem[0x125] == 0xFF and mem[0x130] == 0xC9)
cols = sim.colors()
if MONO:
    check("titulo mono com tinta branca", cols[1] > 500, str(cols))
else:
    check("titulo CG6 com as 4 cores",
          all(c > 20 for c in cols), str(cols))
save_images(sim, PPM.replace("screen", "title"), PREVIEW_TITLE)

# ---------- cenario 2: comeco, ajuda, varredura, escudos, impulso
sim.press("\n")
sim.run(1.4)
check("comecou: 3000 energia, 10 torpedos, 15 klingons",
      sim.var("_game_state") == 1 and sim.var("_energy") == 3000
      and sim.var("_torps") == 10
      and sim.var("_klingons_left") == 15,
      "en=%d torp=%d kling=%d" % (sim.var("_energy"),
                                  sim.var("_torps"),
                                  sim.var("_klingons_left")))
galaxy_k = sum(sim.arr("_gk", i) for i in range(25))
galaxy_b = sum(sim.arr("_gb", i) for i in range(25))
check("galaxia 5x5: 15 klingons e 2 bases",
      galaxy_k == 15 and galaxy_b == 2,
      "k=%d b=%d" % (galaxy_k, galaxy_b))
save_images(sim, PPM, PREVIEW)
sim.press("6")
sim.run(1.2)
check("comando 6: lista de comandos", sim.var("_game_state") == 4)
sim.press("\n")
sim.run(1.2)
check("voltou a ponte", sim.var("_game_state") == 1)
sim.press("2")
sim.run(1.2)
check("comando 2: varredura longo alcance",
      sim.var("_game_state") == 3)
sim.press("\n")
sim.run(1.2)
check("voltou da varredura", sim.var("_game_state") == 1)
# escudos: digita 9, apaga com DEL, digita 500
sim.press("5")
sim.press("9")
sim.press("\b")
sim.type_text("500")
sim.press("\n")
sim.run(1.0)
check("comando 5: escudos 500 (DEL corrigiu)",
      sim.var("_shields") == 500 and sim.var("_energy") == 2500,
      "esc=%d en=%d" % (sim.var("_shields"), sim.var("_energy")))
# warp cancelado com 0 nao move
qx0, qy0 = sim.var("_qx"), sim.var("_qy")
sim.press("1")
sim.press("0")
sim.run(1.0)
check("warp cancelado com 0",
      sim.var("_game_state") == 1 and sim.var("_qx") == qx0
      and sim.var("_qy") == qy0)
# impulso para uma casa livre
sx0, sy0 = sim.var("_sx"), sim.var("_sy")
ks, stars, base = objects(sim)
moved = False
for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
    t = (sx0 + dx, sy0 + dy)
    if (0 <= t[0] <= 7 and 0 <= t[1] <= 7 and t not in ks
            and t not in stars and t != base):
        impulse(sim, dx, dy)
        moved = (sim.var("_sx"), sim.var("_sy")) == t
        break
check("impulso A/W/D/X move no quadrante", moved,
      "setor %d,%d -> %d,%d" % (sx0, sy0, sim.var("_sx"),
                                sim.var("_sy")))

# ---------- cenario 3: capitao automatico ate a vitoria
stats = {"warp": False, "torp": False, "phaser": False,
         "dock": False}
align_tries = 0
last_quad = (sim.var("_qx"), sim.var("_qy"))
for step in range(400):
    if sim.var("_game_state") == 5:
        break
    wait_ponte(sim)
    if sim.var("_game_state") == 5:
        break
    quad = (sim.var("_qx"), sim.var("_qy"))
    if quad != last_quad:
        align_tries = 0
        last_quad = quad
    if sim.var("_docked") and sim.var("_shields") < 400:
        set_shields(sim, 800)
        continue
    kcount = sim.var("_kcount")
    energy = sim.var("_energy")
    if kcount > 0 and energy < 500 and not sim.var("_docked"):
        if go_base(sim, stats):
            continue
    if kcount > 0:
        course = torpedo_course(sim) if sim.var("_torps") > 0 \
            else None
        if course:
            sim.press("3")
            sim.press(course)
            sim.run(1.1)
            wait_ponte(sim)
            stats["torp"] = True
            continue
        # tenta alinhar o torpedo com impulso
        if sim.var("_torps") > 0 and align_tries < 6:
            ks, stars, base = objects(sim)
            sx, sy = sim.var("_sx"), sim.var("_sy")
            tx, ty = min(ks, key=lambda k: abs(k[0] - sx)
                         + abs(k[1] - sy))
            step_move = None
            if sy != ty:
                cand = (0, sign(ty - sy))
                t = (sx + cand[0], sy + cand[1])
                if t not in ks and t not in stars:
                    step_move = cand
            if step_move is None and sx != tx:
                cand = (sign(tx - sx), 0)
                t = (sx + cand[0], sy + cand[1])
                if t not in ks and t not in stars:
                    step_move = cand
            if step_move is not None:
                align_tries += 1
                impulse(sim, step_move[0], step_move[1])
                if sim.var("_docked"):
                    stats["dock"] = True
                continue
        amount = 600 if kcount > 1 else 500
        if energy > amount + 100:
            sim.press("4")
            sim.type_text(str(amount))
            sim.press("\n")
            sim.run(1.1)
            wait_ponte(sim)
            stats["phaser"] = True
            continue
        if go_base(sim, stats):
            continue
        # sem energia e sem base alcancavel: phaser com o resto
        sim.press("4")
        sim.type_text(str(max(1, energy - 60)))
        sim.press("\n")
        sim.run(1.1)
        wait_ponte(sim)
        stats["phaser"] = True
        continue
    # quadrante limpo
    if energy < 900 or sim.var("_torps") == 0:
        if go_base(sim, stats):
            continue
    best = nearest_quad(sim, "_gk")
    if best is None:
        break
    stats["warp"] = True
    warp_step(sim, best[1], best[2])
    if step % 20 == 0:
        print("   passo %d: klingons=%d energia=%d data=%d" % (
            step, sim.var("_klingons_left"), sim.var("_energy"),
            3200 + sim.var("_date_tenths") // 10))
check("VITORIA: 15 klingons destruidos antes de 3290",
      sim.var("_game_state") == 5 and sim.var("_end_kind") == 1
      and sim.var("_klingons_left") == 0
      and sim.var("_date_tenths") < 900,
      "estado=%d fim=%d kling=%d data=%d energia=%d" % (
          sim.var("_game_state"), sim.var("_end_kind"),
          sim.var("_klingons_left"),
          3200 + sim.var("_date_tenths") // 10,
          sim.var("_energy")))
check("usou warp, torpedo e phaser na campanha",
      stats["warp"] and stats["torp"] and stats["phaser"],
      str(stats))
check("atracou numa base para reabastecer", stats["dock"])
check("recorde de abates atualizado", sim.var("_hi_kills") == 15,
      str(sim.var("_hi_kills")))

# ---------- cenario 4: novo jogo e derrota gastando a energia
sim.run(2.0)
for _ in range(5):
    if sim.var("_game_state") == 0:
        break
    sim.press("\n")
    sim.run(1.0)
check("voltou ao titulo", sim.var("_game_state") == 0)
sim.press("\n")
sim.run(1.4)
check("novo jogo com 15 klingons",
      sim.var("_game_state") == 1
      and sim.var("_klingons_left") == 15)
for step in range(60):
    if sim.var("_game_state") == 5:
        break
    wait_ponte(sim)
    if sim.var("_game_state") == 5:
        break
    qx = sim.var("_qx")
    if qx <= 2:
        course, factor = "1", 4 - qx       # leste ate a borda
    else:
        course, factor = "5", qx           # oeste ate a borda
    sim.press("1")
    sim.press(course)
    sim.press(str(factor))
    sim.run(1.1)
check("DERROTA: energia esgotada em warp",
      sim.var("_game_state") == 5 and sim.var("_end_kind") == 2,
      "estado=%d fim=%d energia=%d data=%d" % (
          sim.var("_game_state"), sim.var("_end_kind"),
          sim.var("_energy"),
          3200 + sim.var("_date_tenths") // 10))

print("SMOKE TEST %s: %d/%d verificacoes" % (
    "RG6 mono" if MONO else "CG6", sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
