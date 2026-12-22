# Deducto — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 333 da frente ZX 81 - MC 1000. O ZX81 escolhe um
número secreto e você tem poucos palpites para achá-lo: a
única pista de cada erro é a raiz quadrada da diferença —
pista 10 quer dizer 100 de distância, pista 1 quer dizer 1.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pigeon and the
Magpie”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca, ele foi substituído por um programa ZX81 confirmado
ainda não convertido:

- **Deducto**, de **Tim Hartnell**, programa para **ZX81**
  (1K) em *Getting Acquainted With Your ZX81* (Creative
  Computing Press, 1982), **páginas 47–48** — conferido no
  sumário e no corpo do livro;
- o corpo do livro confere a mecânica original: **10
  palpites** para achar o número **de 1 a 200** escolhido
  pelo ZX81, com a pista dada pela **raiz quadrada da
  diferença absoluta** entre o palpite e o número secreto.

Anti-duplicado: slug `deducto`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `cogitado-pigeon-magpie/` foi
renomeada para `deducto/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A grade 20×10 são os números **1 a 200** (fileira × 20 +
  coluna + 1), com ponto nas dezenas e cruz nos marcos de 50
  em 50. O painel mostra a faixa do secreto, o tempo e os
  acertos; embaixo, o número sob o marcador, quantos palpites
  restam e a última pista com sua barra.
- **O/P** e **A/Z** movem o marcador (esquerda/direita viram
  a fileira) e **M** (ou fogo) dá o palpite. No joystick 1,
  as direções e o fogo fazem o mesmo. Palpite errado marca a
  casa e mostra a **pista**: a raiz quadrada da diferença,
  com uma casa decimal (pista 7.1 ≈ 50 de distância).
  Palpitar de novo numa casa já marcada não gasta palpite.
- **Nível fácil:** secreto de 1 a 100, 12 palpites, 60 s.
  **Normal:** 1 a 200, 10 palpites (como o original), 45 s.
  **Difícil:** 1 a 200, 8 palpites, 30 s. Ficar sem palpites
  ou sem tempo custa uma vida.
- Achar o número vale **50 + 25 por nível + 10 por palpite
  que sobra + metade dos segundos restantes**.
- **Cota:** 6 números (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, números/cota e vidas, a faixa do
  secreto e o tempo com os acertos (`TEMPO 45 AC 2`).

## Adaptações declaradas

- O original é texto puro, com palpites digitados: aqui a
  grade 20×10 vira o mapa dos números 1 a 200, o marcador
  anda pela grade e as casas erradas ficam marcadas. Grade,
  marcador, marcos e barra da pista são desenhos próprios.
- A pista com uma casa decimal e barra, os níveis (faixa,
  palpites e relógio por número), pontos, vidas, cota e
  bônus são acréscimos do padrão da frente; o nível normal
  mantém os 10 palpites e a faixa 1–200 do original.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/deducto.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `deducto.wav` / `deducto.cas` | `deducto-basic.wav` / `deducto-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `deducto-mono.wav` / `deducto-mono.cas` | `deducto-mono-basic.wav` / `deducto-mono-basic.cas` |
| SG6 em blocos | `deducto-sg6.wav` / `deducto-sg6.cas` | `deducto-sg6-basic.wav` / `deducto-sg6-basic.cas` |

Na CG6, fundo azul, casas e textos amarelos, pista vermelha e
marcador verde. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `deducto` | `$336E` |
| `deducto-basic` | `$354C` |
| `deducto-mono` | `$32EF` |
| `deducto-mono-basic` | `$34CD` |
| `deducto-sg6` | `$30C6` |
| `deducto-sg6-basic` | `$32A4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  marcador/secreto, palpita errado de propósito e confere a
  pista e a casa marcada, fecha a cota de 6 números pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1 esgotando os
  palpites:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
