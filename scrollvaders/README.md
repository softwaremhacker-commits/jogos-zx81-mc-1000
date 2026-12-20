# Scrollvaders - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Hansel and Gretel nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); a
Sinclair Library so lista Hansel
and Gretel de 1984, da Arrow, para
ZX-Spectrum 48K. A pasta reservada
foi renomeada de
`hansel-and-gretel/` para
`scrollvaders/`, slug conferido
livre no catalogo, no repo e na
sequencia 167 antes de fixar o
substituto e de novo antes de
escrever. (Um primeiro substituto
cogitado, Zapman, ja estava ocupado
na sequencia 167 quando conferido
de novo e foi abandonado sem
sobrescrever nada.)

Substituto: Scrollvaders, type-in
para ZX81 em Sinclair Programs,
dezembro de 1983, p. 66, na secao
ZX-81 do sumario da revista. Nao
foi localizada descricao publica
alem de titulo, revista e pagina.

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: os
invasores descem em rolagem
continua, com fileira nova no topo
a cada passo; o canhao na base
atira e cada tipo de invasor vale
10, 20 ou 30 pontos; invasor solta
bomba, que pode ser abatida por 5
pontos; invasor que pousa ou bomba
no canhao custa uma vida (3 vidas);
vence quem completar a cota de
abates, com bonus das vidas
restantes; niveis A (FACIL, NORMAL,
DIFICIL) aceleram a rolagem, que
tambem acelera com os abates; B
cota 20 ou 30; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o canhao, M
  atira. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: esquerda/direita move
  o canhao, fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `scrollvaders` e
  `scrollvaders-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `scrollvaders-mono` e
  `scrollvaders-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `scrollvaders-sg6` e
  `scrollvaders-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play
no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- scrollvaders.bin BSS_END=$2B89
- scrollvaders-basic.bin BSS_END=$2D67
- scrollvaders-mono.bin BSS_END=$2BA8
- scrollvaders-mono-basic.bin
  BSS_END=$2D86
- scrollvaders-sg6.bin BSS_END=$2B91
- scrollvaders-sg6-basic.bin
  BSS_END=$2D6F

Fonte unica em `src/scrollvaders.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
torre bloqueando, tiro, piloto que
abate a cota e vence, derrota parado
por pouso/bomba, pausa, recomecar,
cota 30 e joystick (direita, esquerda,
baixo e abate).
Resultado: 59/59 na CG6, 60/60 na RG6
mono (checagem extra de preto sobre
branco) e 59/59 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
