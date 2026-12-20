# Death Duel — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 303 da frente ZX 81 - MC 1000. Duelo de luz estilo
Tron: sua moto de luz deixa um rastro mortal na arena, o
rival faz o mesmo, e quem bater em muro, obstáculo ou rastro
— o seu ou o dele — perde o duelo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Flea and the
Ox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a fábula
(Bugaboo, “The Flea”, é de Spectrum). Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Death Duel**, de **Igor Tavcar**, type-in **ZX81 16K**;
- revista ***Your Computer***, edição de **agosto de 1983**
  (vol. 3, nº 8), páginas **68–69**;
- o sumário da edição confere a mecânica: jogo rápido estilo
  Tron para dois jogadores, forçando o adversário nos muros
  da morte (“ZX-81 DEATH DUEL: A fast Tron-style game for two
  players perfected by Tavcar Igor in Yugoslavia”).

Anti-duplicado: slug `death-duel`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Duel, Gunfight
e High Noon, já convertidos, são outros jogos de duelo;
Tank Attack e Sea Mines, da mesma revista, também já foram
convertidos). A pasta reservada `the-flea-and-the-ox/` foi
renomeada para `death-duel/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 duelos vencidos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** gira para esquerda/direita e **A/Z** para
  cima/baixo (no joystick 1, as direções fazem o mesmo);
  meia-volta é proibida. **M** (ou fogo) segura o **turbo**:
  anda quase o dobro mais rápido e cada passo vale 10 pontos
  em vez de 5.
- Você larga à esquerda, indo para a direita; o rival larga
  à direita, indo para a esquerda, numa arena murada de
  20×10 com quatro obstáculos que mudam de posição a cada
  duelo. O rastro dos dois é permanente: bater em muro,
  obstáculo ou rastro custa uma vida; se o rival bater
  sozinho, você vence o duelo (+200 pontos); baterem os dois
  no mesmo passo — inclusive de frente um no outro — é
  empate fatal e também custa uma vida.
- O **nível** muda a velocidade e o reflexo do rival: no
  fácil ele às vezes não desvia a tempo; no difícil desvia
  sempre pelo lado com mais espaço livre.
- **Cota:** 3 duelos vencidos (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, duelos vencidos/cota e vidas; as
  linhas de informação mostram duelo e vitórias
  (`DUELO 1 VIT 0`) e o ritmo do rival (`RIVAL LENTO`).

## Adaptações declaradas

- O original era para **dois jogadores**; aqui é um jogador
  contra o rival do computador, para partida solo curta no
  padrão da frente.
- Arena 20×10 com obstáculos rotativos, turbo, níveis,
  vidas, cota 3/5, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm o duelo estilo Tron e os muros
  de rastro que matam quem bate.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/death-duel.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `death-duel.wav` / `death-duel.cas` | `death-duel-basic.wav` / `death-duel-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `death-duel-mono.wav` / `death-duel-mono.cas` | `death-duel-mono-basic.wav` / `death-duel-mono-basic.cas` |
| SG6 em blocos | `death-duel-sg6.wav` / `death-duel-sg6.cas` | `death-duel-sg6-basic.wav` / `death-duel-sg6-basic.cas` |

Na CG6, arena azul, seu rastro amarelo, rastro do rival
vermelho, muros e obstáculos verdes. Na RG6, desenhos pretos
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
| `death-duel` | `$31CB` |
| `death-duel-basic` | `$33A9` |
| `death-duel-mono` | `$3179` |
| `death-duel-mono-basic` | `$3357` |
| `death-duel-sg6` | `$3293` |
| `death-duel-sg6-basic` | `$3471` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e as posições e escolhe a direção de maior área livre
  (busca em largura) — fecha a cota de 3 duelos pelo teclado
  e vence um duelo pelo joystick 1 no nível normal, além de
  Q inerte, meia-volta proibida, turbo, pausa, cota 5 e
  derrota batendo no muro até zerar as vidas:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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
