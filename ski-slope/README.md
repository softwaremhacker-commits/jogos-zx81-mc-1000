# Ski Slope - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Little Tommy Tucker nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`little-tommy-tucker/` para
`ski-slope/`, slug conferido livre
no catalogo, no repo e na sequencia
157 antes de fixar o substituto e
de novo antes de escrever.

Substituto: Ski Slope, jogo ZX81 de
1K registrado na Sinclair Library e
listagem em Sinclair Programs,
novembro/dezembro de 1982, p. 28.
Distinto de Slalom e de Ski Run, ja
convertidos neste conjunto.

Mecanica recriada do titulo e do
genero (descida de esqui), sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: pista com rolagem,
portas de slalom que valem pontos
(mais bonus agachado), arvores que
derrubam e tiram uma das 5 vidas,
controle de velocidade (freia e
acelera), agachar para embalar e
pontuar, niveis A (FACIL, NORMAL,
DIFICIL - velocidade inicial e
densidade), modos B DESCIDAS (3
descidas ate a chegada, com vida
recuperada entre elas) e TEMPO
(sobreviver 60 segundos pontuando),
H ajuda, T pausa e R recomeca.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move, A freia, Z
  acelera, M agacha. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  o modo, H ajuda, ENTER comeca.
- Joystick 1: esquerda/direita move,
  cima freia, baixo acelera, fogo
  agacha.

Passe entre os postes da porta para
pontuar; bater na arvore derruba,
tira vida e zera a velocidade por
instantes. Sem vidas, a partida
acaba.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `ski-slope` e
  `ski-slope-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `ski-slope-mono` e
  `ski-slope-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `ski-slope-sg6` e
  `ski-slope-sg6-basic`.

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

- ski-slope.bin BSS_END=$27E3
- ski-slope-basic.bin BSS_END=$29C1
- ski-slope-mono.bin BSS_END=$2809
- ski-slope-mono-basic.bin BSS_END=$29E7
- ski-slope-sg6.bin BSS_END=$28FD
- ski-slope-sg6-basic.bin BSS_END=$2ADB

Fonte unica em `src/ski-slope.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, mover para os
dois lados, frear, acelerar,
agachar e soltar, distancia
andando, pausa, recomecar,
primeira porta pontuando, chegada
da primeira descida e inicio da
segunda, modo TEMPO com relogio
andando, e joystick (move nas duas
direcoes, cima freia, baixo
acelera, fogo agacha). Resultado:
56/56 na CG6, 57/57 na RG6 mono
(checagem extra de preto sobre
branco) e 56/56 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
