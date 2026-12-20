# Virus — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 108 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Intergalactic: The Heretic
Prophet**, jogo da Naughty Dog para PlayStation 5
anunciado para 2027 nas descrições públicas (a
caçadora Jordan A. Mun encalhada no planeta
Sempiria) — não há edição ZX81 dele. O substituto
é **Virus**, clássico moderno do ZX81 com edição
confirmada em descrições públicas: Bob's Stuff
(Bob Smith), 2010, ZX81 16K, shoot'em-up em que a
**munição é limitada** para conter o surto do
vírus, com fases e risco de ser sufocado pela
infecção. Título e slug `virus` conferidos com
`grep -i` contra as pastas do repositório (426
títulos) e contra o `CATALOGO-ZX81.md`: ausentes
dos dois. Pasta reservada com `mkdir` nesta
sequência, sem colidir com as demais (alien-rain,
crash e impact são dos agentes paralelos).
Recriação original a partir da descrição pública
da mecânica, sem ROM, código ou arte copiados;
detalhes de fases, valores e ritmo são adaptação
declarada.

## O jogo

Numa arena com paredes internas, você se move nas
quatro direções e atira na direção encarada, mas
a **munição é limitada**: cada tiro conta, e
recargas de +10 surgem na arena de tempos em
tempos (mais cedo quando a munição baixa). As
bolhas do vírus **perseguem você e se
multiplicam** com o tempo até um teto (T no
placar); encostar numa bolha custa uma das **3
vidas**. Destruir uma bolha vale 50 pontos;
limpar a fase vale 100 mais 2 por tiro restante
e abre a seguinte, com mais bolhas, mais rápidas,
teto maior e outro desenho de paredes (4 desenhos
em rodízio). No título escolhem-se as opções:
**A** dificuldade **FACIL/NORMAL/DIFICIL** (ritmo
e multiplicação do vírus), **Z** munição normal
ou **extra** (+12) e **2** velocidade de **1 a
4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **I/Q/O/P** movem (e encaram a
  direção), **M** atira. Começa com **M**, espaço
  ou ENTER.
- **Joystick 1**: direções movem e encaram (o
  **Q** da matriz é o baixo do joystick 1) e o
  **fogo** atira. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `virus.wav/.cas` | `virus-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `virus-mono.wav/.cas` | `virus-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `virus-sg6.wav/.cas` | `virus-sg6-basic.wav/.cas` |

Na colorida, arena azul, paredes verdes, vírus
vermelho e jogador amarelo; na fiel mono,
entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o
fundo é preto e a cena vai em blocos coloridos,
com o placar em letras de bloco. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos) e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$39AD`/`$3B8B`, RG6
`$39D0`/`$3BAE`, SG6 `$3B4D`/`$3D2B` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
I/Q/O/P movendo e encarando, bot que mira e
destrói um vírus gastando munição, multiplicação
do vírus com o tempo, recarga surgindo e sendo
pegada, pausa, fase limpa no fácil com munição
extra subindo de nível, bot que encosta no vírus
e perde as 3 vidas até o fim do jogo e o mesmo
pelo joystick 1, com Q=baixo e fogo atirando) e
gera os previews PNG: **33/33 verificações em
cada uma das três versões** (CG6, RG6 fiel e
SG6), com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.
Também não foram conferidos os detalhes finos do
original além da descrição pública (número de
fases, valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
