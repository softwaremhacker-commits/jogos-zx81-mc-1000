# Pick Puzzle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 259 era **"The Horse and the
Huntsman"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o cavalo pede ajuda ao caçador contra o cervo e acaba
selado e montado). Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não convertido.

**Substituto: Pick Puzzle**, de D Bauernfeind, type-in
ZX81 16K publicado em *Sinclair Programs*, **agosto de
1985** (página não localizada no texto digitalizado;
corpo da edição conferido: caracteres invertidos
espalhados pelo tabuleiro em grupos de nove, grupos
sobrepostos não ficam invertidos na sobreposição e o
objetivo é terminar com o tabuleiro todo não invertido.
Na mesma edição, Card Gambit e Carol são Spectrum, e
Hoppy é do mesmo autor de Hopping Stones já convertido
neste conjunto — descartados por isso).

O slug `pick-puzzle` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen e a fonte
revista+edição+página; não há outro Pick Puzzle
convertido). A pasta reservada
`the-horse-and-the-huntsman/` foi renomeada para
`pick-puzzle/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

O tabuleiro 10×7 vem embaralhado com casas invertidas
(vermelhas) em grupos de nove. Mova o cursor e inverta
o grupo de nove (3×3) em volta dele: casa invertida
apaga, casa limpa acende, e a sobreposição de grupos
cancela, como no original. Apagar todos os invertidos
resolve o tabuleiro e vale +200, mais +5 por jogada
restante e +1 por segundo restante. Cada tabuleiro tem
limite de jogadas e relógio; estourar um dos dois custa
uma vida (são 3). O embaralhamento inverte grupos a
partir do tabuleiro limpo, o que garante solução; na
metade da cota ele ganha três grupos. Cumprir a cota dá
bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  grupos do embaralhamento (6/9/12), limite de jogadas
  (24/30/36) e relógio (120/90/60 segundos).
- **B** no título: cota de 4 ou 6 tabuleiros.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: tabuleiro
10×7 embaralhado invertendo grupos de nove a partir do
limpo (solução garantida), cursor com inversão do 3×3
em volta dele, limite de jogadas e relógio por
tabuleiro custando vida, pontuação com bônus de jogadas
e tempo, metade da cota com três grupos a mais, cota
com bônus, vidas, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A** sobe, **Z** desce, **M** inverte o grupo de nove.
Joystick 1: direções move, fogo inverte. A tecla **Q**
é inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pick-puzzle.wav` / `pick-puzzle.cas` | `pick-puzzle-basic.wav` / `pick-puzzle-basic.cas` |
| RG6 fiel (preto sobre branco) | `pick-puzzle-mono.wav` / `pick-puzzle-mono.cas` | `pick-puzzle-mono-basic.wav` / `pick-puzzle-mono-basic.cas` |
| SG6 em blocos | `pick-puzzle-sg6.wav` / `pick-puzzle-sg6.cas` | `pick-puzzle-sg6-basic.wav` / `pick-puzzle-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| pick-puzzle | $2B52 |
| pick-puzzle-basic | $2D30 |
| pick-puzzle-mono | $2B7C |
| pick-puzzle-mono-basic | $2D5A |
| pick-puzzle-sg6 | $2BEF |
| pick-puzzle-sg6-basic | $2DCD |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: fundo verde, textos e
cursor amarelos, invertidos vermelhos. Na SG6 cada
bloco tem uma cor só, então o placar e os desenhos são
em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 95/95, RG6 96/96 (com a checagem
extra de preto sobre branco) e SG6 95/95. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, inversão exata do
grupo de nove com M e a inversão de volta, piloto com
solucionador GF(2) resolvendo tabuleiros até cumprir a
cota (com metade da cota), vitória e bônus, derrota
parado no difícil até o relógio zerar as vidas, pausa
com ENTER/R/T, cota 6 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80;
não prova carga de fita, som, teclado/joystick físicos
nem temporização em hardware real. Ressalvas: a SG6 é
global (não mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram geradas com
`-Cz--fast`, e para hardware real pode ser preciso
recompilar sem essa opção. O comportamento é descrito
de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/pick-puzzle.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
