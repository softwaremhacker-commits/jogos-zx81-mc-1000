# Casse-Briques — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 110 do conjunto **ZX 81 - MC 1000**.
A pasta reservada da sequência é `nightflite/`;
o jogo convertido nela é o substituto declarado
abaixo, com slug `casse-briques`.

## Troca declarada

O título da fila era **Nightflite** (Hewson
Consultants, 1982), mas não se confirmou edição
ZX81 dele nas descrições públicas: é jogo do
**ZX Spectrum 16K** (simulador de voo noturno de
Mike Male; o antecessor da Hewson no ZX81,
**Pilot**, já foi convertido neste conjunto).
O substituto é **Casse-Briques**, com edição
ZX81 confirmada em descrições públicas: **ERE
Informatique, 1983, ZX81 16K**, o quebra-tijolos
francês (raquete, bola e parede de tijolos;
depois relançado em coletânea com Pendu, 1984).
Título e slug `casse-briques` conferidos com
`grep -i` contra as pastas do repositório
(434 títulos) e contra o `CATALOGO-ZX81.md`:
ausentes dos dois. Recriação original a partir
da descrição pública do gênero, sem ROM, código
ou arte copiados; desenhos de parede, valores
e ritmo são adaptação declarada.

## O jogo

Rebata a bola com a raquete e **quebre os 40
tijolos** da parede (5 fileiras de 8; as de cima
valem mais, de 50 a 10 pontos). O ponto de
contato na raquete manda no ângulo de saída, e
tijolo batido de lado inverte a bola na
horizontal. A cada 8 tijolos quebrados cai uma
**cápsula**: pegando, +50 pontos e a raquete
alarga até perder a bola. Bola que passa da
raquete custa uma das **3 vidas**. Limpar a
parede vale 100 mais 25 por vida restante e
abre o nível seguinte, com outro desenho de
parede (4 desenhos em rodízio) e tijolos duros
de duas boladas nas fileiras de cima. Se a bola
rebater 10 vezes sem quebrar tijolo, ela muda
de ângulo sozinha, para não repetir a mesma
trajetória para sempre. No título escolhem-se
as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (velocidade da bola),
**Z** raquete normal ou **larga** e **2**
velocidade da raquete de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** movem a raquete, **I/Q**
  sobem e descem a raquete um pouco (mais perto
  dos tijolos, mais risco), **M** solta a bola.
  Começa com **M**, espaço ou ENTER.
- **Joystick 1**: esquerda/direita movem, cima e
  baixo sobem/descem a raquete (o **Q** da matriz
  é o baixo do joystick 1) e o **fogo** solta a
  bola. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `casse-briques.wav/.cas` | `casse-briques-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `casse-briques-mono.wav/.cas` | `casse-briques-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `casse-briques-sg6.wav/.cas` | `casse-briques-sg6-basic.wav/.cas` |

Na colorida, fundo azul, tijolos vermelhos,
amarelos e verdes por fileira, paredes verdes e
raquete amarela; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a
cena vai em blocos coloridos, com o placar em
letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2968`/`$2B46`, RG6
`$29CC`/`$2BAA`, SG6 `$2AE9`/`$2CC7` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P movendo e I/Q subindo e descendo a raquete,
M soltando a bola, bot seguindo a bola e
quebrando tijolos, cápsula caindo e alargando a
raquete, pausa, parede limpa no normal com
raquete larga subindo de nível, bot fugindo da
bola e perdendo as 3 vidas até o fim do jogo e
o mesmo pelo joystick 1, com Q=baixo descendo a
raquete e fogo soltando a bola) e gera os
previews PNG: **33/33 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública do gênero (desenhos de
parede, valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
