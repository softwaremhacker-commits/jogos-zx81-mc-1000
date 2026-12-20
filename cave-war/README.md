# Cave War — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 106 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **State of Decay 3** — jogo moderno de
sobrevivência zumbi para Xbox Series X|S, PC e PlayStation 5,
com lançamento em 2027, sem edição ZX81 nas descrições
públicas. O substituto é **Cave War**, edição ZX81 de Steven
Reid (1985) confirmada em descrições públicas: descer um
túnel desviando das paredes e, ao chegar à caverna, explodir
a parede para seguir adiante. Título e slug `cave-war` foram
conferidos com `grep -i` contra todas as pastas do repositório
do conjunto (418 títulos) e contra o `CATALOGO-ZX81.md`:
ausentes dos dois. A pasta foi reservada com `mkdir` na
sequência 106, sem colidir com as outras pastas da sequência.
Recriação original — túnel, desenho e código próprios, sem
ROM, código ou arte copiados.

## O jogo

Pilote a nave pelo **túnel que rola** (240 de distância até a
caverna), sem bater nas **paredes** nem nas **rochas** que
descem — atire nelas para abrir caminho (+20). Na **caverna**,
uma parede de **tijolos** fecha a passagem: exploda **10
tijolos** (+25 cada) para abrir caminho e avançar de nível,
com túnel mais estreito a cada nível. Bater custa uma vida e
devolve a nave ao centro, com invencibilidade breve. No
título, **A** gira a dificuldade (1–3, túnel mais estreito) e
**2** gira as vidas (3 ou 5).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **O/P** e **A/Z** movem a nave; **M** (ou
  espaço/ENTER) começa e atira; **0** volta ao título.
- **Joystick 1**: as **direções** movem a nave (baixo é o
  **Q** da matriz); o **fogo** começa e atira.
- No título, **H** mostra a ajuda, **A** gira a dificuldade
  e **2** gira as vidas. Ao abrir a parede, **M** ou fogo
  segue para o próximo nível.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `cave-war.wav/.cas` | `cave-war-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `cave-war-mono.wav/.cas` | `cave-war-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `cave-war-sg6.wav/.cas` | `cave-war-sg6-basic.wav/.cas` |

Na colorida, paredes verdes sobre fundo azul, nave amarela e
rochas e tiro vermelhos; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido visualmente no
`preview-mono.png` e no `preview-title-mono.png`); na SG6 o
túnel vai em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2BB5`/`$2D93`, RG6 `$2C16`/`$2DF4`, SG6 `$2CF3`/`$2ED1`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro, sem pokes, em emulador Z80 genérico nas três
versões (dificuldade e vidas no título, ajuda, teclado
O/P/A/Z move e M atira, túnel até a caverna e tijolos
explodidos, 0 de volta; o mesmo pelo joystick, com Y/1/I/Q
movendo — Q=baixo — e fogo atirando até explodir tijolo na
caverna) e gera os previews PNG: **29/29 verificações nas
três versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
