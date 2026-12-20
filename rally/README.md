# Rally — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 90 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Tony Hawk's Pro Skater 3+4**
(Iron Galaxy/Activision, 2025, para Switch, PlayStation,
Xbox e PC) — não há edição ZX81 dele. O substituto é
**Rally** (Microsoft Ltda, Brasil, 1983), confirmado para
o **ZX81** 16K: corrida de rally em um labirinto, testando
habilidade e reflexos, evitando carros de ataque e
obstáculos no trajeto, segundo a descrição da época. Slug
`rally` ausente dos 356 títulos do repositório e reservado
nesta sequência. Recriação original, sem ROM, código ou
arte copiados.

## O jogo

O **carro** percorre o circuito em labirinto atrás das
**bandeiras** de controle (50 pontos cada): juntada a cota
do nível, a **chegada** quadriculada abre e entrar nela
fecha a volta (200 pontos mais o tempo restante), com o
circuito seguinte espelhado e pedindo mais bandeiras.
**Barreiras** e **cones** bloqueiam o caminho, **manchas
de óleo** fazem o carro deslizar uma célula a mais na
direção encarada e as **marcas de pneu** mostram por onde
ele já passou. Os **carros de ataque** nascem nas bordas e
perseguem pelo caminho mais curto — se encostarem, é uma
vida a menos, e as bandeiras já pegas permanecem. O
**turbo** (tecla de fogo, 3 por circuito) avança 2 células
na direção encarada e não é gasto se o caminho estiver
barrado. Adaptações declaradas: circuito de cima com
barreiras e cones, bandeiras que abrem a chegada, carros
de ataque perseguidores (dois nos níveis mais altos),
óleo que desliza, turbo limitado, marcas de pneu, tempo
por vida, 3 vidas por jogador, recorde, três níveis de
habilidade (tecla **A** no título gira 1–3; muda cota,
tempo e velocidade dos carros de ataque) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com seu nível e
suas bandeiras.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** dirigem e **M** aciona o turbo.
- **Joystick 1**: o **fogo** começa e aciona o turbo;
  **esquerda/direita/sobe/desce** dirigem (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `rally.wav/.cas` | `rally-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `rally-mono.wav/.cas` | `rally-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `rally-sg6.wav/.cas` | `rally-sg6-basic.wav/.cas` |

Na colorida, a grama é verde, a pista amarela, o carro e
as bandeiras vermelhos e as barreiras e os carros de
ataque azuis; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`); na
SG6 a pista é amarela, as barreiras azuis e o fundo preto.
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
incremental e carros de ataque e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3D33`/`$3F11`, RG6 `$3D85`/`$3F63`, SG6
`$3D49`/`$3F27` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
dirige nas quatro direções e bate na barreira, desliza no
óleo, aciona o turbo, pega as bandeiras e chega guiado por
BFS — evitando os carros de ataque — até o nível 2 pelo
teclado, fim das 3 vidas sem pokes, e circuito completo
pelo joystick, com Q=baixo) e gera os previews PNG:
**24/24 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
