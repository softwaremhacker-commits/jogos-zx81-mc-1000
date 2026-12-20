# Standard Deviation — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 287 da frente ZX 81 - MC 1000. Quatro pontos de
dados em barras, dois abaixo e dois acima da média: escolha
entre quatro cartões o desvio padrão certo — cuidado com o
cartão que traz a variância.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Frog and the
Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Standard Deviation**, programa para **ZX81 1K** de
  ***The ZX81 Pocket Book***, de **Trevor Toms**, **Phipps
  Associates**, **1981**, **p. 70** (sumário e corpo do livro;
  calcula o desvio padrão de pontos de dados digitados, fita
  “STDDEV”).

Anti-duplicado: slug `standard-deviation`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `the-frog-and-the-lion/` foi
renomeada para `standard-deviation/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 amostras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada amostra tem **4 pontos**: dois abaixo e dois acima da
  média, todos à mesma distância dela — essa distância é o
  **desvio padrão**. **O/P** move o cursor entre os quatro
  cartões e **M** (ou fogo, ou **A**/cima) escolhe o cartão.
  Os distratores são o desvio ±1 e a **variância** (o desvio
  ao quadrado).
- **Nível fácil:** valores e média à vista, 45 s por amostra.
  **Normal:** média oculta, 35 s. **Difícil:** amostra oculta
  (só as barras, sem rótulos), valores maiores, 25 s.
- **Z** (ou baixo) revela a média, custando **5 s**.
- Escolher certo vale **50 + 25 por nível + segundos
  restantes**; escolher errado ou deixar o tempo acabar custa
  uma vida.
- O **ponto fora** cruza o fio de cima de tempos em tempos
  (aviso “PONTO FORA VEM!”); se chegar ao fim antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 amostras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, amostras/cota e vidas, os dados, a
  média (quando o nível permite) e o tempo.

## Adaptações declaradas

- Do original vêm o tema e o cálculo do desvio padrão de
  pontos de dados; a amostra em barras com desvio inteiro, os
  cartões de escolha com distrator de variância, o ponto fora
  que rouba tempo, a dica da média, o relógio por amostra,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente, com desenhos próprios.
- Controles do MC-1000 (O/P, M, A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/standard-deviation.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `standard-deviation.wav` / `standard-deviation.cas` | `standard-deviation-basic.wav` / `standard-deviation-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `standard-deviation-mono.wav` / `standard-deviation-mono.cas` | `standard-deviation-mono-basic.wav` / `standard-deviation-mono-basic.cas` |
| SG6 em blocos | `standard-deviation-sg6.wav` / `standard-deviation-sg6.cas` | `standard-deviation-sg6-basic.wav` / `standard-deviation-sg6-basic.cas` |

Na CG6, fundo azul, barras amarelas, cartões verdes (o do
cursor, amarelo) e ponto fora vermelho. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `standard-deviation` | `$342D` |
| `standard-deviation-basic` | `$360B` |
| `standard-deviation-mono` | `$340F` |
| `standard-deviation-mono-basic` | `$35ED` |
| `standard-deviation-sg6` | `$32E2` |
| `standard-deviation-sg6-basic` | `$34C0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o ponto fora cruzar e roubar
  tempo, responde certo e errado de propósito, fecha a cota
  de 6 amostras pelo teclado, além de pausa, cota 10, acerto
  no nível normal, tempo esgotado no difícil e derrota pelo
  joystick 1:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
