# Conversion Chart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 408 da frente ZX 81 - MC 1000. No quadro,
a máquina de origem, a máquina alvo e o que se quer
fazer: som, cor, tela, espera, sorteio ou desenho?
O jogador escolhe o comando certo na máquina alvo
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Bankers Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
ZX81 confirmada ainda não convertida:

- **Conversion Chart**, seção de **Computer
  Spacegames**, de **Daniel Isaaman e Jenny Tyler**
  (Usborne, **1982**), página **46**;
- o sumário da edição confere título e página; o
  livro traz as listagens principais para o ZX81
  (muitas cabendo em 1K) e a tabela de conversão
  mostra como os comandos mudam entre as máquinas
  cobertas pelo livro.

Anti-duplicado: slug `conversion-chart`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres (conversões já convertidas de
outros temas, como *A Degree of Conversion* e
*Metric Conversions*, são programas distintos, de
outras fontes). As irmãs da 408 reivindicaram em
paralelo `puzzle-answers/` e `summary-of-basic/`,
sem colisão com este substituto. A pasta reservada
`cogitado-bankers-apprentice-rat/` foi renomeada
para `conversion-chart/` só após confirmar que o
destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 conversões**, em
  ciclo, com a origem e o alvo no quadro (linhas
  10–40): som no Spectrum (`BEEP`), som no BBC
  (`SOUND`), cor no Spectrum (`INK`), nova tela no
  BBC (`MODE`), espera no ZX81 (`PAUSE`), sorteio
  no BBC (`RND`) e desenho no ZX81 (`PLOT`).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os comandos embaralhados e distratores de outras
  máquinas (`SOUND`, `CLS`, `WAIT`, `DRAW`); **M**
  (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida e mostra o comando certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas conversões espera e desenho. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma tabela explicativa de conversão
  de comandos entre máquinas; virou partida solo
  curta: quiz de 4 cartões sobre o comando certo na
  máquina alvo, 7 conversões girando, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm o
  tema — converter comandos — e o espírito de
  quadro de aula.
- As conversões foram abreviadas para caber nos
  cartões (`BEEP`, `SOUND`, `INK`, `MODE`, `PAUSE`,
  `RND`, `PLOT`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/conversion-chart.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `conversion-chart.wav` / `.cas` | `conversion-chart-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `conversion-chart-mono.wav` / `.cas` | `conversion-chart-mono-basic.wav` / `.cas` |
| SG6 em blocos | `conversion-chart-sg6.wav` / `.cas` | `conversion-chart-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `conversion-chart` | `$2FCA` |
| `conversion-chart-basic` | `$31A8` |
| `conversion-chart-mono` | `$2FED` |
| `conversion-chart-mono-basic` | `$31CB` |
| `conversion-chart-sg6` | `$316E` |
| `conversion-chart-sg6-basic` | `$334C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê conversão e cartões, confere que o cartão
  certo é o comando da máquina alvo, move o cursor
  2×2 nos quatro sentidos, confirma o certo até
  fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
