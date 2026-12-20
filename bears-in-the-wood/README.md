# BEARS IN THE WOOD — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 54 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Final Fight → Bears in the Wood

O pedido era **Final Fight**, mas as descrições públicas
consultadas **não confirmam edição ZX81** dele: é o beat 'em up
da Capcom de 1989 (arcade), com conversões caseiras de 1991 para
ZX Spectrum, Amiga, Amstrad CPC, Atari ST, Commodore 64 e
consoles — sem ZX81. Por isso houve **troca** para um clássico
ZX81 confirmado ainda não convertido: **Bears in the Wood**
(Unicorn Micro Systems, ZX81 16K, elogiado nas revistas da época
como exemplo de jogo original para a máquina). O slug
`bears-in-the-wood` estava livre nos slugs do repositório e na
pasta da sequência 54, sem repetir Renegade, Target Renegade e
Double Dragon.

Nas descrições públicas, a mãe ursa guia os filhotes pela
floresta — um maze de árvores — até a segurança da caverna,
recolhendo mel das colmeias pelo caminho. Os filhotes se perdem
da mãe e viram presa dos **caçadores** que vagueiam pela
floresta, e a mãe deve **atacá-los** para proteger a família.
Dentro da caverna, ela **enche os potes** com o mel recolhido
e, abrindo a **porta dos fundos** depois de encher todos, ganha
um **filhote extra**. Os pontos vêm do tempo de sobrevivência,
com níveis de habilidade e placar de recordes. É esse núcleo que
esta conversão recria.

## O jogo

- **Floresta:** maze de árvores 16×11 com 7 colmeias e a caverna
  na borda direita. A ursa começa com **3 filhotes** seguindo a
  trilha dela; recolha **6 de mel** e leve a família à caverna
  (sem mel suficiente, a boca da caverna não deixa entrar).
- **Caçadores:** 2 a 4 conforme nível e rodada, perseguindo o
  último filhote da fila. Se um caçador alcança um filhote, ele
  se perde; se alcança a mãe, ela perde uma das **3 vidas** e 5
  segundos. O **fogo carrega**: a ursa acelera por instantes e
  ataca o caçador que estiver colado nela ou no caminho
  (+200 pontos, caçador volta ao canto atordoado).
- **Caverna:** cada toque no fogo enche **1 pote** com 1 de mel
  (+100). Com os 6 potes cheios, o fogo abre a **porta dos
  fundos**: +250 pontos, **um filhote extra** (até 5) e a rodada
  seguinte, com mais caçadores e menos tempo.
- **Pontos:** 1 por segundo de sobrevivência, 50 por mel, 200
  por caçador atacado, 300 por filhote salvo e 5 por segundo
  restante ao entrar na caverna.
- **Fim:** perder todos os filhotes, as 3 vidas ou o tempo da
  rodada (85 s no nível 1) encerra a partida. O **nível é
  ajustável no título** (tecla `A`, 1 a 3; nível maior = mais
  caçadores e menos tempo).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `O`/`K`/`A`/`L` movem a ursa, `M` carrega nos
  caçadores e, na caverna, enche os potes e abre a porta.
- **Joystick 1:** direções movem, fogo carrega/confirma.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `bears-in-the-wood.wav/.cas`, `bears-in-the-wood-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `bears-in-the-wood-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `bears-in-the-wood-sg6*.wav/.cas` |

Na versão CG6 a floresta é verde, as árvores e os caçadores são
azuis, a ursa e o mel são amarelos e os troncos e chapéus são
vermelhos. Na versão SG6 a tela é toda de blocos (o pino A/S é
global na porta $80, sem misturar texto com blocos): placar,
painel e mensagens são desenhados em letras de bloco.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `bears-in-the-wood.bin` | 14109 | $381D |
| `bears-in-the-wood-basic.bin` | 13862 | $39FB |
| `bears-in-the-wood-mono.bin` | 14183 | $3867 |
| `bears-in-the-wood-mono-basic.bin` | 13936 | $3A45 |
| `bears-in-the-wood-sg6.bin` | 13750 | $36B6 |
| `bears-in-the-wood-sg6-basic.bin` | 13503 | $3894 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Final Fight → Bears in the Wood está declarada acima e
  no cabeçalho do fonte: Final Fight não teve edição ZX81
  confirmada nas descrições públicas.
- Valores próprios desta conversão: maze 16×11 desenhado para
  esta versão, 7 colmeias e 6 de mel por rodada, 3 filhotes
  iniciais (teto de 5), 3 vidas, tempo de rodada de 85 s no
  nível 1 (menos nos níveis e rodadas seguintes, mínimo de
  45 s), 2 a 4 caçadores perseguindo o último filhote,
  velocidades da ursa e dos caçadores, duração da carga e os
  valores de pontos. Mantidos das descrições públicas: mãe
  guiando os filhotes pelo maze de árvores, mel das colmeias,
  caçadores atrás dos filhotes, ataque da mãe, potes enchidos
  na caverna, porta dos fundos com filhote extra, pontos de
  sobrevivência, níveis de habilidade e recorde.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só as células da ursa, dos filhotes, dos
  caçadores e o painel redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (a navegação na floresta é por busca de
caminho na matriz, fugindo e carregando nos caçadores): título,
`A` girando o nível 1→2→3→1, ajuda, início pelo teclado, estado
inicial, **caverna bloqueada sem mel**, **recolha dos 6 de mel**,
**entrada na caverna com os filhotes**, **encher os 6 potes**,
**porta dos fundos com filhote extra e rodada 2**, em máquina
fresca a **ursa parada perdendo os filhotes até o fim de jogo** e
volta ao título e, em outra máquina fresca, início pelo fogo do
joystick, movimento nas quatro direções (1/I/Q/Y) e carga com o
fogo — **20/20 verificações em cada versão** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
