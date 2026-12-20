# Fun Fair Adventure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 88 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Lies of P: Overture** (DLC/prequel de
2025, para PS4/PS5, Xbox One/Series X|S e PC) — não há
edição ZX81 dele. O substituto é **Fun Fair Adventure**
(Fawkes Computing, 1983), confirmado para o **ZX81 16K**:
aventura ambientada numa feira/parque de diversões. Slug
`fun-fair-adventure` ausente dos 348 títulos do repositório
e reservado nesta sequência (sem duplicar o `fun-park`, que
é outro jogo, de gestão de parque). Recriação original, sem
ROM, código ou arte copiados.

## O jogo

Entre as **barracas** da feira, acerte o **palhaço-chefe**
com a **bola**: alinhe-se com ele, encare a direção certa e
jogue — cada acerto ganha um **prêmio** (50 pontos).
Acertado, ele **recua e fica atordoado** por alguns
segundos; completada a meta de prêmios, a rodada seguinte
pede mais (200 pontos mais o tempo restante). Ele
**persegue** o visitante e pega se encostar ou ficar colado
por tempo demais; **palhacinhos** nascem nas bordas e também
pegam (30 pontos se a bola os acertar), o **ingresso**
devolve tempo (20 pontos) e, a cada cerca de 20 segundos, o
**carrossel gira** e empurra o visitante uma célula na
direção do giro, se a célula estiver livre. Adaptações
declaradas: a aventura de texto original vira uma caçada
arcade na feira — grade de barracas, bola na direção
encarada, meta de prêmios crescente por rodada e
habilidade, palhacinhos, ingresso, carrossel, tempo por
vida, morto o visitante os prêmios restantes permanecem,
3 vidas por jogador, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título
alterna 1/2 jogadores), cada um com seu nível e seus
prêmios.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** joga a bola.
- **Joystick 1**: o **fogo** começa e joga a bola;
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
| Colorida | CG6 128×192 (`$80=$98`) | `fun-fair-adventure.wav/.cas` | `fun-fair-adventure-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `fun-fair-adventure-mono.wav/.cas` | `fun-fair-adventure-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `fun-fair-adventure-sg6.wav/.cas` | `fun-fair-adventure-sg6-basic.wav/.cas` |

Na colorida, o gramado é verde, o visitante amarelo/azul, o
palhaço vermelho e as barracas azuis com toldo listrado; na
fiel mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`). Na SG6 o A/S é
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
incremental, palhaço, palhacinhos, carrossel e tempo pelo
relógio de ticks para o ritmo ser o mesmo nas três versões)
e confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3D35`/`$3F13`, RG6 `$3D5A`/`$3F38`, SG6 `$3DF4`/`$3FD2`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e joga
a bola, acerta o palhaço-chefe alinhando a bola até o nível
2 pelo teclado, carrossel, fim das 3 vidas sem pokes, e
rodada completa pelo joystick, com Q=baixo) e gera os
previews PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
