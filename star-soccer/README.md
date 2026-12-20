# Star Soccer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 88 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Rematch** (Sloclap, 2025, PS5,
Windows e Xbox Series X|S) — não há edição ZX81 dele.
O substituto é **Star Soccer** (Watson Software
Services), confirmado como original do **ZX81**:
futebol por comandos de texto **P** (passe), **R**
(corrida) e **S** (chute), partidas avulsas entre 24
times (12 ingleses e 12 das seleções da Copa de 1982);
a edição ZX Spectrum é posterior. Slug `star-soccer`
ausente dos 348 títulos do repositório e reservado
nesta sequência. Recriação original do gênero público,
sem ROM, código ou arte copiados.

## O jogo

Versão de ação no **gramado** entre **cones**: você é o
**craque** com a bola e enfrenta a **barreira** de três
defensores. Alinhe-se, encare a direção certa e
**chute** — cada acerto vence um defensor (50 pontos).
Acertada, a barreira **recua e fica atordoada** por
alguns segundos; vencidos todos os defensores, sai o
**gol** (200 pontos mais o tempo restante) e a partida
seguinte é mais dura. A barreira **avança** e desarma
se encostar ou ficar colada por tempo demais;
**marcadores** nascem nas bordas e também desarmam
(30 pontos se o chute os pegar), a **garrafa de
energia** devolve tempo (20 pontos) e, a cada cerca de
20 segundos, o **vento no campo** empurra o craque uma
célula na direção do vento, se a célula estiver livre.
Adaptações declaradas: gramado, cones, chute na direção
encarada, defensores crescentes por partida e
habilidade, marcadores, garrafa, vento, tempo por
posse, desarmado os defensores restantes permanecem,
3 posses por jogador, recorde, três níveis de
habilidade (tecla **A** no título gira 1–3) e **dois
jogadores** alternando a cada posse perdida (tecla
**2** no título alterna 1/2 jogadores), cada um com seu
nível e seus defensores.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** chuta.
- **Joystick 1**: o **fogo** começa e chuta;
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
| Colorida | CG6 128×192 (`$80=$98`) | `star-soccer.wav/.cas` | `star-soccer-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `star-soccer-mono.wav/.cas` | `star-soccer-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `star-soccer-sg6.wav/.cas` | `star-soccer-sg6-basic.wav/.cas` |

Na colorida, o gramado é verde, o craque amarelo, os
defensores vermelhos e os cones azuis; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`). Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o placar vai
em letras de bloco numa linha só e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, barreira, marcadores, vento e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3B5F`/`$3D3D`, RG6 `$3B82`/`$3D60`, SG6 `$3C22`/`$3E00`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
chuta, vence a barreira alinhando o chute até a partida 2 pelo
teclado, vento no campo, fim das 3 posses sem pokes, e gol
completo pelo joystick, com Q=baixo) e gera os previews PNG:
**23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
