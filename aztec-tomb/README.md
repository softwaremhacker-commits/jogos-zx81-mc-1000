# Aztec Tomb - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Snow Queen nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); o jogo
conhecido e a aventura de texto do
ZX Spectrum 48K/C64 (St. Bride's/
Mosaic, 1985), do conto de Andersen.
A pasta reservada foi renomeada de
`the-snow-queen/` para `aztec-tomb/`,
slug conferido livre no catalogo, no
repo e na sequencia 168 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Aztec Tomb, type-in da
secao ZX-81 de Sinclair Programs,
abril de 1984, p. 18, conforme o
sumario da revista e o indice The
Type Fantastic dos type-ins ZX80/81.
Nao foi localizada descricao publica
alem de titulo e pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: o explorador anda pela
camara da tumba (grade 14x9)
recolhendo idolos de ouro (+100,
dourado +250; 3 na tela, renascem
longe dele) ate completar a cota
antes do tempo, com bonus do tempo
restante e das vidas; 5 serpentes
patrulham as fileiras e a mordida
custa uma vida (3 vidas) e devolve o
explorador a entrada, invencivel por
uns segundos; o chicote atordoa a
serpente vizinha por uns segundos e
vale +50; espinhos no chao custam 25
e contam erro, e 3 erros custam uma
vida; as serpentes aceleram a cada
idolo; niveis A (FACIL 150 s, NORMAL
130 s, DIFICIL 90 s, com serpentes
mais rapidas); B cota 10 ou 15;
ESPACO pausa (na pausa, R recomeca e
T volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o explorador,
  M chicote. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem o
  explorador, fogo chicote.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `aztec-tomb` e
  `aztec-tomb-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `aztec-tomb-mono` e
  `aztec-tomb-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `aztec-tomb-sg6` e
  `aztec-tomb-sg6-basic`.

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

- aztec-tomb.bin BSS_END=$2FCA
- aztec-tomb-basic.bin BSS_END=$31A8
- aztec-tomb-mono.bin BSS_END=$2FED
- aztec-tomb-mono-basic.bin
  BSS_END=$31CB
- aztec-tomb-sg6.bin BSS_END=$2EC6
- aztec-tomb-sg6-basic.bin
  BSS_END=$30A4

Fonte unica em `src/aztec-tomb.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que recolhe os idolos (busca de
caminho desviando de espinhos e
serpentes), parede bloqueando, chicote,
cota completa vencendo, derrota por 9
espinhos (3 erros por vida), pausa,
recomecar, cota 15 e joystick (desce,
sobe e recolhe idolo).
Resultado: 66/66 na CG6, 67/67 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
