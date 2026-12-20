# Chopper Checkers - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Doctor
Foster nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil.
Substituto: **Chopper Checkers**,
listagem em *70 Games for the
Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983,
p. 99), na secao de jogos de
tabuleiro e simulacoes (sumario do
livro confirma o titulo, ao lado de
Mandala Checkers). O slug
`chopper-checkers` estava livre no
catalogo, no repo e na sequencia 153
(conferido antes de fixar e de novo
antes de escrever), e a pasta foi
renomeada de `doctor-foster/` para
`chopper-checkers/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou textos copiados:
damas 8x8 contra o computador, com as
pecas desenhadas como helicopteros
(rotor sobre o corpo). Lance diagonal
de 1 casa para a frente; captura
saltando a peca vizinha para a casa
vazia logo atras, com captura em
cadeia no mesmo turno; chegar a
ultima fileira promove a dama, que
anda e captura tambem para tras.
Vence quem capturar todas as pecas do
rival ou deixa-lo sem lance. Captura
vale 100 pontos (150 promovendo),
promocao sem captura 50, lance comum
5, e a vitoria soma 300 mais 25 por
peca sua restante. Adaptacoes
declaradas: opcoes no titulo A nivel
(facil, normal, dificil - a CPU vai
de quase aleatoria a gananciosa
evitando entregar captura) e B
captura livre ou obrigatoria, H
ajuda.

## Controles

- Teclado: O/P/A/Z movem o cursor,
  M ou ENTER escolhe a peca e joga
  para a casa do cursor, T pausa,
  R recomeca.
- Joystick 1: direcoes movem o
  cursor, fogo escolhe/joga e comeca.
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
  `chopper-checkers.wav/.cas`,
  `chopper-checkers-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `chopper-checkers-mono.wav/.cas`,
  `chopper-checkers-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `chopper-checkers-sg6.wav/.cas`,
  `chopper-checkers-sg6-basic.wav/.cas`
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

- chopper-checkers.bin BSS_END=$32A8
- chopper-checkers-basic.bin BSS_END=$3486
- chopper-checkers-mono.bin BSS_END=$331A
- chopper-checkers-mono-basic.bin BSS_END=$34F8
- chopper-checkers-sg6.bin BSS_END=$3306
- chopper-checkers-sg6-basic.bin BSS_END=$34E4

Fonte unica em `src/chopper-checkers.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker - so as casas que mudam).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e captura, ajuda, Q inerte no teclado,
casa vazia nao escolhendo, lance
simples com resposta da CPU, captura
cacada jogando lances legais lidos do
tabuleiro na memoria (com cadeia se
surgir), pontos e score espelhado,
pausa, recomecar, modo captura
obrigatoria e joystick (quatro
direcoes, Q como baixo, fogo
escolhendo). Resultado: 48/48 na CG6,
49/49 na RG6 mono (checagem extra de
preto sobre branco) e 48/48 na SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness proprio.
