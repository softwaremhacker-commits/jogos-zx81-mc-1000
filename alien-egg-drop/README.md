# Alien Egg Drop - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Elves and the Shoemaker nao
tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers
e zx81stuff); e o conto dos
irmaos Grimm. A pasta reservada
foi renomeada de
`the-elves-and-the-shoemaker/`
para `alien-egg-drop/`, slug
conferido livre no catalogo, no
repo e na sequencia 165 antes de
fixar o substituto e de novo
antes de escrever.

Substituto: Alien Egg Drop, de
D Potter, type-in para ZX81 em
Sinclair Programs, abril de
1985, p. 36, conforme o indice
The Type Fantastic dos type-ins
ZX80/81 da revista. Nao foi
localizada descricao publica alem
de titulo, autor e pagina.

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
o disco voador cruza o ceu nos
dois sentidos soltando ovos e
bombas; o cesto movel apara o
ovo que cai na celula dele (ovo
verde 100 pontos, dourado 250);
ovo que quebra no chao ou bomba
aparada custa 1 de 3 vidas, bomba
no chao nao custa, e M/fogo
levanta um escudo curto que
segura a bomba por +50 (com
recarga); vence quem completar a
cota antes do tempo, com bonus
do tempo restante e das vidas; a
queda acelera a cada ovo; niveis
A (FACIL 90 s, NORMAL 70 s,
DIFICIL 50 s, com queda e solta
mais rapidas); B cota 10 ou 14;
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o cesto,
  M levanta o escudo. Q e inerte
  no teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda a cota, H ajuda, ENTER
  comeca.
- Joystick 1: direcoes movem o
  cesto, fogo levanta o escudo.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `alien-egg-drop` e
  `alien-egg-drop-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `alien-egg-drop-mono`
  e `alien-egg-drop-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `alien-egg-drop-sg6` e
  `alien-egg-drop-sg6-basic`.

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

- alien-egg-drop.bin BSS_END=$2A7D
- alien-egg-drop-basic.bin BSS_END=$2C5B
- alien-egg-drop-mono.bin BSS_END=$2A9E
- alien-egg-drop-mono-basic.bin BSS_END=$2C7C
- alien-egg-drop-sg6.bin BSS_END=$2A23
- alien-egg-drop-sg6-basic.bin BSS_END=$2C01

Fonte unica em `src/alien-egg-drop.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, chao bloqueando,
movimentos, escudo, piloto que
apara os ovos fugindo das bombas e
completa a cota vencendo, derrota
fugindo dos ovos ate quebrar 3,
pausa, recomecar, cota 14 e
joystick (sobe, baixo e apara ovo).
Resultado: 63/63 na CG6, 64/64 na
RG6 mono (checagem extra de preto
sobre branco) e 63/63 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
