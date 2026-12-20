# Graph Plotter - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Ten in the
Bed nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil.
Substituto: **Graph Plotter**, listagem
em *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 176), na
secao educacional. O slug
`graph-plotter` estava livre no
catalogo, no repo e na sequencia 152
(conferido antes de fixar e de novo
antes de escrever), e a pasta foi
renomeada de `ten-in-the-bed/` para
`graph-plotter/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou textos copiados:
a curva-alvo pontilhada esconde os
coeficientes A, B e C de
Y = A*X2/12 + B*X/2 + C; voce estima
os valores, ajusta e plota a sua
curva por cima. O erro e a soma das
diferencas nos 13 pontos (X de -6 a
6); erro dentro da tolerancia do
nivel acerta a curva. Sao 3
tentativas por curva (esgotar custa
uma das 3 vidas), 8 curvas certas
vencem; acerto vale 100 mais 50 por
tentativa que sobrou, menos 2 por
ponto de erro, com bonus de 50 para
erro zero. Adaptacoes declaradas:
opcoes no titulo A nivel (facil,
normal, dificil - muda tolerancia e
faixa dos coeficientes), B modo
(reta, com A travado em 0, ou
parabola), H ajuda.

## Controles

- Teclado: A, B, C escolhem o
  coeficiente, O diminui, P aumenta,
  ENTER plota, T pausa, R recomeca.
- Joystick 1: esquerda/direita escolhe
  o coeficiente, cima/baixo ajusta,
  fogo plota e comeca.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio do
  jogo. Q e o baixo do joystick 1 e fica
  inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `graph-plotter.wav/.cas`,
  `graph-plotter-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `graph-plotter-mono.wav/.cas`,
  `graph-plotter-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `graph-plotter-sg6.wav/.cas`,
  `graph-plotter-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue ate
o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos > Cassete),
digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`:
monte, digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- graph-plotter.bin BSS_END=$24FE
- graph-plotter-basic.bin BSS_END=$26DC
- graph-plotter-mono.bin BSS_END=$2525
- graph-plotter-mono-basic.bin BSS_END=$2703
- graph-plotter-sg6.bin BSS_END=$2603
- graph-plotter-sg6-basic.bin BSS_END=$27E1

Fonte unica em `src/graph-plotter.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e modo, ajuda, Q inerte no teclado,
plotagem errada contando tentativa e
erro, acerto ajustando os tres
coeficientes lidos da memoria, pontos
e score espelhado, nova rodada, pausa,
recomecar, 3 erros custando vida, modo
reta com A travado e acerto, e joystick
(escolhe, ajusta, desfaz e plota com
fogo). Resultado: 53/53 na CG6, 54/54
na RG6 mono (checagem extra de preto
sobre branco) e 53/53 na SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness proprio.
