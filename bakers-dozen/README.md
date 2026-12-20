# Baker's Dozen — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 302 da frente ZX 81 - MC 1000. Tabuleiro de trilha
com 24 pontos e 16 linhas: você e a CPU põem 12 peças cada,
alternando, e quem fechar o primeiro trinco — três peças em
linha — leva a partida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Elephant and the
Whale”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Baker's Dozen**, de **Tim Hartnell**, no livro
  ***Getting Acquainted With Your ZX81*** (Creative Computing
  Press, 1982), páginas **86–88**;
- o corpo da edição confere a mecânica: o ZX81 joga forte e
  atacando, num jogo baseado em Nine Men's Morris (trilha) e
  noughts and crosses; cada lado tem 12 peças, postas
  alternando no tabuleiro de trilha, e o objetivo é fazer
  três peças em linha ao longo de qualquer das linhas do
  diagrama; o programa tinha opção de o jogador ou o ZX81
  começar.

Anti-duplicado: slug `bakers-dozen`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. Candidatos descartados do mesmo
livro: Swarm-Storm (variante em gráficos inversos de
Swarm/Star-Burst, já convertidos), Moon Lander (colide com o
Moonlander já convertido) e Zombie (colide com Zombies). A
pasta reservada `the-elephant-and-the-whale/` foi renomeada
para `bakers-dozen/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o cursor pela grade 7×7 do tabuleiro e
  **M** (ou fogo) põe a peça no ponto livre sob o cursor. No
  joystick 1, as direções e o fogo fazem o mesmo. Ponto fora
  do tabuleiro ou já ocupado é recusado com aviso.
- Suas peças são os quadrados cheios; as da CPU, quadrados
  vazados, com um marcador na última peça posta por ela. O
  trinco vencedor acende na cor contrária.
- Cada lado põe no máximo **12 peças** por partida. Fechar
  três em linha vence a partida na hora; tabuleiro cheio sem
  trinco é **empate** e a partida se repete (+50 pontos).
- **Quem começa alterna** a cada partida; no nível difícil, a
  CPU começa a primeira. No **fácil**, a CPU joga quase ao
  acaso; no **normal**, ela fecha trinco, bloqueia o seu e
  arma ameaças; no **difícil**, também arma e defende garfos
  (duas ameaças ao mesmo tempo).
- Pontos: 10 por peça posta, +30 por bloquear uma ameaça da
  CPU, +20 por ameaça armada e 500 mais 20 por peça não usada
  ao vencer a partida.
- **Cota:** 2 partidas vencidas (padrão) ou 3. São 3 vidas;
  perder uma partida custa uma vida, e na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; a linha de
  informação mostra a partida e as peças postas de cada lado
  (`PARTIDA 1 2/2`), e a seguinte diz de quem é a vez.

## Adaptações declaradas

- A opção original de escolher quem começa virou alternância
  automática a cada partida, com a CPU começando a primeira
  no nível difícil.
- Cursor na grade 7×7, níveis de CPU, cota de partidas,
  vidas, empate que repete, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta. Do original vêm o
  tabuleiro de trilha, as 12 peças de cada lado postas
  alternando e a vitória pelo primeiro trinco.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bakers-dozen.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bakers-dozen.wav` / `bakers-dozen.cas` | `bakers-dozen-basic.wav` / `bakers-dozen-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bakers-dozen-mono.wav` / `bakers-dozen-mono.cas` | `bakers-dozen-mono-basic.wav` / `bakers-dozen-mono-basic.cas` |
| SG6 em blocos | `bakers-dozen-sg6.wav` / `bakers-dozen-sg6.cas` | `bakers-dozen-sg6-basic.wav` / `bakers-dozen-sg6-basic.cas` |

Na CG6, fundo azul, linhas do tabuleiro verdes, suas peças e
textos amarelos, peças da CPU e cursor vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: cursor, peça posta e linhas são
  redesenhados pontualmente, sem redesenhar a cena toda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bakers-dozen` | `$365C` |
| `bakers-dozen-basic` | `$383A` |
| `bakers-dozen-mono` | `$368E` |
| `bakers-dozen-mono-basic` | `$386C` |
| `bakers-dozen-sg6` | `$36A7` |
| `bakers-dozen-sg6-basic` | `$3885` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  tabuleiro e escolhe a melhor jogada (trinco, bloqueio,
  garfo, ameaça) — fecha a cota de 2 partidas pelo teclado e
  uma partida pelo joystick 1, além de ponto inválido/ocupado,
  resposta da CPU, pausa, cota 3 e derrota jogando de
  propósito as piores peças contra a CPU difícil:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
