# Planet Defender — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 96 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Terminator 2D: No Fate** (2025,
Nintendo Switch, PlayStation 4/5, Xbox One/Series X|S e
PC) — não há edição ZX81 dele. O substituto, no mesmo
tema de tiro e defesa, é **Planet Defender**, clássico
com edição ZX81 16K (John Prince Software; também
Lambda 8300, Scan Bit Software). Slug `planet-defender`
ausente dos 380 títulos do repositório e reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

Pilote a nave sobre a cidade e **abata os alienígenas**
que descem oscilando e soltando **bombas**. Cada abate
vale **100 pontos**; cumprir a **quota da onda**
(6 + 2 por nível) sobe o nível, dá **250 de bônus** e
acelera a descida. Você tem **3 vidas**: perde uma se
um alien **pousar**, se uma **bomba** acertar a nave ou
se colidir com um alien — com um instante de
invulnerabilidade ao renascer. Adaptações declaradas:
nave move em quatro direções na faixa inferior, recorde,
três níveis de habilidade (tecla **A** no título gira
1–3; muda velocidade, quantidade e bombas) e **dois
jogadores** alternando a partida inteira (tecla **2**
no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  movem para os lados, **A/Z** sobem/descem e **M**
  atira (segure para tiro contínuo).
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita/cima/baixo** movem a nave (baixo é
  o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `planet-defender.wav/.cas` | `planet-defender-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `planet-defender-mono.wav/.cas` | `planet-defender-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `planet-defender-sg6.wav/.cas` | `planet-defender-sg6-basic.wav/.cas` |

Na colorida, céu azul, nave e tiros amarelos,
alienígenas e bombas vermelhos e chão verde; na fiel
mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o fundo
é preto com a cena em blocos coloridos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2F25`/`$3103`, RG6 `$2F4C`/`$312A`, SG6
`$3054`/`$3232` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, nave pelo teclado, bot que mira e abate
a quota subindo de nível, bombas inimigas, fim de jogo
parado, e o mesmo pelo joystick, com Q=baixo descendo a
nave) e gera os previews PNG: **21/21 verificações nas
três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
