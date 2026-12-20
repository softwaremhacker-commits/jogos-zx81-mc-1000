# MINESWEEPER — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 38 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Edição ZX81 confirmada

*Minesweeper* teve edição ZX81 confirmada em descrições
públicas: **Minesweeper 1K** (2018, YRS, ZX81 1K) consta do
catálogo público de software Sinclair, e há ainda **ZX81
Minesweeper** (2022, Crayon21, ZX81 16K). Regras das descrições
públicas do campo minado: grade de casas fechadas com minas
escondidas; abrir uma casa segura mostra **quantas minas há
nas oito casas ao redor**; casa com **0** abre a área vizinha
em cascata; **bandeira** marca a suspeita e protege da
abertura; abrir uma **mina encerra** a partida; **vence** quem
abre todas as casas sem mina. O contador mostra minas menos
bandeiras e há cronômetro.

## O jogo

Nível **1–3** no título escolhe o tabuleiro: **8×8 com 10
minas**, **10×10 com 18** ou **12×12 com 28**. A **primeira
casa aberta é sempre segura** (as minas só são sorteadas nela,
fora dela e das vizinhas, garantindo uma abertura). O número
de cada casa aberta conta as minas nas oito vizinhas; casa
vazia abre a região em cascata. Bandeira marca e protege:
casa marcada não abre. Confirmar um **número já aberto** cujas
bandeiras ao redor já somam o número abre os vizinhos fechados
de uma vez (o *chording* clássico) — com bandeira errada, pode
explodir. Pontos: **10 por casa aberta** e **+500 ao vencer**;
o recorde guarda a maior pontuação da sessão. Ao vencer, as
minas restantes ganham bandeira automática; ao explodir, todas
as minas aparecem.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `1`/`2`/`3` escolhem o **nível**; `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick; `H` ajuda.
- **Teclado:** `I`/`A` (ou `7`/`6`) e `O`/`P` (ou `5`/`8`) movem
  o **cursor** (segurar repete), `M`/espaço/ENTER **abre** a
  casa (ou os vizinhos, num número satisfeito), `F` põe e tira
  a **bandeira**.
- **Joystick 1:** direções movem o cursor, **fogo** abre,
  **cima+fogo** põe e tira a bandeira.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `minesweeper.wav/.cas`, `minesweeper-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `minesweeper-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `minesweeper-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): painel e números são
desenhados em letras de bloco, cada casa tem 4×3 elementos
alinhados ao byte semigráfico (uma cor por byte de 2×3) e o
cursor **pisca** trocando a cor da casa. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio
do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `minesweeper.bin` | 11643 | $2E7B |
| `minesweeper-basic.bin` | 11396 | $3059 |
| `minesweeper-mono.bin` | 11711 | $2EBF |
| `minesweeper-mono-basic.bin` | 11464 | $309D |
| `minesweeper-sg6.bin` | 11154 | $2C92 |
| `minesweeper-sg6-basic.bin` | 10907 | $2E70 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- Tabuleiros de **8×8/10, 10×10/18 e 12×12/28** minas, dimensionados
  para a tela do MC-1000 nos três modos de vídeo (os clássicos
  9×9/10, 16×16/40 e 30×16/99 não cabem legíveis em 128×192
  nem em 64×48 blocos). Densidade crescente por nível.
- Primeira casa sempre segura com abertura garantida,
  cronômetro (teto 999 s), contador minas−bandeiras, pontos e
  recorde da sessão, e *chording* ao confirmar número
  satisfeito — recursos das descrições públicas do gênero.
- Sem garantia de tabuleiro resolvível só por lógica: como nas
  edições clássicas, pode sobrar um palpite no fim.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só a casa que muda, o cursor e o cabeçalho do cronômetro).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade: título, nível 1–3 com tabuleiros e minas,
ajuda, início pelo teclado, cursor nos quatro sentidos,
primeira abertura segura com cascata e as 10 minas fora da
vizinhança, números conferidos casa a casa contra as minas
sorteadas, bandeira que protege da abertura, desmarcar e
remarcar, abertura dos vizinhos pelo número satisfeito,
vitória abrindo a última casa segura com bônus e bandeiras
automáticas, explosão ao pisar numa mina conhecida, nova
partida, abandono e, em máquina fresca, início, movimento,
abertura e bandeira (cima+fogo) pelo joystick —
**28/28 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. As posições das minas são lidas da
memória para jogar certo e um poke apenas encurta a vitória
(deixa uma casa segura fechada); as decisões são jogadas na
matriz simulada.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
