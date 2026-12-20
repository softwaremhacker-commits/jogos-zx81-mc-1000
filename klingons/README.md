# Klingons — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 79 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Dragon's Dogma 2**, mas não há edição
ZX81 dele. O substituto anterior, **Mothership**, era
duplicata da sequência 42 e foi descartado. O substituto é
**Klingons**, da fita **10 Games** da J.K. Greye Software
(1981), confirmado para o **ZX81** e ainda não convertido
neste conjunto (slug `klingons` ausente dos 312 títulos do
repositório e das demais pastas da sequência 79 — Polaris,
War of the Worlds e Galaxy Conflict). A descrição pública
da fita diz: a nave volta de uma expedição de mineração,
encontra a frota de batalha klingon, não tem canhões e deve
abalroar todos com o escudo, vista de cima, com a nave
rolando para baixo e os klingons para cima, e pontos extras
por couraçados e naves capitânia atingidos. Recriação
original dessas regras públicas, sem ROM, código ou arte
copiados.

## O jogo

Sem canhões: você **abalroa** a frota com o **escudo**. Cada
impacto e cada nave que escapa pelo fundo gastam energia do
escudo; com o escudo esgotado, perde-se uma vida.
Adaptações declaradas: cruzador (10 pontos), couraçado de
2 impactos (25) e nave capitânia de 3 impactos (50);
cápsulas de carga da mineração que reparam o escudo (+50);
**impulso** que acelera a nave e reduz o dano do impacto;
frotas com cota de abalroamentos, 3 vidas por jogador,
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita, **A** sobe, **Z** desce e **M** segurado é o
  impulso.
- **Joystick 1**: o **fogo** começa e é o impulso;
  **esquerda/direita/sobe/desce** movem a nave (baixo é o
  **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `klingons.wav/.cas` | `klingons-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `klingons-mono.wav/.cas` | `klingons-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `klingons-sg6.wav/.cas` | `klingons-sg6-basic.wav/.cas` |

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
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores no
título, ajuda, abalroa cruzador subindo com impulso pelo
teclado, move nos dois eixos, fim das 3 vidas sem pokes, e
abalroa e move pelo joystick, com Q=baixo) e gera os
previews PNG. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
