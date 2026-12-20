# Balloon Buster — TS1000 → CCE MC-1000

Sequência 131 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Hopscotch** (amarelinha),
mas não há edição ZX81/TS1000 confirmada
nas buscas feitas (NVG/WOS, INDEX TSLIB/NVG,
Sinclair Library, Timex/Sinclair Computers
e zx81stuff): só aparecem o jogo de rua e
homônimos de outras máquinas. O substituto
é **Balloon Buster**, de **Nick Wilson**,
type-in do livro *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 26). Na descrição
do livro, o jogador se move embaixo da tela
e atira para cima numa fileira de balões
encostados no teto, tentando estourar todos;
tiro em espaço vazio faz aparecer outro
balão, e a partida começa com 9 balões.
O slug `balloon-buster` não constava do
catálogo nem do repositório do conjunto nem
das pastas da sequência 131 (conferido antes
de fixar e de novo antes de escrever).
Recriação original pelas regras públicas,
sem ROM, código ou arte copiados, textos em
pt-BR sem acentos pelo charset da máquina.

## O jogo e as adaptações

O canhão anda embaixo e atira para cima.
Cada balão estourado vale **100 pontos**;
tiro que chega ao teto num lugar vazio faz
**nascer um balão novo** naquele lugar e
tira **20 pontos** — é a regra central do
original. Estourar todos fecha a partida,
com bônus pelo número de tiros e pelo tempo
(300 menos 10 por tiro e 1 por segundo, sem
ficar negativo). O placar mostra balões
restantes, pontos, tiros e relógio.

Adaptações declaradas: o teto tem **12
lugares** fixos e o tiro acerta o lugar mais
próximo; opções no título de **6, 9 ou 12
balões** iniciais (9 é o padrão do original;
com 12, o teto começa cheio) e de
**velocidade** lenta/rápida (canhão e tiro);
pontos, bônus e relógio; um tiro por vez.
No título: **A** número de balões, **B**
velocidade, **H** ajuda.

## Controles

- Teclado: **O/P** move o canhão (segure),
  **M** ou **ENTER** atira, **T** pausa,
  **R** recomeça. **Q** não faz nada no
  teclado: é o baixo do joystick 1.
- Joystick 1: esquerda/direita move,
  **fogo** atira (cima/baixo sem ação).
- Quem começa (teclado ou fogo) escolhe o
  modo; não misture os dois no meio.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

- **CG6 colorida**: `balloon-buster` e
  `balloon-buster-basic` — céu azul, balões
  vermelhos, amarelos e verdes encostados no
  teto, canhão vermelho sobre o chão verde.
- **RG6 fiel monocromática**:
  `balloon-buster-mono` e
  `balloon-buster-mono-basic` — preto sobre
  branco, como no ZX81 (conferido nos
  previews).
- **SG6 em blocos**: `balloon-buster-sg6` e
  `balloon-buster-sg6-basic` — tela toda em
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
BSS_END: CG6 $2034 / BASIC $2212;
RG6 $2036 / BASIC $2214;
SG6 $2223 / BASIC $2401.

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro
nas três versões num emulador Z80 genérico,
sem pokes (só leitura de variáveis): opções
do título (6/9/12 balões, velocidade),
ajuda, Q inerte no teclado, mover o canhão,
estourar um balão, tiro no vazio criando
balão novo, estourar o novo, pausa,
recomeçar, partida completa com 6 balões e
bônus, e joystick (mover, baixo sem ação e
fogo). Resultado: 38/38 verificações em cada
versão. Os previews (`preview*.png`, 6 no
total) saem desse roteiro e foram conferidos
visualmente, incluindo o preto sobre branco
da RG6.

O que o smoke **não** prova: carga de fita,
cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real — isso é
teste de Marcelo no aparelho. A SG6 também
não tem teste em hardware e o EMU1000 não a
renderiza.
