# Love and Death — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 93 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Silent Hill f** (Konami, 2025,
PlayStation 5, Xbox Series X/S e Windows) — não há edição
ZX81 dele. O substituto é **Love and Death** (1982), clássico
ZX81 da Automata UK, de Mel Croucher: o ciclo da vida, da
juventude à velhice, com a Morte no encalço. Slug
`love-and-death` ausente dos 368 títulos do repositório e
reservado nesta sequência. Recriação original e
bem-comportada, sem ROM, código ou arte copiados.

## O jogo

Labirinto de 16×13: **recolha os 4 corações** das fases da
vida (chegue ao lado e aperte **M**/fogo; cada coração vale
pontos) e, com todos recolhidos, **saia pela porta** no canto
inferior direito (+200 pontos mais o tempo restante), abrindo
o cenário seguinte. As **figuras da Morte perseguem pelo
caminho mais curto** — ser pego, ou estourar o tempo, custa
uma vida (3 por jogador, corações já recolhidos continuam
recolhidos). Adaptações declaradas: 3 mapas que giram a cada
cenário, Morte extra a partir do terceiro cenário, tempo,
recorde, três níveis de habilidade (tecla **A** no título gira
1–3; muda a velocidade da Morte e o tempo) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com seu cenário.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** andam
  para esquerda/direita, **A/Z** sobem/descem e **M** recolhe
  o coração ao lado.
- **Joystick 1**: o **fogo** começa e recolhe; as
  **direções** andam (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida e no fim de jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `love-and-death.wav/.cas` | `love-and-death-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `love-and-death-mono.wav/.cas` | `love-and-death-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `love-and-death-sg6.wav/.cas` | `love-and-death-sg6-basic.wav/.cas` |

Na colorida, os corredores são verdes, as paredes azuis, os
corações vermelhos e a Morte de manto preto; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81 (conferido
no `preview-mono.png`); na SG6 o chão é preto e paredes,
corações e Mortes vão em blocos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o placar vai em
letras de bloco numa linha só e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e
depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só viajante e Mortes são redesenhados) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3754`/`$3932`, RG6 `$3794`/`$3972`, SG6 `$383C`/`$3A1A`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções, tenta
recolher coração, completa a jornada e sai chegando ao
cenário 2 pelo teclado, fim das 3 vidas sem pokes, e jornada
completa pelo joystick, com Q=baixo descendo) e gera os
previews PNG: **24/24 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
