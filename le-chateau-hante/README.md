# Le Château Hanté — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 82 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Silent Hill 2**, survival horror da
Konami de 2001 para PlayStation 2 (depois Xbox e Windows) —
não há edição ZX81 dele. O substituto é **Le Château Hanté**
(Sprites, 1984), jogo confirmado para o **ZX81 com 16K** e
ainda não convertido neste conjunto (slug `le-chateau-hante`
ausente dos 324 títulos do repositório e das demais pastas
da sequência 82). O título francês é "o castelo assombrado",
no espírito de terror do pedido. Recriação original a partir
do título/tema público, sem ROM, código ou arte copiados.

## O jogo

Suba o castelo andar a andar pelas **escadas**, ache as
**3 chaves** escondidas nos andares e fuja das **gárgulas**
que despencam do teto — elas piscam um aviso no alto antes
de cair. Adaptações declaradas: a **porta do topo só abre
com as 3 chaves** (50 pontos cada uma, 10 por andar novo,
100 mais o tempo restante pela saída), tempo por vida
(75/60/45 s conforme a habilidade), **corrente de ar**
empurrando o visitante a partir do nível 3, escadas e
chaves mudando de lugar a cada nível, gárgulas mais
frequentes e rápidas nos níveis seguintes, 3 vidas por
jogador, recorde, três níveis de habilidade (tecla **A** no
título gira 1–3) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna 1/2 jogadores),
cada um com seu nível e suas chaves. Gárgula na cabeça ou
tempo esgotado custa uma vida; as chaves já achadas ficam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** sobe pela escada, **Z**
  desce pela escada e **M** também sobe.
- **Joystick 1**: o **fogo** começa e sobe;
  **esquerda/direita/sobe/desce** andam e sobem (baixo é
  o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `le-chateau-hante.wav/.cas` | `le-chateau-hante-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `le-chateau-hante-mono.wav/.cas` | `le-chateau-hante-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `le-chateau-hante-sg6.wav/.cas` | `le-chateau-hante-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, gárgulas e tempo pelo relógio de ticks para o
ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$3460`/`$363E`,
RG6 `$3483`/`$3661`, SG6 `$3536`/`$3714` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, move nos dois eixos, sobe pelas escadas
achando as 3 chaves até a porta do topo pelo teclado
desviando das gárgulas, fim das 3 vidas sem pokes, e sobe
e move pelo joystick, com Q=baixo) e gera os previews PNG:
**21/21 verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
