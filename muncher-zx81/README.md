# Muncher! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 76 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Super Smash Bros. Ultimate**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo
de luta de 2018 da Bandai Namco Studios/Sora Ltd., publicado
pela Nintendo só para o Nintendo Switch. O substituto é
**Muncher!**, da Silversoft (1982), confirmado para o
**ZX81** nas listas públicas de jogos da máquina e ainda não
convertido neste conjunto — **Munchees** é outro jogo, já
convertido. Recriação original a partir das regras públicas
(clone de Pac-Man), com labirinto e desenhos próprios, sem
ROM, código ou arte copiados.

## O jogo

O comedor limpa os **pontos** do labirinto (10 cada) fugindo
de **quatro fantasmas**. As quatro **pílulas de poder** (50)
deixam os fantasmas azuis e comíveis em cadeia
(200/400/800/1600) por alguns segundos. Quando restam 60
pontos, surge uma **fruta-bonus** (300) sob a casa dos
fantasmas. Comer tudo passa de nível; são **cinco níveis**
de velocidade (os fantasmas aceleram e a pílula dura menos)
e depois deles o jogo segue no ritmo máximo. São **três
vidas**, com vida extra aos 10.000 pontos, e o **túnel**
lateral atravessa para o outro lado.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/L** ou
  **O/P** dirigem para os lados, **K** para cima e **S**
  para baixo. O comedor segue na direção até você virar.
- **Joystick 1**: o **fogo** começa; as direções dirigem
  (**baixo é o Q** da matriz).
- No título, **A** gira o nível inicial (1–5) e **H** mostra
  a ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `muncher.wav/.cas` | `muncher-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `muncher-mono.wav/.cas` | `muncher-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `muncher-sg6.wav/.cas` | `muncher-sg6-basic.wav/.cas` |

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
fita, cores exatas, ritmo nem teclado/joystick no aparelho —
isso fica para o teste no MAME4droid e em hardware real.

Preparado por Marcelo Coelho Silva.
