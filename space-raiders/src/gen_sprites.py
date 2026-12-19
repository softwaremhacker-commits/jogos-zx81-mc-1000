#!/usr/bin/env python3
"""Gera src/sprites.h: desenhos ORIGINAIS do Space Raiders MC-1000.

Bitmaps desenhados do zero para esta conversao (nenhum grafico
original copiado). Saidas:
 - CG6: variantes pre-compostas com o fundo azul (cor 2), x par
   (v0 = x multiplo de 4, v2 = deslocado de 2 px), por combinacao
   tipo+cor das fileiras, 2 quadros de animacao.
 - RG6: idem, branco (3) sobre preto (0).
 - SG6: padroes de blocos derivados por OR de pares de pixels
   (alienigena 4x3 blocos, nave 6x2, nave-mae 8x2).
"""
# cores CG6: 0 verde 1 amarelo 2 azul(fundo) 3 vermelho
ALIEN = [
    [  # tipo 0 (fileira de cima)
        ["..X..X..", "...XX...", ".XXXXXX.", "XX.XX.XX",
         "XXXXXXXX", "..X..X..", ".X....X."],
        ["..X..X..", "...XX...", ".XXXXXX.", "XX.XX.XX",
         "XXXXXXXX", ".X.XX.X.", "X......X"],
    ],
    [  # tipo 1 (fileiras do meio)
        ["X......X", ".X....X.", ".XXXXXX.", "XX.XX.XX",
         "XXXXXXXX", ".X.XX.X.", "X.X..X.X"],
        ["X......X", ".X....X.", ".XXXXXX.", "XX.XX.XX",
         "XXXXXXXX", "X..XX..X", ".X....X."],
    ],
    [  # tipo 2 (fileiras de baixo)
        ["...XX...", "..XXXX..", ".XXXXXX.", "XX.XX.XX",
         "XXXXXXXX", "X..XX..X", ".X....X."],
        ["...XX...", "..XXXX..", ".XXXXXX.", "XX.XX.XX",
         "XXXXXXXX", ".X.XX.X.", "X......X"],
    ],
]
PLAYER = [".....XX.....", ".....XX.....", "....XXXX....",
          "....XXXX....", ".XXXXXXXXXX.", "XXXXXXXXXXXX",
          "XXXXXXXXXXXX", "XXXXXXXXXXXX"]
MOTHER = [".....XXXXXX.....", "...XXXXXXXXXX...",
          "..XXXXXXXXXXXX..", ".XX.XX.XX.XX.XX.",
          "XXXXXXXXXXXXXXXX", "..XX..XX..XX..XX",
          "...X..X..X..X..."]
# combinacoes tipo+cor usadas: fileiras vermelho/amarelo/verde/
# amarelo/verde sobre fundo azul
COMBOS = [(0, 3), (1, 1), (1, 0), (2, 1), (2, 0)]


def check(bmp, w):
    for row in bmp:
        assert len(row) == w, (row, w)


def compose(bmp, fg, bg, shift):
    """Bytes 2bpp pre-compostos; shift 0 ou 2 px a direita."""
    w = len(bmp[0])
    nbytes = (w + shift + 3) // 4
    out = []
    for row in bmp:
        px = [bg] * shift + [fg if c == 'X' else bg for c in row]
        px += [bg] * (nbytes * 4 - len(px))
        for b in range(nbytes):
            v = 0
            for k in range(4):
                v |= px[b * 4 + k] << (6 - 2 * k)
            out.append(v)
    return out


def blocks(bmp, row_groups):
    """OR de pares horizontais; row_groups = lista de faixas."""
    w = len(bmp[0]) // 2
    out = []
    for rows in row_groups:
        v = 0
        for bx in range(w):
            if any(bmp[r][bx * 2 + d] == 'X'
                   for r in rows for d in (0, 1)):
                v |= 1 << (7 - bx)
        out.append(v)
    return out


def arr(name, data):
    return ("static const unsigned char %s[] = {%s};\n"
            % (name, ",".join("0x%02X" % b for b in data)))


def main():
    for t in ALIEN:
        for f in t:
            check(f, 8)
    check(PLAYER, 12)
    check(MOTHER, 16)
    s = []
    s.append("/* Gerado por gen_sprites.py - desenhos originais. */\n")
    # CG6 e RG6: alienigenas
    for mode, bg in (("cg6", 2), ("rg6", 0)):
        for ci, (tp, col) in enumerate(COMBOS):
            fg = col if mode == "cg6" else 3
            for fr in range(2):
                for var, shift in enumerate((0, 2)):
                    s.append(arr("spr_%s_a%d_f%d_v%d"
                                 % (mode, ci, fr, var),
                                 compose(ALIEN[tp][fr], fg, bg, shift)))
        for name, bmp, col in (("player", PLAYER, 1),
                               ("mother", MOTHER, 3)):
            fg = col if mode == "cg6" else 3
            for var, shift in enumerate((0, 2)):
                s.append(arr("spr_%s_%s_v%d" % (mode, name, var),
                             compose(bmp, fg, bg, shift)))
    # tabelas de ponteiros [combo][quadro][variante]
    for mode in ("cg6", "rg6"):
        rows = []
        for ci in range(len(COMBOS)):
            rows.append("    {%s}" % ",".join(
                "{spr_%s_a%d_f%d_v0,spr_%s_a%d_f%d_v1}"
                % (mode, ci, fr, mode, ci, fr) for fr in range(2)))
        s.append("static const unsigned char *spr_%s_alien[5][2][2] = {\n%s\n};\n"
                 % (mode, ",\n".join(rows)))
        s.append("static const unsigned char *spr_%s_player[2] = "
                 "{spr_%s_player_v0,spr_%s_player_v1};\n" % (mode, mode, mode))
        s.append("static const unsigned char *spr_%s_mother[2] = "
                 "{spr_%s_mother_v0,spr_%s_mother_v1};\n" % (mode, mode, mode))
    # SG6 blocos: padroes 4x3 desenhados a mao (o OR de pares
    # virava bloco solido e os quadros ficavam iguais)
    sg6_alien = [
        [["X..X", "XXXX", ".XX."], ["X..X", "XXXX", "X..X"]],
        [[".XX.", "XXXX", "X..X"], [".XX.", "XXXX", ".XX."]],
        [["XXXX", "X..X", ".XX."], ["XXXX", "X..X", "X..X"]],
    ]
    for tp in range(3):
        for fr in range(2):
            data = []
            for row in sg6_alien[tp][fr]:
                v = 0
                for bx, ch in enumerate(row):
                    if ch == 'X':
                        v |= 1 << (7 - bx)
                data.append(v)
            s.append(arr("spr_sg6_a%d_f%d" % (tp, fr), data))
    s.append(arr("spr_sg6_player",
                 blocks(PLAYER, [(0, 1, 2, 3), (4, 5, 6, 7)])))
    s.append(arr("spr_sg6_mother",
                 blocks(MOTHER, [(0, 1, 2), (3, 4, 5, 6)])))
    rows = ["    {spr_sg6_a%d_f0,spr_sg6_a%d_f1}" % (tp, tp)
            for tp in range(3)]
    s.append("static const unsigned char *spr_sg6_alien[3][2] = {\n%s\n};\n"
             % ",\n".join(rows))
    open("sprites.h", "w").write("".join(s))
    print("sprites.h gerado:", len("".join(s)), "bytes de fonte")


if __name__ == "__main__":
    main()
