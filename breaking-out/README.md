# Breaking Out — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 344 da frente ZX 81 - MC 1000. Rebata a bola
com a raquete da linha de baixo, quebre os 48 tijolos
do muro e não deixe a bola cair: aos 40 tijolos vem a
bola bônus, e muro limpo conta para a cota.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and the
Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Breaking Out**, type-in **ZX81 16K** de
  **L G Scotford**, de Eastbourne, East Sussex;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1982**, página **52** (no sumário,
  “Breakout”; no corpo, “Breaking out”, na seção de
  programas de 16K);
- o corpo da edição confere a mecânica: programa de
  breakout em BASIC com código de máquina, desenvolvido
  a partir do artigo de introdução ao código de máquina
  de Toni Baker na primeira edição; a bola rebate na
  parede de blocos gráficos e a linha de baixo, com a
  raquete de 3 espaços inversos, decide se a bola é
  apanhada; o placar S da bola que chega a 60 dá
  **“BONUS BALL”** (bola extra), as bolas B diminuem ao
  perder e o total TS é mostrado ao fim.

Anti-duplicado: slug `breaking-out`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Breakout,
Double Breakout e Breakout 3 já convertidos são outros
programas. Candidatos descartados na varredura:
Clearance e Generate (*Sinclair Programs*,
setembro/outubro de 1982) são de Spectrum no corpo da
edição, apesar do sumário, e Alphabet Sort da mesma
edição já foi convertido como Alphabetical Sorting. A
pasta reservada `cogitado-cat-ass/` foi renomeada para
`breaking-out/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 muros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a raquete (no joystick 1, esquerda/direita).
  A bola rebate nas paredes laterais, no teto, nos
  tijolos e na raquete: ponta da raquete manda a bola na
  diagonal para aquele lado e centro manda reto. A
  raquete pode encostar nas paredes laterais.
- **M** (ou fogo do joystick 1) dá **efeito**: inverte a
  direção horizontal da bola uma vez por subida.
- O muro tem **48 tijolos** em 3 fileiras; cada tijolo
  vale **10 pontos**. Aos **40 tijolos** do muro vem a
  **bola bônus** (vida extra, como os 60 pontos do
  original). Muro limpo vale **100 pontos** e 1 na cota.
- **Nível:** fácil tem bola mais lenta e raquete de 4;
  normal e difícil têm raquete de 3, e no difícil a bola
  é mais rápida.
- São 3 vidas; deixar a bola passar da raquete custa uma.
  Na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, muros/cota e vidas; as linhas
  de informação mostram muro e tijolos restantes e o
  andamento rumo à bola bônus.

## Adaptações declaradas

- A parede do original virou muro de **48 tijolos**
  (3 fileiras de 16), com 10 pontos por tijolo, bola
  bônus aos 40 tijolos do muro, muro limpo valendo 100
  e cota de 2/3 muros, níveis com velocidade e largura
  de raquete, efeito pelo ponto de contato e com
  M/fogo, vidas, pontos e bônus — acréscimos do padrão
  da frente para partida solo curta. Do original vêm o
  breakout em si, a raquete de 3 na linha de baixo que
  decide o apanho, a parede de blocos, o placar por bola,
  a bola bônus ao atingir a marca e as bolas que
  diminuem ao perder.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/breaking-out.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `breaking-out.wav` / `breaking-out.cas` | `breaking-out-basic.wav` / `breaking-out-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `breaking-out-mono.wav` / `breaking-out-mono.cas` | `breaking-out-mono-basic.wav` / `breaking-out-mono-basic.cas` |
| SG6 em blocos | `breaking-out-sg6.wav` / `breaking-out-sg6.cas` | `breaking-out-sg6-basic.wav` / `breaking-out-sg6-basic.cas` |

Na CG6, fundo azul, fileiras de tijolos vermelha, amarela
e verde, bola vermelha, raquete e paredes amarelas. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `breaking-out` | `$2C9A` |
| `breaking-out-basic` | `$2E78` |
| `breaking-out-mono` | `$2C57` |
| `breaking-out-mono-basic` | `$2E35` |
| `breaking-out-sg6` | `$2D22` |
| `breaking-out-sg6-basic` | `$2F00` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  prevê o pouso da bola, escolhe o ponto de contato na
  raquete simulando as trajetórias e usa o efeito para
  mirar nos tijolos restantes — limpa a cota de 2 muros
  pelo teclado e um muro pelo joystick 1, além de bola
  bônus, vida da metade, pausa, cota 3 e derrota fugindo
  da bola:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
