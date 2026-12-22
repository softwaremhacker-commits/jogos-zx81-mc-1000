# Corner Checkers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 350 da frente ZX 81 - MC 1000. Corrida de
peças ao canto oposto: leve suas 4 peças amarelas do
canto de baixo/esquerda ao canto vermelho de
cima/direita antes que a CPU faça o caminho inverso —
passo ou salto, e salto encadeia.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Calf and
the Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Corner Checkers**, type-in **ZX81** de
  **Tim Hartnell**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1982**, página **48** (artigo
  *Programming Your Computer for Board Games*; o índice
  de type-ins da revista marca o programa para ZX81 e
  Spectrum).

Anti-duplicado: slug `corner-checkers`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Calculating
VAT e Instalment Payments, da mesma edição, não foram
usados). A pasta reservada `cogitado-calf-lion/` foi
renomeada para `corner-checkers/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do gênero
(corrida de peças ao canto oposto, no espírito das
damas de canto/Halma), com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o cursor para esquerda/direita e **A/Z**
  para cima/baixo (ou direções do joystick 1), dentro do
  tabuleiro 8×8. **M** (ou fogo) **pega** a peça amarela
  sob o cursor e **solta** no destino: casa vizinha vazia
  (passo, em qualquer das 8 direções) ou casa vazia além
  de uma peça qualquer (salto). Depois de um salto, se
  houver outro salto possível, a peça continua na mão:
  salte de novo ou aperte **M** sobre ela para encerrar
  a vez. Destino inválido é recusado sem gastar a vez.
- A cada vez sua, a **CPU** move uma peça vermelha em
  direção ao seu canto. Vence a partida quem primeiro
  puser as **4 peças no canto oposto 2×2**; se a CPU
  chegar antes — ou se você estourar o **limite de
  vezes** da partida —, perde uma vida e a partida
  recomeça.
- **Pontos:** passo vale 10, salto 20, mais 5 por casa
  de avanço rumo ao canto; peça que entra no canto vale
  50; vencer a partida vale 150 mais 2 por vez que
  sobrou do limite.
- **Nível:** no fácil a CPU escolhe o avanço mais lento
  e o limite é de 60 vezes; no normal ela escolhe o
  melhor avanço (limite 45); no difícil, o melhor avanço
  e **encadeia saltos** como você (limite 35).
- **Cota:** 2 partidas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; as
  linhas de informação mostram peças em casa dos dois
  lados (`CASA 1/4 CPU 0`) e vezes usadas e limite
  (`VEZ 12 LIM 45`).

## Adaptações declaradas

- Tabuleiro 8×8 com 4 peças por lado nos cantos 2×2,
  CPU solo com três níveis de esperteza, limite de vezes
  por partida, pontos, vidas e cota de 2/3 partidas —
  acréscimos do padrão da frente para partida solo
  curta. Do gênero vêm a corrida ao canto oposto, o
  passo e o salto em 8 direções e o salto encadeado.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no
  lugar das teclas do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/corner-checkers.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `corner-checkers.wav` / `corner-checkers.cas` | `corner-checkers-basic.wav` / `corner-checkers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `corner-checkers-mono.wav` / `corner-checkers-mono.cas` | `corner-checkers-mono-basic.wav` / `corner-checkers-mono-basic.cas` |
| SG6 em blocos | `corner-checkers-sg6.wav` / `corner-checkers-sg6.cas` | `corner-checkers-sg6-basic.wav` / `corner-checkers-sg6-basic.cas` |

Na CG6, campo verde com casas pares azuis, suas peças e
textos amarelos, peças da CPU vermelhas. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- Direções calculadas sem array: elemento de array
  direto em expressão miscompilou no build SG6 (a CPU
  fácil ficava bloqueando o canto-alvo) e foi reescrito
  em passos simples.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `corner-checkers` | `$3D7F` |
| `corner-checkers-basic` | `$3F5D` |
| `corner-checkers-mono` | `$3CE9` |
| `corner-checkers-mono-basic` | `$3EC7` |
| `corner-checkers-sg6` | `$3CC8` |
| `corner-checkers-sg6-basic` | `$3EA6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o tabuleiro e escolhe a melhor vez (passos e
  cadeias de saltos) — vence a cota de 2 partidas pelo
  teclado e uma pelo joystick 1, além de pegar/soltar
  peça, destino inválido, metade com vida extra, pausa,
  cota 3 e derrota jogando para perder:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
