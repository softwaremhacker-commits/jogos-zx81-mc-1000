# Star Map — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 326 da frente ZX 81 - MC 1000. No mapa do céu, as
estrelas piscam num retângulo negro e uma nova acende e apaga
entre elas: mire o telescópio e fotografe a nova enquanto ela
está acesa, antes que a nuvem roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Frogs and the
Sun”** (fábula de Esopo, Perry 314). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca, ele foi substituído por um programa ZX81 confirmado
ainda não convertido:

- **Star Map**, programa de exibição para **ZX81** de
  *Getting Acquainted with your ZX-81*, de **Tim Hartnell**
  (Interface);
- reproduzido na ***Sinclair Programs***, **maio/junho de
  1982**, **página 15** — conferido no sumário e no corpo da
  edição;
- o corpo da edição confere a mecânica original: o programa
  monta um **retângulo preto** e passa a imprimir e apagar
  **estrelas** num vazio negro, desenhando figuras na tela se
  deixado rodar por tempo suficiente.

Anti-duplicado: slug `star-map`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `cogitado-frogs-sun/` foi
renomeada para `star-map/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 novas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra o **mapa do céu** 20×9 com estrelas que
  piscam, horizonte e base do telescópio embaixo, um
  **satélite** cruzando a fileira 8 e uma **nova** que acende
  e apaga num ponto do mapa. O painel dá a dica de
  **quadrante** (NOROESTE/NORDESTE/SUDOESTE/SUDESTE), o tempo
  e os acertos; embaixo, as coordenadas da mira e se a nova
  está acesa ou apagada.
- **O/P** e **A/Z** movem a mira do telescópio e **M** (ou
  fogo) fotografa. No joystick 1, as direções e o fogo fazem o
  mesmo. A foto só vale com a mira sobre a nova **e ela
  acesa**: fotografar o céu vazio ou a nova apagada, ou deixar
  o tempo acabar, custa uma vida.
- **Nível fácil:** nova acesa por mais tempo, 30 s por nova.
  **Normal:** pisca médio, 25 s. **Difícil:** acende e apaga
  rápido, 20 s.
- Fotografar certo vale **50 + 25 por nível + segundos
  restantes**.
- A **nuvem** cruza o topo de tempos em tempos (aviso “NUVEM
  VEM!”); se chegar ao fim antes da sua foto, rouba **5 s** do
  relógio.
- **Cota:** 6 novas (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, novas/cota e vidas, o quadrante da
  nova e o tempo com os acertos (`TEMPO 25 AC 2`).

## Adaptações declaradas

- O original é um programa de exibição, sem jogo: aqui o
  retângulo de estrelas que piscam vira a caçada fotográfica —
  achar a nova que pisca entre as estrelas do mapa e
  fotografá-la acesa, com dica de quadrante. Céu, estrelas,
  nova, mira, satélite, nuvem e horizonte são desenhos
  próprios.
- O piscar da nova por nível, a nuvem que rouba tempo, o
  relógio por nova, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/star-map.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-map.wav` / `star-map.cas` | `star-map-basic.wav` / `star-map-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-map-mono.wav` / `star-map-mono.cas` | `star-map-mono-basic.wav` / `star-map-mono-basic.cas` |
| SG6 em blocos | `star-map-sg6.wav` / `star-map-sg6.cas` | `star-map-sg6-basic.wav` / `star-map-sg6-basic.cas` |

Na CG6, céu azul, estrelas amarelas, nova vermelha, mira,
satélite, nuvem e horizonte verdes. Na RG6, desenhos pretos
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
| `star-map` | `$3589` |
| `star-map-basic` | `$3767` |
| `star-map-mono` | `$350A` |
| `star-map-mono-basic` | `$36E8` |
| `star-map-sg6` | `$32E4` |
| `star-map-sg6-basic` | `$34C2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  mira/nova, espera a nuvem cruzar e roubar tempo, fotografa
  certo e errado de propósito, fecha a cota de 6 novas pelo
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
