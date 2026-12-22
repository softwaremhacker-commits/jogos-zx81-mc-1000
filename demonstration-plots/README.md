# Demonstration Plots — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 327 da frente ZX 81 - MC 1000. No papel
quadriculado, a curva seno ou espiral está plotada em pontos
e um ponto vermelho acende e apaga sobre ela: mova a caneta
do plotter e plote o ponto enquanto ele está aceso, antes
que o borrão roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jackdaw and the
Doves”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca, ele foi substituído por um programa ZX81 confirmado
ainda não convertido:

- **Demonstration Plots**, type-in para **ZX81** na
  ***Sinclair Programs***, **maio/junho de 1982**, **página
  28** — conferido no sumário e no corpo da edição;
- o corpo da edição confere a mecânica original: o programa
  pode criar um programa de demonstração eficaz usando as
  **funções extras disponíveis no ZX-81**, com **espirais e
  senos** plotados, para rodar em **modo lento (SLOW)** se
  houver memória suficiente.

Anti-duplicado: slug `demonstration-plots`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `cogitado-jackdaw-doves/` foi
renomeada para `demonstration-plots/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pontos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra o **papel quadriculado** 20×9 com a
  curva plotada em pontos — **seno** numa rodada, **espiral**
  na seguinte —, eixo e origem embaixo, uma **borracha**
  cruzando a fileira 8 e um **ponto-alvo** que acende e apaga
  sobre a curva. O painel dá o nome da curva
  (`CURVA SENO`/`CURVA ESPIRAL`), o tempo e os acertos;
  embaixo, as coordenadas da caneta e se o ponto está aceso
  ou apagado.
- **O/P** e **A/Z** movem a caneta do plotter e **M** (ou
  fogo) plota. No joystick 1, as direções e o fogo fazem o
  mesmo. A plotagem só vale com a caneta sobre o ponto **e
  ele aceso**: plotar fora da curva ou com o ponto apagado,
  ou deixar o tempo acabar, custa uma vida.
- **Nível fácil:** ponto aceso por mais tempo, 30 s por
  ponto. **Normal:** pisca médio, 25 s. **Difícil:** acende e
  apaga rápido, 20 s.
- Plotar certo vale **50 + 25 por nível + segundos
  restantes**.
- O **borrão** cruza o topo de tempos em tempos (aviso
  “BORRAO VEM!”); se chegar ao fim antes da sua plotagem,
  rouba **5 s** do relógio.
- **Cota:** 6 pontos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o nome da
  curva e o tempo com os acertos (`TEMPO 25 AC 2`).

## Adaptações declaradas

- O original é um programa de demonstração, sem jogo: aqui
  as espirais e senos plotados viram a caçada ao ponto —
  achar o ponto que pisca sobre a curva seno ou espiral e
  plotá-lo aceso, com dica do nome da curva. Papel, curva,
  ponto, caneta, borracha, borrão e eixo são desenhos
  próprios.
- O piscar do ponto por nível, o borrão que rouba tempo, o
  relógio por ponto, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/demonstration-plots.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `demonstration-plots.wav` / `demonstration-plots.cas` | `demonstration-plots-basic.wav` / `demonstration-plots-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `demonstration-plots-mono.wav` / `demonstration-plots-mono.cas` | `demonstration-plots-mono-basic.wav` / `demonstration-plots-mono-basic.cas` |
| SG6 em blocos | `demonstration-plots-sg6.wav` / `demonstration-plots-sg6.cas` | `demonstration-plots-sg6-basic.wav` / `demonstration-plots-sg6-basic.cas` |

Na CG6, papel azul, curva amarela, ponto vermelho, caneta,
borracha, borrão e eixo verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `demonstration-plots` | `$3644` |
| `demonstration-plots-basic` | `$3822` |
| `demonstration-plots-mono` | `$35C5` |
| `demonstration-plots-mono-basic` | `$37A3` |
| `demonstration-plots-sg6` | `$339F` |
| `demonstration-plots-sg6-basic` | `$357D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  caneta/ponto, espera o borrão cruzar e roubar tempo, plota
  certo e errado de propósito, fecha a cota de 6 pontos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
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
