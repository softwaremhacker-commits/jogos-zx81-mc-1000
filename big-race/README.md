# Big Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 90 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Peak** (Aggro Crab/Landfall,
Windows em 2025 e consoles em 2026) — não há edição
ZX81 dele. O substituto é **Big Race** (1983),
confirmado na lista de jogos do ZX81: corrida de
carros. Slug `big-race` ausente dos 356 títulos do
repositório e reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados.

## O jogo

Corrida vertical vista de cima: dirija até o **KM 90**
antes de o tempo acabar. **Ultrapassar** um carro vale
50 pontos; o **latão de combustível** dá 25 pontos e
+8 de tempo; vencer a corrida rende 200 pontos mais o
tempo restante e abre a corrida seguinte, com tráfego
mais rápido e menos tempo. A **grama** segura o carro
(velocidade máxima reduzida fora da pista), bater custa
uma vida (3 por jogador, progresso mantido) e o
**turbo** (3 por corrida) dá um empurrão de velocidade.
Adaptações declaradas: direção contínua,
acelerador/freio/banguela (sem acelerar o carro perde
velocidade), turbo limitado, latão de combustível,
grama que segura, chegada no KM 90 com linha de
chegada visível, tempo, 3 vidas, recorde, três níveis
de habilidade (tecla **A** no título gira 1–3; muda
tráfego e tempo) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna
1/2 jogadores), cada um com sua corrida e seu
progresso.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P** dirigem, **A** acelera, **Z** freia e
  **M** dá o turbo.
- **Joystick 1**: o **fogo** começa e dá o turbo;
  **esquerda/direita** dirigem, **sobe** acelera e
  **desce** freia (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `big-race.wav/.cas` | `big-race-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `big-race-mono.wav/.cas` | `big-race-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `big-race-sg6.wav/.cas` | `big-race-sg6-basic.wav/.cas` |

Na colorida, a pista é azul, a grama verde, as faixas
amarelas e o carro do jogador vermelho; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 a pista é
azul, a grama verde e as faixas amarelas em blocos.
Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco
numa linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só entidades e faixas são redesenhadas) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$33AB`/`$3589`, RG6 `$32E5`/`$34C3`, SG6
`$3468`/`$3646` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
dirige, acelera e freia, turbo, pilota desviando do
tráfego até vencer a corrida e chegar à corrida 2 pelo
teclado, fim das 3 vidas sem pokes, e corrida completa
pelo joystick, com Q=baixo freando) e gera os previews
PNG: **24/24 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
