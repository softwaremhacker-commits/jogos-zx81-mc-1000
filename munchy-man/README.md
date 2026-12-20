# Munchy-Man — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 273 era **"The Trees and
the Axe"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse
título — só a fábula. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Munchy-Man**, de **Conrad Jagger**,
type-in para o ZX81 16K publicado em *Home
Computing Weekly* **nº 27, 6 a 13 de setembro de
1983, pp. 14–15**. O corpo da edição foi
conferido: é a versão ZX81 do arcade Pac-Man, com
fantasmas bem maus que atravessam o labirinto,
quatro níveis de habilidade, quatro pílulas de
poder que dão poder 15 para comer os fantasmas e
três vidas. Não é type-in de Spectrum nem de ZX80
(candidatos descartados na conferência: Card
Gambit e Carol, de *Sinclair Programs* de dezembro
de 1983, e Knight Flight, de *ZX Computing* de
abril/maio de 1983, são de Spectrum no corpo das
edições; Save the Fleet, da mesma *Home Computing
Weekly*, também é só de Spectrum).

O slug `munchy-man` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte; *Munch*, de Dominic
Stocqueler, *Home Computing Weekly* nº 2, p. 27,
é outro type-in, já convertido). A pasta reservada
`the-trees-and-the-axe/` foi renomeada para
`munchy-man/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

Coma todos os pontos do labirinto 20×10 sem ser
pego pelos fantasmas — eles atravessam as paredes
atrás de você, como no original. As quatro
pílulas dos cantos dão **poder 15** (o **W** do
placar): nesse tempo os fantasmas fogem e podem
ser comidos (+200). Ponto vale +10, pílula +50,
fruta (aparece na metade dos pontos) +100 e
labirinto limpo +100. Ser pego custa uma das 3
vidas e as posições recomeçam, com os pontos já
comidos mantidos. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante. **M** (ou fogo) dá um
impulso de velocidade, com recarga.

- **A** no título: nível (fácil/normal/difícil) —
  2, 3 ou 4 fantasmas, cada vez mais rápidos (o
  original tinha quatro níveis; aqui são três,
  adaptação declarada). A cada labirinto limpo os
  fantasmas aceleram um pouco.
- **B** no título: cota de 2 ou 4 labirintos
  limpos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
labirinto próprio 20×10 com pontos nas casas
livres alternadas (68 pontos), cota de labirintos
com vidas, fruta na metade dos pontos, impulso,
níveis, pausa e ajuda, no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** esquerda/direita, **A/Z**
sobe/desce, **M** impulso. Joystick 1: direções
movem, fogo dá o impulso. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `munchy-man.wav` / `munchy-man.cas` | `munchy-man-basic.wav` / `munchy-man-basic.cas` |
| RG6 fiel (preto sobre branco) | `munchy-man-mono.wav` / `munchy-man-mono.cas` | `munchy-man-mono-basic.wav` / `munchy-man-mono-basic.cas` |
| SG6 em blocos | `munchy-man-sg6.wav` / `munchy-man-sg6.cas` | `munchy-man-sg6-basic.wav` / `munchy-man-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| munchy-man | $35A9 |
| munchy-man-basic | $3787 |
| munchy-man-mono | $35D0 |
| munchy-man-mono-basic | $37AE |
| munchy-man-sg6 | $35C5 |
| munchy-man-sg6-basic | $37A3 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só as casas
antigas e as novas do jogador e dos fantasmas são
desenhadas). Na CG6: fundo azul, paredes verdes,
pontos e jogador amarelos, fantasmas e pílulas
vermelhos (fugindo, os fantasmas ficam verdes),
moldura amarela. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos
semigrafados sobre fundo preto (paredes azuis,
pontos verdes, jogador amarelo, fantasmas e
pílulas vermelhos).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 93/93, RG6 94/94
(com a checagem extra de preto sobre branco) e SG6
93/93. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, posição inicial, grade
com paredes/pontos/pílulas, Q inerte, mover nas
quatro direções com O/P/A/Z, impulso com M, piloto
que lê a grade e come os pontos por BFS (fugindo
dos fantasmas e usando as pílulas) até cumprir a
cota de 2 labirintos (com vida extra na metade),
vitória e bônus, derrota no difícil parado até
zerar as vidas, pausa com ENTER/R/T, cota 4 e
joystick 1 (inclusive o baixo via Q) limpando um
labirinto, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação
Z80; não prova carga de fita, som, teclado/joystick
físicos nem temporização em hardware real.
Ressalvas: a SG6 é global (não mistura texto e
blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa
opção. O comportamento é descrito de forma neutra,
sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/munchy-man.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
