# The Fourier Series — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 327 da frente ZX 81 - MC 1000. No osciloscópio, uma
onda-alvo (quadrada, triângulo ou serra) espera ser reconstruída:
some os harmônicos 1, 3 e 5 na amplitude certa até a sua onda
igualar a do alvo, antes que o ruído roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The House-Dog and the
Wolf”** (fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca, ele
foi substituído por um programa ZX81 confirmado ainda não
convertido:

- **The Fourier Series**, de **Clive Bannister**, type-in
  utilitário para **ZX81**;
- publicado na ***Sinclair User*** **nº 10**, **janeiro de
  1983**, **página 58** — conferido no índice de type-ins
  ZX80/81 da revista (computador 81, utilitário) e no sumário da
  edição (type-ins nas pp. 53–61); o título não consta da lista
  Spectrum da mesma edição, onde estão por exemplo Brick Bucket
  (p. 55) e City Lander (p. 56).

Anti-duplicado: slug `fourier-series`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen —
livres. A pasta reservada `cogitado-house-dog-wolf/` foi
renomeada para `fourier-series/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir do título, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 ondas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra o **osciloscópio** 20×9: a **onda-alvo**
  vermelha, a **sua onda** amarela (coincidências destacadas),
  a grade de pontos, a varredura cruzando a base e o eixo com o
  marcador do harmônico escolhido. O painel mostra o tipo da
  onda (QUADRADA/TRIANGULO/SERRA), o tempo e os acertos; embaixo,
  as amplitudes `H1= H3= H5=` e o harmônico escolhido com o
  **erro** atual (`SEL H5 E3`).
- **O/P** escolhe o harmônico (1, 3 ou 5), **A/Z** sobe e desce
  a amplitude dele (0–4) e **M** (ou fogo) entrega a onda. No
  joystick 1, as direções e o fogo fazem o mesmo. O erro é a
  soma das diferenças de amplitude para o alvo: entregar com
  erro acima da tolerância, ou deixar o tempo acabar, custa uma
  vida.
- **Nível fácil:** alvo sempre aceso, tolerância de erro 3, 60 s
  por onda. **Normal:** alvo pisca, tolerância 1, 45 s.
  **Difícil:** alvo pisca rápido, tolerância 0 (só a onda
  exata), 30 s.
- Entregar certo vale **100 + 25 por nível + segundos restantes
  − 10 por ponto de erro** (mínimo 50).
- O **ruído** cruza o topo de tempos em tempos (aviso “RUIDO
  VEM!”); se chegar ao fim antes da sua entrega, rouba **5 s**
  do relógio.
- **Cota:** 6 ondas (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, ondas/cota e vidas, o tipo da onda e
  o tempo com os acertos (`TEMPO 38 AC 0`).

## Adaptações declaradas

- O original é um utilitário de séries de Fourier, sem jogo:
  aqui ele vira o jogo de osciloscópio — reconstruir a
  onda-alvo somando os harmônicos ímpares 1, 3 e 5, como na
  síntese clássica das ondas quadrada, triângulo e serra.
  Osciloscópio, ondas, grade, varredura, ruído e eixo são
  desenhos próprios; a tabela de senos é própria e discreta
  (20 pontos por período).
- O piscar do alvo por nível, a tolerância de erro, o ruído que
  rouba tempo, o relógio por onda, pontos, vidas, cota e bônus
  são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/fourier-series.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fourier-series.wav` / `fourier-series.cas` | `fourier-series-basic.wav` / `fourier-series-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fourier-series-mono.wav` / `fourier-series-mono.cas` | `fourier-series-mono-basic.wav` / `fourier-series-mono-basic.cas` |
| SG6 em blocos | `fourier-series-sg6.wav` / `fourier-series-sg6.cas` | `fourier-series-sg6-basic.wav` / `fourier-series-sg6-basic.cas` |

Na CG6, osciloscópio verde, onda do jogador amarela, onda-alvo
vermelha e grade amarela. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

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
| `fourier-series` | `$37D9` |
| `fourier-series-basic` | `$39B7` |
| `fourier-series-mono` | `$375A` |
| `fourier-series-mono-basic` | `$3938` |
| `fourier-series-sg6` | `$3534` |
| `fourier-series-sg6-basic` | `$3712` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  amplitudes/alvo, espera o ruído cruzar e roubar tempo, ajusta
  os harmônicos e entrega certo e errado de propósito, fecha a
  cota de 6 ondas pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
