# Gun Command — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 93 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Battlefield 6** (Battlefield Studios/EA,
2025, Windows, PlayStation 5 e Xbox Series X/S) — não há edição
ZX81 dele. O substituto é **Gun Command** (1982), clássico ZX81
16K da *Cassette Two* de Michael Orwin: interceptar os mísseis
que atravessam a tela. Slug `gun-command` ausente dos 368 títulos
do repositório e reservado nesta sequência. Recriação original,
sem ROM, código ou arte copiados.

## O jogo

Mísseis atravessam o céu nos dois sentidos; na borda, viram e
descem uma fileira rumo às bases. **Mova o canhão** pela base,
**suba e desça a mira** e **atire** (M/fogo): o projétil sobe e
explode na altura da mira, derrubando o que estiver no raio
(acerto direto também derruba; cada míssil vale 100 a 180 pontos,
mais alto vale mais). Limpe a **cota da onda** (8 acertos na
primeira, até 12) para avançar, com bônus de 200 mais o tempo
restante; ondas seguintes trazem mais mísseis e menos tempo.
Míssil no chão, ou estourar o tempo, custa uma vida (3 por
jogador, acertos da onda já feitos ficam). Adaptações declaradas:
mira em duas alturas móveis, virada com descida na borda, tempo,
recorde, três níveis de habilidade (tecla **A** no título gira
1–3; muda a velocidade dos mísseis e o tempo) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título alterna
1/2 jogadores), cada um com sua onda.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** movem o
  canhão, **A/Z** sobem/descem a mira e **M** atira.
- **Joystick 1**: o **fogo** começa e atira; **esquerda/direita**
  movem o canhão e **cima/baixo** a mira (baixo é o **Q** da
  matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `gun-command.wav/.cas` | `gun-command-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `gun-command-mono.wav/.cas` | `gun-command-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `gun-command-sg6.wav/.cas` | `gun-command-sg6-basic.wav/.cas` |

Na colorida, o céu é azul, o chão verde, as bases e o canhão
amarelos e os mísseis e a explosão vermelhos; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o céu é preto e bases, mísseis e
explosão vão em blocos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o placar vai em letras de
bloco numa linha só e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e
depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só canhão, mira, mísseis, projétil e explosão são
redesenhados) e confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$31D4`/`$33B2`, RG6 `$31FB`/`$33D9`, SG6
`$32B7`/`$3495` (gaming/BASIC). `tests/smoke_z80.py <binário>`
roda o mesmo roteiro em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda, canhão e mira nas quatro
direções, atira, limpa a onda 1 mirando nos mísseis pelo
teclado, fim das 3 vidas sem pokes, e onda completa pelo
joystick, com Q=baixo descendo a mira) e gera os previews PNG:
**24/24 verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
