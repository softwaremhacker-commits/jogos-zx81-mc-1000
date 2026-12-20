# DRAGON MAZE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 56 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Batman → Dragon Maze

O pedido era **Batman**, mas as descrições públicas consultadas
**não confirmam edição ZX81** dele: Batman (1986, Ocean Software)
é o jogo de ação-aventura isométrico para ZX Spectrum, Amstrad
CPC/PCW e MSX — sem ZX81. Por isso houve **troca** para um
clássico ZX81 confirmado ainda não convertido: **Dragon Maze**
(Macronics, 1981, ZX81 com 16K, consta da lista pública de jogos
do ZX81 e foi resenhado na época). O slug `dragon-maze` estava
livre nos slugs do repositório e na pasta da sequência 56.

Nas descrições públicas, o **labirinto inteiro é mostrado só no
começo**; ao começar a andar, o caminho **some e vai sendo
revelado conforme se explora**; em vez de Minotauro, há um
**dragão que persegue o jogador se ele se aproximar do canto
dele**. É esse núcleo que esta conversão recria.

## O jogo

- **Memorize:** cada labirinto (16×11) aparece inteiro no início,
  com o explorador embaixo à esquerda, o covil do dragão no canto
  de cima à esquerda e a **saída no canto de cima à direita**. Ao
  dar o primeiro passo, o labirinto some na névoa.
- **Exploração:** só ficam reveladas as células já visitadas e as
  vizinhas imediatas. Cada célula nova revelada vale **1 ponto**.
- **Dragão:** dorme no canto dele. Chegar a até 4 células de
  distância **acorda o dragão**, que passa a perseguir o
  explorador pelos corredores (acordado, ele nunca se esconde na
  névoa). Ser pego custa **1 das 3 vidas** e recomeça o
  labirinto, com nova chance de memorizar.
- **Saída:** alcançar a saída vale **100 pontos** (+10 por olhada
  não usada) e avança para o labirinto seguinte — são 3
  orientações do mesmo desenho (normal, espelhado em X, espelhado
  em Y), depois o ciclo recomeça com o dragão mais rápido.
- **Olhada:** o fogo revela o labirinto inteiro por cerca de
  3 segundos, ao custo de 10 pontos; são **3 olhadas** por
  labirinto.
- **Nível:** ajustável no título (tecla `A`, 1 a 3); nível maior,
  dragão mais rápido.
- **Fim:** perder as 3 vidas encerra a partida, com o resumo de
  saídas, passos, capturas, olhadas e pontos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `O`/`K`/`A`/`L` movem o explorador, `M` é a olhada.
- **Joystick 1:** direções movem, fogo é a olhada.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `dragon-maze.wav/.cas`, `dragon-maze-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `dragon-maze-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `dragon-maze-sg6*.wav/.cas` |

Na versão CG6 a caverna é azul, as paredes são verdes, o
explorador é amarelo com chapéu vermelho e o dragão é vermelho;
a névoa é azul com pontos verdes. Na versão SG6 a tela é toda de
blocos (o pino A/S é global na porta $80, sem misturar texto com
blocos): placar, painel e mensagens são desenhados em letras de
bloco e a névoa são pontos azuis sobre o preto. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio do
smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `dragon-maze.bin` | 12224 | $30C0 |
| `dragon-maze-basic.bin` | 11977 | $329E |
| `dragon-maze-mono.bin` | 12228 | $30C4 |
| `dragon-maze-mono-basic.bin` | 11981 | $32A2 |
| `dragon-maze-sg6.bin` | 11751 | $2EE7 |
| `dragon-maze-sg6-basic.bin` | 11504 | $30C5 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Batman → Dragon Maze está declarada acima e no
  cabeçalho do fonte: Batman não teve edição ZX81 confirmada nas
  descrições públicas.
- Valores próprios desta conversão: labirinto 16×11 desenhado
  para esta versão em 3 orientações, saída no canto oposto ao do
  dragão, raio de revelação de 1 célula (visitadas + vizinhas),
  distância de 4 células para acordar o dragão, 3 vidas, 3
  olhadas de ~3 s com o fogo ao custo de 10 pontos (adaptação; o
  original não tinha botão de ação), 1 ponto por célula nova,
  100 pontos pela saída (+10 por olhada poupada), velocidades do
  explorador e do dragão e nível em 3 graus. Mantidos das
  descrições públicas: labirinto inteiro só no começo, caminho
  que some ao andar e é revelado ao explorar e dragão que
  persegue quem se aproxima do canto dele.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só as células do explorador, do dragão,
  das recém-reveladas e o painel redesenham quando mudam; nas
  transições de névoa só as células não vistas redesenham).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (a navegação no labirinto é por busca de
caminho na matriz, desviando do dragão): título, `A` girando o
nível 1→2→3→1, ajuda, início pelo teclado, **labirinto inteiro
no começo**, **andar escondendo o labirinto na névoa**, **fogo
fazendo a olhada e ela expirando**, **aproximar do canto
acordando o dragão**, **fugir e achar a saída avançando ao
labirinto 2**, em máquina fresca **acordar o dragão e ficar
parado perdendo as 3 vidas até o fim de jogo** e volta ao título
e, em outra máquina fresca, início pelo fogo do joystick,
movimento nas quatro direções (1/I/Q/Y) e olhada com o fogo —
**19/19 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
