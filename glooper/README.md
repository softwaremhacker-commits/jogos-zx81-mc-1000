# Glooper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 75 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Sid Meier's Civilization VI**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo
de 2016 da Firaxis/2K para PC e consoles modernos (a série
começou em 1991, também sem ZX81). O substituto é
**Glooper**, da Quicksilva (1983), confirmado para o
**ZX81 16K** e ainda não convertido neste conjunto —
**Gloops** e **Super Glooper** são outros jogos, já
convertidos. Recriação original a partir das regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Um carro come os **pontos** do labirinto (10 cada) fugindo
de **três carros-fantasma**. As quatro **pílulas de poder**
(50) deixam os fantasmas azuis e comíveis (200) por alguns
segundos — aproveite para caçá-los. Comer todos os pontos
limpa o labirinto e passa de nível; são **sete níveis** de
velocidade (os fantasmas aceleram) e depois deles o jogo
segue no ritmo máximo. São **três vidas** e o **túnel**
lateral atravessa para o outro lado.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/L** ou
  **O/P** dirigem para os lados, **K** para cima e **S**
  para baixo. O carro segue na direção até você virar.
- **Joystick 1**: o **fogo** começa; as direções dirigem
  (**baixo é o Q** da matriz).
- No título, **A** gira o nível inicial (1–7) e **H** mostra
  a ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `glooper.wav/.cas` | `glooper-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `glooper-mono.wav/.cas` | `glooper-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `glooper-sg6.wav/.cas` | `glooper-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (teclado e joystick,
sem pokes: piloto BFS dirige até comer pontos, pega uma
pílula e confere os fantasmas assustados, e perde uma vida
para um fantasma) e gera os previews PNG. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`). O smoke não prova carga de
fita, cores exatas nem ritmo no aparelho — isso fica para o
teste no MAME4droid.

Preparado por Marcelo Coelho Silva.
