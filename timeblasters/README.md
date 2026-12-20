# Timeblasters — ZX81 → CCE MC-1000

Sequência 128 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Connect Four**, mas ele
já foi convertido neste conjunto (edição
ZX81 da CDS, 1982), então entrou um
substituto confirmado e ainda não
convertido.

Substituto: **Timeblasters**, de Dan
Tandberg / Calliope Software, fita para
**TS1000/ZX81** de 1983 (lista do
Timex/Sinclair Computers): tiroteio
espacial em código de máquina em que os
alienígenas controlam o tempo — errar
tiros ou deixar inimigos passarem acelera
o jogo, e só acertar uma estação espacial
bem no centro desacelera. São 5 naves,
seis níveis de Novato a Mestre e, a cada
100 abates, mais 5 naves e uma pequena
desaceleração. O slug `timeblasters` não
constava do catálogo nem do repositório
do conjunto nem das pastas da sequência
128 (conferido antes de fixar o
substituto e de novo antes de escrever).
Recriação original pelas descrições
públicas, sem ROM, código ou arte
copiados, textos em pt-BR sem acentos
pelo charset da máquina.

## O jogo e as adaptações

Sua nave fica à esquerda e só sobe e
desce; naves alienígenas e estações vêm
da direita. Atire com precisão: cada tiro
que sai da tela sem acertar acelera o
tempo (o placar mostra TEMPO), e cada
inimigo que passa também. A estação
aguenta tiros na borda, mas um tiro bem
na linha do centro, chegando à coluna
central, destrói a estação, rende bônus
e desacelera o tempo. Colisão ou tiro
inimigo custa uma nave; a cada 100
abates, +5 naves e o tempo freia um
pouco. Pontos: nave 10, estação 50,
centro da estação +50 de bônus.

No título: **A** nível (1 Novato a 6
Mestre, como no original), **B** naves
(5, 3 ou 7), **H** ajuda. O padrão é o
fiel ao original: nível 1 e 5 naves.

Adaptações declaradas: controles A/Z/M
(o original usava E/F/7) e joystick 1;
opção de 3/7 naves além das 5 fiéis;
tiro inimigo simples das naves
alienígenas; placar com recorde da
sessão; estações a cada quatro inimigos.

## Controles

- Teclado: **A** sobe, **Z** desce, **M**
  atira, **T** pausa (ENTER volta, T de
  novo sai).
- Joystick 1: cima/baixo move e o fogo
  atira. O baixo do joystick 1 é a linha
  do **Q**, que por isso não é usada no
  teclado.
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`timeblasters`,
  `timeblasters-basic`): espaço azul,
  nave amarela, inimigos vermelhos e
  estações verdes.
- **RG6 fiel monocromática**
  (`timeblasters-mono`,
  `timeblasters-mono-basic`): desenho
  preto sobre fundo branco, como no ZX81
  (conferido no preview).
- **SG6 em blocos** (`timeblasters-sg6`,
  `timeblasters-sg6-basic`): tela toda em
  blocos semigráficos, placar em letras
  de bloco. No MC-1000 o SG4/SG6 é global
  (porta $80), sem mistura de texto e
  blocos célula a célula.

Para carregar: copie o WAV para a pasta
das ROMs, inicie a máquina até o prompt
do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play. Se não carregar, use a
fita `-basic` com `LOAD`, Play e depois
`RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título
`preview-title*.png`, conferidos
visualmente.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`) e confere
BSS_END < $4000 em todos: CG6 $2F26 /
basic $3104; mono $2F46 / basic $3124;
SG6 $3044 / basic $3222.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções de nível e naves, ajuda,
Q inerte no teclado, subir/descer, tiro
errado acelerando o tempo, abate de nave
mirando pelo estado lido, centro da
estação desacelerando, pausa, fim de
jogo por três colisões com a opção de 3
naves e o joystick 1 movendo (Q = baixo)
e abatendo no fogo: **38/38 verificações
em cada versão** (CG6, RG6 e SG6), via
`tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.
