# Barrage Balloons - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Ding Dong Bell nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`ding-dong-bell/` para
`barrage-balloons/`, slug conferido
livre no catalogo, no repo e na
sequencia 158 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Barrage Balloons, de
L Davis, listagem para o ZX81
publicada em Sinclair Programs,
novembro de 1984, p. 17, conforme
o indice de type-ins da revista
(lista ZX80/81).

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: um balao de
barragem preso por cabo a um
guincho defende a cidade dos
bombardeiros que cruzam a tela;
aviao que passar abaixo do balao
bate no cabo e cai (pontos, com
combo), aviao que bater no balao
estoura o balao e aviao que cruzar
a tela bombardeia uma casa - 3
vidas no total. Niveis A (FACIL,
NORMAL, DIFICIL - velocidade do
aviao e vento que empurra o balao
nos niveis acima do facil), modos
B 10 DEFESAS (dez avioes no cabo
vencem) e TEMPO (90 segundos; seis
defesas ou mais vencem), H ajuda,
T pausa e R recomeca. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o guincho, A ou
  M sobe o balao, Z desce. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita move,
  cima ou fogo sobe, baixo desce.

Suba o balao acima da altitude do
aviao e posicione o cabo no caminho
dele; se o balao ficar na altitude
do aviao, ele estoura.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `barrage-balloons` e
  `barrage-balloons-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `barrage-balloons-mono` e
  `barrage-balloons-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `barrage-balloons-sg6` e
  `barrage-balloons-sg6-basic`.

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

- barrage-balloons.bin BSS_END=$2952
- barrage-balloons-basic.bin BSS_END=$2B30
- barrage-balloons-mono.bin BSS_END=$297A
- barrage-balloons-mono-basic.bin BSS_END=$2B58
- barrage-balloons-sg6.bin BSS_END=$2A6C
- barrage-balloons-sg6-basic.bin BSS_END=$2C4A

Fonte unica em
`src/barrage-balloons.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, sobe
com A, Q inerte no teclado, desce
com Z, defesa completa com piloto
automatico que le as variaveis e
aperta as teclas (cabo derruba o
aviao), balao estourando na
altitude do aviao, bomba na cidade
com o balao estacionado embaixo,
pausa, recomecar, modo TEMPO com
relogio e defesa, e joystick (baixo
desce e defesa com piloto).
Resultado: 55/55 na CG6, 56/56 na
RG6 mono (checagem extra de preto
sobre branco) e 55/55 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
