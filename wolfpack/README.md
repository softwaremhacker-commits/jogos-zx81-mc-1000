# WOLFPACK — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 57 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Operation Wolf → Wolfpack

O pedido era **Operation Wolf**, mas as descrições públicas
consultadas **não confirmam edição ZX81** dele: Operation Wolf
(1988, Ocean Software, licenciado do arcade da Taito) é jogo de
ZX Spectrum 48K/128K e de outros formatos da época (Amiga,
Amstrad CPC, Atari ST, Commodore 64, MSX, NES, PC/DOS, Master
System) — sem ZX81. Por isso houve **troca** para um clássico
ZX81 confirmado ainda não convertido: **Wolfpack** (Sinclair,
Cassette 1 – Games, 1981, para ZX81), cujo slug `wolfpack`
estava livre nos slugs do repositório e na pasta da sequência 57.

Nas descrições públicas, em **Wolfpack** o jogador controla um
navio no topo da tela, movendo-o para a esquerda e para a
direita, e deve soltar uma **carga de profundidade** para
acertar o submarino abaixo, que cruza a tela **da direita para
a esquerda**; há **só uma carga por submarino** e, quando ele
alcança a borda, **escapou**. É esse núcleo que esta conversão
recria.

## O jogo

- **Navio:** o contratorpedeiro anda no topo, só para a
  esquerda e para a direita.
- **Submarino:** surge à direita, em uma de 4 profundidades, e
  cruza para a esquerda; os submarinos seguintes vêm um pouco
  mais rápidos, e o nível maior acelera todos.
- **Carga:** o fogo solta a **única carga de profundidade**
  daquele submarino; ela afunda na vertical a partir do navio,
  então é preciso mirar **adiante** do submarino, levando em
  conta o tempo de queda. Errou, não há segunda carga: é esperar
  o submarino afundar ou escapar.
- **Pontos:** afundar vale conforme a profundidade — 20, 40, 60
  ou 80 pontos, da mais rasa à mais funda.
- **Patrulha:** são **10 submarinos** por partida; o painel
  mostra pontos, submarino atual, afundados, escapados e se a
  carga está pronta ou usada. Ao fim dos 10, o resumo traz
  afundados, escapados, cargas, acertos e pontos.
- **Nível:** ajustável no título (tecla `A`, 1 a 3); nível
  maior, submarino mais rápido.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `A`/`O` movem o navio para a esquerda, `L`/`P`
  para a direita, `M` solta a carga.
- **Joystick 1:** esquerda/direita movem o navio, fogo solta a
  carga (cima/baixo não movem o navio, como no original).
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `wolfpack.wav/.cas`, `wolfpack-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `wolfpack-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `wolfpack-sg6*.wav/.cas` |

Na versão CG6 o céu é azul, o mar é verde, o navio é amarelo
com cabine vermelha, o submarino é vermelho e a carga é
amarela. Na versão SG6 a tela é toda de blocos (o pino A/S é
global na porta $80, sem misturar texto com blocos): placar,
painel e mensagens são desenhados em letras de bloco. **O
EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `wolfpack.bin` | 8855 | $2397 |
| `wolfpack-basic.bin` | 8608 | $2575 |
| `wolfpack-mono.bin` | 8888 | $23B8 |
| `wolfpack-mono-basic.bin` | 8641 | $2596 |
| `wolfpack-sg6.bin` | 8669 | $22DD |
| `wolfpack-sg6-basic.bin` | 8422 | $24BB |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Operation Wolf → Wolfpack está declarada acima e no
  cabeçalho do fonte: Operation Wolf não teve edição ZX81
  confirmada nas descrições públicas.
- Valores próprios desta conversão: patrulha de 10 submarinos
  por partida (o original era uma caça contínua, sem esse
  fechamento), 4 profundidades sorteadas, velocidades do navio,
  do submarino e da queda da carga, aceleração ao longo da
  patrulha e no nível (1–3), pontos por profundidade
  (20/40/60/80) e pausa entre submarinos. Mantidos das
  descrições públicas: navio no topo movendo-se só para a
  esquerda/direita, submarino abaixo cruzando da direita para a
  esquerda, **uma única carga de profundidade por submarino** e
  escape ao alcançar a borda.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só navio, submarino, carga e painel
  redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (o piloto automático calcula a interceptação
pela profundidade e pela velocidade do submarino): título, `A`
girando o nível 1→2→3→1, ajuda, início pelo teclado,
**submarino à vista com a carga pronta**, **A/L movendo o navio
no topo**, **carga acertando e afundando o submarino**,
**erro proposital sem segunda carga para o mesmo submarino**,
**submarino alcançando a borda e escapando**, em máquina fresca
**os 10 submarinos escapando até o fim da patrulha** e volta ao
título e, em outra máquina fresca, início pelo fogo do joystick,
movimento esquerda/direita (Y/1, com I/Q sem mover o navio) e
carga com o fogo — **19/19 verificações em cada versão**
(CG6, RG6 e SG6), com previews de título e de jogo gerados do
próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
