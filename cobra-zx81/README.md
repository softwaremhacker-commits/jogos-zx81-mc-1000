# Cobra — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 91 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Wuchang: Fallen Feathers**
(Leenzee/505 Games, lançado em 24/07/2025 para
PlayStation 5, Xbox Series X/S e Windows) — não há
edição ZX81 dele. O substituto é **Cobra**
(Loriciels, 1984), confirmado na lista de jogos do
ZX81. Slug `cobra-zx81` ausente dos 360 títulos do
repositório e reservado nesta sequência — distinto
do *Cobra* da Ocean (1986, só Spectrum/C64/CPC).
Recriação original, sem ROM, código ou arte copiados.

## O jogo

A cobra caça no jardim cercado: coma **10 sapos**
(+20 cada, crescendo um segmento por sapo) para
completar a fase e avançar, com mais flores e
ritmo mais rápido. Bater na **cerca**, numa
**flor** ou no **próprio corpo** custa uma vida
(3 por jogador, sapos da fase mantidos). O **rato
bônus** aparece com prazo e vale +50. O **veneno**
(3 por fase) destrói a flor até três casas à
frente (+5). Completar a fase rende 200 pontos
mais o tempo restante; se o **tempo** acabar,
também perde uma vida. Adaptações declaradas:
jardim em grade, cota de 10 sapos, rato bônus com
prazo, veneno limitado, tempo por fase, 3 vidas,
recorde, três níveis de habilidade (tecla **A** no
título gira 1–3; muda ritmo, flores e tempo) e
**dois jogadores** alternando a cada vida perdida
(tecla **2** no título alterna 1/2 jogadores),
cada um com sua fase e seu progresso.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **Q**/**A** sobem/descem, **O**/**P** vão para
  esquerda/direita e **M** cospe o veneno.
- **Joystick 1**: o **fogo** começa e cospe o
  veneno; **sobe/desce** e **esquerda/direita**
  dirigem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `cobra-zx81.wav/.cas` | `cobra-zx81-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `cobra-zx81-mono.wav/.cas` | `cobra-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `cobra-zx81-sg6.wav/.cas` | `cobra-zx81-sg6-basic.wav/.cas` |

Na colorida, o jardim é verde, a cobra amarela de
cabeça vermelha, os sapos e flores azuis e a cerca
amarela; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o jardim é verde com
cobra e cerca amarelas em blocos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco numa
linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só cabeça, pescoço e cauda são redesenhados
a cada passo) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$34D8`/`$36B6`, RG6 `$34FC`/`$36DA`, SG6
`$3599`/`$3777` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
dirige Q/O/A/P, veneno, autopiloto BFS come os 10 sapos
e chega à fase 2 pelo teclado, fim das 3 vidas sem
pokes, e fase completa pelo joystick, com Q=baixo) e
gera os previews PNG: **22/22 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
