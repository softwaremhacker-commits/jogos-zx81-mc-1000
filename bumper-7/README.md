# Bumper 7 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 95 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Metroid Prime 4: Beyond** (2025,
Nintendo Switch e Switch 2) — não há edição ZX81 dele. O
substituto é **Bumper 7** (1981), clássico ZX81 de 1K da
Axis Software. As regras originais não estão documentadas
na fonte consultada; esta é uma recriação livre a partir
do título (rebatedor, bola e sete bumpers), sem afirmar
fidelidade às regras do cassete de 1K. Slug `bumper-7`
ausente dos 376 títulos do repositório e da sequência 95,
reservado nesta sequência. Recriação original, sem ROM,
código ou arte copiados.

## O jogo

Mesa com **sete bumpers** de dois toques: cada toque vale
**50 pontos** e derrubar os sete limpa a mesa com **bônus
de 200**; a próxima onda desloca os bumpers e acelera a
bola. A fileira de **tijolos** vale **10 pontos** cada e o
rebatedor **5** por rebatida, com ângulo conforme o ponto
de contato. Adaptações declaradas: **empurrão da mesa**
(A/Z no teclado; I/Q no joystick, com Q empurrando a bola
para baixo) e **tilt** aos três empurrões seguidos, saque
com **M**/fogo (automático após 5 s), recorde, três níveis
de habilidade (tecla **S** no título gira 1–3; muda a
velocidade da bola e a largura do rebatedor) e **dois
jogadores** alternando a cada bola perdida (tecla **2** no
título).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e lança a bola;
  **O/P** movem o rebatedor, **A/Z** empurram a mesa.
- **Joystick 1**: o **fogo** começa e lança; **esquerda/direita**
  movem, **cima** empurra para a esquerda e **baixo** (o **Q**
  da matriz) empurra a bola para baixo.
- No título, **H** mostra a ajuda, **S** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `bumper-7.wav/.cas` | `bumper-7-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `bumper-7-mono.wav/.cas` | `bumper-7-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `bumper-7-sg6.wav/.cas` | `bumper-7-sg6-basic.wav/.cas` |

Na colorida, mesa azul, bumpers vermelhos, tijolos verdes e
rebatedor amarelo; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com bumpers e
tijolos em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o placar vai em
letras de bloco numa linha só e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$2A76`/`$2C54`, RG6 `$2A99`/`$2C77`, SG6
`$2B3C`/`$2D1A` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico nas
três versões (nível e jogadores no título, ajuda, move nas
duas direções, lança a bola, bot segue a bola e limpa a mesa
de 7 bumpers sem pokes, fim de jogo sem pokes com o
rebatedor parado no canto, e acertos pelo joystick, com
Q=baixo empurrando a bola) e gera os previews PNG: **22/22
verificações nas três versões**. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
