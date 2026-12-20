#!/usr/bin/env python3
"""Smoke CROZXY ROAD (substituto de Kerbal Space Program, sem edicao ZX81). Matriz simulada, mesmo roteiro nas 3 versoes, sem pokes: o piloto observa faixas/veiculos e so pula em janela segura, teclado e joystick."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "crozxy-road"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/crozxy-road-sg6-screen.ppm" if SG6 else
    "/tmp/crozxy-road-mono-screen.ppm" if MONO else
    "/tmp/crozxy-road-screen.ppm")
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
             "_max_dist", "_hops_no", "_base_d",
             "_chicken_px", "_vis_type", "_vis_dir",
             "_vis_spd", "_vis_len", "_vis_cycle",
             "_vis_veh", "_vis_trees",
             "_control_joystick_mode",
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



DIRS_KB = {(1,0):"L",(-1,0):"A",(0,1):"S",(0,-1):"K"}
DIRS_JOY = {(1,0):"1",(-1,0):"Y",(0,1):"Q",(0,-1):"I"}
# dy aqui e na tela: -1 = frente (distancia+1), +1 = tras

def var_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value

def uvar_at(sim, name, idx):
    addr = symbols[name] + idx * 2
    return sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)

def read_rows(sim):
    rows = []
    for idx in range(11):
        rows.append({
            "type": var_at(sim, "_vis_type", idx),
            "dir": var_at(sim, "_vis_dir", idx),
            "len": var_at(sim, "_vis_len", idx),
            "cycle": var_at(sim, "_vis_cycle", idx),
            "veh": var_at(sim, "_vis_veh", idx),
            "trees": uvar_at(sim, "_vis_trees", idx),
        })
    return rows

def chicken_idx(sim):
    return 10 - (sim.var("_player_y") - sim.var("_base_d"))

def safe_cell(sim, idx, px, margin=None):
    """px = x da galinha (unidades de casa/8). So observa."""
    if idx < 0 or idx > 10 or px < 0 or px > 120:
        return False
    row = read_rows(sim)[idx]
    center = px + 4
    if row["type"] == 0:            # grama
        return not (row["trees"] >> (px // 8)) & 1
    if row["type"] == 2:            # rio: centro no tronco
        for k in (-1, 0, 1, 2):
            sx = row["veh"] + k * (row["cycle"] // 2)
            if sx + 9 <= center < sx + row["len"] - 9:
                if row["dir"] > 0 and center > 108:
                    return False
                if row["dir"] < 0 and center < 20:
                    return False
                return True
        return False
    # estrada / trilho
    if margin is None:
        margin = 34 if row["type"] == 3 else 13
    ks = (0,) if row["type"] == 3 else (-1, 0, 1, 2)
    for k in ks:
        sx = row["veh"] + k * (row["cycle"] // 2)
        if sx - margin <= center < sx + row["len"] + margin:
            return False
    return True

def current_danger(sim):
    idx = chicken_idx(sim)
    px = sim.var("_chicken_px")
    row = read_rows(sim)[idx]
    if row["type"] in (1, 3):
        return not safe_cell(sim, idx, px, margin=18)
    if row["type"] == 2:
        center = px + 4
        if row["dir"] > 0 and center > 108:
            return True
        if row["dir"] < 0 and center < 20:
            return True
    return False

def hop(sim, key):
    # segura ate o pulo registrar (adaptativo por versao),
    # solta e espera so o cooldown
    line, mask = KEY_POS[key]
    before = sim.var("_hops_no")
    sim.pressed[line] |= mask
    for _ in range(60):
        sim.run(0.02)
        if sim.var("_hops_no") != before:
            break
        if sim.var("_game_state") != 2:
            break
    sim.pressed[line] &= ~mask
    sim.run(0.10)

def clearance(sim, idx, px):
    row = read_rows(sim)[idx]
    center = px + 4
    if row["type"] == 0:
        return 100
    if row["type"] == 2:
        return 50
    best = 999
    ks = (0,) if row["type"] == 3 else (-1, 0, 1, 2)
    for k in ks:
        sx = row["veh"] + k * (row["cycle"] // 2)
        if center < sx:
            d = sx - center
        elif center >= sx + row["len"]:
            d = center - (sx + row["len"])
        else:
            d = 0
        if d < best:
            best = d
    return best

def flee(sim, dirs):
    idx = chicken_idx(sim)
    px = sim.var("_chicken_px")
    cands = []
    for dx, dy in ((0, 1), (-1, 0), (1, 0), (0, -1)):
        nx = px + dx * 8
        if 0 <= nx <= 120 and safe_cell(sim, idx + dy, nx, margin=0):
            cands.append((clearance(sim, idx + dy, nx), dx, dy))
    if not cands:
        sim.run(0.10)
        return
    cands.sort(reverse=True)
    _, dx, dy = cands[0]
    hop(sim, dirs[(dx, dy)])

def forward_ok(sim, idx, px):
    if not safe_cell(sim, idx - 1, px):
        return False
    row = read_rows(sim)[idx - 1]
    if row["type"] in (0, 2):
        return True
    # estrada/trilho: margem grande ou saida na faixa seguinte
    if safe_cell(sim, idx - 1, px, margin=18):
        return True
    if idx - 2 >= 0 and safe_cell(sim, idx - 2, px):
        return True
    return False

def advance(sim, target, dirs, max_iter=2500):
    wait_count = 0
    last_hops = sim.var("_hops_no")
    for _ in range(max_iter):
        if sim.var("_game_state") != 2:
            return False
        if sim.var("_max_dist") >= target:
            return True
        idx = chicken_idx(sim)
        px = sim.var("_chicken_px")
        if sim.var("_hops_no") != last_hops:
            last_hops = sim.var("_hops_no")
            wait_count = 0
        # esperando janela na grama: pula de lado p/ a
        # aguia nao pegar quem fica parado
        if wait_count > 60 and read_rows(sim)[idx]["type"] == 0:
            for dx, dy in ((-1, 0), (1, 0), (0, 1)):
                nx = px + dx * 8
                if 0 <= nx <= 120 and safe_cell(sim, idx + dy, nx, margin=0):
                    hop(sim, dirs[(dx, dy)])
                    wait_count = 0
                    break
            else:
                wait_count = 0
            continue
        if forward_ok(sim, idx, px):
            hop(sim, dirs[(0, -1)])
            continue
        # em estrada/trilho, sai p/ a frente assim que der
        if read_rows(sim)[idx]["type"] in (1, 3) \
                and safe_cell(sim, idx - 1, px, margin=4):
            hop(sim, dirs[(0, -1)])
            continue
        # na grama, desvia de lado p/ alinhar com a janela
        # da frente (arvore, tronco ou brecha entre carros)
        if read_rows(sim)[idx]["type"] == 0:
            order = (-1, 1) if px > 64 else (1, -1)
            moved = False
            for dx in order:
                nx = px + dx * 8
                if (0 <= nx <= 120
                        and safe_cell(sim, idx, nx, margin=0)
                        and forward_ok(sim, idx, nx)):
                    hop(sim, dirs[(dx, 0)])
                    moved = True
                    break
            if moved:
                continue
        # em estrada/trilho perto da borda, volta p/ o centro
        # p/ alinhar com o tronco da frente
        if read_rows(sim)[idx]["type"] in (1, 3) and (px > 88 or px < 32):
            dx = -1 if px > 88 else 1
            nx = px + dx * 8
            if safe_cell(sim, idx, nx, margin=4):
                hop(sim, dirs[(dx, 0)])
                continue
        # no rio perto da borda, sai p/ a frente se der
        if read_rows(sim)[idx]["type"] == 2:
            rdir = read_rows(sim)[idx]["dir"]
            if ((rdir > 0 and px > 84) or (rdir < 0 and px < 36)) \
                    and safe_cell(sim, idx - 1, px, margin=4):
                hop(sim, dirs[(0, -1)])
                continue
        # no rio, pula contra a corrente p/ ganhar tempo
        if read_rows(sim)[idx]["type"] == 2:
            rdir = read_rows(sim)[idx]["dir"]
            if (rdir > 0 and px > 84) or (rdir < 0 and px < 36):
                nx = px - rdir * 8
                if 0 <= nx <= 120 and safe_cell(sim, idx, nx, margin=0):
                    hop(sim, dirs[(-rdir, 0)])
                    continue
        if read_rows(sim)[idx - 1]["type"] != 0:
            if current_danger(sim):
                flee(sim, dirs)
            else:
                wait_count += 1
                sim.run(0.10)
            continue
        moved = False
        order = (-1, 1) if px > 64 else (1, -1)
        for dx in order:
            nx = px + dx * 8
            if (0 <= nx <= 120
                    and safe_cell(sim, idx, nx, margin=4)
                    and safe_cell(sim, idx - 1, nx)):
                hop(sim, dirs[(dx, 0)])
                moved = True
                break
        if moved:
            continue
        if current_danger(sim):
            flee(sim, dirs)
            continue
        wait_count += 1
        sim.run(0.12)
    return sim.var("_max_dist") >= target

def wait_hop(sim, dx, dy, key, max_iter=250):
    for _ in range(max_iter):
        if sim.var("_game_state") != 2:
            return False
        idx = chicken_idx(sim)
        px = sim.var("_chicken_px")
        if safe_cell(sim, idx + dy, px + dx * 8):
            hop(sim, key)
            return True
        if current_danger(sim):
            return False
        sim.run(0.12)
    return False

def goto_title(sim):
    for _ in range(6):
        if sim.var("_game_state") == 0:
            return True
        hold(sim, "T" if sim.var("_game_state") == 2 else "M", 0.9)
        sim.run(0.6)
    return sim.var("_game_state") == 0

def main():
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
    tap(sim, "A"); sim.run(1.0); s2 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(1.0); s3 = sim.var("_skill_mode")
    tap(sim, "A"); sim.run(1.0)
    check("A gira nivel 1-2-3-1",
          (s2, s3, sim.var("_skill_mode")) == (2, 3, 1),
          "%d %d %d" % (s2, s3, sim.var("_skill_mode")))
    tap(sim, "H"); sim.run(2.0)
    check("ajuda", sim.var("_game_state") == 1)
    tap(sim, "M"); sim.run(1.5)
    check("volta ao titulo", sim.var("_game_state") == 0)
    tap(sim, "M"); sim.run(1.5)
    check("inicio pelo teclado",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 0
          and sim.var("_lives") == 1
          and sim.var("_player_y") == 0
          and sim.var("_score") == 0,
          "dist=%d" % sim.var("_max_dist"))
    hop(sim, "S")
    y_back = sim.var("_player_y")
    hop(sim, "K")
    check("teclado S tras e K frente",
          y_back == -1 and sim.var("_player_y") == 0,
          "%d->%d" % (y_back, sim.var("_player_y")))
    ok4 = advance(sim, 4, DIRS_KB)
    # espera a fronteira do quadro p/ a foto nao sair
    # no meio do desenho do cabecalho
    fw = symbols.get("_frame_wait", 0)
    for _ in range(200):
        if fw <= sim.m.pc < fw + 0x60:
            break
        sim.run(0.01)
    save_images(sim, PPM, PREVIEW)
    ok8 = advance(sim, 6, DIRS_KB) if ok4 else False
    check("teclado atravessou faixas (dist>=6)",
          ok8 and sim.var("_game_state") == 2
          and sim.var("_score") >= 6
          and sim.var("_hops_no") >= 6,
          "dist=%d pulos=%d pts=%d estado=%d motivo=%d py=%d px=%d"
          % (sim.var("_max_dist"), sim.var("_hops_no"),
             sim.var("_score"), sim.var("_game_state"),
             sim.var("_end_reason"), sim.var("_player_y"),
             sim.var("_chicken_px")))
    check("sem violacao de direcao AY",
          sim.direction_violations == 0,
          str(sim.direction_violations))
    goto_title(sim)
    check("volta ao titulo", sim.var("_game_state") == 0,
          "estado=%d motivo=%d" % (sim.var("_game_state"),
                                   sim.var("_end_reason")))
    # joystick: fogo comeca, I frente, Q tras, Y/1 lados
    sim = Sim(); sim.run(3.0); tap(sim, "9"); sim.run(1.5)
    check("inicio pelo fogo do joystick",
          sim.var("_game_state") == 2
          and sim.var("_control_joystick_mode") == 1
          and sim.var("_lives") == 1)
    hop(sim, "Q")
    y_back = sim.var("_player_y")
    hop(sim, "I")
    check("joystick Q tras e I frente",
          y_back == -1 and sim.var("_player_y") == 0,
          "%d->%d" % (y_back, sim.var("_player_y")))
    okj = advance(sim, 4, DIRS_JOY)
    check("joystick atravessou faixas (dist>=4)",
          okj and sim.var("_game_state") == 2
          and sim.var("_score") >= 4,
          "dist=%d pulos=%d estado=%d motivo=%d py=%d px=%d"
          % (sim.var("_max_dist"), sim.var("_hops_no"),
             sim.var("_game_state"), sim.var("_end_reason"),
             sim.var("_player_y"), sim.var("_chicken_px")))
    check("joystick sem violacao AY",
          sim.direction_violations == 0)
    goto_title(sim)
    check("volta ao titulo (joystick)",
          sim.var("_game_state") == 0)
    # aguia: nivel 3, parado na grama inicial
    sim = Sim(); sim.run(3.0)
    tap(sim, "A"); tap(sim, "A"); sim.run(0.5)
    tap(sim, "M"); sim.run(1.0)
    for _ in range(80):
        if sim.var("_game_state") != 2:
            break
        sim.run(2.0)
    check("aguia pega quem fica parado",
          sim.var("_game_state") == 5
          and sim.var("_end_reason") == 4
          and sim.var("_deaths") == 1,
          "estado=%d motivo=%d"
          % (sim.var("_game_state"), sim.var("_end_reason")))
    print("SMOKE TEST: %d/%d verificacoes"
          % (sum(checks), len(checks)))
    return 0 if all(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
