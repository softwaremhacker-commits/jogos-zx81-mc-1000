# One Little Ghost — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 110 do conjunto **ZX 81 - MC 1000**.
A pasta reservada da sequência é `knot-in-3d/`;
o jogo convertido nela é o substituto declarado
abaixo, com slug `one-little-ghost`.

## Troca declarada

O título da fila era **Knot in 3D** (New
Generation Software, 1983), mas ele não tem
edição ZX81: as descrições públicas o confirmam
como jogo do **ZX Spectrum 48K** (Malcolm Evans,
New Generation Software, 1983), de trilhas tipo
Light Cycles numa grade 3D. O substituto é
**One Little Ghost**, com edição ZX81 confirmada
em descrições públicas: **Bob's Stuff, 2012,
ZX81 16K**. Título e slug `one-little-ghost`
conferidos com `grep -i` contra as pastas do
repositório (434 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. Recriação
original a partir da descrição pública, sem ROM,
código ou arte copiados. Adaptações declaradas: o
labirinto isométrico com rolagem do original virou
um **labirinto plano inteiro na tela**, de desenho
próprio; valores, ritmo e o impulso com fogo/M
são desta versão.

## O jogo

Pac-Man invertido: **você é o fantasma**, num
labirinto de 16×14 células com **114 pontos** e
túnel lateral, perseguido por **quatro Pacs** que
caçam cada um a seu jeito (na sua célula, à sua
frente, alternando com um canto e espelhando a
sua coluna). Coma todos os pontos para limpar a
fase. Ponto vale 10; as **pílulas de poder** nos
cantos valem 50 e **assustam os Pacs** por um
tempo — assustados, eles fogem e podem ser
comidos em cadeia por 200/400/800/1600, e comer
os quatro numa mesma sequência de medo repõe
espírito. Não há vidas: há **espírito/energia**,
que o contato com um Pac normal drena sem
reiniciar a fase; espírito zero encerra o jogo.
Uma fruta bônus de 300 pontos surge no centro ao
comer 50 pontos. Limpar a fase vale 100 mais
metade do espírito, repõe espírito e abre a
seguinte, com Pacs mais rápidos e medo mais
curto. O **impulso** (M ou fogo) avança uma
célula de uma vez, custa 2 de espírito e tem
recarga. No título escolhem-se as opções: **A**
dificuldade **FACIL/NORMAL/DIFICIL** (velocidade
dos Pacs e duração do medo), **Z** espírito
normal ou **extra** (100 ou 150) e **2**
velocidade do fantasma de **1 a 4** (padrão 2).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **I/Q/O/P** movem (a virada é
  guardada e acontece no alinhamento da célula),
  **M** dá o impulso. Começa com **M**, espaço ou
  ENTER.
- **Joystick 1**: direções movem (o **Q** da
  matriz é o baixo do joystick 1) e o **fogo** dá
  o impulso. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `one-little-ghost.wav/.cas` | `one-little-ghost-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `one-little-ghost-mono.wav/.cas` | `one-little-ghost-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `one-little-ghost-sg6.wav/.cas` | `one-little-ghost-sg6-basic.wav/.cas` |

Na colorida, fundo azul, paredes verdes, pontos
e fantasma amarelos, Pacs vermelhos e Pacs
assustados verdes; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo
é preto e a cena vai em blocos coloridos, com o
placar em letras de bloco. Na SG6 o A/S é global
na porta `$80` (sem mistura de texto com blocos)
e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, desenho incremental,
IRQ própria sem encadear a da ROM e matriz de
teclado via AY com reg7 reescrito a cada
varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$366B`/`$3849` (13.675/
13.428 bytes), RG6 `$369B`/`$3879` (13.723/
13.476 bytes), SG6 `$3837`/`$3A15` (14.135/
13.888 bytes), gaming/BASIC.
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
P/O/I/Q movendo e encarando, pontos comidos e
pontuados, pílula assustando os Pacs, Pac
assustado comido em cadeia, pausa, fruta bônus
pegada, fase limpa no fácil com espírito extra
subindo de nível, bot que encosta nos Pacs até o
espírito zerar e o fim do jogo, e o mesmo pelo
joystick 1, com Q=baixo descendo, subindo de
volta e fogo dando impulso) e gera os previews
PNG: **33/33 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública (labirinto, valores e
ritmo aqui são adaptação declarada).

Preparado por Marcelo Coelho Silva.
