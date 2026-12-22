# Arrows Game — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 410 da frente ZX 81 - MC 1000. Duas setas com
pontas opostas enganam o olho: julgue o comprimento da
segunda seta a partir do valor dado da primeira e escolha,
entre quatro cartões, o valor certo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Saddlers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
um programa ZX81 confirmado ainda não convertido:

- **Arrows Game**, de **M. James e S. M. Gee**, em **The Art
  of Programming the 1K ZX81** (Bernard Babani, **1982**),
  página **29**;
- sumário e corpo da edição conferem: duas setas são
  impressas, uma com pontas para dentro e outra com pontas
  para fora, e o objetivo é dizer se a segunda é igual,
  menor ou maior que a primeira — ilusão visual clássica.

Anti-duplicado: slug `arrows-game`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Candidatos
descartados: **Lunar Landing** (perto demais de **Lunar
Lander**, já convertido, e reivindicado por uma irmã da
sequência 410); **Days of Our Lives**, **Moving Graphics** e
**Labyrinth** já foram convertidos. As irmãs da sequência
410 reivindicaram `character-set`, `lunar-landing` e
`missile-launcher`, sem colisão com este. A pasta reservada
`cogitado-saddlers-apprentice-rat/` foi renomeada para
`arrows-game/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada par mostra as setas 1 e 2, o valor da seta 1
  (`SETA1 = 36`) e **quatro cartões** com números: um é o
  comprimento certo da seta 2 e três são distratores. **O/P**
  e **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- São **7 pares** em ciclo, alternando pontas dentro/fora:
  36→36 (igual), 36→32, 40→44, 32→36, 44→40, 36→40 e 40→36.
  As pontas fazem a seta parecer menor ou maior do que é.
- **Nível fácil:** 20 s por par e distratores longe (±8).
  **Normal:** 15 s (±6). **Difícil:** 10 s e distratores
  perto (±4, a diferença real dos pares).
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (dois pares dão 50 a mais); errar ou deixar o
  tempo acabar custa uma vida e mostra o valor certo
  (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número do
  par, o tempo e a sequência (`PAR2 T19 SER1`).

## Adaptações declaradas

- Em vez de responder só menor/igual/maior, o jogador escolhe
  o comprimento numérico da seta 2 entre quatro cartões; os
  sete pares, os valores e os traços proporcionais são
  próprios, em pt-BR sem acentos. Do programa original vêm o
  tema das duas setas de pontas opostas e a ilusão visual.
- Cartões de valor, relógio por par, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/arrows-game.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arrows-game.wav` / `.cas` | `arrows-game-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arrows-game-mono.wav` / `.cas` | `arrows-game-mono-basic.wav` / `.cas` |
| SG6 em blocos | `arrows-game-sg6.wav` / `.cas` | `arrows-game-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, setas e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `arrows-game` | `$321F` |
| `arrows-game-basic` | `$33FD` |
| `arrows-game-mono` | `$3242` |
| `arrows-game-mono-basic` | `$3420` |
| `arrows-game-sg6` | `$33C3` |
| `arrows-game-sg6-basic` | `$35A1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência seta1 + diferença
  = seta2 de cada par, acerta até a cota de 6 pelo teclado,
  pausa/recomeça/título, cota 10, nível normal e derrota pelo
  joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
