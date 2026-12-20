# Condition Red — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 77 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Diablo IV**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de 2023
da Blizzard para plataformas modernas. O substituto é
**Condition Red**, da Work Force (1982), confirmado para o
**ZX81** 16K e ainda não convertido neste conjunto. A
descrição pública da época da versão ZX81 diz: mover para
cima/baixo, disparar lasers, ação rápida em código de
máquina e tabela de recorde. Recriação original dessas
regras públicas, sem ROM, código ou arte copiados.

## O jogo

Sua nave fica à esquerda e só **sobe e desce**, disparando
**lasers** para a direita contra o que vem do outro lado.
Adaptações declaradas: meteoros (10 pontos), naves
defensoras que também atiram (25), mísseis rápidos (40),
ondas a cada 10 acertos, **energia** que drena com o tempo
e quando um inimigo passa, tanque de **combustível** para
recolher (+25 de energia e 15 pontos), 3 vidas, recorde e
três velocidades (tecla **A** no título gira 1–3).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A** sobe,
  **Z** desce e **M** segurado dispara o laser.
- **Joystick 1**: o **fogo** começa e dispara; **cima/baixo**
  movem a nave (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `condition-red.wav/.cas` | `condition-red-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `condition-red-mono.wav/.cas` | `condition-red-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `condition-red-sg6.wav/.cas` | `condition-red-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (sobe/desce e acerta
com o laser pelo teclado até o fim das 3 vidas, e sobe/desce
e acerta pelo joystick, sem pokes) e gera os previews PNG.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
