# Treasure Island — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 80 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Palworld**, mas não há edição ZX81
dele: é da Pocketpair, para PC, Xbox, PlayStation e Mac.
O substituto é **Treasure Island**, da Bamby Software
(1983), confirmado para o **ZX81** 16K, gênero arcade
(catálogo Sinclair Library e lista de jogos do ZX81), e
ainda não convertido neste conjunto (slug
`treasure-island` ausente dos 316 títulos do repositório;
na sequência 80 havia apenas `frogs`). Recriação original
a partir do título e do gênero públicos, sem ROM, código
ou arte copiados.

## O jogo

Ilha vista de cima: pegue os **baús de ouro** (50 pontos,
cota de 4 por ilha) fugindo dos **piratas** que perseguem
você. A **espada** (fogo) afasta o pirata próximo (25
pontos se ele cair; o capitão aguenta dois golpes), o
**barril de rum** recupera energia e cada contato com
pirata tira 25 de energia. Adaptações declaradas: cota
por ilha, energia, 3 vidas por jogador, recorde, três
níveis de habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida (tecla
**2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita, **A** sobe, **Z** desce e **M** é a espada.
- **Joystick 1**: o **fogo** começa e é a espada;
  **esquerda/direita/sobe/desce** movem o caçador (baixo é o
  **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `treasure-island.wav/.cas` | `treasure-island-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `treasure-island-mono.wav/.cas` | `treasure-island-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `treasure-island-sg6.wav/.cas` | `treasure-island-sg6-basic.wav/.cas` |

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
seis: CG6 `$31AE`/`$338C`, RG6 `$31D9`/`$33B7`, SG6
`$3379`/`$3557` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda, pega
baú subindo com espada pelo teclado, move nos dois eixos,
fim das 3 vidas sem pokes com os piratas perseguindo, e
baú e movimento pelo joystick, com Q=baixo) e gera os
previews PNG: **21/21 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
