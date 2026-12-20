# Puzzled — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 272 da frente ZX 81 - MC 1000. Jogo de quebra-cabeça
deslizante: um cubo 4×4 com as peças 1–9, A–F e um vazio,
embaralhadas; ordene em ordem crescente, com o vazio no canto
inferior direito, antes de estourar o limite de deslizes.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Snake and the
Eagle”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **Puzzled**, de **V Yates**;
- revista ***Sinclair Programs***, edição de **junho de 1985**;
- página **não localizada no OCR** consultado da edição — por
  isso nenhuma página é afirmada aqui;
- o corpo da edição foi conferido: o texto diz que Puzzled foi
  escrito para o **ZX-81 de 16K** por V Yates, de Mid Lothian, e
  descreve letras e números embaralhados contidos num cubo, a
  colocar na ordem crescente correta, com cursor movido pelas
  teclas 5/6/7/8 e a tecla 0 para posicionar o espaço.

Anti-duplicado: slug `puzzled`, título, autor e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia — livre (os
vizinhos `the-puzzler` e `pick-puzzle` são outros jogos). A
pasta reservada `the-snake-and-the-eagle/` foi renomeada para
`puzzled/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 4 cubos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** movem o cursor para esquerda/direita, **A/Z** para
  cima/baixo; **M** desliza a peça sob o cursor para o vazio.
  No joystick 1, as direções e o fogo fazem o mesmo.
- Se a peça estiver na mesma fileira ou coluna do vazio, toda a
  fileira/coluna entre o cursor e o vazio anda um passo
  (adaptação declarada). Cursor sobre o vazio ou fora de
  alinhamento só mostra aviso, sem gastar deslize.
- O embaralho é feito por deslizes válidos a partir do cubo
  resolvido, portanto o cubo é sempre solucionável.
- Níveis: fácil embaralha 10 deslizes com limite de 150;
  normal, 18 com limite de 120; difícil, 30 com limite de 90.
  Estourar o limite custa uma vida e conta uma falha.
- **Cota:** 2 cubos (padrão) ou 4 cubos. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cubo fechado vale 100 pontos
  mais 1 por peça certa ao fechar; cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, cubos/cota, vidas, deslizes restantes,
  peças certas (`CERTAS n/15`) e deslizes usados.

## Adaptações declaradas

- Controles do MC-1000 (O/P, A/Z, M ou joystick 1) no lugar das
  teclas 5/6/7/8 e 0 do original.
- Deslize de fileira/coluna inteira quando o cursor está
  alinhado com o vazio.
- Níveis, limite de deslizes, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente; o original é o cubo de peças
  embaralhadas a ordenar.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/puzzled.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `puzzled.wav` / `puzzled.cas` | `puzzled-basic.wav` / `puzzled-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `puzzled-mono.wav` / `puzzled-mono.cas` | `puzzled-mono-basic.wav` / `puzzled-mono-basic.cas` |
| SG6 em blocos | `puzzled-sg6.wav` / `puzzled-sg6.cas` | `puzzled-sg6-basic.wav` / `puzzled-sg6-basic.cas` |

Na CG6, peças numéricas são verdes e letras vermelhas sobre
fundo azul, com cursor em moldura amarela. Na RG6, peças pretas
com glifo branco sobre fundo branco. Na SG6, peças numéricas
verdes e letras azuis em blocos, com o glifo vazado em preto e
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas e o cursor
  antigo/novo são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `puzzled` | `$2C68` |
| `puzzled-basic` | `$2E46` |
| `puzzled-mono` | `$2C5E` |
| `puzzled-mono-basic` | `$2E3C` |
| `puzzled-sg6` | `$2E0B` |
| `puzzled-sg6-basic` | `$2FE9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade, resolve o cubo por A* (distância de Manhattan) e executa
  os deslizes pelo teclado e pelo joystick 1:
  - CG6: **75/75**;
  - RG6: **76/76** (checagem extra preto sobre branco);
  - SG6: **75/75**.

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
