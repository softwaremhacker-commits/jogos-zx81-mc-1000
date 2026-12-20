# Label Printer - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
The Raggedy Man nao tem edicao
ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil.
Substituto: **Label Printer**,
listagem em *70 Games for the
Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley,
1983, p. 201), na secao de
utilitarios. O slug
`label-printer` estava livre no
catalogo, no repo e na sequencia
154 (conferido antes de fixar e
de novo antes de escrever; o
Etchasketch cogitado antes ja
constava convertido como
`etch-a-sketch` e foi
descartado), e a pasta foi
renomeada de
`the-raggedy-man/` para
`label-printer/`.

Sem ROM, codigo, arte ou textos
copiados. O utilitario de
etiquetas vira jogo, adaptacao
declarada: letras passam numa
esteira e o jogador carimba a
letra certa do pedido quando ela
esta sob o carimbo; completar a
palavra imprime a etiqueta e
6 etiquetas vencem. Carimbo
errado gasta um dos 3 papeis;
sem papel ou sem tempo, acaba.
O/P muda a velocidade da esteira
(mais veloz, mais pontos por
letra); modos NORMAL e RAPIDO
(esteira veloz, pontos dobram),
niveis facil/normal/dificil,
opcoes no titulo A nivel,
B modo, H ajuda. Palavras
pt-BR proprias, sem acentos.

## Controles

- Teclado: M ou ENTER carimba,
  O/P velocidade da esteira,
  T pausa, R recomeca.
- Joystick 1: esquerda/direita
  velocidade, fogo carimba e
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
  `label-printer.wav/.cas`,
  `label-printer-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `label-printer-mono.wav/.cas`,
  `label-printer-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `label-printer-sg6.wav/.cas`,
  `label-printer-sg6-basic.wav/.cas`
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

- label-printer.bin BSS_END=$233C
- label-printer-basic.bin BSS_END=$251A
- label-printer-mono.bin BSS_END=$236A
- label-printer-mono-basic.bin BSS_END=$2548
- label-printer-sg6.bin BSS_END=$2442
- label-printer-sg6-basic.bin BSS_END=$2620

Fonte unica em
`src/label-printer.c` (C original,
modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7
reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, velocidade com
O/P, carimbo da letra certa lendo
`pat[]`/`belt[]` ate imprimir a
primeira etiqueta, pontos e score
espelhado, novo pedido, erro
gastando papel, pausa, recomecar,
tres erros acabando o papel, modo
rapido dobrando pontos e joystick
(velocidade e fogo carimbando).
Resultado: 50/50 na CG6, 51/51 na
RG6 mono (checagem extra de preto
sobre branco) e 50/50 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
