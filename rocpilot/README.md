# RocPilot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 111 do conjunto **ZX 81 - MC 1000**.
Pasta reservada `rocpilot/`, sem tocar nas
pastas paralelas da sequência.

## Confirmação do título

**RocPilot** está confirmado como programa
ZX81 em descrição pública: a lista do arquivo
NVG (World of Spectrum) traz "4 ZX81 games -
Eliza, Luna Lander, Mad Mine, RocPilot"
(`zx81/snaps/games.zip`), coletânea de
programas ZX81 da época. Nas descrições
públicas consultadas **não** se achou editora,
ano nem mecânica detalhada do original — e
nenhum dos três é inventado aqui. A recriação
é original, a partir do nome e do gênero que
ele indica (pilotar um foguete e pousar), sem
ROM, código ou arte copiados; gravidade,
combustível, plataforma, cápsula, vento,
valores e ritmo são adaptação declarada.
Título e slug `rocpilot` conferidos com
`grep -i` contra as pastas do repositório
(439 títulos) e contra o `CATALOGO-ZX81.md`:
ausentes dos dois (há `crocky`, `rock-crush`
e `rocket-man`, outros jogos).

## O jogo

Pilote o foguete e **pouse na plataforma
plana** entre as colinas. A gravidade puxa
sempre; o motor principal freia a queda e os
laterais corrigem a deriva, tudo gastando
**combustível**. Pouso bom exige chegar
devagar na vertical e quase sem velocidade
lateral; bater nas colinas ou chegar rápido
demais custa uma das **3 vidas**. Uma
**cápsula** flutua sobre a plataforma:
pegando, +50 pontos e combustível extra.
Pousar vale 200 mais metade do combustível
restante e 50 por nível, e abre o nível
seguinte, com a plataforma em outro lugar e
mais estreita. Rajadas de **vento** empurram
o foguete de lado. No título escolhem-se as
opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (gravidade e limites
de pouso), **Z** tanque normal ou **extra** e
**2** vento de **0 a 3**.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** jatos laterais, **I**
  ou **M** motor principal, **Q** jato de
  descida (desce mais rápido). Começa com
  **M**, espaço ou ENTER.
- **Joystick 1**: esquerda/direita laterais,
  cima ou **fogo** motor principal e baixo
  jato de descida (o **Q** da matriz é o baixo
  do joystick 1). Começa com fogo ou uma
  direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `rocpilot.wav/.cas` | `rocpilot-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `rocpilot-mono.wav/.cas` | `rocpilot-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `rocpilot-sg6.wav/.cas` | `rocpilot-sg6-basic.wav/.cas` |

Na colorida, céu azul, foguete amarelo e
vermelho, colinas verdes e plataforma
vermelha; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido
no `preview-mono.png`); na SG6 o fundo é preto
e a cena vai em blocos coloridos, com o placar
em letras de bloco. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos)
e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM e matriz de teclado via AY
com reg7 reescrito a cada varredura) e confere
**BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$273A`/`$2918`, RG6 `$27A1`/`$297F`, SG6
`$28BD`/`$2A9B` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (opções A/Z/2 valendo no
jogo, ajuda, teclado O/P laterais, I/M motor
e Q descendo mais rápido, bot pegando a
cápsula e pousando até subir de nível, pausa,
três quedas sem motor até o fim do jogo e o
mesmo pelo joystick 1, com Q=baixo descendo e
fogo como motor) e gera os previews PNG:
**31/31 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste no MAME4droid ou em hardware real, e
a versão SG6 não teve teste em hardware.
Também não foram conferidos os detalhes finos
do original além do nome na coletânea pública
(editora, ano e mecânica do original seguem
não localizados; o que há aqui é adaptação
declarada).

Preparado por Marcelo Coelho Silva.
