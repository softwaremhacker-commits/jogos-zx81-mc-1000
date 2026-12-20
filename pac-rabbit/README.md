# PAC RABBIT — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 55 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Golden Axe → Pac Rabbit

O pedido era **Golden Axe**, mas as descrições públicas
consultadas **não confirmam edição ZX81** dele: é o beat 'em up
da Sega de 1989 (arcade), com conversões caseiras a partir de
1989/1990 para Mega Drive, Master System, ZX Spectrum, Amiga,
Amstrad CPC, Commodore 64 e outras plataformas — sem ZX81. Por
isso houve **troca** para um clássico ZX81 confirmado ainda não
convertido: **Pac Rabbit** (1983, ZX81 com 16K, distribuído pela
International Publishing & Software; resenhado na época como um
dos jogos de labirinto mais divertidos da máquina). O slug
`pac-rabbit` estava livre nos slugs do repositório e na pasta da
sequência 55.

Nas descrições públicas, o jogador é um **coelho** perseguido por
**quatro caçadores/cães** num labirinto grande: deve comer
**todas as cenouras** (1 ponto cada) antes de ser capturado.
**Cenouras mágicas** espalhadas pelo labirinto invertem os
caçadores, que passam a poder ser comidos (10 pontos cada).
Há **buracos nas laterais** — entrar por um lado faz sair pelo
outro —, **dez vidas**, **seis labirintos** em dois conjuntos
(três mais simples e três mais complicados) e **escolha de
velocidade**. É esse núcleo que esta conversão recria.

## O jogo

- **Labirinto:** 16×11 com 101 cenouras, sendo **4 mágicas** nos
  cantos. Comer todas limpa o labirinto (+100 pontos) e avança
  para o seguinte, até o sexto, depois recomeça o ciclo mais
  rápido. São 3 desenhos de labirinto reaproveitados nos 6
  estágios, com os caçadores acelerando a cada estágio.
- **Caçadores:** 4 cães perseguem o coelho pelos corredores.
  Ser pego custa **1 das 10 vidas** e reposiciona todos.
- **Cenoura mágica:** +5 pontos e, por cerca de 10 segundos, os
  caçadores fogem e podem ser comidos (**+10** cada; o comido
  volta ao centro atordoado). Guarde as mágicas para quando
  estiver cercado.
- **Túneis:** três fileiras com buracos nas laterais; sair por
  um lado faz o coelho reaparecer no outro.
- **Velocidade:** ajustável no título (tecla `A`, 1 a 3),
  simplificação das dez velocidades do original.
- **Fim:** perder as 10 vidas encerra a partida, com o resumo de
  labirintos limpos, cenouras, caçadores comidos e pontos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda a velocidade (1–3); `M`, espaço
  ou ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `O`/`K`/`A`/`L` movem o coelho, `M` pausa/retoma.
- **Joystick 1:** direções movem, fogo pausa/retoma.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `pac-rabbit.wav/.cas`, `pac-rabbit-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `pac-rabbit-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `pac-rabbit-sg6*.wav/.cas` |

Na versão CG6 o campo é verde, as paredes são azuis, o coelho e
as folhas das cenouras são amarelos e os caçadores e cenouras
são vermelhos (assustados, os caçadores ficam azuis). Na versão
SG6 a tela é toda de blocos (o pino A/S é global na porta $80,
sem misturar texto com blocos): placar, painel e mensagens são
desenhados em letras de bloco. **O EMU1000 não renderiza SG6**;
essa versão foi conferida no harness próprio do smoke test, pelo
datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `pac-rabbit.bin` | 12336 | $3130 |
| `pac-rabbit-basic.bin` | 12089 | $330E |
| `pac-rabbit-mono.bin` | 12383 | $315F |
| `pac-rabbit-mono-basic.bin` | 12136 | $333D |
| `pac-rabbit-sg6.bin` | 11878 | $2F66 |
| `pac-rabbit-sg6-basic.bin` | 11631 | $3144 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Golden Axe → Pac Rabbit está declarada acima e no
  cabeçalho do fonte: Golden Axe não teve edição ZX81 confirmada
  nas descrições públicas.
- Valores próprios desta conversão: labirintos 16×11 desenhados
  para esta versão (3 desenhos nos 6 estágios, 101 cenouras e 4
  mágicas nos cantos por labirinto), três fileiras de túnel,
  duração da magia (~10 s), velocidades do coelho e dos
  caçadores, bônus de 100 por labirinto limpo, 5 pontos pela
  cenoura mágica, velocidade em 3 níveis (o original tinha dez)
  e o fogo como pausa (adaptação; o original não tinha botão de
  ação). Mantidos das descrições públicas: coelho comendo
  cenouras no labirinto, 4 caçadores, cenouras mágicas que
  invertem os caçadores, 1 ponto por cenoura e 10 por caçador
  comido, buracos laterais, 10 vidas, 6 labirintos e escolha de
  velocidade.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só as células do coelho, dos caçadores e
  o painel redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (a navegação no labirinto é por busca de
caminho na matriz, fugindo dos caçadores): título, `A` girando a
velocidade 1→2→3→1, ajuda, início pelo teclado, estado inicial,
**cenoura mágica invertendo os caçadores**, **comer um caçador
assustado**, **túnel lateral saindo do outro lado**, **fogo
pausando e retomando**, **limpar o labirinto inteiro comendo as
101 cenouras e avançar ao labirinto 2**, em máquina fresca o
**coelho parado perdendo as 10 vidas até o fim de jogo** e volta
ao título e, em outra máquina fresca, início pelo fogo do
joystick, movimento nas quatro direções (1/I/Q/Y) e pausa com o
fogo — **20/20 verificações em cada versão** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
