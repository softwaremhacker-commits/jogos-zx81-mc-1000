# Sea Wolf — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 71 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Dragon Quest XI**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de 2017
(Nintendo 3DS e PlayStation 4 no lançamento; depois Windows,
Nintendo Switch, Xbox One e Stadia). O substituto é **Sea
Wolf**, de Stephen Hartley Computing (1983), confirmado para o
ZX81 16K e ainda não convertido neste conjunto: do periscópio
de um submarino, o jogador lança torpedos nos navios que
cruzam a superfície em faixas, valendo mais pontos os mais
distantes e rápidos, antes que o relógio acabe; minas soltas
pelos contratorpedeiros afundam rumo ao submarino. Recriação
original a partir dessas regras públicas, sem ROM, código ou
arte copiados.

## O jogo

Navios cruzam em **quatro faixas**: a lancha rápida do topo
vale **300**, o contratorpedeiro **200**, o cargueiro **150** e
o petroleiro lento de baixo **100**. Você tem **40 segundos** e
**3 vidas**; a cada **8 acertos** sobe o nível, ganha **+15s** e
os navios aceleram. Até **2 torpedos** por vez. O
contratorpedeiro solta **minas** que afundam e explodem na
profundidade do periscópio raso: **mergulhe fundo** para
escapar. A patrulha termina quando o tempo acaba ou as vidas
se esgotam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/L** ou **O/P**
  miram, **K** sobe, **S** mergulha, **M** lança o torpedo.
- **Joystick 1**: o **fogo** começa; esquerda/direita miram,
  cima sobe, **baixo (Q)** mergulha, fogo lança o torpedo.
- No título, **A** gira o nível inicial (1–3) e **H** mostra a
  ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `sea-wolf.wav/.cas` | `sea-wolf-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `sea-wolf-mono.wav/.cas` | `sea-wolf-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `sea-wolf-sg6.wav/.cas` | `sea-wolf-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas gaming)
e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (teclado e joystick,
sem pokes) e gera os previews PNG. O smoke não prova carga de
fita, cores exatas nem ritmo no aparelho — isso fica para o
teste no MAME4droid.

Preparado por Marcelo Coelho Silva.
