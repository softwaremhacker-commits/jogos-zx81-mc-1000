# CroZXy Road — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 74 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Kerbal Space Program**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo
moderno da Squad, com primeira versão pública em 2011 e
lançamento completo em 2015 para computadores e consoles. O
substituto é **CroZXy Road**, de Bob Smith (2015), reescrita
de Crossy Road confirmada para o **ZX81 16K** e ainda não
convertida neste conjunto. Como na edição ZX81, **não há
moedas** para coletar. A edição ZX81 usa apresentação
isométrica; esta conversão adota vista de cima em faixas,
mantendo as regras. Recriação original a partir dessas
regras públicas, sem ROM, código ou arte copiados.

## O jogo

A galinha atravessa faixas infinitas, um pulo de cada vez, e
o ponto é a **maior distância** alcançada. Na **grama**, as
árvores bloqueiam o pulo. Na **estrada**, carros e caminhões
atropelam. No **rio**, só o tronco salva — e ele carrega a
galinha com a correnteza, então não demore para sair. No
**trilho**, o trem passa rápido. Ficar parado esperando
demais faz a **águia** pegar a galinha. É uma vida só: um
atropelamento, um mergulho, o trem, ser levada pelo rio ou a
águia encerram a partida. Nos níveis iniciais mais altos o
tráfego anda mais rápido e a águia tem menos paciência.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/L** ou
  **O/P** pulam para os lados, **K** pula para a frente e
  **S** para trás. **M** durante o jogo também pula para a
  frente. Segurar não repete o pulo: é um toque por pulo (o
  toque durante a pausa entre pulos fica guardado).
- **Joystick 1**: o **fogo** começa e, durante o jogo, pula
  para a frente; as direções pulam (**baixo é o Q** da
  matriz).
- No título, **A** gira o nível inicial (1–3) e **H** mostra
  a ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `crozxy-road.wav/.cas` | `crozxy-road-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `crozxy-road-mono.wav/.cas` | `crozxy-road-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `crozxy-road-sg6.wav/.cas` | `crozxy-road-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (teclado e joystick,
sem pokes: o piloto observa as faixas e só pula em janela
segura, atravessa até a distância 6 pelo teclado e 4 pelo
joystick, e a águia pega quem fica parado) e gera os
previews PNG. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`). O smoke não prova
carga de fita, cores exatas nem ritmo no aparelho — isso
fica para o teste no MAME4droid.

Preparado por Marcelo Coelho Silva.
