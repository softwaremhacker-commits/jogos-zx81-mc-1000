# Adventure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 95 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Where Winds Meet** (2025, PlayStation 5,
Windows, Android e iOS; Xbox Series X|S em 2026) — não há edição
ZX81 dele. O substituto é **Adventure** (1982), aventura ZX81 da
Simpson Software resenhada na *Sinclair User* nº 2: um castelo
mítico com 25 locais ligados e criaturas como hobbits, anões e
piratas. Slug `adventure-zx81` ausente dos 376 títulos do
repositório e da sequência 95, reservado nesta sequência.
Recriação original, sem ROM, código, texto ou arte copiados.

## O jogo

Explore o castelo de **25 salas** (5×5) e recolha os **6
tesouros** — um deles está no **cofre**, cuja porta só abre com
a **chave**. Pegue a **espada** para enfrentar os monstros que
perseguem você em cada sala (sem ela, o toque custa uma vida),
o **lampião** para enxergar nas três salas escuras e a **poção**
para recuperar uma vida. Com os 6 tesouros, volte à **entrada**
para limpar o nível (bônus de 200) e jogar de novo com os
objetos redistribuídos e mais monstros. Tesouro vale 100,
monstro 50 e item 25. Adaptações declaradas: ação em tempo real
em vez de comandos digitados, vidas, níveis, recorde e três
habilidades (tecla **A** no título gira 1–3; muda número e
velocidade dos monstros).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** andam para
  oeste/leste, **A/Z** para norte/sul e **M** luta com a espada.
- **Joystick 1**: o **fogo** começa e luta; as **direções** andam
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda e **A** gira a habilidade.
  **T** volta ao título durante a partida. Tesouros e itens são
  pegos andando sobre eles.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `adventure-zx81.wav/.cas` | `adventure-zx81-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `adventure-zx81-mono.wav/.cas` | `adventure-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `adventure-zx81-sg6.wav/.cas` | `adventure-zx81-sg6-basic.wav/.cas` |

Na colorida, salas azuis com paredes verdes, monstros vermelhos
e tesouros verdes; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`); na SG6 o
fundo é preto com paredes e entidades em blocos coloridos. Na
SG6 o A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco numa linha só e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas gaming)
e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$34C9`/`$36A7`, RG6 `$34F7`/`$36D5`, SG6
`$356C`/`$374A` (gaming/BASIC). `tests/smoke_z80.py <binário>`
roda o mesmo roteiro em emulador Z80 genérico nas três versões
(habilidade, ajuda, fim de jogo sem espada, bot que pega
lampião, espada e chave, coleta os 6 tesouros — cofre incluso —
e volta à entrada limpando o nível, tudo sem pokes, e
joystick com Q=baixo atravessando porta) e gera os previews
PNG: **24/24 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
