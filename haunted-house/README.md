# Haunted House — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 104 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Blood of Dawnwalker**, RPG de
ação em mundo aberto da Rebel Wolves lançado em 2026
para Windows, PlayStation 5 e Xbox Series X/S
(descrições públicas: Coen, amaldiçoado pelo vampirismo,
tem 30 dias para salvar a família na Europa do século
XIV) — não há edição ZX81 dele. O substituto é
**Haunted House**, aventura com edição ZX81 confirmada
em descrições públicas: o livro da Usborne *Write Your
Own Adventure Programs for Your Microcomputer* (Jenny
Tyler e Les Howarth) traz Haunted House como exemplo de
construção de aventura, com versão ZX81 reduzida a 36
cômodos. Título e slug `haunted-house` conferidos com
`grep -i` contra as pastas do repositório (410 títulos)
e contra o `CATALOGO-ZX81.md`: ausentes dos dois. Pasta
reservada com `mkdir` nesta sequência, sem colidir com
as demais. Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.

## O jogo

Adaptação declarada: a aventura de texto vira
exploração em grade da **casa assombrada**. Pegue os
**6 objetos** — vela, chave, alho, estaca, cruz e moeda
(100 pontos cada) — fugindo dos **fantasmas** que
perseguem você pelos cômodos. O **spray** bane o
fantasma no alcance (50 pontos) e tem cargas limitadas
(começa com 6, +1 por objeto, até 9). Com os 6 objetos
a **porta** se abre: saia antes do **amanhecer**
(60 segundos por casa) para ganhar o bônus e entrar na
casa seguinte, com mais fantasmas e mais rápidos.
Fantasma que encosta ou o amanhecer custam uma vida
(3 no início, extra a cada 2.000 pontos). Habilidade
0–6 (tecla **A** no título) acelera os fantasmas e a
tecla **2** alterna o alcance do spray entre 1 e 2
células.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **O/P** esquerda/direita, **Q** cima,
  **A** baixo, **M** ou **Z** spray (ou espaço/ENTER
  para começar).
- **Joystick 1**: **Y/1** esquerda/direita, **I** cima,
  **baixo** (o **Q** da matriz) desce e o **fogo** usa
  o spray.
- No título, **H** mostra a ajuda, **A** gira a
  habilidade e **2** alterna o alcance do spray.
  **T** volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `haunted-house.wav/.cas` | `haunted-house-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `haunted-house-mono.wav/.cas` | `haunted-house-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `haunted-house-sg6.wav/.cas` | `haunted-house-sg6-basic.wav/.cas` |

Na colorida, casa azul-noite com paredes vermelhas,
jogador e objetos amarelos e fantasmas verdes; na fiel
mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o fundo
é preto e a cena vai em blocos coloridos. Na SG6 o A/S
é global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$33BF`/`$359D`, RG6
`$33EA`/`$35C8`, SG6 `$3546`/`$3724` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (habilidade e
spray no título, ajuda, mover nos quatro sentidos e
usar spray pelo teclado, bot sem pokes pegando os 6
objetos e saindo da casa 1 por BFS desviando e banindo
fantasmas, e o mesmo pelo joystick com Q=baixo, mais
fim de jogo parado nos dois controles) e gera os
previews PNG: **25/25 verificações na CG6 e na SG6 e
26/26 na RG6** (a extra confere o preto sobre branco).
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
