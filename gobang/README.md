# Gobang — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 274 da frente ZX 81 - MC 1000. Jogo de tabuleiro
chinês: em um tabuleiro 9×9, o jogador (pedras O) e o
computador (pedras X) alternam pedras nas interseções; quem
fizer uma linha de cinco pedras — horizontal, vertical ou
diagonal — vence a partida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Vain Crow”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Gobang**, de **A. N. Morton**;
- revista ***ZX Computing***, edição de **dezembro de
  1984/janeiro de 1985**, página **132**;
- o corpo da edição foi conferido: jogo de tabuleiro para
  ZX81 (“ZX81 BOARD GAME”), cinco pedras em linha na
  diagonal, vertical ou horizontal, tabuleiro 9×9 com
  coordenadas, o computador sempre começa com um X no
  centro, o jogador põe O, e há três níveis de jogo. Não é
  type-in de Spectrum — sumário e corpo dizem ZX81 (o
  “Card Gambit” da *Sinclair Programs* de dezembro de 1983,
  cogitado antes, é do Spectrum 48K e foi evitado).

Anti-duplicado: slug `gobang`, título, autor e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livre. A pasta reservada `the-vain-crow/` foi
renomeada para `gobang/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  a força da CPU), **B** alterna a cota (2 ou 3 partidas
  vencidas), **H** abre a ajuda e **ENTER** começa no
  teclado. Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- **O/P** e **A/Z** movem o cursor pelo tabuleiro 9×9;
  **M** (ou fogo) põe a pedra O na casa livre. No joystick
  1, as direções e o fogo fazem o mesmo. A CPU responde com
  um X após uma breve pausa.
- A CPU começa cada partida no centro, como no original.
  Cinco em linha vence a partida (**+200**); cada pedra do
  jogador vale **+5**; empate com o tabuleiro cheio vale
  **+50** e a partida se repete.
- Níveis: no fácil a CPU joga muitas vezes ao acaso perto
  das pedras; no normal bloqueia e ataca com algum ruído;
  no difícil avalia ataque e defesa pelas ameaças de 2, 3
  e 4 pedras.
- **Cota:** 2 partidas vencidas (padrão) ou 3. São 3 vidas
  — perder uma partida custa uma vida; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas vencidas/cota, vidas e
  pedras X da CPU, além da partida atual, das pedras O e
  da barra de casas livres.

## Adaptações declaradas

- Cursor com O/P A/Z e M/fogo no lugar das coordenadas
  digitadas do original.
- A CPU é uma avaliação própria de ameaças (ataque e
  defesa por linhas de 2 a 5), não o código da listagem;
  no fácil ela erra de propósito, como acréscimo do padrão
  da frente.
- Vidas, cota, pontos, bônus e empate com repetição são
  acréscimos do padrão da frente; o original é a partida
  avulsa de cinco em linha em três níveis.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/gobang.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `gobang.wav` / `gobang.cas` | `gobang-basic.wav` / `gobang-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `gobang-mono.wav` / `gobang-mono.cas` | `gobang-mono-basic.wav` / `gobang-mono-basic.cas` |
| SG6 em blocos | `gobang-sg6.wav` / `gobang-sg6.cas` | `gobang-sg6-basic.wav` / `gobang-sg6-basic.cas` |

Na CG6, tabuleiro azul com linhas amarelas, pedras O
amarelas, X vermelhos e cursor verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, linhas azuis, O amarelo
e X vermelho em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do
  tabuleiro 9×9 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `gobang` | `$37A7` |
| `gobang-basic` | `$3985` |
| `gobang-mono` | `$3782` |
| `gobang-mono-basic` | `$3960` |
| `gobang-sg6` | `$38C2` |
| `gobang-sg6-basic` | `$3AA0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  tabuleiro, avalia ataque/defesa e vence a cota de 2
  partidas no fácil pelo teclado, põe pedra pelo joystick 1
  no normal e perde as 3 vidas jogando mal contra o difícil,
  além de pausa, cota 3 e Q inerte:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
