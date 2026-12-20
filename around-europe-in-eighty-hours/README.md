# Around Europe in Eighty Hours — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 86 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **South of Midnight** (Compulsion
Games, Xbox Series X|S e PC em 2025) — não há edição
ZX81 dele. O substituto é **Around Europe in Eighty
Hours** (International Publishing & Software Inc,
1982), confirmado para o **ZX81 16K** e ainda não
convertido neste conjunto (slug
`around-europe-in-eighty-hours` ausente dos 340 títulos
do repositório e reservado nesta sequência; o outro
candidato, Stormforce, já estava reservado por outro
agente da mesma sequência). Recriação original do
gênero público (viagem de tabuleiro), sem ROM, código
ou arte copiados.

## O jogo

A aposta feita num clube de **Londres**: visitar todas
as **cidades-alvo** (vermelhas no mapa de 16 cidades e
28 rotas) e **voltar a Londres em 80 horas**. Mova o
**cursor** até uma cidade ligada por rota à sua e
viaje: cada rota consome **horas e dinheiro** (o
cursor mostra o custo), **atrasos** e **greves**
custam mais, o **cartão postal** escondido numa cidade
dá pontos e dinheiro, e o **rival Sir Roger** vagueia
pelo mapa e rouba 2 horas se encostar em você. O
relógio real também consome 1 hora a cada 8 segundos.
Alvo visitado vale 100 pontos e $40; voltar a tempo
vale 200 mais as horas e o dinheiro restantes, e a
viagem seguinte tem um alvo a mais. São **3 viagens**
por jogador. Adaptações declaradas: mapa, rotas,
alvos, dinheiro, eventos, cartão postal, rival, espera
em hotel, recorde, três níveis de habilidade (tecla
**A** no título gira 1–3: mais alvos e menos dinheiro)
e **dois jogadores** alternando a cada viagem (tecla
**2** no título alterna 1/2 jogadores), cada um com
seu nível, viagens e pontos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** movem o cursor e **M** viaja
  para a cidade sob o cursor (ou espera 4 horas no
  hotel, se o cursor estiver na sua cidade).
- **Joystick 1**: o **fogo** começa e viaja/espera;
  **esquerda/direita/sobe/desce** movem o cursor
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `around-europe.wav/.cas` | `around-europe-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `around-europe-mono.wav/.cas` | `around-europe-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `around-europe-sg6.wav/.cas` | `around-europe-sg6-basic.wav/.cas` |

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
incremental do mapa) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3AA6`/`$3C84`, RG6 `$3AE1`/`$3CBF`,
SG6 `$3AF6`/`$3CD4` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, cursor nas quatro direções, espera no
hotel, viagem completa guiada pelo mapa — alvos lidos das
variáveis e rota planejada por Dijkstra — até voltar a
Londres e subir de nível pelo teclado, fim das 3 viagens
sem pokes esperando no hotel, e viagem completa pelo
joystick, com Q=baixo) e gera os previews PNG:
**22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
