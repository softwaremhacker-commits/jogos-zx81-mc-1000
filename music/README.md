# Music (?) - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado The Alphabet
Song nao tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff,
INDEX TSLIB/NVG); e cantiga infantil.
Substituto: **Music (?)**, listagem em
*70 Games for the Timex/Sinclair 1000 and
1500* (Tim Hartnell, Addison-Wesley, 1983,
p. 86), na secao de jogos de tabuleiro e
simulacoes. O slug `music` estava livre
no catalogo, no repo e na sequencia 151
(conferido antes de fixar e de novo antes
de escrever), e a pasta foi renomeada de
`the-alphabet-song/` para `music/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou textos copiados:
piano de 8 notas (DO RE MI FA SOL LA SI
DO agudo) com som pelo AY. No modo
MEMORIA o computador toca uma sequencia
que comeca com 3 a 5 notas (conforme o
ritmo) e cresce de uma em uma; voce
repete nas teclas; nota certa vale 10,
sequencia completa vale 50 de bonus,
erro custa uma das 3 vidas e a melodia
e tocada de novo; completar 12 notas
vence. No modo LIVRE voce toca a vontade
e cada nota vale 5. Adaptacoes
declaradas: opcoes no titulo A ritmo
(lento, normal, rapido - muda tambem o
tamanho inicial), B modo (memoria/livre),
H ajuda; pauta com os pontos da
sequencia na tela.

## Controles

- Teclado: A S D F G H J K tocam as 8
  notas, T pausa, R recomeca, ENTER
  comeca/volta.
- Joystick 1: esquerda/direita move o
  cursor nas teclas do piano, fogo toca
  a nota e comeca.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio do
  jogo. Q e o baixo do joystick 1 e fica
  inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192: `music.wav/.cas`,
  `music-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `music-mono.wav/.cas`,
  `music-mono-basic.wav/.cas` (previews
  `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `music-sg6.wav/.cas`,
  `music-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`,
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

- music.bin BSS_END=$21B7
- music-basic.bin BSS_END=$2395
- music-mono.bin BSS_END=$21CD
- music-mono-basic.bin BSS_END=$23AB
- music-sg6.bin BSS_END=$22E1
- music-sg6-basic.bin BSS_END=$24BF

Fonte unica em `src/music.c` (C original,
modo de jogo, IRQ propria, teclado direto
da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de ritmo e
modo, ajuda, computador tocando a
sequencia, nota errada custando vida com
replay, repeticao certa lendo a sequencia
da memoria, crescimento para 5 notas,
pontos e score espelhado, Q inerte no
teclado, pausa, recomecar, modo livre
pontuando e joystick (cursor ate a nota
certa e fogo acertando). Resultado:
43/43 na CG6, 44/44 na RG6 mono (checagem
extra de preto sobre branco) e 43/43 na
SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo, afinacao das notas
e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo
no aparelho. A versao SG6 nao tem teste
em hardware real e o EMU1000 nao
renderiza SG6; ela foi conferida so no
harness proprio.
