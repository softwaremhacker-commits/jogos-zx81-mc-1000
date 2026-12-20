# Kampvogn — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 91 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Grounded 2** (Obsidian/
Eidos-Montréal, acesso antecipado para Windows e
Xbox Series X/S em 2025 e PlayStation 5 em 2026)
— não há edição ZX81 dele. O substituto é
**Kampvogn**, de Peter Gjørup, confirmado na
lista de jogos do ZX81: *kampvogn* é tanque/
blindado em dinamarquês. Slug `kampvogn` ausente
dos 360 títulos do repositório e reservado nesta
sequência. Recriação original, sem ROM, código
ou arte copiados.

## O jogo

Batalha de tanques vista de cima numa arena com
paredes: cumpra a **cota de abates** de cada onda
antes de o tempo acabar. **Abater** um tanque vale
100 pontos; **quebrar tijolo** vale 10 (o **aço**
não quebra); o **kit de reparo** dá 25 pontos,
+10 de tempo e um **escudo**, que absorve um
impacto; vencer a onda rende 200 pontos mais o
tempo restante e abre a onda seguinte, com cota
maior e menos tempo. Bater ou ser atingido sem
escudo custa uma vida (3 por jogador, progresso
da onda mantido). Adaptações declaradas: arena,
paredes de tijolo destrutíveis e de aço, ondas
com cota, kit, escudo, tempo por onda, 3 vidas,
recorde, três níveis de habilidade (tecla **A** no
título gira 1–3; muda cota, inimigos simultâneos,
velocidade e cadência) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com sua
onda e seu progresso.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e
  atira; **O**/**P**/**A**/**Z** dirigem nas
  quatro direções.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita/sobe/desce** dirigem (baixo
  é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o
  nível e **2** alterna 1/2 jogadores. **T** volta
  ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `kampvogn.wav/.cas` | `kampvogn-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `kampvogn-mono.wav/.cas` | `kampvogn-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `kampvogn-sg6.wav/.cas` | `kampvogn-sg6-basic.wav/.cas` |

Na colorida, a arena é verde, os tijolos
vermelhos, o aço e o tanque do jogador amarelos
e os inimigos vermelhos; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 a arena
é preta, os tijolos azuis e os tanques vermelho
e amarelo em blocos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o
placar vai em letras de bloco numa linha só e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear
a da ROM, matriz de teclado via AY com reg7
reescrito a cada varredura e desenho incremental
— só entidades são apagadas e redesenhadas) e
confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$3C26`/`$3E04`, RG6 `$3C4D`/`$3E2B`,
SG6 `$3CEC`/`$3ECA` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões (nível e jogadores no título, ajuda,
dirige nas quatro direções, atira, robô alinha,
desvia das balas e abate até vencer a onda e
chegar à onda 2 pelo teclado, fim das 3 vidas
sem pokes, e onda completa pelo joystick, com
Q=baixo) e gera os previews PNG: **22/22
verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid
ou em hardware real.

Preparado por Marcelo Coelho Silva.
