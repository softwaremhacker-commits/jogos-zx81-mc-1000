# Kill the Chopper - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Darning Needle nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen. A pasta reservada
foi renomeada de `the-darning-needle/`
para `kill-the-chopper/`, slug
conferido livre no catalogo, no repo
e na sequencia 172 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Kill the Chopper,
listagem ZX81 de Making the Most of
Your ZX81 (Tim Hartnell, 1981,
p. 30; sumario da edicao no
archive.org).

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: o canhao antiaereo fica
na zona de baixo da grade 16x11
(fileiras 8-9) e atira para cima, um
tiro por vez; o helicoptero cruza o
ceu (fileiras 1-4) alternando o
sentido a cada um, sobe e desce e
solta bombas que caem na vertical;
abater vale +100, bomba destruida no
ar +25, nuvem dissipada +5 (as 10
nuvens sorteadas bloqueiam o tiro);
bomba no canhao ou explodindo na
coluna dele custa uma vida (3 vidas)
e o helicoptero recomeca sem perder
os abatidos da cota; se o
helicoptero fugir pela borda conta
fuga, e 3 fugas custam uma vida;
cota de 8 ou 12 abatidos, com bonus
de 100 por vida restante; niveis A
mudam o ritmo do helicoptero (FACIL,
NORMAL, DIFICIL) e cada helicoptero
novo e um pouco mais rapido; B cota
8 ou 12; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move, M atira.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `kill-the-chopper` e
  `kill-the-chopper-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `kill-the-chopper-mono` e
  `kill-the-chopper-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `kill-the-chopper-sg6` e
  `kill-the-chopper-sg6-basic`.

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

- kill-the-chopper.bin BSS_END=$2F5F
- kill-the-chopper-basic.bin
  BSS_END=$313D
- kill-the-chopper-mono.bin
  BSS_END=$2F7F
- kill-the-chopper-mono-basic.bin
  BSS_END=$315D
- kill-the-chopper-sg6.bin
  BSS_END=$2F13
- kill-the-chopper-sg6-basic.bin
  BSS_END=$30F1

Fonte unica em `src/kill-the-chopper.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que desvia das bombas baixas,
mira a frente do helicoptero e atira
ate completar a cota de 8 vencendo,
parede bloqueando, tiro, derrota por
bomba no canhao (3 vidas), pausa,
recomecar, cota 12 e joystick (baixo
no chao, sobe e abate helicoptero).
Resultado: 65/65 na CG6, 66/66 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 65/65 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
