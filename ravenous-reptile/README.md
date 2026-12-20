# Ravenous Reptile - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Old Mother Goose nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`old-mother-goose/` para
`ravenous-reptile/`, slug conferido
livre no catalogo, no repo e na
sequencia 162 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Ravenous Reptile, de
Gerard Pegram, listagem para o
ZX81 16K em Sinclair Programs,
outubro de 1984, p. 37: cogumelos
de valores variados aparecem na
tela e a cobra (o reptil) precisa
come-los antes que o valor chegue
a zero e virem veneno; comer soma
o valor aos pontos e acrescenta
secoes ao corpo conforme o valor
restante.

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
grade 20x20, valor inicial 30
caindo ate virar veneno (comer o
venenoso custa vida; ele apodrece
e nasce outro), meta de 8
cogumelos, 3 vidas, parede e corpo
custam vida, niveis A de
velocidade (LENTA, NORMAL,
RAPIDA), modos B VIDAS e TEMPO
(90 segundos), M/fogo turbo, combo
por comer com valor alto, ESPACO
pausa (na pausa, R recomeca e T
volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z vira a cobra,
  M turbo. Q e inerte no teclado (e
  o baixo do joystick 1). No titulo,
  A muda a velocidade, B muda o
  modo, H ajuda, ENTER comeca.
- Joystick 1: direcoes viram a
  cobra, fogo turbo.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `ravenous-reptile`
  e `ravenous-reptile-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `ravenous-reptile-mono` e
  `ravenous-reptile-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `ravenous-reptile-sg6` e
  `ravenous-reptile-sg6-basic`.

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

- ravenous-reptile.bin BSS_END=$27DC
- ravenous-reptile-basic.bin BSS_END=$29BA
- ravenous-reptile-mono.bin BSS_END=$2795
- ravenous-reptile-mono-basic.bin BSS_END=$2973
- ravenous-reptile-sg6.bin BSS_END=$2828
- ravenous-reptile-sg6-basic.bin BSS_END=$2A06

Fonte unica em
`src/ravenous-reptile.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de velocidade e modo, ajuda,
Q inerte no teclado, valor do
cogumelo caindo, piloto BFS come 8
cogumelos e vence, derrota batendo
na parede ate acabar as vidas,
pausa, recomecar, modo TEMPO e
joystick (baixo, piloto come).
Resultado: 59/59 na CG6, 60/60 na
RG6 mono (checagem extra de preto
sobre branco) e 59/59 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
