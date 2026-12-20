# Rocket Attack - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
There Was an Old Woman nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`there-was-an-old-woman/` para
`rocket-attack/`, slug conferido
livre no catalogo, no repo e na
sequencia 162 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Rocket Attack, type-in
ZX81 da Sinclair Programs,
maio/junho de 1982, p. 11 (tambem
no sumario de setembro/outubro de
1982, p. 42; registro ZX81 16K na
Sinclair Library).

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
canhao movel defende 6 casas de
foguetes que descem mirando
nelas; acertar vale pontos com
combo de acertos seguidos;
foguete que pousa destroi a casa;
sobreviver a 2 ondas vence;
niveis A (FACIL 5, NORMAL 7,
DIFICIL 9 foguetes por onda,
descida mais rapida); modos B
CIDADE (sem casas, derrota) e
TEMPO (60 segundos de pontos,
casa atingida e reconstruida);
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo),
H ajuda. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o canhao, M
  atira o missil. Q e inerte no
  teclado (e o baixo do joystick
  1). No titulo, A muda o nivel,
  B muda o modo, H ajuda, ENTER
  comeca.
- Joystick 1: esquerda/direita
  move, fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `rocket-attack` e
  `rocket-attack-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `rocket-attack-mono`
  e `rocket-attack-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `rocket-attack-sg6` e
  `rocket-attack-sg6-basic`.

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

- rocket-attack.bin BSS_END=$2A99
- rocket-attack-basic.bin BSS_END=$2C77
- rocket-attack-mono.bin BSS_END=$2ABD
- rocket-attack-mono-basic.bin BSS_END=$2C9B
- rocket-attack-sg6.bin BSS_END=$2ED0
- rocket-attack-sg6-basic.bin BSS_END=$30AE

Fonte unica em `src/rocket-attack.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, canhao para os
dois lados, piloto mira e derruba
os foguetes das 2 ondas e vence,
derrota sem defender ate perder as
6 casas, pausa, recomecar, modo
TEMPO com relogio e casa refeita
e joystick (baixo, move e fogo
derruba). Resultado: 63/63 na
CG6, 64/64 na RG6 mono (checagem
extra de preto sobre branco) e
63/63 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
