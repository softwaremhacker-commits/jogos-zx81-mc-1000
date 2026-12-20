# Supa Snail - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Frog Went A-Courting nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e a
cantiga tradicional do sapo e da
ratinha. A pasta reservada foi
renomeada de `frog-went-a-courting/`
para `supa-snail/`, slug conferido
livre no catalogo, no repo e na
sequencia 159 antes de fixar o
substituto e de novo antes de
escrever (o primeiro cogitado,
slug-slither, ja era pasta de outro
conversor da sequencia 159 e foi
descartado sem escrever nela).

Substituto: Supa Snail, de Robert
Courtney, listagem para o ZX81 1K
publicada em Sinclair Programs,
abril de 1984, p. 15. Na descricao
publica da revista, o jogador
protege a plantacao da fazenda
afugentando o caracol com a
zarabatana: digitava-se a linha e
a coluna do palpite, o acerto
manda o caracol para outra fazenda
e o erro custa plantacao.

Mecanica recriada dessa descricao,
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: em vez de
digitar linha e coluna, a mira se
move numa grade 16x12 de plantas;
o caracol anda pela horta comendo
a plantacao; 10 ervilhas por
fazenda, erro derruba a planta da
mira, ficar sem ervilhas ou com a
horta comida custa uma das 3
vidas; niveis A (FACIL, NORMAL,
DIFICIL - velocidade do caracol),
modos B 5 FAZENDAS (acertar em 5
fazendas vence) e TEMPO (90
segundos, 3 acertos vencem),
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a mira,
  M atira a ervilha. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  o modo, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem a
  mira, fogo atira a ervilha.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `supa-snail` e
  `supa-snail-basic`.
- RG6 fiel monocromatica, preto
  sobre branco (conferido no
  preview): `supa-snail-mono` e
  `supa-snail-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `supa-snail-sg6` e
  `supa-snail-sg6-basic`.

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

- supa-snail.bin BSS_END=$26B0
- supa-snail-basic.bin BSS_END=$288E
- supa-snail-mono.bin BSS_END=$26DD
- supa-snail-mono-basic.bin BSS_END=$28BB
- supa-snail-sg6.bin BSS_END=$2699
- supa-snail-sg6-basic.bin BSS_END=$2877

Fonte unica em `src/supa-snail.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, erro deliberado
gastando ervilha, mira com piloto
automatico ate acertar o caracol,
outra fazenda com ervilhas
renovadas, pausa, recomecar, modo
TEMPO com relogio e joystick
(baixo mira, mira e acerta).
Resultado: 48/48 na CG6, 49/49 na
RG6 mono (checagem extra de preto
sobre branco) e 48/48 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
