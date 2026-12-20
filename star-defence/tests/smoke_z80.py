#!/usr/bin/env python3
"""Smoke test do STAR DEFENCE num emulador Z80.

Troca declarada da sequencia 48: Congo Bongo nao
tem edicao ZX81 confirmada; entra Star Defence
(JRS Software, 1983, ZX81 16K). Mesmo harness das
sequencias anteriores: binario em 0x0100, entrada
0x0200 (gaming/TLOAD), AY e porta $80 simulados,
IRQ 368 Hz, matriz digitada de verdade, mesmo
roteiro nas tres versoes (CG6, RG6, SG6 pelo
datasheet; EMU1000 nao renderiza SG6). Roteiro:
titulo, A gira a habilidade 1-2-3-1, ajuda,
inicio pelo teclado (3 vidas, escudo 20, 3 bombas
smart), mover O/P/I/A, piloto mirando nos
alienigenas e atirando laser ate matar 3, segurar
o fogo para a bomba inteligente, piloto ate
fechar 20 e abrir a onda 2, em maquina fresca
piloto suicida sem atirar ate o fim de jogo,
volta ao titulo e joystick em maquina fresca
(Q = baixo do joystick 1; fogo = laser)."""
import re
import sys
import z80

BIN = sys.argv[1] if len(sys.argv) > 1 else "star-defence"
MONO = "mono" in BIN
SG6 = "sg6" in BIN
PPM = sys.argv[2] if len(sys.argv) > 2 else (
    "/tmp/star-defence-sg6-screen.ppm" if SG6 else
    "/tmp/star-defence-mono-screen.ppm" if MONO else
    "/tmp/star-defence-screen.ppm")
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
             "_round_no", "_games", "_player_x",
             "_player_y", "_lives", "_deaths",
             "_kills", "_kills_wave", "_kills_total",
             "_shield", "_shield_hits",
             "_smart_bombs", "_smart_used",
             "_shots", "_hits", "_bombs_dropped",
             "_bombs_on_planet", "_skill_mode",
             "_end_reason", "_rounds_done",
             "_enemy_count", "_enemy_x", "_enemy_y",
             "_enemy_alive",
             "_freeze_timer", "_freeze_kind",
             "_frame_no", "_control_joystick_mode",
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


def player(sim):
    return (sim.var("_player_x"), sim.var("_player_y"))


def wait_until(sim, cond, timeout=10.0):
    t = 0.0
    while t < timeout:
        if cond():
            return True
        sim.run(0.1)
        t += 0.1
    return cond()


def var_at(sim, name, idx):
    addr = symbols[name] + 2 * idx
    value = sim.m.memory[addr] | (sim.m.memory[addr + 1] << 8)
    return value - 0x10000 if value & 0x8000 else value


def set_key(sim, ch, on):
    line, mask = KEY_POS[ch]
    if on:
        sim.pressed[line] |= mask
    else:
        sim.pressed[line] &= ~mask


def tap_until(sim, ch, cond, timeout=3.0):
    set_key(sim, ch, True)
    t = 0.0
    while t < timeout and not cond():
        sim.run(0.05)
        t += 0.05
    set_key(sim, ch, False)
    sim.run(0.2)
    return cond()


def aliens(sim):
    out = []
    for i in range(6):
        if var_at(sim, "_enemy_alive", i):
            out.append((var_at(sim, "_enemy_x", i),
                        var_at(sim, "_enemy_y", i)))
    return out


def aim_step(sim, fire_key, suicide=False):
    """Um passo do piloto: alinha a nave com o
    alienigena alvo (com antecedencia pelo voo
    rasante), desvia de quem chega perto e atira
    (so observa variaveis e aperta teclas)."""
    als = aliens(sim)
    px, py = player(sim)
    if not als:
        sim.run(0.15)
        return
    if suicide:
        tx, ty = min(als)
        goal_y = ty
    else:
        far = [a for a in als if a[0] > 46]
        tx, ty = min(far) if far else min(als)
        # antecedencia: o alvo sobe/desce no rasante
        prev = getattr(aim_step, "prev", {})
        vy = ty - prev.get(tx, ty)
        aim_step.prev = {tx: ty}
        lead = vy * 6
        if lead > 8:
            lead = 8
        if lead < -8:
            lead = -8
        goal_y = ty + lead
        near = [a for a in als if a[0] < 38]
        if near:
            nx, ny = min(near)
            goal_y = ny - 26 if ny > 84 else ny + 26
    up = "I"
    down = "Q" if fire_key == "9" else "A"
    if py > goal_y + 2:
        set_key(sim, up, True)
        sim.run(0.08)
        set_key(sim, up, False)
    elif py < goal_y - 2:
        set_key(sim, down, True)
        sim.run(0.08)
        set_key(sim, down, False)
    else:
        sim.run(0.03)
    if not suicide and tx > px + 14:
        set_key(sim, fire_key, True)
        sim.run(0.1)
        set_key(sim, fire_key, False)
        sim.run(0.12)
    else:
        sim.run(0.1)


def pilot_until(sim, cond, steps=3000, fire_key="M",
                suicide=False):
    for _ in range(steps):
        if cond():
            return True
        if sim.var("_game_state") != 2:
            return cond()
        if sim.var("_freeze_timer") > 0:
            sim.run(0.3)
            continue
        aim_step(sim, fire_key, suicide)
    return cond()


check("BSS abaixo de $4000",
      symbols["__BSS_END_head"] < 0x4000,
      hex(symbols["__BSS_END_head"]))
sim = Sim()
sim.run(3.0)
check("porta de video", sim.video_mode == EXPECT_PORT,
      hex(sim.video_mode or 0))
check("titulo",
      sim.var("_game_state") == 0
      and sim.var("_skill_mode") == 1
      and sum(1 for c in sim.colors() if c > 50) >= 2,
      str(sim.colors()))
save_images(sim, PPM, PREVIEW_TITLE)
sim.press("A", 0.7); sim.run(0.5)
check("A muda a habilidade 1-2",
      sim.var("_skill_mode") == 2
      and sim.var("_game_state") == 0,
      "hab=%d" % sim.var("_skill_mode"))
sim.press("A", 0.7); sim.run(0.5)
sim.press("A", 0.7); sim.run(0.5)
check("A gira a habilidade de volta a 1",
      sim.var("_skill_mode") == 1,
      "hab=%d" % sim.var("_skill_mode"))
sim.press("H", 0.9); sim.run(1.2)
check("ajuda abre", sim.var("_game_state") == 1)
sim.press("M", 0.7); sim.run(0.8)
check("ajuda volta ao titulo",
      sim.var("_game_state") == 0)
sim.press("M", 0.7); sim.run(0.5)
check("inicio teclado: 3 vidas, escudo 20, "
      "3 bombas smart, onda 1",
      sim.var("_game_state") == 2
      and sim.var("_lives") == 3
      and sim.var("_round_no") == 1
      and sim.var("_shield") == 20
      and sim.var("_smart_bombs") == 3
      and sim.var("_kills_wave") == 0
      and player(sim) == (12, 84)
      and sim.var("_control_joystick_mode") == 0,
      "vidas=%d escudo=%d smart=%d jogador=%s"
      % (sim.var("_lives"), sim.var("_shield"),
         sim.var("_smart_bombs"), player(sim)))
wait_until(sim, lambda: sim.var("_freeze_timer") <= 35,
           10.0)
wait_until(sim, lambda: len(aliens(sim)) >= 2, 10.0)
sim.run(3.0)
save_images(sim, PPM, PREVIEW)
wait_until(sim, lambda: sim.var("_freeze_timer") == 0,
           6.0)
check("tela de jogo com cores e alienigena",
      sum(1 for c in sim.colors() if c > 50) >= 2
      and len(aliens(sim)) >= 1,
      "%s alien=%s" % (sim.colors(), aliens(sim)))
als0 = aliens(sim)
ok = wait_until(sim, lambda: aliens(sim) != als0, 10.0)
check("alienigenas voam em rasante", ok,
      "%s -> %s" % (als0, aliens(sim)))
tap_until(sim, "P", lambda: player(sim)[0] > 12)
check("P avanca a nave", player(sim)[0] > 12,
      "jogador=%s" % (player(sim),))
tap_until(sim, "O", lambda: player(sim)[0] <= 12)
check("O recua a nave", player(sim)[0] <= 12,
      "jogador=%s" % (player(sim),))
tap_until(sim, "I", lambda: player(sim)[1] < 84)
check("I sobe a nave", player(sim)[1] < 84,
      "jogador=%s" % (player(sim),))
tap_until(sim, "A", lambda: player(sim)[1] >= 84)
check("A desce a nave", player(sim)[1] >= 84,
      "jogador=%s" % (player(sim),))
ok = pilot_until(sim, lambda: sim.var("_kills") >= 3,
                 steps=1200)
check("piloto atira laser e mata 3 alienigenas",
      ok and sim.var("_score") >= 30
      and sim.var("_shots") >= 3,
      "mortos=%d pts=%d tiros=%d bombas=%d escudo=%d"
      % (sim.var("_kills"), sim.var("_score"),
         sim.var("_shots"), sim.var("_bombs_dropped"),
         sim.var("_shield")))
# segurar o fogo: bomba inteligente limpa a tela
wait_until(sim, lambda: len(aliens(sim)) >= 3, 15.0)
kills_before = sim.var("_kills")
for _ in range(4):
    if sim.var("_smart_used") >= 1:
        break
    if sim.var("_freeze_timer") > 0:
        wait_until(sim,
                   lambda: sim.var("_freeze_timer") == 0,
                   8.0)
    wait_until(sim, lambda: len(aliens(sim)) >= 3, 15.0)
    set_key(sim, "M", True)
    sim.run(2.5)
    set_key(sim, "M", False)
    sim.run(0.4)
wait_until(sim, lambda: sim.var("_kills") > kills_before,
           8.0)
check("segurar o fogo: bomba inteligente",
      sim.var("_smart_used") >= 1
      and sim.var("_smart_bombs") == 2
      and sim.var("_kills") > kills_before,
      "smart=%d/%d mortos %d->%d"
      % (sim.var("_smart_used"),
         sim.var("_smart_bombs"), kills_before,
         sim.var("_kills")))
ok = pilot_until(
    sim, lambda: sim.var("_round_no") == 2, steps=4000)
check("piloto fecha 20 e abre a onda 2",
      ok and sim.var("_rounds_done") == 1
      and sim.var("_kills_total") >= 20,
      "onda=%d mortos=%d pts=%d escudo=%d vidas=%d "
      "bombas_planeta=%d"
      % (sim.var("_round_no"), sim.var("_kills_total"),
         sim.var("_score"), sim.var("_shield"),
         sim.var("_lives"),
         sim.var("_bombs_on_planet")))
wait_until(sim, lambda: sim.var("_freeze_timer") == 0,
           8.0)
check("onda 2: contagem zerada, escudo reparado",
      sim.var("_round_no") == 2
      and sim.var("_kills_wave") < 20
      and sim.var("_shield") > 0
      and player(sim)[0] == 12,
      "onda=%d mortos_onda=%d escudo=%d smart=%d"
      % (sim.var("_round_no"), sim.var("_kills_wave"),
         sim.var("_shield"), sim.var("_smart_bombs")))
check("sobreviveu ao roteiro",
      sim.var("_lives") >= 1
      and sim.var("_game_state") == 2,
      "vidas=%d pts=%d"
      % (sim.var("_lives"), sim.var("_score")))

hard = Sim()
hard.run(3.0)
hard.press("M", 0.7); hard.run(0.5)
check("maquina fresca comeca com 3 vidas",
      hard.var("_game_state") == 2
      and hard.var("_lives") == 3
      and hard.var("_shield") == 20)
ok = pilot_until(
    hard, lambda: hard.var("_game_state") == 5,
    steps=6000, suicide=True)
check("sem atirar, a defesa cai: fim de jogo",
      ok and (hard.var("_lives") <= 0
              or hard.var("_shield") <= 0)
      and hard.var("_deaths") >= 1,
      "estado=%d vidas=%d mortes=%d escudo=%d "
      "motivo=%d bombas_planeta=%d"
      % (hard.var("_game_state"), hard.var("_lives"),
         hard.var("_deaths"), hard.var("_shield"),
         hard.var("_end_reason"),
         hard.var("_bombs_on_planet")))
hard.run(2.0)
hard.press("M", 0.9); hard.run(0.8)
check("fim de jogo volta ao titulo",
      hard.var("_game_state") == 0)

joy = Sim()
joy.run(3.0)
joy.press("9", 0.7)
joy.run(0.5)
check("inicio pelo fogo do joystick",
      joy.var("_game_state") == 2
      and joy.var("_control_joystick_mode") == 1
      and joy.var("_lives") == 3
      and joy.var("_shield") == 20
      and player(joy) == (12, 84))
wait_until(joy, lambda: joy.var("_freeze_timer") == 0,
           6.0)
tap_until(joy, "1", lambda: player(joy)[0] > 12)
check("joystick 1 avanca a nave",
      player(joy)[0] > 12,
      "jogador=%s" % (player(joy),))
tap_until(joy, "Y", lambda: player(joy)[0] <= 12)
check("joystick Y recua a nave",
      player(joy)[0] <= 12,
      "jogador=%s" % (player(joy),))
tap_until(joy, "I", lambda: player(joy)[1] < 84)
check("joystick I sobe a nave",
      player(joy)[1] < 84,
      "jogador=%s" % (player(joy),))
tap_until(joy, "Q", lambda: player(joy)[1] >= 84)
check("Q e o baixo do joystick 1 (desce)",
      player(joy)[1] >= 84,
      "jogador=%s" % (player(joy),))
ok = pilot_until(joy, lambda: joy.var("_kills") >= 1,
                 steps=1200, fire_key="9")
check("fogo do joystick atira e mata",
      ok and joy.var("_shots") >= 1,
      "mortos=%d tiros=%d pts=%d"
      % (joy.var("_kills"), joy.var("_shots"),
         joy.var("_score")))
check("AY reg7 sem violacoes de direcao",
      sim.direction_violations == 0
      and hard.direction_violations == 0
      and joy.direction_violations == 0,
      "%d/%d" % (sim.direction_violations,
                 joy.direction_violations))

print("SMOKE TEST %s: %d/%d verificacoes"
      % (BIN, sum(checks), len(checks)))
sys.exit(0 if all(checks) else 1)
