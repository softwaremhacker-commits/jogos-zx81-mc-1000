# Cubic Equations - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
The Walrus and the Carpenter nao
tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e poema/cantiga.
Substituto: **Cubic Equations**,
listagem educacional em *70 Games
for the Timex/Sinclair 1000 and
1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 190).
O slug `cubic-equations` estava
livre no catalogo, no repo e na
sequencia 155 (conferido antes
de fixar e de novo antes de
escrever; `plotting-sine-curves`
ja estava tomado na sequencia),
e a pasta foi renomeada de
`the-walrus-and-the-carpenter/`
para `cubic-equations/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados: a curva alvo
y = x3 + a x2 + b x + c aparece
por alguns segundos e some; o
jogador ajusta a, b e c de
memoria ate igualar a curva e
confirma. Exato vale 100 mais
bonus de tempo; perto vale
pontos pela proximidade.
Adaptacoes declaradas: 10
rodadas, vence com 5 exatos ou
mais, espiar com D custa 25
pontos (so teclado), niveis A
(faixa dos coeficientes e tempo
de vista; dificil a/b -3 a 3,
c -4 a 4), modos B TEMPO
(relogio por rodada, 3 vidas) e
LIVRE (sem relogio), H ajuda.

## Controles

- Teclado: O/P escolhe o
  coeficiente (A, B ou C), A/Z
  muda o valor, ENTER confirma,
  D espia o alvo, T pausa,
  R recomeca.
- Joystick 1: esquerda/direita
  escolhe o coeficiente,
  cima/baixo muda o valor, fogo
  confirma e comeca.
- Quem comeca escolhe o controle;
  nao misture teclado e joystick
  no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa (BASIC
LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `cubic-equations.wav/.cas`,
  `cubic-equations-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `cubic-equations-mono.wav/.cas`,
  `cubic-equations-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `cubic-equations-sg6.wav/.cas`,
  `cubic-equations-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a
pasta `roms` ao lado do
`mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita
(Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds
com o z88dk `+mc1000` local do
projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB)
em todos:

- cubic-equations.bin BSS_END=$284B
- cubic-equations-basic.bin BSS_END=$2A29
- cubic-equations-mono.bin BSS_END=$286F
- cubic-equations-mono-basic.bin BSS_END=$2A4D
- cubic-equations-sg6.bin BSS_END=$2990
- cubic-equations-sg6-basic.bin BSS_END=$2B6E

Fonte unica em
`src/cubic-equations.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker; curva
plotada por formula propria).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, vista do alvo,
escolha/ajuste de coeficientes,
espiada,
montagem exata lendo `pat[]`,
pontos e score espelhado, nova
rodada, pausa, recomecar, tempo
esgotado custando vida, modo
livre resolvendo e joystick
(escolhe/ajusta nas quatro
direcoes e
confirma com fogo). Resultado:
60/60 na CG6, 61/61 na RG6 mono
(checagem extra de preto sobre
branco) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
