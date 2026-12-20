# Sitting Target — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 97 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **007 First Light** — é o jogo de
2026 da IO Interactive (origem do James Bond) para PS5,
Windows, Xbox Series X/S e Nintendo Switch 2, sem edição
ZX81. O substituto, no tema do agente e do alvo, é
**Sitting Target**, clássico com edição ZX81 confirmada
na **Cassette 50** (Cascade, 1983, lista da edição ZX81).
Slug `sitting-target` ausente dos 384 títulos do
repositório e reservado nesta sequência, sem colisão com
os demais conversores. Recriação original, sem ROM,
código ou arte copiados.

## O jogo

Galeria de tiro numa fachada de **12 janelas (4×3)**: o
alvo aparece sentado numa janela e **foge se você
demorar** — a barra sob a fachada mostra o tempo dele.
Mire com o cursor e atire: **5 acertos vencem a rodada**,
**3 fugas** ou **12 tiros** encerram. Cada acerto vale
100 pontos mais bônus de rapidez, com recorde acumulado
entre rodadas, e as rodadas seguintes ficam mais
rápidas. Três níveis de habilidade (tecla **A** no título
gira 1–3; no nível maior o alvo fica menos tempo) e
tecla **2** no título alterna **1 ou 2 alvos**
simultâneos.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e atira;
  **A/Z** sobem/descem a mira e **O/P** movem para
  esquerda/direita (segurar repete).
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** e **cima/baixo** movem a mira
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 alvos. **T** volta ao título;
  no fim da rodada, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `sitting-target.wav/.cas` | `sitting-target-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `sitting-target-mono.wav/.cas` | `sitting-target-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `sitting-target-sg6.wav/.cas` | `sitting-target-sg6-basic.wav/.cas` |

Na colorida, fundo azul, molduras e mira amarelas,
interior das janelas verde e alvo vermelho; na fiel
mono, entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é preto
com a cena em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o painel
vai em letras de bloco e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2853`/`$2A31`, RG6 `$2875`/`$2A53`, SG6
`$297B`/`$2B59` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e alvos no
título, ajuda, mira pelo teclado, rodada completa
mirando no alvo lido da memória sem pokes — 5 acertos em
5 tiros —, próxima rodada completa, e o mesmo pelo
joystick, com Q=baixo descendo a mira) e gera os
previews PNG: **21/21 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
