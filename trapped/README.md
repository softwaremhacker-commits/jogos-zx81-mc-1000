# Trapped — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 362 da frente ZX 81 - MC 1000. Atravesse um
labirinto sem volta: só direita, sobe e desce. Chegue à
saída na coluna da direita antes que o tempo acabe — e
sem ficar encurralado entre os muros.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pig and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Trapped**, type-in **ZX81 1K** de **Adam Waring**;
- revista ***ZX Computing***, edição de
  **dezembro de 1982/janeiro de 1983**, página **118**,
  na seção “Squeezing it all into 1K”;
- o corpo da edição confere a mecânica: o jogo segue o
  tema do labirinto com uma diferença — é impossível
  vencer, só fazer o melhor possível; a ideia é navegar o
  asterisco pelo labirinto e ir o mais à direita possível;
  as teclas 6, 7 e 8 mandam para baixo, para cima e para
  a direita, e a esquerda foi omitida porque na prática
  nunca era usada.

Anti-duplicado: slug `trapped`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-pig-cat/` foi renomeada para
`trapped/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **P** anda para a direita, **A/Z** sobe/desce — ou as
  direções do joystick 1. **M** (ou fogo) mostra a dica
  “SAIDA A DIREITA”. A esquerda é inerte, sem volta, como
  no original; **Q** também é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O labirinto de **20×10** é sorteado a cada fuga, sempre
  com um caminho garantido da entrada (à esquerda) até a
  **saída na coluna da direita**. Passo à direita vale 5
  pontos, sobe/desce vale 1 e cada **estrela** no caminho
  vale 10.
- Ficar **encurralado** (sem direita, sobe nem desce
  livres) ou deixar o **tempo** acabar custa uma vida.
  Chegar à saída fecha uma fuga: **200 pontos mais 2 por
  segundo restante**.
- **Nível:** fácil tem muros mais ralos e 40 segundos por
  fuga; normal, 30 segundos; difícil, muros mais densos
  e 20 segundos.
- **Cota:** 3 fugas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, fugas/cota e vidas; as linhas
  de informação mostram a fuga e o tempo restante e as
  estrelas colhidas.

## Adaptações declaradas

- O original é impossível de vencer — só ir o mais à
  direita possível. Aqui, chegar à saída fecha uma fuga,
  com cota de 3/5 fugas, níveis, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
- Do original vêm o labirinto, o avanço só para a
  direita/sobe/desce e a esquerda omitida. São acréscimos
  declarados o caminho garantido sorteado, a saída, as
  estrelas, o tempo por nível e a derrota por ficar
  encurralado.
- Controles do MC-1000 (P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/trapped.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `trapped.wav` / `trapped.cas` | `trapped-basic.wav` / `trapped-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `trapped-mono.wav` / `trapped-mono.cas` | `trapped-mono-basic.wav` / `trapped-mono-basic.cas` |
| SG6 em blocos | `trapped-sg6.wav` / `trapped-sg6.cas` | `trapped-sg6-basic.wav` / `trapped-sg6-basic.cas` |

Na CG6, fundo azul, muros vermelhos, jogador e saída
amarelos e estrelas verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `trapped` | `$3123` |
| `trapped-basic` | `$3301` |
| `trapped-mono` | `$3106` |
| `trapped-mono-basic` | `$32E4` |
| `trapped-sg6` | `$3183` |
| `trapped-sg6-basic` | `$3361` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a grade e traça o caminho por busca em largura sem
  volta (só direita/sobe/desce) — fecha a cota de 3 fugas
  pelo teclado e uma fuga pelo joystick 1, além de Q e
  esquerda inertes, dica do fogo, pausa, cota 5 e derrota
  por tempo esgotado:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
