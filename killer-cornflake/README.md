# Killer Cornflake - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Rock-a-Bye Baby nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga de ninar. A pasta
reservada foi renomeada de
`rock-a-bye-baby/` para
`killer-cornflake/`, slug conferido
livre no catalogo, no repo e na
sequencia 161 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Killer Cornflake,
type-in para ZX81 1K em Sinclair
Programs, setembro de 1984, p. 14
(registrado tambem na Sinclair
Library como ZX81 16K): apanhar
torroes de acucar e po-los na
tigela, perseguido pelo floco
assassino que tenta mastigar.

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
labirinto 16x12, carrega 1 torrao
por vez, tigela no canto inferior
direito, 3 vidas, niveis A (FACIL,
NORMAL, DIFICIL = ritmo do floco),
modos B 6 ACUCARES e TEMPO (90
segundos, maximo possivel, torrao
entregue repoe no campo), combo de
entregas sem ser pego, pego perde
vida e o torrao carregado volta ao
campo, ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move. Q e inerte
  no teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda o modo, H ajuda, ENTER
  comeca.
- Joystick 1: direcoes movem.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `killer-cornflake` e
  `killer-cornflake-basic`.
- RG6 fiel monocromatica, preto
  sobre branco (conferido no
  preview): `killer-cornflake-mono` e
  `killer-cornflake-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `killer-cornflake-sg6` e
  `killer-cornflake-sg6-basic`.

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

- killer-cornflake.bin BSS_END=$2A28
- killer-cornflake-basic.bin BSS_END=$2C06
- killer-cornflake-mono.bin BSS_END=$2A4B
- killer-cornflake-mono-basic.bin BSS_END=$2C29
- killer-cornflake-sg6.bin BSS_END=$2A51
- killer-cornflake-sg6-basic.bin BSS_END=$2C2F

Fonte unica em
`src/killer-cornflake.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, O/P/A/Z, piloto
BFS apanha torroes fugindo do floco
e entrega os 6 na tigela vencendo,
pegada de proposito correndo atras
do floco e perdendo vida, pausa,
recomecar, modo TEMPO com relogio
e entrega, e joystick (baixo pat4,
anda e entrega). Resultado: 61/61
na CG6, 62/62 na RG6 mono
(checagem extra de preto sobre
branco) e 61/61 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
