# Zedman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 105 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **John Carpenter's Toxic
Commando** — FPS cooperativo da Saber Interactive /
Focus Entertainment lançado em 12/03/2026 para PC,
PlayStation 5 e Xbox Series X|S, sem edição ZX81 nas
descrições públicas. O substituto é **Zedman**, com
edição ZX81 16K confirmada nas descrições públicas
(Babtech, 1982; resenha na Sinclair User n. 6, de
setembro de 1982): um rato num labirinto 19×19 come os
pontos fugindo de quatro fantasmas, e os sinais de
dólar dos cantos tornam os fantasmas comestíveis por
pouco tempo. Título e slug `zedman` conferidos com
`grep -i` contra as pastas do repositório (414 títulos)
e contra o catálogo: ausentes. Pasta reservada nesta
sequência, sem colisão com as demais pastas da
sequência 105. Recriação original, sem ROM, código,
arte ou texto copiados; labirinto, pontuação e
adaptações (túnel lateral, bônus de fase e vida extra)
são desta versão.

## O jogo

Guie o **rato** pelo labirinto 19×19 e coma todos os
**167 pontos** (10 pontos cada; os quatro **sinais dos
cantos** valem 50). Ao comer um sinal, os **quatro
fantasmas** ficam comestíveis por pouco tempo — e
escorregadios, como avisava a resenha original: valem
200/400/800/1600 em sequência, e os olhos voltam para
a casa central. Ser pego custa 1 de **3 vidas**; limpar
o labirinto dá **+500** e abre o nível seguinte, mais
rápido; aos **5000 pontos** ganha uma vida extra. Os
fantasmas saem da casa um a um e têm temperamentos
próprios (perseguição, emboscada, dispersão pelos
cantos e timidez), com fases alternadas de dispersão.
Dez **níveis de habilidade** (tecla **A** sobe e **2**
desce no título): habilidade maior, fantasmas mais
rápidos e sinal mais curto. Há um **túnel** lateral na
linha da casa dos fantasmas.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  lados, **A/Z** sobe/desce (a direção fica memorizada
  até a próxima esquina).
- **Joystick 1**: o **fogo** começa; **I/Q/Y/1**
  direcionam (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A**/**2** ajustam
  a habilidade 1–10. **T** volta ao título; no fim do
  jogo, **M**/fogo abre um jogo novo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `zedman.wav/.cas` | `zedman-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `zedman-mono.wav/.cas` | `zedman-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `zedman-sg6.wav/.cas` | `zedman-sg6-basic.wav/.cas` |

Na colorida, paredes verdes e pontos amarelos sobre
fundo azul, rato amarelo e fantasmas vermelhos (verdes
quando comestíveis); na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto, com
paredes e pontos azuis em blocos, rato amarelo e
fantasmas vermelhos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas `-basic`,
`LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM e matriz de teclado via AY com reg7 reescrito
a cada varredura) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$39CA`/`$3BA8`, RG6
`$39ED`/`$3BCB`, SG6 `$3835`/`$3A13` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões (habilidade
A/2, ajuda, início pelo teclado, Z descendo, comer
pontos navegando por BFS sobre o labirinto conhecido
e lendo as posições da memória — sem pokes —, sinal
do canto, comer um fantasma, perder as vidas até o
fim de jogo, voltar ao título e o mesmo pelo joystick,
com Q=baixo) e gera os previews PNG: **23/23
verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou em
hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
