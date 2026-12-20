# Maze Dash - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
Jabberwocky nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
poema/cantiga, e o jogo homonimo
achado e de outra maquina
(TRS-80). Substituto: **Maze
Dash**, programa TS1000/ZX81
associado a Tim Hartnell no
acervo Timex/Sinclair Computers,
com descricao publica: atravessar
barreiras verticais com brechas
ate sair pela direita, batendo o
menos possivel nas paredes. O slug
`maze-dash` estava livre no
catalogo, no repo e na sequencia
155 (conferido antes de fixar e de
novo antes de escrever), e a pasta
foi renomeada de `jabberwocky/`
para `maze-dash/`.

Mecanica recriada da descricao
publica, sem ROM, codigo, arte ou
textos copiados: o jogador comeca
na esquerda e atravessa 10
barreiras verticais, cada uma com
uma brecha sorteada, ate sair pela
coluna da direita. Adaptacoes
declaradas: 5 labirintos para
vencer, brecha conforme o nivel A
(facil 4 casas, normal 3, dificil
2), premio da rodada comecando em
1000 e caindo 2 por passo e 40 por
batida na parede (valores
proprios), sair vale 100 mais o
premio restante, modos B TEMPO
(relogio de 30 s por labirinto, 3
vidas) e LIVRE (sem relogio), H
ajuda.

## Controles

- Teclado: O/P/A/Z move, ENTER
  comeca, T pausa, R recomeca.
- Joystick 1: direcoes movem, fogo
  comeca.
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
  `maze-dash.wav/.cas`,
  `maze-dash-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `maze-dash-mono.wav/.cas`,
  `maze-dash-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `maze-dash-sg6.wav/.cas`,
  `maze-dash-sg6-basic.wav/.cas`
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

- maze-dash.bin BSS_END=$21A1
- maze-dash-basic.bin BSS_END=$237F
- maze-dash-mono.bin BSS_END=$21C7
- maze-dash-mono-basic.bin BSS_END=$23A5
- maze-dash-sg6.bin BSS_END=$2255
- maze-dash-sg6-basic.bin BSS_END=$2433

Fonte unica em `src/maze-dash.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, movimento,
batida na parede contando, saida
do labirinto lendo as brechas em
`pat[]`, pontos e score espelhado,
segundo labirinto, pausa,
recomecar, tempo esgotado custando
vida e joystick (move nas
direcoes, Q desce, sai do
labirinto). Resultado: 49/49 na
CG6, 50/50 na RG6 mono (checagem
extra de preto sobre branco) e
49/49 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
