# Biroman - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Kookaburra nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil australiana. A
pasta reservada foi renomeada de
`kookaburra/` para `biroman/`, slug
conferido livre no catalogo, no
repo e na sequencia 160 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Biroman, listagem da
secao ZX81 de Sinclair Programs,
setembro de 1984, p. 57, conforme o
sumario da edicao (ao lado de Sheep
Roundup).

Mecanica recriada do titulo
(biorritmo), sem ROM, codigo ou
arte copiados. Adaptacoes
declaradas: o Biroman corre em 5
corredores do corpo, desviando de
virus e bacterias (tocar custa uma
das 3 vidas) e coletando celulas;
os ciclos fisico (23), emocional
(28) e intelectual (33) oscilam de
0 a 100 no placar (F e E) e o
fisico alto rende +80 na celula, o
baixo +30, o medio +50; passar
raspando vale bonus; niveis A
(FACIL, NORMAL, DIFICIL), modos B
3 DIAS (completar 3 dias vence) e
TEMPO (90 segundos; 8 celulas
vencem), adrenalina temporaria,
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P troca de corredor, A
  esforco, Z repouso, M adrenalina.
  Q e inerte no teclado (e o baixo
  do joystick 1). No titulo, A muda
  o nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita troca
  de corredor, cima esforco, baixo
  repouso, fogo adrenalina.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `biroman` e
  `biroman-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `biroman-mono` e
  `biroman-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `biroman-sg6` e `biroman-sg6-basic`.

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

- biroman.bin BSS_END=$2AED
- biroman-basic.bin BSS_END=$2CCB
- biroman-mono.bin BSS_END=$2B1A
- biroman-mono-basic.bin BSS_END=$2CF8
- biroman-sg6.bin BSS_END=$2BE6
- biroman-sg6-basic.bin BSS_END=$2DC4

Fonte unica em `src/biroman.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda,
entidades surgindo, passos e
pontos andando, ciclos do
biorritmo, Q inerte no teclado,
direcao O/P ate os corredores
extremos, A esforco e Z repouso,
adrenalina, correr com piloto
seguro, infectar de proposito e
perder vida, pausa, recomecar, modo
TEMPO com relogio e joystick (baixo
repouso, move e fogo adrenalina).
Resultado: 56/56 na CG6, 57/57 na
RG6 mono (checagem extra de preto
sobre branco) e 56/56 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
