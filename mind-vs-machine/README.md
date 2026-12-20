# Mind vs. Machine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 94 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Arc Raiders** (Embark Studios, 2025,
PlayStation 5, Windows e Xbox Series X|S) — não há edição
ZX81 dele. O substituto é **Mind vs. Machine** (1982),
clássico ZX81 de 2K da 2-Bit Software, mente contra
máquinas, no mesmo espírito de incursão contra máquinas
letais. Slug `mind-vs-machine` ausente dos 372 títulos do
repositório e reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados; o original é
2K e pouco documentado, então a mecânica abaixo é
adaptação declarada.

## O jogo

Arena de 16×13 células com paredes internas: colete os
**3 núcleos** (+100 cada) para abrir a **porta de
extração** à direita e fuja por ela (+250). Quatro robôs
perseguem você — ser tocado custa uma vida (3 vidas) e
você renasce na entrada. **M/fogo atira** na direção em
que você olha; destruir um robô vale +50 e ele é
reposicionado longe. **2 extrações vencem**; o tempo por
nível acaba e a partida termina. Adaptações declaradas:
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3; muda velocidade dos robôs e o tempo) e **dois
jogadores** alternando a partida inteira (tecla **2** no
título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** movem
  para esquerda/direita, **A/Z** sobem/descem e **M** atira.
- **Joystick 1**: o **fogo** começa e atira; as **direções**
  movem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `mind-vs-machine.wav/.cas` | `mind-vs-machine-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `mind-vs-machine-mono.wav/.cas` | `mind-vs-machine-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `mind-vs-machine-sg6.wav/.cas` | `mind-vs-machine-sg6-basic.wav/.cas` |

Na colorida, o chão é azul com paredes verdes, você de
amarelo e robôs vermelhos; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 a arena é preta com paredes
verdes e entidades em blocos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o placar
vai em letras de bloco numa linha só e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só entidades são redesenhadas) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$31D6`/`$33B4`, RG6 `$31DA`/`$33B8`, SG6 `$32D3`/`$34B1`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, move nas quatro direções,
atira, coleta núcleos, destrói robôs, extrai 2 vezes e
vence pelo teclado sem pokes, fim de jogo, e extração pelo
joystick, com Q=baixo descendo) e gera os previews PNG:
**24/24 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
