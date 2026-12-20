# Arcade Action — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 92 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Ninja Gaiden: Ragebound**
(The Game Kitchen/Dotemu, lançado em 31/07/2025 para
PC, Switch, PlayStation e Xbox) — não há edição ZX81
dele. O substituto é **Arcade Action** (Micromega,
1983), clássico ZX81 de 1K com cinco jogos numa fita:
**Overtaker**, **Missile Man**, **Spacefighter
Pilot**, **Greedy Gobbler** e **Extra Terrestrial**.
Slug `arcade-action` ausente dos 364 títulos do
repositório e reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados.

## Os jogos

No título, **1–5** (ou **Y**, que gira) escolhe o
jogo, **A** gira a habilidade (1–3) e **H** mostra a
ajuda. Cada jogo tem 3 vidas, tempo, recorde e
rodadas seguintes mais rápidas; completar a cota
fecha a rodada (+200 mais o tempo restante):

1. **Overtaker** — ultrapasse **8 carros** (+50
   cada); quanto mais rápido, mais pontos por tempo.
   Bater ou estourar o tempo custa uma vida.
2. **Missile Man** — destrua os **8 alienígenas**
   (+100 cada) antes que desçam ou acertem você.
3. **Spacefighter Pilot** — destrua os **6 canhões**
   (+100 cada) protegendo a nave-mãe, que aguenta
   3 impactos dos tiros do solo.
4. **Greedy Gobbler** — coma **24 pontos** do
   labirinto fugindo dos 3 fantasmas.
5. **Extra Terrestrial** — bombardeie as **6
   cidades** (+100 cada) desviando dos tiros do solo.

Adaptações declaradas: menu 1–5 com habilidade,
vidas, tempo e recorde comuns aos cinco; Overtaker
com freio; Gobbler completa a rodada com 24 pontos
comidos (não o labirinto inteiro); Pilot com a
nave-mãe de 3 impactos e 6 canhões; Terrestrial com
6 cidades e altura livre do disco.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O/P** esquerda/direita, **A/Z** sobe/desce (no
  Overtaker, acelera/freia) e **M** atira/bombardeia.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem, **sobe/desce** controlam
  a altura/velocidade (baixo é o **Q** da matriz).
- **T** volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `arcade-action.wav/.cas` | `arcade-action-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `arcade-action-mono.wav/.cas` | `arcade-action-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `arcade-action-sg6.wav/.cas` | `arcade-action-sg6-basic.wav/.cas` |

Na colorida, o céu é azul, o chão verde e as
entidades amarelas e vermelhas; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é
preto e tudo vai em blocos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o
placar vai em letras de bloco numa linha só e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$3D5C`/`$3F3A`, RG6 `$3D7E`/`$3F5C`, SG6
`$3E16`/`$3FF4` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (habilidade e escolha 1–5/Y, ajuda, os
cinco jogos pelo teclado — ultrapassa carros, acerta
alienígena, destrói canhão, come pontos e bombardeia as
6 cidades fechando a rodada —, fim das 3 vidas sem pokes
e rodada completa pelo joystick, com Q=baixo descendo) e
gera os previews PNG: **36/36 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
