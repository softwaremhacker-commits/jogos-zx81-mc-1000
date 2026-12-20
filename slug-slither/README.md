# Slug Slither - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Jack and the Beanstalk nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); o jogo
conhecido e do ZX Spectrum 48K
(Thor, 1984). A pasta reservada foi
renomeada de
`jack-and-the-beanstalk/` para
`slug-slither/`, slug conferido
livre no catalogo, no repo e na
sequencia 159 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Slug Slither, listagem
para o ZX81 publicada em Sinclair
Programs, maio de 1983, p. 52,
na secao ZX-81 do indice da edicao.

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados: a
lesma desliza sem parar pelo
jardim; comer alface pontua e faz
crescer; pedra, parede e o proprio
corpo custam uma das 3 vidas; sal
encolhe a lesma (curta demais,
mata). Adaptacoes declaradas:
niveis A (FACIL, NORMAL, DIFICIL -
velocidade), modos B JARDINS
(3 jardins, 8 alfaces em cada um,
mais pedras a cada jardim) e TEMPO
(90 segundos; 12 alfaces vencem),
gosma acumulada para turbo,
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z muda a direcao
  da lesma (sem meia-volta), M
  segurado e o turbo com gosma.
  Q e inerte no teclado (e o baixo
  do joystick 1). No titulo, A muda
  o nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes mudam o
  rumo da lesma, fogo segurado e
  o turbo com gosma.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `slug-slither` e
  `slug-slither-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `slug-slither-mono`
  e `slug-slither-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `slug-slither-sg6` e
  `slug-slither-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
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

- slug-slither.bin BSS_END=$2B6E
- slug-slither-basic.bin BSS_END=$2D4C
- slug-slither-mono.bin BSS_END=$2B91
- slug-slither-mono-basic.bin BSS_END=$2D6F
- slug-slither-sg6.bin BSS_END=$2CF0
- slug-slither-sg6-basic.bin BSS_END=$2ECE

Fonte unica em `src/slug-slither.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda,
lesma deslizando, Q inerte no
teclado, turbo com gosma, piloto
guiando ate comer alface, parede
perdendo vida e renascimento,
pausa, recomecar, modo TEMPO com
relogio e joystick (guia a lesma e
fogo da turbo). Resultado: 49/49
na CG6, 50/50 na RG6 mono
(checagem extra de preto sobre
branco) e 49/49 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
