# Escape from Mars — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 95 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Escape from Tarkov** (Battlestate
Games, Windows; alfa fechado em 2016, versão 1.0 em 2025) —
não há edição ZX81 dele. O substituto é **Escape from
Mars**, clássico ZX81 16K da Aardvark (Rodger Olsen): a nave
caiu em Marte, é preciso explorar a cidade marciana, reparar
a nave e fugir. Slug `escape-from-mars` ausente dos 376
títulos do repositório e da sequência 95, reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

Aventura de ação vista de cima, no espírito de coleta e
extração: recolha as **6 peças** da nave — **injetor, tubo,
grão, água, garrafa de oxigênio e isqueiro** (do enredo
original, em que o combustível é álcool destilado) — valendo
**100 pontos** cada, desvie dos **marcianos** em patrulha
entre os prédios da cidade ou abata-os com o raio (**+50**,
eles voltam depois de um tempo), cuide do **oxigênio** e,
com tudo na mochila, **volte à nave** para extrair: fuga vale
**300 + o oxigênio restante**. Cada nível traz mais
marcianos, mais rápidos e menos oxigênio. Toque de marciano
ou oxigênio zerado custa uma vida e devolve você à nave,
mantendo as peças já coletadas. Adaptações declaradas:
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3; muda número/ritmo dos marcianos e o oxigênio) e
**dois jogadores** alternando a partida inteira (tecla **2**
no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** movem
  para os lados, **A/Z** sobem/descem e **M** atira no rumo
  do último movimento.
- **Joystick 1**: o **fogo** começa e atira; as **direções**
  movem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `escape-from-mars.wav/.cas` | `escape-from-mars-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `escape-from-mars-mono.wav/.cas` | `escape-from-mars-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `escape-from-mars-sg6.wav/.cas` | `escape-from-mars-sg6-basic.wav/.cas` |

Na colorida, solo vermelho de Marte, prédios azuis,
astronauta e peças amarelos e marcianos verdes; na fiel
mono, entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é preto com
prédios vermelhos e entidades em blocos coloridos. Na SG6 o
A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco numa linha só e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$3639`/`$3817`, RG6 `$365C`/`$383A`, SG6
`$36E3`/`$38C1` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico nas
três versões (nível e jogadores no título, ajuda, move nas
quatro direções, atira, bot com busca de caminho coleta as 6
peças e extrai na nave sem pokes, fim de jogo sem pokes pelo
oxigênio, e coleta pelo joystick, com Q=baixo descendo) e
gera os previews PNG: **24/24 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow` (venv
em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
