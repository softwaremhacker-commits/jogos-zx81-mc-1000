# Sheep Roundup - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Hush Little Baby nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga de ninar. A pasta
reservada foi renomeada de
`hush-little-baby/` para
`sheep-roundup/`, slug conferido
livre no catalogo, no repo e na
sequencia 159 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Sheep Roundup,
listagem para o ZX81 publicada em
Sinclair Programs, setembro de
1984, p. 55, conforme o sumario
da edicao (secao ZX81).

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados: o
cao pastor posiciona-se atras das
ovelhas, que fogem dele, e as
empurra para o curral pela
abertura da cerca antes que o
tempo acabe; o lobo entra no pasto
cacando ovelhas e o latido o
espanta (e apressa as ovelhas
proximas). Adaptacoes declaradas:
6 ovelhas, niveis A (FACIL,
NORMAL, DIFICIL - tempo e
velocidade das ovelhas e do lobo),
modos B REBANHO (todas as 6 no
curral) e TEMPO (60 segundos;
4 no curral vencem), ESPACO pausa
(na pausa, R recomeca e T volta
ao titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o cao
  (esquerda/direita/cima/baixo),
  M late. Q e inerte no teclado (e
  o baixo do joystick 1). No titulo,
  A muda o nivel, B muda o modo,
  H ajuda, ENTER comeca.
- Joystick 1: direcoes movem o cao
  (baixo e o Q da matriz), fogo
  late e espanta o lobo.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `sheep-roundup` e
  `sheep-roundup-basic`.
- RG6 fiel monocromatica, preto
  sobre branco (conferido no
  preview): `sheep-roundup-mono` e
  `sheep-roundup-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `sheep-roundup-sg6` e
  `sheep-roundup-sg6-basic`.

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

- sheep-roundup.bin BSS_END=$30E9
- sheep-roundup-basic.bin BSS_END=$32C7
- sheep-roundup-mono.bin BSS_END=$313B
- sheep-roundup-mono-basic.bin BSS_END=$3319
- sheep-roundup-sg6.bin BSS_END=$30EA
- sheep-roundup-sg6-basic.bin BSS_END=$32C8

Fonte unica em `src/sheep-roundup.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda,
Q inerte no teclado, cao andando
nas direcoes, latido, curral com
piloto automatico empurrando a
ovelha, lobo espantado com latido,
pausa, recomecar, modo TEMPO com
relogio e joystick (Q desce o cao,
fogo late, direita anda).
Resultado: 49/49 na CG6, 50/50 na
RG6 mono (checagem extra de preto
sobre branco) e 49/49 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
