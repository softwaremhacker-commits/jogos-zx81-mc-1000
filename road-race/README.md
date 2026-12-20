# Road Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 86 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Split Fiction** (Hazelight Studios,
2025, para PlayStation 5, Windows e Xbox Series X/S, e
Nintendo Switch 2 em 2025) — não há edição ZX81 dele. O
substituto é **Road Race** (Meow Micros, 1983), confirmado
para o **ZX81** na lista de jogos do ZX81 e ainda não
convertido neste conjunto (slug `road-race` ausente dos 340
títulos do repositório e reservado nesta sequência;
`stormforce`, outro candidato, já estava reservado por
outro pedido da mesma sequência). Recriação original, sem
ROM, código ou arte copiados; as regras do original não
foram localizadas em fonte acessível, então a corrida de
demolição abaixo é adaptação declarada.

## O jogo

Na **arena cercada de pneus**, derrote o **carro campeão**:
alinhe-se com ele, encare a direção certa e dispare o
**pulso** (50 pontos por acerto). Acertado, ele **recua e
fica atordoado** por alguns segundos; zerada a
**resistência** dele, a arena seguinte é mais exigente
(200 pontos mais o tempo restante). Ele **persegue** o seu
carro e abalroa se encostar ou ficar colado por tempo
demais; **carros rivais** nascem nas bordas e também
abalroam (30 pontos se o pulso os pegar), e o **galão de
combustível** devolve tempo (20 pontos). Adaptações
declaradas: arena de demolição, pulso na direção encarada,
resistência crescente por nível e habilidade, rivais,
combustível, tempo por vida, morto o jogador a resistência
do campeão permanece, 3 vidas por jogador, recorde, três
níveis de habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida (tecla
**2** no título alterna 1/2 jogadores), cada um com seu
nível e resistência.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** dirigem (e encaram a direção) e
  **M** dispara o pulso.
- **Joystick 1**: o **fogo** começa e dispara;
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
| Colorida | CG6 128×192 (`$80=$98`) | `road-race.wav/.cas` | `road-race-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `road-race-mono.wav/.cas` | `road-race-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `road-race-sg6.wav/.cas` | `road-race-sg6-basic.wav/.cas` |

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
incremental, campeão, rivais e tempo pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3976`/`$3B54`, RG6 `$39A7`/`$3B85`, SG6 `$3A35`/`$3C13`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, dirige nas quatro direções e
dispara, derrota o campeão alinhando o pulso até o nível 2
pelo teclado, fim das 3 vidas sem pokes, e missão completa
pelo joystick, com Q=baixo) e gera os previews PNG:
**22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
