# Death Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 296 da frente ZX 81 - MC 1000. O labirinto da
morte se ergue com paredes verticais de tijolos, tochas,
caveiras e um morcego no topo: você entra pela esquerda e
precisa achar as passagens até a porta da saída, à direita,
antes que o relógio acabe — batendo na parede, pontos e
tempo despencam; batendo na borda, a travessia termina.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Two Goats”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **Death Maze**, primeiro programa de ***49 Explosive
  Games for the ZX81***, editado por **Tim Hartnell**
  (Interface, **1981**): o ZX81 gera um labirinto, o jogador
  (o sinal `$`) começa do lado esquerdo e deve chegar ao
  direito o mais rápido possível, com as teclas de subir,
  descer e ir para a direita; o placar cai sem parar, bater
  numa linha preta derruba o placar dramaticamente e bater
  em qualquer borda — menos a da direita — encerra a rodada
  na hora. Há recorde (`BEST SO FAR`).

Anti-duplicado: slug `death-maze`, título e fonte
livro+ano foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. *Maze*, *Maze Dash*,
*Maze Escape*, *ZX Maze* e *Maze of Death* são outros
programas, sem colisão de título, slug ou fonte. A pasta
reservada `the-two-goats/` foi renomeada para
`death-maze/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 travessias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O labirinto ocupa 20×10 casas: você entra na coluna 1, a
  porta da saída fica no corredor da coluna 19 e nove
  paredes verticais de tijolos, nas colunas pares, têm
  passagens em fileiras sorteadas. Tochas, caveiras, o
  morcego passeando e o histórico das travessias ficam no
  topo; os corações das vidas, embaixo.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo, casa a casa (no joystick 1, as direções fazem
  o mesmo). Recuar é liberado.
- No **fácil**, cada parede tem **2 passagens** e a
  travessia tem **30 s** de relógio; no **normal**, **1
  passagem** e **24 s**; no **difícil**, **1 passagem** e
  **16 s**.
- Avançar a uma coluna nova vale **5 pontos**; cada uma das
  **3 gemas** escondidas no labirinto vale **25**. Chegar à
  saída vale **50 + tempo restante/15 + 20 por nível**.
- **Bater na parede** derruba o placar e o relógio, como no
  original: **−20 pontos e −2 s**, sem atravessar.
  **Bater na borda** (cima, baixo ou esquerda) encerra a
  travessia e custa uma vida, também como no original.
  Deixar o relógio esgotar custa uma vida.
- **Cota:** 4 travessias (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, travessias/cota e vidas, a
  travessia atual, o tempo com as gemas (`T28 GEMAS 1`) e a
  posição (`COL 7 LIN 3`).

## Adaptações declaradas

- Do original vêm o labirinto gerado com paredes verticais
  e passagens, a partida à esquerda e a chegada à direita,
  a queda dramática ao bater na parede, o encerramento da
  rodada ao bater na borda e o recorde.
- O placar que caía sem parar virou relógio por travessia
  (com bônus pelo tempo restante); a parede ficou sólida —
  a batida derruba pontos e relógio sem atravessar, em vez
  de cruzar a linha perdendo placar; a borda que encerrava
  a rodada passou a custar uma vida. Recuar para a
  esquerda, proibido no original (só subir, descer e
  direita), foi liberado.
- Gemas, pontos por coluna nova, passagens por nível,
  histórico das travessias, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/death-maze.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `death-maze.wav` / `death-maze.cas` | `death-maze-basic.wav` / `death-maze-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `death-maze-mono.wav` / `death-maze-mono.cas` | `death-maze-mono-basic.wav` / `death-maze-mono-basic.cas` |
| SG6 em blocos | `death-maze-sg6.wav` / `death-maze-sg6.cas` | `death-maze-sg6-basic.wav` / `death-maze-sg6-basic.cas` |

Na CG6, fundo azul, paredes vermelhas, aventureiro e gemas
amarelos e saída verde. Na RG6, cena preta sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; escrita na grade por `set_cell()` em
  passos simples, evitando o padrão `grid[y*20+x]` direto,
  que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `death-maze` | `$3D01` |
| `death-maze-basic` | `$3EDF` |
| `death-maze-mono` | `$3C51` |
| `death-maze-mono-basic` | `$3E2F` |
| `death-maze-sg6` | `$37B4` |
| `death-maze-sg6-basic` | `$3992` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e acha o caminho até a saída (busca em largura),
  bate na parede conferindo evento e queda do relógio,
  fecha a cota de 4 travessias pelo teclado (com vida extra
  na metade e histórico na cena), morre na borda, deixa o
  tempo esgotar no difícil, além de pausa, cota 6, nível
  normal e travessia e derrota pelo joystick 1:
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
