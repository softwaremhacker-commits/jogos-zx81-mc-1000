# Columbia — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 101 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Gears of War: E-Day** — jogo
para Xbox Series X/S e Windows (PC), sem edição ZX81
nas descrições públicas. O substituto é **Columbia**,
jogo ZX81 confirmado (Sprites, 1984; consta da lista
pública de jogos do ZX81). Título e slug `columbia`
foram conferidos com `grep -i` contra todas as pastas
do repositório do conjunto (398 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. A pasta foi
reservada com `mkdir` na sequência 101, sem colidir
com as outras pastas da sequência. Recriação
original — cenário, desenho e código próprios, sem
ROM, código ou arte copiados; as descrições públicas
confirmam a edição ZX81, mas não detalham as regras,
e as regras abaixo são a adaptação declarada desta
conversão.

## O jogo

Pilote a nave **Columbia** em órbita sobre a Terra:
resgate **6 satélites** por missão tocando-os (150
pontos cada), atire nos **detritos** que derivam pela
órbita (100 pontos) e desvie das colisões. São **3
vidas** e um relógio por missão; completar a missão
vale 500 mais bônus de tempo, e a missão seguinte
traz detritos mais rápidos e menos tempo. Adaptações
declaradas: propulsor que dobra a velocidade por
alguns segundos (baixo+fogo), recorde, três níveis de
habilidade (tecla **A** no título gira 1–3; muda a
velocidade dos detritos e o tempo) e **dois
jogadores** alternando a partida inteira (tecla **2**
no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e atira;
  **O/P** voa para esquerda/direita, **A** sobe, **Z**
  desce e **Z+M** liga o propulsor.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** voam, **cima** sobe, **baixo**
  desce (baixo é o **Q** da matriz) e **baixo+fogo**
  liga o propulsor.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `columbia.wav/.cas` | `columbia-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `columbia-mono.wav/.cas` | `columbia-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `columbia-sg6.wav/.cas` | `columbia-sg6-basic.wav/.cas` |

Na colorida, espaço azul, Terra verde, nave amarela e
detritos vermelhos; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido
visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 a órbita vai em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$319E`/`$337C`, RG6
`$31C3`/`$33A1`, SG6 `$32CB`/`$34A9` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro,
sem pokes, em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda, voar nas quatro
direções, propulsor e tiro em detrito pelo teclado,
piloto resgatando os 6 satélites até completar a
missão, fim de jogo por colisão; o mesmo pelo
joystick, com Q=desce) e gera os previews PNG:
**21/21 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
