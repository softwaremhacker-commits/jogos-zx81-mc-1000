# Smash and Grab — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 318 da frente ZX 81 - MC 1000. Dirija pela arena
cheia de obstáculos pegando as libras: o veículo só anda em
círculo ou em tangente reta, e cada folha limpa dobra os
obstáculos da seguinte.

## Origem e troca declarada

O cogitado reservado da sequência era **“The She-Goats and
the Goatherd”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Smash and Grab**, type-in **ZX81 16K** de **Peter Wylie**,
  de Christchurch, Dorset;
- revista ***Sinclair User***, **nº 8, novembro de 1982**,
  página **44** (seção Program Printout);
- o corpo da edição confere a mecânica: arena cheia de
  obstáculos, pontos por cada libra (£) atingida e uma das
  cinco vidas perdida a cada colisão; o veículo só viaja em
  círculos ou em tangentes, conforme a tecla 5 ou 8 esteja
  apertada; limpar todas as libras de uma folha permite jogar
  de novo com o dobro de obstáculos; há rotina de nome e
  recorde.

Anti-duplicado: slug `smash-and-grab`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Star Smash,
Bombsmash e Moneygrabber são outros jogos, já convertidos).
A pasta reservada `cogitado-she-goats/` foi renomeada para
`smash-and-grab/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 folhas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O veículo anda sozinho em **8 direções**. **Sem fogo, ele
  gira** 45° a cada passo, desenhando um círculo; segurando
  **M** (ou o fogo do joystick 1) ele segue **reto, em
  tangente**. **O/P** (ou A/Z; no joystick, esquerda/direita)
  escolhem o sentido do giro.
- Pegue todas as **libras** da folha: cada uma vale **100
  pontos** e limpar a folha vale **250**. A folha seguinte
  tem o **dobro de obstáculos** (teto de 24), como no
  original.
- Bater num bloco ou na parede custa uma das **5 vidas** (como
  no original) e o veículo volta ao ponto de saída, com as
  libras já pegas mantidas.
- **Nível (A):** fácil, 5 libras e 6 blocos, devagar; normal,
  6 libras e 8 blocos; difícil, 7 libras e 10 blocos, rápido.
- **Cota:** 2 folhas (padrão) ou 3. Na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, folhas/cota e vidas; a segunda
  linha mostra a folha e as libras pegas (`FOLHA1 MOEDA 1/5`).

## Adaptações declaradas

- Arena de 20×10 casas e 8 direções; o círculo/tangente das
  teclas 5/8 do original virou: sem fogo gira 45° por passo
  no sentido escolhido, com M/fogo segue reto em tangente, e
  O/P mudam o sentido do giro.
- Libras por nível (5/6/7) valendo 100 pontos, blocos
  iniciais por nível (6/8/10) dobrando a cada folha com teto
  de 24, folha limpa valendo 250, cota de 2/3 folhas, níveis,
  vida extra na metade e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm a arena com
  obstáculos, as libras, as 5 vidas, a colisão que perde vida,
  o andar só em círculo ou tangente e o dobro de obstáculos a
  cada folha limpa.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/smash-and-grab.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `smash-and-grab.wav` / `smash-and-grab.cas` | `smash-and-grab-basic.wav` / `smash-and-grab-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `smash-and-grab-mono.wav` / `smash-and-grab-mono.cas` | `smash-and-grab-mono-basic.wav` / `smash-and-grab-mono-basic.cas` |
| SG6 em blocos | `smash-and-grab-sg6.wav` / `smash-and-grab-sg6.cas` | `smash-and-grab-sg6-basic.wav` / `smash-and-grab-sg6-basic.cas` |

Na CG6, arena azul, libras e textos amarelos, blocos
vermelhos e veículo verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `smash-and-grab` | `$3083` |
| `smash-and-grab-basic` | `$3261` |
| `smash-and-grab-mono` | `$3068` |
| `smash-and-grab-mono-basic` | `$3246` |
| `smash-and-grab-sg6` | `$303B` |
| `smash-and-grab-sg6-basic` | `$3219` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade da memória e busca o caminho até a libra mais perto
  no espaço (posição, direção), só aceitando libra em estado
  que sobrevive sem bater (poda de becos sem saída) — fecha a
  cota de 2 folhas pelo teclado (com os blocos dobrando de 6
  para 12 na segunda folha) e uma folha pelo joystick 1, além
  de pausa, cota 3, níveis normal/difícil e derrota batendo
  em tangente até zerar as 5 vidas:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
