# Alien Landing - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Lavender's Blue nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`lavenders-blue/` para
`alien-landing/`, slug conferido
livre no catalogo, no repo e na
sequencia 157 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Alien Landing, de
Howard Ramsay, listagem para o
ZX81 publicada em Sinclair User,
dezembro de 1984, p. 122, conforme
o indice de type-ins da revista.

Mecanica recriada do titulo e do
genero pouso lunar, sem ROM,
codigo ou arte copiados.
Adaptacoes declaradas: o disco
voador desce entre colinas e tem
de pousar devagar, sem deslizar,
na plataforma; gravidade, vento
que empurra nos niveis acima do
facil, combustivel que a propulsao
gasta e o pouso repoe, 3 vidas,
niveis A (FACIL, NORMAL, DIFICIL -
gravidade e vento), modos B
5 POUSOS (cinco pousos vencem) e
TEMPO (90 segundos; tres pousos
ou mais vencem), H ajuda, T pausa
e R recomeca. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move, A ou M
  propulsao, Z freio. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  o modo, H ajuda, ENTER comeca.
- Joystick 1: esquerda/direita move,
  cima ou fogo propulsao, baixo
  freio.

Pouse com o centro do disco sobre
a plataforma, descendo devagar e
sem deslizar de lado; bater nas
colinas, pousar rapido ou fora da
base custa uma vida.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `alien-landing` e
  `alien-landing-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `alien-landing-mono` e
  `alien-landing-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `alien-landing-sg6` e
  `alien-landing-sg6-basic`.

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

- alien-landing.bin BSS_END=$2801
- alien-landing-basic.bin BSS_END=$29DF
- alien-landing-mono.bin BSS_END=$2825
- alien-landing-mono-basic.bin BSS_END=$2A03
- alien-landing-sg6.bin BSS_END=$291B
- alien-landing-sg6-basic.bin BSS_END=$2AF9

Fonte unica em `src/alien-landing.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, freio com Z,
pouso completo com piloto
automatico que le as variaveis e
aperta as teclas, queda sem
propulsao batendo e perdendo vida,
pausa, recomecar, modo TEMPO com
relogio e pouso, e joystick (baixo
freia e pouso com piloto).
Resultado: 51/51 na CG6, 52/52 na
RG6 mono (checagem extra de preto
sobre branco) e 51/51 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
