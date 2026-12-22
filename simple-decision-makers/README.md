# Simple Decision Makers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 394 da frente ZX 81 - MC 1000. Pergunte ao
oráculo: some os sinais do dilema e marque o veredito —
soma positiva é SIM, negativa é NAO e zero é TALVEZ.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Draper and
the Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto/fábula. Pela regra de
troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Simple Decision Makers**, de **Tim Hartnell**, no
  livro **Making the Most of Your ZX81** (Reston, **1981**),
  página **7** (sumário p. 7, entre Random Numbers e
  Russian Roulette);
- o corpo da edição confere a mecânica: o programa
  **DECISION MAKER** recebe a pergunta do jogador e
  responde ao acaso com um de três vereditos (sim, não ou
  o terceiro, de dúvida), com sorteio de três saídas.

Anti-duplicado: slug `simple-decision-makers`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen, com espaço e tudo
junto — livres (`decision-maker`, da Sinclair Programs, é
outro programa já convertido). A pasta reservada
`cogitado-draper-rat/` foi renomeada para
`simple-decision-makers/` só após confirmar que o destino
não existia; as irmãs da sequência 394 reivindicaram
`arrays`, `high-noon-at-the-old-intergalactic` e
`magic-roundabout`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do capítulo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 decisões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada decisão mostra um **dilema** (ex.: “VIAJO
  AMANHA?”) e os **sinais** com valores. Some os sinais:
  soma **positiva = SIM**, **negativa = NAO** e **zero =
  TALVEZ**. Marque o cartão do veredito do oráculo.
- **O/P/A/Z** move o cursor entre os quatro cartões
  (SIM, NAO, TALVEZ, TROCA); no joystick 1, as direções
  fazem o mesmo. **M** (ou fogo) marca o cartão.
- O cartão **TROCA** sorteia sinais novos para o mesmo
  dilema, custando **10 pontos** e reiniciando o tempo da
  decisão. Acerto vale 100 pontos, mais 5 por segundo
  restante e 10 por acerto seguido; erro ou tempo
  esgotado custa uma vida e mostra o veredito certo.
- **Nível:** fácil 3 sinais de -1 a +1 e 20 segundos;
  normal 5 sinais de -2 a +2 e 15 segundos; difícil 7
  sinais de -3 a +3 e 10 segundos.
- **Cota:** 6 decisões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, decisões/cota e vidas; a linha
  de informação mostra a decisão, o tempo e a sequência.

## Adaptações declaradas

- O original só recebe a pergunta e sorteia um dos três
  vereditos; aqui o veredito é deduzido da soma dos sinais
  do dilema, com cartão TROCA pago, níveis, vidas, pontos,
  cota e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm o título, a pergunta
  ao oráculo e os três vereditos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/simple-decision-makers.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `simple-decision-makers.wav` / `simple-decision-makers.cas` | `simple-decision-makers-basic.wav` / `simple-decision-makers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `simple-decision-makers-mono.wav` / `simple-decision-makers-mono.cas` | `simple-decision-makers-mono-basic.wav` / `simple-decision-makers-mono-basic.cas` |
| SG6 em blocos | `simple-decision-makers-sg6.wav` / `simple-decision-makers-sg6.cas` | `simple-decision-makers-sg6-basic.wav` / `simple-decision-makers-sg6-basic.cas` |

Na CG6, fundo azul, dilema e cartões amarelos, sinais e
destaques vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tabela,
  cartões, informação e placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `simple-decision-makers` | `$307B` |
| `simple-decision-makers-basic` | `$3259` |
| `simple-decision-makers-mono` | `$309E` |
| `simple-decision-makers-mono-basic` | `$327C` |
| `simple-decision-makers-sg6` | `$31A7` |
| `simple-decision-makers-sg6-basic` | `$3385` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  soma, sinais e veredito, confere a soma dos sinais e o
  cartão certo, usa o cartão TROCA (-10), acerta a cota de
  6 pelo teclado e 1 decisão pelo joystick 1, além de
  pausa, cota 10 e derrota por erros:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
