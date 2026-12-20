# Snuffles - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Ice Maiden nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e
conto/cantiga infantil. A pasta
reservada foi renomeada de
`the-ice-maiden/` para `snuffles/`,
slug conferido livre no catalogo, no
repo e na sequencia 172 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Snuffles, type-in ZX81
16K de J Hallett em Sinclair
Programs, agosto de 1983, p. 9
(sumario da edicao e descricao
publica no archive.org: recolher
potes de mel da arvore a esquerda
pulando as pedras rolantes, o
buraco e o muro; sob o pote, ele
cai para o jogador; no original, 5/8
move e 0 pula).

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: o
urso anda no chao da grade 16x11,
com a arvore a esquerda e o pote
pendurado na coluna 2; ficar sob o
pote faz ele cair e ser aparado
(+50); levar o pote a cesta na
coluna 14 conta para a cota (+100)
e pendura um pote novo; o muro na
coluna 6 e o buraco na coluna 10 so
se atravessam pulando; as pedras
rolantes vem da direita pelo chao,
caem no buraco ou batem no muro e
renascem a direita (a terceira pedra
entra apos 3 entregas); pedra no
chao ou buraco custa uma vida (3
vidas) e o pote volta a arvore;
pousar sobre a pedra faz quicar
(+10); cota de 6 ou 10 potes, com
bonus de 100 por vida restante;
niveis A mudam o ritmo das pedras
(FACIL, NORMAL, DIFICIL) e cada
entrega acelera um pouco; B cota 6
ou 10; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move, M ou A pula.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita move,
  cima ou fogo pula.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `snuffles` e
  `snuffles-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `snuffles-mono` e
  `snuffles-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `snuffles-sg6` e
  `snuffles-sg6-basic`.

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

- snuffles.bin BSS_END=$303D
- snuffles-basic.bin BSS_END=$321B
- snuffles-mono.bin BSS_END=$3054
- snuffles-mono-basic.bin
  BSS_END=$3232
- snuffles-sg6.bin BSS_END=$2E8D
- snuffles-sg6-basic.bin
  BSS_END=$306B

Fonte unica em `src/snuffles.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
pulo e pouso, muro bloqueando no chao,
piloto que pula muro/buraco/pedras,
apara o pote sob a arvore e entrega na
cesta ate completar a cota de 6
vencendo, derrota caindo no buraco
(3 vidas), pausa, recomecar, cota 10 e
joystick (baixo no chao, entrega pote).
Resultado: 67/67 na CG6, 68/68 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 67/67 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
