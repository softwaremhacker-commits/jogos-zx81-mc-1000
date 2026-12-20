# Apple Jack - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The House That Jack Built nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`the-house-that-jack-built/` para
`apple-jack/`, slug conferido livre
no catalogo, no repo e na
sequencia 162 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Apple Jack, de
G Walker, type-in ZX81 em Sinclair
Programs, abril de 1984, p. 50,
conforme o indice de type-ins
The Type Fantastic (Sinclair
Programs, lista ZX80/81).

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: Jack move o
cesto sob a macieira e pega as
macas que caem; maca podre pega ou
maca boa no chao tira vida (modo
COLHEITA, 3 vidas, meta por nivel
A: FACIL 8, NORMAL 10, DIFICIL 16
macas) ou quebra o combo (modo
TEMPO, 90 segundos); maca dourada
vale 50, podre deixada cair vale
5, combo de acertos soma pontos;
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o cesto, M
  corre (segurado). Q e inerte no
  teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda o modo, H ajuda, ENTER
  comeca.
- Joystick 1: esquerda/direita
  movem o cesto, fogo corre.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `apple-jack` e
  `apple-jack-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `apple-jack-mono` e
  `apple-jack-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `apple-jack-sg6` e
  `apple-jack-sg6-basic`.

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

- apple-jack.bin BSS_END=$263D
- apple-jack-basic.bin BSS_END=$281B
- apple-jack-mono.bin BSS_END=$2660
- apple-jack-mono-basic.bin BSS_END=$283E
- apple-jack-sg6.bin BSS_END=$2761
- apple-jack-sg6-basic.bin BSS_END=$293F

Fonte unica em `src/apple-jack.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, cesto para os
dois lados, piloto pega as macas
boas fugindo das podres e enche o
cesto (vitoria), derrota fugindo
das macas ate perder as vidas,
pausa, recomecar, modo TEMPO e
joystick (baixo, move e piloto
pega). Resultado: 56/56 na CG6,
57/57 na RG6 mono (checagem extra
de preto sobre branco) e 56/56 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
