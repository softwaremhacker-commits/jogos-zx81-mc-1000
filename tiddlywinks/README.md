# Tiddlywinks — ZX81 → CCE MC-1000

Sequência 130 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Original confirmado (sem troca)

O cogitado era **Tiddlywinks** e a edição
ZX81 existe: type-in de **Tim Grubb** para
o **ZX81 de 1K**, publicado na revista
**Sinclair Programs** de janeiro/fevereiro
de 1983. Na descrição da revista, as fichas
são numeradas de 1 a 3, a cada turno
escolhe-se a ficha e a força do salto para
ela cair no pote no meio da tela, e o
computador conta as tentativas até todas
caírem no pote. Não é o *Tiddly Drinks* do
ZX Spectrum (1987), que é outro jogo. O slug
`tiddlywinks` não constava do catálogo nem
do repositório do conjunto nem das pastas da
sequência 130 (conferido antes de fixar e de
novo antes de escrever). Recriação original
pelas regras públicas, sem ROM, código ou
arte copiados, textos em pt-BR sem acentos
pelo charset da máquina.

## O jogo e as adaptações

As fichas numeradas ficam na parte de baixo
da mesa e o pote, no centro. Escolha a ficha,
mire e regule a força do salto: a ficha voa
em arco (com sombra no chão) e cai onde a
mira e a força mandarem, rebatendo nas
bordas da mesa. Cair no pote vale **100
pontos**; cada salto custa **5**; terminar
abaixo do par (4 saltos por ficha) rende
**bônus de 20 por salto economizado**. O
placar mostra fichas no pote, pontos,
tentativas e força. Depois de cada salto a
seleção avança sozinha para a próxima ficha
que ainda está fora.

Adaptações declaradas: além da força do
original, entra a **mira com ângulo** (passos
de 5 graus, com pontinhos de mira), o salto
**animado com sombra e rebote** nas bordas,
opções de **3, 6 ou 9 fichas** e **vento**
opcional (desvia o pouso para o lado, valor
mostrado no placar e sorteado a cada turno),
pontos, bônus e relógio. Sem vento o pouso é
exato: mira e força certas caem no pote. No
título: **A** número de fichas, **B** vento,
**H** ajuda.

## Controles

- Teclado: **O/P** gira a mira, **A/Z**
  aumenta/diminui a força, **M** ou **ENTER**
  salta, **N** troca de ficha, **1 a 9**
  escolhe a ficha pelo número, **T** pausa,
  **R** recomeça. **Q** não faz nada no
  teclado: é o baixo do joystick 1.
- Joystick 1: esquerda/direita gira a mira,
  cima/baixo regula a força, **fogo** salta
  (a seleção avança sozinha a cada salto).
- Quem começa (teclado ou fogo) escolhe o
  modo; não misture os dois no meio.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

- **CG6 colorida**: `tiddlywinks` e
  `tiddlywinks-basic` — mesa azul com borda
  amarela sobre feltro verde, pote vermelho
  e fichas numeradas amarelas, vermelhas e
  verdes.
- **RG6 fiel monocromática**:
  `tiddlywinks-mono` e
  `tiddlywinks-mono-basic` — preto sobre
  branco, como no ZX81 (conferido nos
  previews).
- **SG6 em blocos**: `tiddlywinks-sg6` e
  `tiddlywinks-sg6-basic` — tela toda em
  blocos semigráficos (no MC-1000 o SG4/SG6
  é global, via porta $80, sem misturar texto
  e blocos célula a célula; o placar vai em
  letras de bloco e a mira vira um ponto só,
  porque a cor SG6 é por célula 2x3). O
  EMU1000 não renderiza SG6 e não há teste
  em hardware dela.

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
BSS_END: CG6 $27AA / BASIC $2988;
RG6 $27B2 / BASIC $2990;
SG6 $2A5D / BASIC $2C3B.

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro
nas três versões num emulador Z80 genérico,
sem pokes (só leitura de variáveis): opções
do título (3/6/9 fichas, vento), ajuda, Q
inerte no teclado, mira e força, troca e
escolha de ficha pelo número, salto da ficha
central no pote, salto fora do pote, pausa,
recomeçar, partida completa em 3 saltos com
bônus e joystick (mira, força e fogo).
Resultado: 41/41 verificações em cada
versão. Os previews (`preview*.png`) saem
desse roteiro e foram conferidos
visualmente.

O que o smoke **não** prova: carga de fita,
cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real — isso é
teste de Marcelo no aparelho. A SG6 também
não tem teste em hardware e o EMU1000 não a
renderiza.
