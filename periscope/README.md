# Periscope - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Butterfly nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e
conto/cantiga infantil. A pasta
reservada foi renomeada de
`the-butterfly/` para `periscope/`,
slug conferido livre no catalogo, no
repo e na sequencia 173 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Periscope, type-in ZX81
1K/16K de Mark Snowshall em Sinclair
Programs, agosto de 1983, p. 26
(sumario da edicao e descricao
publica no archive.org: o navio
surge ao acaso na tela e o jogador
indica a linha e a coluna do tiro;
acertar o casco vale 1 ponto, o
centro vale 5, so o conves nao vale
nada; 10 navios, com placar final
de afundados e pontos).

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: o
mar e uma grade 16x11 e o navio tem
5 celulas de casco com o conves
sobre o centro; ele fica visivel
por um tempo e depois some, e a
mira do periscopio anda pela grade
para o tiro de memoria, um torpedo
por navio; centro +50, casco +10
(escala x10 do 5/1 original),
conves ou erro 0; apos o tiro o
navio reaparece para conferir; cota
de 10 ou 15 navios, vitoria
afundando 6 de 10 ou 9 de 15;
niveis A mudam o tempo de vista
(FACIL, NORMAL, DIFICIL), B cota
10 ou 15; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a mira, M
  atira. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes movem a mira,
  fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `periscope` e
  `periscope-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `periscope-mono` e
  `periscope-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `periscope-sg6` e
  `periscope-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play
no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- periscope.bin BSS_END=$26C6
- periscope-basic.bin BSS_END=$28A4
- periscope-mono.bin BSS_END=$26EF
- periscope-mono-basic.bin
  BSS_END=$28CD
- periscope-sg6.bin BSS_END=$26B1
- periscope-sg6-basic.bin
  BSS_END=$288F

Fonte unica em `src/periscope.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
mira nos quatro sentidos, navio que
some, tiros no centro (+50), no casco
(+10), no conves (0) e errado (0),
piloto que acerta o centro ate fechar
a cota de 10 vencendo, derrota com um
so afundado, pausa, recomecar, cota
15 e joystick (Q desce a mira, fogo
acerta o centro).
Resultado: 60/60 na CG6, 61/61 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
