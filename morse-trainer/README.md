# Morse Trainer - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Apples and
Bananas nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil. Substituto: **Morse Trainer**,
listagem em *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 183),
na secao de programas educativos. O slug
`morse-trainer` estava livre no catalogo,
no repo e na sequencia 152 (conferido
antes de fixar e de novo antes de
escrever), e a pasta foi renomeada de
`apples-and-bananas/` para
`morse-trainer/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou textos copiados:
treino de codigo Morse com lampada de
sinal e som pelo AY. No modo ESCUTA o
computador transmite uma letra (ponto e
traco na lampada, no som e na faixa de
simbolos) e voce responde a letra; no
modo TRANSMITE a letra-alvo aparece e
voce tecla o sinal, toque curto para
ponto e longo para traco, com uma pausa
para conferir. Acerto vale 20, 30 ou 40
conforme a velocidade; erro custa uma
das 3 vidas e a mesma letra se repete;
15 acertos vencem. O conjunto de letras
cresce com os acertos (comeca pelas mais
comuns do Morse). Adaptacoes declaradas:
opcoes no titulo A velocidade (lenta,
normal, rapida), B modo
(escuta/transmite), H ajuda; alfabeto na
tela para o cursor do joystick; a letra
Q fica fora do treino porque e o baixo
do joystick 1 e inerte no teclado.

## Controles

- Teclado: a letra responde no modo
  escuta, ESPACO repete o sinal, M
  segurado tecla o sinal no modo
  transmite, ENTER pausa/comeca/volta,
  APAGAR recomeca.
- Joystick 1: as setas movem o cursor no
  alfabeto e fogo escolhe a letra (modo
  escuta); no modo transmite, fogo
  segurado tecla o sinal. Fogo tambem
  comeca.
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
  `morse-trainer.wav/.cas`,
  `morse-trainer-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `morse-trainer-mono.wav/.cas`,
  `morse-trainer-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `morse-trainer-sg6.wav/.cas`,
  `morse-trainer-sg6-basic.wav/.cas`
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

- morse-trainer.bin BSS_END=$26DA
- morse-trainer-basic.bin BSS_END=$28B8
- morse-trainer-mono.bin BSS_END=$2700
- morse-trainer-mono-basic.bin BSS_END=$28DE
- morse-trainer-sg6.bin BSS_END=$27E5
- morse-trainer-sg6-basic.bin BSS_END=$29C3

Fonte unica em `src/morse-trainer.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de
velocidade e modo, ajuda, computador
transmitindo a letra, Q inerte no
teclado, letra errada custando vida com
retransmissao, ESPACO repetindo, letra
certa pontuando, pausa, recomecar, modo
transmite teclando ponto/traco com M e
joystick (cursor ate a letra certa no
alfabeto e fogo acertando). Resultado:
45/45 na CG6, 46/46 na RG6 mono
(checagem extra de preto sobre branco)
e 45/45 na SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e duracao dos sinais
e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo
no aparelho. A versao SG6 nao tem teste
em hardware real e o EMU1000 nao
renderiza SG6; ela foi conferida so no
harness proprio.
