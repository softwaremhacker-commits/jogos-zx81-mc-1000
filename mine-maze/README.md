# Mine Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 265 era **"The Monkey and
the Camel"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Mine Maze**, type-in ZX81 publicado
em *Sinclair Programs*, **dezembro de 1984, p. 65**
(autor não localizado). O índice ZX80/81 da revista
foi conferido: em 1984 a seção é ZX-81, pois as
listagens ZX80 pararam em maio de 1983 — não é
type-in de Spectrum nem de ZX80.

O slug `mine-maze` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte; o candidato Ten Pin Bowling
foi descartado por ser variante do Tenpin Bowling
já convertido). A pasta reservada
`the-monkey-and-the-camel/` foi renomeada para
`mine-maze/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o mineiro num labirinto de mina de 16×9
casas, com paredes de rocha e passagens alternadas.
Encoste numa gema para pegá-la (+100). Com **M**
(ou fogo) você quebra com a picareta as rochas das
casas vizinhas (+25 cada), mas a carga é limitada
— cada gema repõe uma carga. As minas se espalham
pela mina com o tempo e pisar numa custa uma das
3 vidas. A escada de saída fica sob o entulho no
canto superior direito e só se revela quando a cota
de gemas é cumprida; a bússola no placar (N/S/E/O)
aponta para ela. Chegar à escada com a cota
cumprida vence, com bônus de +300, mais +100 por
vida restante. Na metade da cota vem uma vida extra.

- **A** no título: nível (fácil/normal/difícil) —
  muda a velocidade com que as minas se espalham e
  o número inicial de minas (3/5/7).
- **B** no título: cota de 8 ou 12 gemas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
labirinto desenhado na tela com paredes de rocha,
gemas a coletar ao encostar, minas que se espalham
casa a casa com o tempo, picareta com M/fogo
quebrando rocha vizinha com carga limitada reposta
na gema, escada sob entulho revelada ao cumprir a
cota, bússola de letras no placar, 3 vidas,
pontuação, cota com bônus, níveis, pausa e ajuda
no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** anda, **M** picareta.
Joystick 1: direções andam, fogo quebra rocha. A
tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mine-maze.wav` / `mine-maze.cas` | `mine-maze-basic.wav` / `mine-maze-basic.cas` |
| RG6 fiel (preto sobre branco) | `mine-maze-mono.wav` / `mine-maze-mono.cas` | `mine-maze-mono-basic.wav` / `mine-maze-mono-basic.cas` |
| SG6 em blocos | `mine-maze-sg6.wav` / `mine-maze-sg6.cas` | `mine-maze-sg6-basic.wav` / `mine-maze-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| mine-maze | $327B |
| mine-maze-basic | $3459 |
| mine-maze-mono | $32A6 |
| mine-maze-mono-basic | $3484 |
| mine-maze-sg6 | $3272 |
| mine-maze-sg6-basic | $3450 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: mina azul, textos e gemas
amarelos, minas e mineiro vermelhos, rochas verdes.
Na SG6 cada bloco tem uma cor só, então o placar e
os desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 94/94, RG6 95/95 (com a
checagem extra de preto sobre branco) e SG6 94/94.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, andar com Z/A, picaretada
gastando carga, Q inerte, piloto que pega as gemas
por busca de caminho até cumprir a cota (com vida
extra na metade) e sai pela escada revelada, vitória
e bônus, derrota pisando nas minas no difícil até
zerar as vidas, pausa com ENTER/R/T, cota 12 e
joystick 1 (inclusive o baixo via Q) cumprindo a
cota, além de porta de vídeo, ausência de violação
de direção do AY reg7 e BSS < $4000.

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
`src/mine-maze.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
