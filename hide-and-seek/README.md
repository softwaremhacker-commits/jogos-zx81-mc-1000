# Hide and Seek — TS1000/ZX81 → CCE MC-1000

Sequência 132 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Original confirmado (sem troca)

O cogitado **Hide and Seek** tem edição
TS1000/ZX81 confirmada: consta como
**Treasure Hunt** nos livros *Your TS/1000
& ZX81* (D. Hergert) e *Byteing Deeper
into your TS/1000* (M. Harrison), e aparece
na coleção **Games** registrada em
Timex/Sinclair Computers (1985, modificada
para o TS/2068), com a nota de que
"Hide & Seek is Treasure Hunt". É distinto
do adventure *Hide and Seek* do ZX Spectrum
(1995, Adventure Probe). O slug
`hide-and-seek` não constava do catálogo nem
do repositório do conjunto nem das pastas da
sequência 132 (conferido antes de fixar e de
novo antes de escrever). Recriação original
pelas regras públicas (procurar o escondido
com dicas de direção), sem ROM, código ou
arte copiados, textos em pt-BR sem acentos
pelo charset da máquina.

## O jogo e as adaptações

Amigos se escondem num parque de **8×5
esconderijos** (árvores, arbustos e caixas).
Mova a moldura e procure: achou, **+200
pontos**; errou, a dica diz **QUENTE**
(distância até 2), **MORNO** (até 4) ou
**FRIO**, mais o **rumo** do amigo mais
próximo. Procurar onde já procurou não
gasta tentativa. Ache todos antes de acabar
as tentativas para fechar a partida, com
bônus de **20 pontos por tentativa** que
sobrar.

Adaptações declaradas: parque 8×5 fixo;
opções no título de **2, 3 ou 4 amigos**
(3 é o padrão; tentativas = 8 por amigo) e
de **dica com ou sem rumo**; pontos, bônus
e relógio no placar. No título: **A** número
de amigos, **B** dica com/sem rumo,
**H** ajuda.

## Controles

- Teclado: **O/P/A/Z** move a moldura,
  **M** ou **ENTER** procura, **T** pausa,
  **R** recomeça. **Q** não faz nada no
  teclado: é o baixo do joystick 1.
- Joystick 1: move nas quatro direções,
  **fogo** procura.
- Quem começa (teclado ou fogo) escolhe o
  modo; não misture os dois no meio.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

- **CG6 colorida**: `hide-and-seek` e
  `hide-and-seek-basic` — parque azul,
  árvores verdes, arbustos vermelhos, caixas
  amarelas, moldura vermelha.
- **RG6 fiel monocromática**:
  `hide-and-seek-mono` e
  `hide-and-seek-mono-basic` — preto sobre
  branco, como no ZX81 (conferido nos
  previews).
- **SG6 em blocos**: `hide-and-seek-sg6` e
  `hide-and-seek-sg6-basic` — tela toda em
  blocos semigráficos (no MC-1000 o SG4/SG6
  é global, via porta $80, sem misturar texto
  e blocos célula a célula; o placar vai em
  letras de bloco). O EMU1000 não renderiza
  SG6 e não há teste em hardware dela.

Para carregar: copie o WAV para a pasta das
ROMs, inicie a máquina até o prompt do
BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; na reserva, `LOAD`, Play
e depois `RUN`.

## Build

`./build.sh` recompila as três versões com o
z88dk `+mc1000` local do Freeway (ou o do
PATH) e confere BSS < $4000 (cabe em 16 KB)
nos seis builds.
BSS_END: CG6 $24F2 / BASIC $26D0;
RG6 $24EF / BASIC $26CD;
SG6 $26DA / BASIC $28B8.

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro
nas três versões num emulador Z80 genérico,
sem pokes (só leitura de variáveis): opções
do título (2/3/4 amigos, dica com/sem rumo),
ajuda, Q inerte no teclado, mover a moldura
nas quatro direções, procura vazia com dica
de distância certa, já-procurou sem gastar
tentativa, pausa, recomeçar, partida
completa com 2 amigos e bônus, e joystick
(mover nas quatro direções, baixo pelo Q e
fogo procurando). Resultado: 35/35
verificações em cada versão. Os previews
(`preview*.png`, 6 no total) saem desse
roteiro e foram conferidos visualmente,
incluindo o preto sobre branco da RG6.

O que o smoke **não** prova: carga de fita,
cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real — isso é
teste de Marcelo no aparelho. A SG6 também
não tem teste em hardware e o EMU1000 não a
renderiza.
