# Ecological Modelling — ZX 81 → MC-1000 (sequência 605)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado reservado da sequência 605, **"Castlerockmen Apprentice
Rat"**, não tem edição ZX81/TS1000 confirmada nas buscas: é nome
gerado, sem jogo ZX81 localizado. Foi substituído, com a troca
declarada aqui e no cabeçalho do fonte, por **Ecological Modelling**,
de **William Masefield**, type-in ZX81 publicado na revista
***Your Computer***, **agosto de 1982** (Vol. 2, nº 8), **pp. 46–48**.
Um índice de terceiros grafa "Ecological Monitoring", mas o corpo da
edição confere o título **Ecological Modelling** e o programa para o
ZX-81 que simula a doença em plantação e a relação predador-presa
(aranhas e moscas), em matriz 10×10, com vizinhos norte/sul/leste/
oeste, árvore doente morrendo após 4 ciclos, superlotação,
reprodução e histogramas/tabelas ao fim.

Candidatos descartados pelo corpo da edição: Pipeline (Sinclair
Programs, maio/1983) é Spectrum 48K; Stopwatch é ZX80; Space Runner
(Your Computer, jan/1983) é VIC-20.

Anti-duplicado conferido (título, slug e variantes com/sem hífen,
modeling/modelling/monitoring, fonte+edição+página) no catálogo
principal, nos catálogos das faixas B e C, no `repo/` e em todas as
pastas `sequencia-*/`: slug `ecological-modelling` livre. O vizinho
Ecological Chain (sequência 307) é outro título, outra fonte e outra
mecânica. A pasta reservada `cogitado-castlerockmen-apprentice-rat/`
foi renomeada para `ecological-modelling/` ao decidir o substituto.

Sem ROM, código, arte ou listagem copiados: a mecânica foi recriada
da descrição pública do artigo, com as adaptações abaixo declaradas.

## Como jogar

Você é o ecologista de uma floresta 20×10 (o original usa 10×10):
árvores sadias (verdes), imunes (amarelas) e doentes (vermelhas).
A cada ciclo a doença se espalha, a doente morre após 4 ciclos,
árvore superlotada (4 vizinhas) morre e árvore com poucas vizinhas
se reproduz — como no modelo original.

- **O/P/A/Z** movem o cursor; **M** cura a doente sob o cursor
  (vira imune, +25, gasta uma muda; sem muda, corta, +10) ou planta
  imune em célula vazia/sadia (+5, gasta muda). Mudas: 15 no início,
  +2 por ciclo até 20.
- No normal e no difícil, a **aranha** do segundo modelo do artigo
  ajuda: persegue a doente mais próxima e a come (+15).
- **A** no título muda o nível (fácil/normal/difícil: 5/9/14 doentes
  iniciais e força do espalhamento); **B** muda a cota; **H** ajuda.
- **Cota: 12 ou 20 ciclos** com a floresta viva (sadias+imunes ≥ 90
  ao fim) **ou erradicar** a doença. Colapso (sadias+imunes < 25, ou
  cota sem floresta suficiente) custa uma vida e começa nova estação;
  3 vidas. Metade da cota dá vida extra. Bônus de 300 + 100 por vida.
- Teclado **ou** joystick 1, sem misturar: quem começa escolhe.
  **Q** é inerte no teclado (é o "baixo" do joystick 1).
- **ESPAÇO** pausa (ENTER volta, R recomeça, T título).

Adaptações declaradas: campo 20×10, cursor do ecologista que
cura/planta com mudas, aranha ajudante, pontos, vidas, estações e
cota 12/20 ciclos ou erradicação; superlotação a partir de 4
vizinhas; no difícil a doença também passa às vizinhas diretas.

## Versões e fitas

Mesmo fonte C (`src/ecological-modelling.c`), três telas: CG6
colorida, RG6 preto sobre branco (`-DMONO`) e SG6 em blocos
(`-DSG6`, placar em blocos, sem misturar texto e blocos). Cada uma
em modo de jogo (TLOAD) e BASIC: **6 builds, 12 fitas WAV/CAS**,
com `.bin` e `.map`. Cabe em 16 KB, IRQ própria, matriz AY com
reg7 reescrito, desenho incremental.

| Build | BSS_END |
|---|---|
| ecological-modelling | $388D |
| ecological-modelling-basic | $3A6B |
| ecological-modelling-mono | $3869 |
| ecological-modelling-mono-basic | $3A47 |
| ecological-modelling-sg6 | $3740 |
| ecological-modelling-sg6-basic | $391E |

Todos com BSS_END < $4000, conferido no `build.sh`.

## Testes

`tests/smoke_z80.py` sem pokes, verde nas três versões:
CG6 **94/94**, RG6 **95/95** (checagem extra preto/branco),
SG6 **94/94** — título/ajuda/A/B, início no teclado, Q inerte,
cura e plantio pelo piloto, ciclos, metade com vida extra, cota
12 vencida com bônus, pausa ESPAÇO/ENTER/R/T, cota 20, difícil
com aranha, joystick (começa com Q, baixo, cura), derrota no
difícil sem intervir, BSS e AY sem violação. Os 6 previews
(`preview*.png`) foram conferidos visualmente.

Ressalvas: na SG6 o placar é em blocos e a linha de contagens fica
junto ao topo da floresta; teste em MAME4droid/hardware real ainda
não feito — o smoke roda em emulador Z80 próprio, e o carregamento
rápido (`-Cz--fast`) pode precisar de ajuste de volume no aparelho.
