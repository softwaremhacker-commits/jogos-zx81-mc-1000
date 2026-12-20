# Martian Knock Out — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 89 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Alters** (11 bit studios, PC,
PS5 e Xbox em 2025) — não há edição ZX81 dele. O
substituto é **Martian Knock Out** (Sinclair/ICL, cassete
Super Programs 5, 1982), confirmado para o **ZX81** na
lista de programas da cassete (ZX81 + 16K). Slug
`martian-knock-out` ausente das 352 entradas do
repositório e reservado nesta sequência (`labyrinth` já
estava reservado por outro título da mesma sequência).
Recriação original, sem ROM, código ou arte copiados.

## O jogo

O **astronauta** percorre a base marciana entre rochas
pegando **tanques de oxigênio** (50 pontos): juntada a
cota do nível, a **eclusa** abre e entrar nela fecha a
missão (200 pontos mais o tempo restante), com a base
seguinte pedindo mais tanques. **Marcianos** nascem nas
bordas, perseguem pela base e pegam o astronauta se
encostarem (30 pontos se o **raio**, disparado na direção
encarada, os atordoar); **fendas de lava** matam quem
pisar nelas, as **pegadas** marcam as células já pisadas
e a cada cerca de 20 segundos a **tempestade de poeira**
empurra o astronauta uma célula, se não houver rocha.
Adaptações declaradas: base de rochas, cota de oxigênio,
eclusa, marcianos, raio, lava, pegadas, tempestade, tempo
por vida, morto o astronauta o oxigênio já pego permanece
e as pegadas somem, 3 vidas por jogador, recorde, três
níveis de habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida (tecla
**2** no título alterna 1/2 jogadores), cada um com seu
nível e seus tanques.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** dispara o raio.
- **Joystick 1**: o **fogo** começa e dispara o raio;
  **esquerda/direita/sobe/desce** andam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `martian-knock-out.wav/.cas` | `martian-knock-out-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `martian-knock-out-mono.wav/.cas` | `martian-knock-out-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `martian-knock-out-sg6.wav/.cas` | `martian-knock-out-sg6-basic.wav/.cas` |

Na colorida, o solo é amarelo, as rochas verdes, o
astronauta e a lava vermelhos, os marcianos verdes e os
tanques azuis; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`); na
SG6 o solo é amarelo sobre fundo preto. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com blocos), o
placar vai em letras de bloco numa linha só e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real
para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, marcianos, tempestade e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3ABB`/`$3C99`, RG6 `$3ABE`/`$3C9C`, SG6 `$3B5E`/`$3D3C`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
dispara o raio, pega o oxigênio e entra na eclusa guiado
por BFS — evitando rochas, lava e marcianos — até o nível
2 pelo teclado, tempestade, fim das 3 vidas sem pokes, e
fuga completa pelo joystick, com Q=baixo) e gera os
previews PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
