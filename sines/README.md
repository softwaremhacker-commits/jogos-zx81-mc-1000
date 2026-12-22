# Sines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 392 da frente ZX 81 - MC 1000. A tabela de senos
do ZX81 vira jogo: complete a linha que falta da tabela,
escolhendo o valor certo do seno entre quatro cartões,
antes de o tempo da linha acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Knitter and
the Rat”** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Sines**, de **Tim Hartnell**, em *Making the Most of
  Your ZX81* (Reston, 1981), página **92**;
- o corpo do livro confere a mecânica: o programa pede o
  menor e o maior número e imprime a tabela de senos
  (`SIN D`, com o ângulo D em graus convertido a radianos),
  paginada de 11 em 11 linhas, com pausa para NEWLINE
  entre as páginas para não estourar a tela.

Anti-duplicado: slug `sines`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de
grafia/slug com e sem hífen, com espaço e tudo junto —
livres (`sine-curves`, `sine-cos`, `cascading-sine-curves`,
`double-sine-wave` e `plotting-sine-curves` são outros
programas, de outras fontes). Candidatos descartados:
Number Crunching (seção do mesmo livro cujos programas
Maths Demonstration e Number Juggle já foram convertidos
na sequência 391), Demonstration Plots, Quadratic
Equations, Standard Deviation, Equation Solver, Birds,
Capriccio, Star Map, Geiger, Space Boy, Derby Day,
Multiplication Quiz, French Vocabulary e Life Expectancy
(já convertidos). A pasta reservada `cogitado-knitter-rat/`
foi renomeada para `sines/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (1 ou 2 páginas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada linha mostra o ângulo que falta com as linhas
  vizinhas de contexto (ex.: `SIN 150 = 500`,
  `>SIN 180 = ?`, `SIN 210 = -500`). O seno vai em
  **milésimos**: 500 vale 0,500, -866 vale -0,866.
- **O/P** e **A/Z** escolhem o cartão na grade 2×2 e **M**
  (ou fogo) responde. No joystick 1, as direções e o fogo
  fazem o mesmo.
- Acerto vale **20 + segundos restantes**; sequência de 5
  acertos vale **+50**. Valor errado ou tempo esgotado
  conta erro, quebra a sequência e tira 10 pontos; **3
  erros custam uma vida** e a linha recomeça.
- **11 acertos fecham a página** (+50), como a paginação
  de 11 linhas do original. O nível muda o passo da tabela
  e o tempo por linha: fácil passo de 30 graus e 12 s,
  normal 15 graus e 9 s, difícil 10 graus e 7 s (com
  distratores mais próximos).
- **Cota:** 1 página (11 acertos, padrão) ou 2 páginas
  (22). São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra página, tempo e linha (`PAG1 T11
  L3/11`).

## Adaptações declaradas

- A tabela impressa do original virou jogo de completar a
  linha que falta, com cartões, contexto das linhas
  vizinhas, tempo por linha, erros/vidas, níveis, cota de
  páginas, pontos e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm a tabela de
  senos em graus e a paginação de 11 linhas.
- Os valores do seno são arredondados a milésimos, com
  distratores em passos conforme o nível.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sines.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sines.wav` / `sines.cas` | `sines-basic.wav` / `sines-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sines-mono.wav` / `sines-mono.cas` | `sines-mono-basic.wav` / `sines-mono-basic.cas` |
| SG6 em blocos | `sines-sg6.wav` / `sines-sg6.cas` | `sines-sg6-basic.wav` / `sines-sg6-basic.cas` |

Na CG6, quadro verde, textos amarelos e destaque vermelho.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas da cena são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sines` | `$32E5` |
| `sines-basic` | `$34C3` |
| `sines-mono` | `$3308` |
| `sines-mono-basic` | `$34E6` |
| `sines-sg6` | `$3411` |
| `sines-sg6-basic` | `$35EF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  cartão certo, erra de propósito, acerta até a metade
  (vida extra) e fecha a cota de 1 página pelo teclado,
  confere a cota de 2 páginas, pausa/R/T e, pelo joystick 1,
  acerta uma linha e perde as vidas com erros repetidos:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
