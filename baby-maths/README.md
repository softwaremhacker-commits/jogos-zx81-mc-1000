# Baby Maths — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 107 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **OD**, de Hideo Kojima
(Kojima Productions/Xbox Game Studios, com Jordan
Peele): projeto de terror para Xbox/PC anunciado
em 2023, sem edição ZX81 nas descrições públicas.
O substituto é **Baby Maths**, com edição ZX81
confirmada nas descrições públicas (Sprites, 1984,
ZX81 16K; lista de jogos ZX81 e catálogo Sinclair):
matemática inicial para crianças. Título e slug
`baby-maths` conferidos com `grep -i` contra as
pastas do repositório (422 títulos) e contra o
catálogo: ausentes. Pasta reservada nesta
sequência, sem colisão com as demais pastas da
sequência 107. Recriação original, sem ROM,
código, arte ou texto copiados; contar maçãs,
somar e subtrair em 10 perguntas com 3 opções,
estrelas e habilidade 1–10 são adaptações desta
versão.

## O jogo

Dez **perguntas** alternando **contar as maçãs**,
**somar** e **subtrair**, cada uma com **3 opções**
e as maçãs desenhadas na tela para ajudar a contar.
Acerto vale **10 + habilidade pontos** e **1
estrela**; com **7 ou mais acertos** você vence.
Dez **níveis de habilidade** (tecla **A** sobe e
**2** desce no título): habilidade maior, números
maiores.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e
  confirma; **A/Z** sobe/desce o cursor nas opções.
- **Joystick 1**: o **fogo** começa e confirma;
  **I/Q** sobe/desce o cursor (baixo é o **Q** da
  matriz).
- No título, **H** mostra a ajuda, **A**/**2** ajustam
  a habilidade 1–10. **T** volta ao título; no fim,
  **M**/fogo abre uma rodada nova.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `baby-maths.wav/.cas` | `baby-maths-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `baby-maths-mono.wav/.cas` | `baby-maths-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `baby-maths-sg6.wav/.cas` | `baby-maths-sg6-basic.wav/.cas` |

Na colorida, maçãs vermelhas com talo verde e
texto amarelo/vermelho sobre fundo azul; na fiel
mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na SG6
o fundo é preto, com maçãs vermelhas e texto em
blocos. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6**
— use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear
a da ROM e matriz de teclado via AY com reg7
reescrito a cada varredura) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6
`$1E37`/`$2015`, RG6 `$1E57`/`$2035`, SG6
`$1E79`/`$2057` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões
(habilidade A/2, ajuda, início pelo teclado, cursor
Z/A, acertar lendo resposta e opções da memória —
sem pokes —, errar de propósito, fechar as 10
perguntas com 9 acertos, voltar ao título e o
mesmo pelo joystick, com Q=baixo e fogo
confirmando) e gera os previews PNG: **26/26
verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
