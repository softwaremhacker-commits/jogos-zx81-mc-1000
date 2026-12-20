# Slithery Jim - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Flax nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto infantil de Andersen, sem
jogo ZX81 localizado. A pasta
reservada foi renomeada de
`the-flax/` para `slithery-jim/`,
slug conferido livre no catalogo,
no repo e na sequencia 174 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Slithery Jim, de Ron
Wood, type-in ZX81 de Sinclair
Programs, outubro de 1984, p. 35
(indice The Type Fantastic, lista
de type-ins ZX80/81 da revista).

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: Jim e uma
lesma que desliza sozinha na horta
de grade 16x11 (interior 1..14 x
1..9), guiada sem meia-volta;
comer a maca da +50 e cresce um
segmento (a cada 3 macas, a
dourada vale +100); cerca viva,
monte de sal (3 fixos) e o proprio
rabo custam uma vida (3 vidas) e
Jim renasce curto, invencivel por
instantes; cota de 6 ou 10 macas,
com bonus de 100 por vida restante;
niveis A mudam o ritmo do deslize
(FACIL, NORMAL, DIFICIL) e cada
maca acelera um pouco; B cota 6 ou
10; M/fogo acelera; ESPACO pausa
(na pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z guia, M acelera.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: quatro direcoes guiam,
  fogo acelera.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `slithery-jim` e
  `slithery-jim-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `slithery-jim-mono` e
  `slithery-jim-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `slithery-jim-sg6` e
  `slithery-jim-sg6-basic`.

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

- slithery-jim.bin BSS_END=$2B34
- slithery-jim-basic.bin
  BSS_END=$2D12
- slithery-jim-mono.bin
  BSS_END=$2B56
- slithery-jim-mono-basic.bin
  BSS_END=$2D34
- slithery-jim-sg6.bin BSS_END=$2A7A
- slithery-jim-sg6-basic.bin
  BSS_END=$2C58

Fonte unica em `src/slithery-jim.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
sem meia-volta, M acelera, piloto BFS
que guia o Jim, come macas, cresce e
fecha a cota de 6 vencendo, derrota
na cerca (3 vidas), pausa, recomecar,
cota 10 e joystick (baixo, fogo
acelera, come maca). Resultado:
62/62 na CG6, 63/63 na RG6 mono
(checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 62/62 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
