# The Circle Game — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 338 da frente ZX 81 - MC 1000. Copie o círculo
modelo para o seu lado da tela ajustando raio e centro,
antes que o tempo acabe — e cuidado: nos níveis altos o
modelo muda sozinho, como um círculo que não para de ser
redesenhado.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **The Circle Game**, de **Harry Doakes**, type-in para
  **ZX81/TS1000**;
- revista ***SYNC***, volume 4, número 2, edição de
  **março/abril de 1984**, páginas **46–54**;
- o corpo da edição confere: é um artigo de código de
  máquina que ensina a desenhar um círculo na tela do
  ZX81/TS1000, com raio **R** e centro **(S,T)**, pelo
  método de Marvin Minsky (`X=X-Y/32`, `Y=Y+X/32`) em
  aritmética de ponto fixo, sem SIN/COS.

Anti-duplicado: slug `circle-game`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por serem Spectrum no corpo das edições,
embora livres nos sumários: Weights e Thirst
(*Sinclair Programs*, maio de 1984, pp. 60–61) e
Dinosaur Muncher (*Sinclair Programs*, julho de 1984,
p. 38). A pasta reservada `cogitado-man-dog/` foi
renomeada para `circle-game/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 círculos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **modelo** fica à esquerda e a sua **cópia** à direita,
  cada um com o anel do círculo, os eixos e o centro
  marcados. **O/P** escolhe o parâmetro — **raio**,
  **centro X** ou **centro Y** (o marcador no topo pisca
  na coluna do parâmetro, dos dois lados) —, **A/Z**
  ajusta o valor entre 5 posições e **M** (ou fogo)
  confere. No joystick 1, as direções e o fogo fazem o
  mesmo. A cópia começa sempre no meio: raio 4, centro
  (0,0).
- Conferir com os 3 parâmetros certos fecha o círculo:
  **100 pontos**, mais **2 por segundo** restante e **20
  por conferência** que sobrou. Cada parâmetro certo novo
  rende **10 pontos** na conferência.
- Conferência errada mostra quantos parâmetros estão
  certos, custa **5 segundos** e gasta uma conferência.
  Sem conferências, ou com o tempo esgotado, perde-se uma
  vida.
- **Nível (A):** fácil tem modelo perto do meio, **75 s**
  e **5 conferências**; normal, raio em toda a faixa,
  **60 s** e **4 conferências**; difícil, raio e centro
  em toda a faixa, **45 s** e **3 conferências**. No
  normal e no difícil o modelo muda um parâmetro sozinho
  a cada **30 s** / **20 s**, com o aviso “MODELO
  MUDOU!”.
- **Cota:** 6 círculos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, círculos/cota e vidas; as
  linhas de informação mostram tempo e conferências
  restantes (`TEMPO 68 CONF 4`) e a mensagem mostra o
  parâmetro e o valor escolhidos (`CENTRO X -1`).

## Adaptações declaradas

- O artigo original, que desenha um círculo por código de
  máquina, virou jogo de copiar o círculo modelo
  ajustando raio e centro X/Y em 5 posições cada, com
  eixos e centro marcados, faixas, tempo e conferências
  por nível, modelo que muda sozinho no normal/difícil,
  cota de 6/10 círculos, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm o círculo definido por raio e centro e
  o desenho ponto a ponto do anel. Na grade 20×10 da
  cena, o anel sai oval conforme a proporção da célula
  de cada versão.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/circle-game.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `circle-game.wav` / `circle-game.cas` | `circle-game-basic.wav` / `circle-game-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `circle-game-mono.wav` / `circle-game-mono.cas` | `circle-game-mono-basic.wav` / `circle-game-mono-basic.cas` |
| SG6 em blocos | `circle-game-sg6.wav` / `circle-game-sg6.cas` | `circle-game-sg6-basic.wav` / `circle-game-sg6-basic.cas` |

Na CG6, fundo azul, anéis vermelhos, eixos amarelos,
centro verde e textos amarelos e vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: os círculos só são recalculados
  quando um parâmetro, o marcador ou o impacto mudam, e
  só as células alteradas da cena 20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `circle-game` | `$3357` |
| `circle-game-basic` | `$3535` |
| `circle-game-mono` | `$3349` |
| `circle-game-mono-basic` | `$3527` |
| `circle-game-sg6` | `$3397` |
| `circle-game-sg6-basic` | `$3575` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  modelo e cópia, ajusta cada parâmetro até igualar e
  confere — fecha a cota de 6 círculos pelo teclado e um
  círculo pelo joystick 1, além de conferência errada com
  custo de 5 s, metade da cota com vida extra, pausa,
  cota 10, tempo esgotado no difícil e derrota sem
  conferências:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
