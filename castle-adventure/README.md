# CASTLE ADVENTURE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 33 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Edição ZX81 confirmada

*Castle Adventure* teve edição ZX81 confirmada em descrições
públicas: **CDS Microsystems, 1982, ZX81 16K** (lista de jogos
ZX81 e catálogos da editora; relato de partida da versão ZX81
citando o manual). Não confundir com os homônimos de MS-DOS
(1984, Kevin Bales) e de ZX Spectrum (Zenobi), cujas regras não
foram usadas aqui.

Regras das descrições públicas do original ZX81: o objetivo é
**encontrar a saída escondida do castelo e sair com o máximo de
energia possível**; inimigos como **dragão, cobra, anões,
goblins e aranhas** tentam impedir. É uma aventura de salas com
quebra-cabeças de fechadura e chave: tabuleiro de xadrez com
anões que pegam quem fica adjacente, labirintos, um **código
azul** que dá a **chave preta**, a porta preta que guarda a
**tocha**, a tocha que **espanta o goblin** e rende a **chave
de ouro**, a porta de ouro que guarda a **besta**, o **raio de
plasma** que a carrega, a **varinha** que permite pegar a
**esmeralda** e a esmeralda que abre a saída.

## O jogo

O castelo é um mapa de 20×14 casas em quatro alas ligadas por
portas. Você começa com **100 de energia**; contato com inimigo
(inclusive diagonal, como os anões do tabuleiro) drena 6 (10 do
dragão), com invulnerabilidade temporária, e a marcha cansa 1 a
cada 25 passos. O placar é a energia com que você sai; o
recorde guarda a melhor fuga.

A cadeia de itens desta conversão:

1. **Espada** na ala inicial (cobra e aranha rondam); ela corta
   a **teia** que fecha a passagem ao salão de xadrez.
2. No salão de xadrez: **código azul** e **raio de plasma**; o
   **dragão** (3 golpes de espada) guarda o baú da **chave
   preta** — encoste no baú e use a ação com o código.
3. A **porta preta** leva à ala da **tocha**; pegá-la espanta o
   **goblin**, que solta a **chave de ouro** (uma aranha ronda).
4. A **porta de ouro** leva à **besta**; besta + raio derrubam
   o **anão** que guarda a **varinha**.
5. A varinha abre o baú da **esmeralda**; com ela, a **saída**
   na parede oeste se abre. Saia com o máximo de energia.

Atacar sem a arma certa não funciona: goblin só foge da tocha,
anão só cai com besta e raio, e golpear cobra, aranha ou dragão
sem espada custa 5 de energia. Mensagens na tela dizem o que
falta em cada porta e baú.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `M`, espaço ou ENTER começa pelo **teclado**; o
  **fogo do joystick** começa pelo joystick; `H` ajuda.
- **Teclado:** `O`/`P` esquerda/direita (também `5`/`8`), `I`
  sobe (também `7`), `A` desce (também `6`), `M` ou espaço
  **usa/ataca** na direção encarada (baús abrem encostando e
  usando).
- **Joystick 1:** direções movem, fogo usa/ataca.
- **ENTER** pausa/retoma, **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `castle-adventure.wav/.cas`, `castle-adventure-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `castle-adventure-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `castle-adventure-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): o placar é desenhado
em letras de bloco e cada casa do castelo vira um bloco de
3×2 elementos, então vizinhos podem compartilhar cor. **O
EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `castle-adventure.bin` | 12723 | $32B3 |
| `castle-adventure-basic.bin` | 12476 | $3491 |
| `castle-adventure-mono.bin` | 12854 | $3336 |
| `castle-adventure-mono-basic.bin` | 12607 | $3514 |
| `castle-adventure-sg6.bin` | 13172 | $3474 |
| `castle-adventure-sg6-basic.bin` | 12925 | $3652 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- O original é uma aventura de menus e salas com minijogos
  (xadrez do cavalo contra anões, quebra-cabeça de peças
  deslizantes, labirintos numerados). Esta conversão condensa
  a cadeia documentada — espada, teia, código azul, chave
  preta, tocha, goblin, chave de ouro, besta, raio de plasma,
  varinha, esmeralda, saída — num castelo explorável de mapa
  único, com o salão de xadrez como piso quadriculado da ala
  do dragão; os minijogos de cavalo e de peças deslizantes e
  os labirintos numerados não foram reproduzidos como telas
  separadas.
- Valores de energia (100 inicial, −6/−10 por contato, −5 sem
  espada, −1 a cada 25 passos), 3 golpes no dragão, movimento
  aleatório dos inimigos dentro da própria ala e o desenho do
  mapa são a interpretação desta conversão onde as descrições
  públicas são omissas.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só as casas que mudam são redesenhadas).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
navegando pelo mapa e digitando as direções de verdade:
título, ajuda, início pelo teclado, movimento nas quatro
direções, pausa, espada, contato drenando energia, cobra
abatida, teia cortada, código azul, raio de plasma, dragão
abatido, baú da chave preta, porta preta, tocha espantando o
goblin, chave de ouro, porta de ouro, besta, anão abatido com
besta e raio, varinha, baú da esmeralda, saída do castelo com
energia e recorde, morte sem energia e, em máquina fresca,
início, movimento nas quatro direções e ação pelo joystick —
**43/43 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. Posições são forçadas por poke apenas
nos testes de contato e de morte.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
