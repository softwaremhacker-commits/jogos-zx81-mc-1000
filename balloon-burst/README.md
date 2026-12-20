# Balloon Burst - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Pease Porridge Hot nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil de palmas. A
pasta reservada foi renomeada de
`pease-porridge-hot/` para
`balloon-burst/`, slug conferido
livre no catalogo, no repo e na
sequencia 157 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Balloon Burst, type-in
de Adrian Blair publicado em
Sinclair Programs, julho de 1984,
p. 50, para o ZX81 (lista Type
Fantastic dos type-ins da revista;
a Sinclair Library tambem registra
Balloon Burst para ZX81 16K).

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados: baloes sobem pela tela e
o jogador move o lancador de
dardos na base, estourando os
baloes antes que escapem pelo
topo. Adaptacoes declaradas: balao
rapido vale 20 (normal 10), balao-
bomba nao pode estourar (tira vida
e pontos; deixar escapar e o
certo), combo de acertos seguidos
com bonus, deriva lateral dos
baloes, niveis A (FACIL, NORMAL,
DIFICIL - velocidade e quantidade
de baloes), modos B VIDAS
(estourar 25; 3 escapadas ou
bombas perdem) e TEMPO (60
segundos para estourar 20), H
ajuda, T pausa e R recomeca.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o lancador, M
  atira o dardo, Z freia. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita
  move, fogo atira, baixo freia.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `balloon-burst` e
  `balloon-burst-basic`.
- RG6 fiel monocromatica, preto
  sobre branco (conferido no
  preview): `balloon-burst-mono` e
  `balloon-burst-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `balloon-burst-sg6` e
  `balloon-burst-sg6-basic`.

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

- balloon-burst.bin BSS_END=$2B96
- balloon-burst-basic.bin BSS_END=$2D74
- balloon-burst-mono.bin BSS_END=$2BBD
- balloon-burst-mono-basic.bin BSS_END=$2D9B
- balloon-burst-sg6.bin BSS_END=$2CB0
- balloon-burst-sg6-basic.bin BSS_END=$2E8E

Fonte unica em `src/balloon-burst.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, mover nas duas
direcoes, freio com Z, dardo
estourando baloes e pontuando,
pausa, recomecar, modo TEMPO ate
esgotar o relogio e joystick (move
nas duas direcoes, baixo freia,
fogo atira). Resultado: 54/54 na
CG6, 55/55 na RG6 mono (checagem
extra de preto sobre branco) e
54/54 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
