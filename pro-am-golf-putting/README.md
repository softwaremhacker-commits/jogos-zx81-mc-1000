# Pro-Am Golf Putting - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Aiken Drum nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff); e so a cantiga infantil
escocesa. A pasta reservada foi
renomeada de `aiken-drum/` para
`pro-am-golf-putting/`, slug
conferido livre no catalogo, no repo
e na sequencia 158 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Pro-Am Golf Putting, de
The ZX81 Pocket Book (Trevor Toms,
Phipps Associates, 1981, p. 34):
tee e buraco sorteados no green e
tacada escolhida por direcao (do
relogio) e forca.

Mecanica recriada de descricoes
publicas, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
mira de 12 direcoes girada com O/P,
forca de 1 a 20 com A/Z, M bate;
a bola rola com atrito e rebate nas
bordas, areia freia, agua custa 1
tacada e devolve a bola, arvore
para a bola; par 2 a 4 pela
distancia, pontos por buraco com
bonus de birdie e hole in one,
maximo de 10 tacadas por buraco;
niveis A (FACIL, NORMAL, DIFICIL -
atrito do green), modos B 9 ou 18
buracos, H ajuda, T pausa e R
recomeca. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P gira a mira, A/Z
  forca, M ou espaco bate. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita gira
  a mira, cima/baixo forca, fogo
  bate.

Chegue devagar ao buraco: bola
rapida passa por cima sem cair.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `pro-am-golf-putting`
  e `pro-am-golf-putting-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `pro-am-golf-putting-mono` e
  `pro-am-golf-putting-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `pro-am-golf-putting-sg6` e
  `pro-am-golf-putting-sg6-basic`.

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

- pro-am-golf-putting.bin BSS_END=$2AC6
- pro-am-golf-putting-basic.bin BSS_END=$2CA4
- pro-am-golf-putting-mono.bin BSS_END=$2B55
- pro-am-golf-putting-mono-basic.bin BSS_END=$2D33
- pro-am-golf-putting-sg6.bin BSS_END=$2BE0
- pro-am-golf-putting-sg6-basic.bin BSS_END=$2DBE

Fonte unica em
`src/pro-am-golf-putting.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, giro de mira e
forca, piloto automatico que simula
as trajetorias e emboca o buraco 1,
pontos e score espelhado, pausa,
recomecar, modo 18 buracos e
joystick (gira, forca com o baixo e
emboca com piloto).
Resultado: 44/44 na CG6, 45/45 na
RG6 mono (checagem extra de preto
sobre branco) e 44/44 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
